// Kids Lab · Day-1 test firmware
// Board: Waveshare ESP32-S3-Touch-LCD-5 (SKU 28117, 800x480 RGB, GT911 touch, CH422G expander)
// Measures what docs/01-DEVICE-CONSTRAINTS.md §7 asks for. Four modes (buttons on top):
//   TOUCH  - paint tiles with your fingers (multi-touch, touch-to-draw time)
//   FLAPPY - load test: 2 pipes + a bird, ~30 tiles redrawn per step, tap the grid for 4/6/8 steps per second
//   SAVE   - the same animation while 16 KB is written to flash every 2 s (watch for glitches)
//   BENCH  - tile / full screen / text draw times, PSRAM speed, flash write
//   SAVE: tap the grid to switch the target: FLASH (internal, flickers) / SD (microSD card)
// Serial (USB, any baud): "hello", "stats", "bench", "e <data>" (echo test, replies "a <len>").

#include <Arduino.h>
#include <esp_display_panel.hpp>
#include <FFat.h>
#include <SD_MMC.h>
#include <SD.h>
#include <SPI.h>
#include "font5x7.h"

using namespace esp_panel::board;
using namespace esp_panel::drivers;

#define FW "daytest-3"
struct Pipe { int col, gap; };
static const int W = 800, H = 480, BAR = 64, CELL = 40, GY = 72, COLS = 20, ROWS = 9, HUDY = 440;
static Board *board = nullptr;
static LCD *lcd = nullptr;
static Touch *touch = nullptr;
static uint16_t *buf = nullptr;
static const int BUFPX = W * 48;
static volatile uint32_t vsyncs = 0;
IRAM_ATTR static bool onRefresh(void *) { vsyncs++; return false; }

static inline uint16_t C565(uint8_t r, uint8_t g, uint8_t b) { return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3); }
static uint16_t BG, PANEL, INK, MUTED, YEL, GRN, RED, BLU, PINK, PIPE, SKY, DARK;

// ---------- drawing
static void fillRect(int x, int y, int w, int h, uint16_t c) {
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x;
  if (y + h > H) h = H - y;
  if (w <= 0 || h <= 0) return;
  int rows = min(h, BUFPX / w);
  for (int i = 0; i < w * rows; i++) buf[i] = c;
  for (int yy = 0; yy < h; yy += rows) { int r = min(rows, h - yy); lcd->drawBitmap(x, y + yy, w, r, (const uint8_t *)buf); }
}
static const Glyph *glyph(char c) {
  if (c >= 'a' && c <= 'z') c -= 32;
  for (auto &g : FONT) if (g.c == c) return &g;
  return &FONT[0];
}
static int textW(const char *s, int sc) { return max(0, (int)strlen(s) * 6 * sc - sc); }
static int drawText(int x, int y, const char *s, int sc, uint16_t fg, uint16_t bg, int minW = 0) {
  int tw = textW(s, sc), w = max(tw, minW), h = 7 * sc;
  if (x + w > W) w = W - x;
  if (w <= 0 || w * h > BUFPX) return 0;
  for (int i = 0; i < w * h; i++) buf[i] = bg;
  int n = strlen(s);
  for (int k = 0; k < n; k++) {
    const Glyph *g = glyph(s[k]);
    for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (g->r[ry] & (1 << (4 - rx)))
      for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) {
        int X = k * 6 * sc + rx * sc + px, Y = ry * sc + py;
        if (X < w) buf[Y * w + X] = fg;
      }
  }
  lcd->drawBitmap(x, y, w, h, (const uint8_t *)buf);
  return tw;
}
static void textCenter(int cx, int y, const char *s, int sc, uint16_t fg, uint16_t bg) { drawText(cx - textW(s, sc) / 2, y, s, sc, fg, bg); }
static inline int tileX(int c) { return c * CELL; }
static inline int tileY(int r) { return GY + r * CELL; }
static void tile(int c, int r, uint16_t col) { if (c < 0 || c >= COLS || r < 0 || r >= ROWS) return; fillRect(tileX(c) + 1, tileY(r) + 1, CELL - 2, CELL - 2, col); }

// ---------- state
enum Mode { M_TOUCH, M_FLAPPY, M_SAVE, M_BENCH };
static const char *MODE_NAMES[] = {"TOUCH", "FLAPPY", "SAVE", "BENCH"};
static int mode = M_TOUCH;
static char hud[64] = "";
static bool hudDirty = true;
static uint32_t hz = 0, lastHzAt = 0, lastVs = 0;
static float touchMs = 0; static int maxFingers = 0;
static int sps = 6; static uint32_t lastStep = 0, stepCount = 0;
static uint32_t stepUsSum = 0, stepUsMax = 0, stepN = 0, tilesLast = 0; static float stepAvgMs = 0, stepMaxMs = 0;
static uint32_t lastSave = 0; static float saveMs = -1; static bool saveOk = false, fatOk = false;
static const char *sdMode = "NONE"; static fs::FS *sdFs = nullptr; static bool saveToSd = false; static float sdMs = -1;
static void sdCs(int level) { auto ex = board->getIO_Expander(); if (ex) ex->getBase()->digitalWrite(4, level); }
static void mountSd() {
  sdCs(1);                                             // SD mode: DAT3/CS high
  if (SD_MMC.setPins(12, 11, 13) && SD_MMC.begin("/sdcard", true)) { sdMode = "MMC"; sdFs = &SD_MMC; return; }
  SD_MMC.end();
  sdCs(0);                                             // SPI mode: CS held low by the expander, no CS GPIO
  SPI.begin(12, 13, 11, -1);
  if (SD.begin(255, SPI, 20000000)) { sdMode = "SPI"; sdFs = &SD; return; }
  sdCs(1);
}
struct Bench { float tileUs = -1, fullMs = -1, textUs = -1, psramMBs = -1, sramMBs = -1, flashMs = -1; } bench;

static float saveTo(fs::FS &fs, bool flash);
static void setHud(const char *s) { if (strcmp(s, hud)) { strncpy(hud, s, sizeof(hud) - 1); hudDirty = true; } }
static void drawBar() {
  for (int i = 0; i < 4; i++) {
    uint16_t bg = (i == mode) ? YEL : PANEL, fg = (i == mode) ? DARK : INK;
    fillRect(i * 200 + 4, 4, 192, 56, bg);
    textCenter(i * 200 + 100, 18, MODE_NAMES[i], 4, fg, bg);
  }
}
static void drawHud() {
  char a[24]; snprintf(a, sizeof a, "%u HZ", (unsigned)hz);
  fillRect(0, HUDY, W, H - HUDY, BG);
  drawText(12, HUDY + 10, a, 3, GRN, BG);
  drawText(150, HUDY + 10, hud, 3, INK, BG);
  hudDirty = false;
}

// ---------- flappy load test
static Pipe pipes[2];
static int birdRow = 4, birdDir = 1;
static void drawPipeCol(const Pipe &p, int c) { for (int r = 0; r < ROWS; r++) if (r < p.gap || r >= p.gap + 3) tile(c, r, PIPE); }
static void clearPipeCol(const Pipe &p, int c) { for (int r = 0; r < ROWS; r++) if (r < p.gap || r >= p.gap + 3) tile(c, r, SKY); }
static bool vsyncSync = true, darkSave = false;
static void waitVsync() { uint32_t v = vsyncs, t = millis(); while (vsyncs == v && millis() - t < 40) {} }
static void flappyStart() {
  fillRect(0, GY, W, ROWS * CELL, SKY);
  pipes[0] = {COLS - 2, 2}; pipes[1] = {COLS / 2, 4};
  for (auto &p : pipes) { drawPipeCol(p, p.col); drawPipeCol(p, p.col + 1); }
  birdRow = 4; tile(4, birdRow, YEL);
  stepUsSum = stepUsMax = stepN = 0;
}
static void flappyStep() {
  if (vsyncSync) waitVsync();                      // draw right after a refresh, so the scan doesn't catch a half-drawn step
  uint32_t t0 = micros(); int tiles = 0;
  for (auto &p : pipes) {
    clearPipeCol(p, p.col + 1); tiles += ROWS - 3; // old trailing column: only its wall tiles
    p.col--;
    if (p.col < -2) { p.col = COLS; p.gap = 1 + random(ROWS - 4); }
    drawPipeCol(p, p.col); tiles += ROWS - 3;      // new leading column
  }
  int old = birdRow; birdRow += birdDir; if (birdRow <= 1 || birdRow >= ROWS - 2) birdDir = -birdDir;
  bool wall = false; for (auto &p : pipes) if ((p.col == 4 || p.col + 1 == 4) && (old < p.gap || old >= p.gap + 3)) wall = true;
  tile(4, old, wall ? PIPE : SKY); tile(4, birdRow, YEL); tiles += 2;
  uint32_t us = micros() - t0;
  stepUsSum += us; stepN++; if (us > stepUsMax) stepUsMax = us; tilesLast = tiles; stepCount++;
}

// ---------- flash save test
static uint8_t *saveBuf = nullptr;
static float saveFile() { if (saveToSd) return sdFs ? saveTo(*sdFs, false) : -1; return fatOk ? saveTo(FFat, true) : -1; }
static float saveTo(fs::FS &fs, bool flash) {
  for (int i = 0; i < 16384; i++) saveBuf[i] = (uint8_t)(i * 7 + stepCount);
  auto bl = board->getBacklight();
  if (flash && darkSave && bl) bl->off();
  uint32_t t0 = micros();
  File f = fs.open("/test.bin", FILE_WRITE); if (!f) { if (bl) bl->on(); return -1; }
  f.write(saveBuf, 16384); f.close();
  float ms = (micros() - t0) / 1000.0f;
  if (flash && darkSave && bl) { delay(30); bl->on(); }
  f = fs.open("/test.bin", FILE_READ); saveOk = false;
  if (f) { saveOk = true; for (int i = 0; i < 16384 && saveOk; i += 512) { uint8_t b[512]; f.read(b, 512); if (memcmp(b, saveBuf + i, 512)) saveOk = false; } f.close(); }
  return ms;
}

// ---------- bench
static void printStats();
static void runBench() {
  fillRect(0, GY, W, ROWS * CELL, BG);
  textCenter(W / 2, GY + 160, "MEASURING", 5, YEL, BG);
  delay(200);
  uint32_t t0 = micros();
  for (int i = 0; i < 300; i++) tile(random(COLS), random(ROWS), (uint16_t)random(65535));
  bench.tileUs = (micros() - t0) / 300.0f;
  t0 = micros();
  for (int i = 0; i < 6; i++) fillRect(0, 0, W, H, i & 1 ? BG : PANEL);
  bench.fullMs = (micros() - t0) / 6000.0f;
  fillRect(0, 0, W, H, BG);
  t0 = micros();
  for (int i = 0; i < 50; i++) drawText(40, GY + 40, "SCORE 123", 4, INK, BG);
  bench.textUs = (micros() - t0) / 50.0f;
  uint8_t *ps = (uint8_t *)ps_malloc(1 << 20);
  if (ps) { t0 = micros(); for (int i = 0; i < 10; i++) memset(ps, i, 1 << 20); bench.psramMBs = 10.0f / ((micros() - t0) / 1e6f); free(ps); }
  uint8_t *in = (uint8_t *)heap_caps_malloc(65536, MALLOC_CAP_INTERNAL);
  if (in) { t0 = micros(); for (int i = 0; i < 160; i++) memset(in, i, 65536); bench.sramMBs = 10.0f / ((micros() - t0) / 1e6f); free(in); }
  bench.flashMs = fatOk ? saveTo(FFat, true) : -1; bool fOk = saveOk;
  sdMs = sdFs ? saveTo(*sdFs, false) : -1; bool sOk = saveOk; saveOk = fOk;
  // show
  fillRect(0, 0, W, H, BG); drawBar();
  char l[48]; int y = GY + 8;
  snprintf(l, sizeof l, "TILE 40PX  %.0f US", bench.tileUs); drawText(30, y, l, 4, INK, BG); y += 44;
  snprintf(l, sizeof l, "FULL SCREEN  %.1f MS", bench.fullMs); drawText(30, y, l, 4, INK, BG); y += 44;
  snprintf(l, sizeof l, "TEXT  %.0f US", bench.textUs); drawText(30, y, l, 4, INK, BG); y += 44;
  snprintf(l, sizeof l, "PSRAM %.0f  SRAM %.0f MB/S", bench.psramMBs, bench.sramMBs); drawText(30, y, l, 4, INK, BG); y += 44;
  snprintf(l, sizeof l, "FLASH 16KB  %.0f MS %s", bench.flashMs, saveOk ? "OK" : "FAIL"); drawText(30, y, l, 4, INK, BG); y += 44;
  snprintf(l, sizeof l, "SD %s 16KB  %.0f MS %s", sdMode, sdMs, sdFs ? (sOk ? "OK" : "FAIL") : ""); drawText(30, y, l, 4, INK, BG); y += 44;
  snprintf(l, sizeof l, "MAX FINGERS  %d", maxFingers); drawText(30, y, l, 4, INK, BG);
  setHud("TAP BENCH TO RUN AGAIN"); hudDirty = true;
  printStats();
}

// ---------- modes
static uint32_t touchPaintN = 0;
static void enterMode(int m) {
  mode = m; drawBar();
  if (m == M_TOUCH) { fillRect(0, GY, W, ROWS * CELL, BG); for (int c = 0; c < COLS; c++) for (int r = 0; r < ROWS; r++) tile(c, r, PANEL); setHud("TOUCH THE TILES"); }
  if (m == M_FLAPPY || m == M_SAVE) { flappyStart(); lastSave = millis(); saveMs = -1; }
  if (m == M_SAVE) sps = 8;
  if (m == M_BENCH) runBench();
  hudDirty = true;
}

static bool wasDown = false;
static void pollTouch() {
  uint32_t t0 = micros();
  if (!touch->readRawData(-1, -1, 0)) return;
  TouchPoint pts[5]; int n = touch->getPoints(pts, 5);
  if (n < 0) n = 0;
  if (n > maxFingers) maxFingers = n;
  bool down = n > 0, press = down && !wasDown; wasDown = down;
  if (!down) return;
  if (press && pts[0].y < BAR + 4) { int m = constrain(pts[0].x / 200, 0, 3); enterMode(m); return; }
  if (mode == M_TOUCH) {
    static const uint16_t *cols[5] = {&YEL, &GRN, &BLU, &RED, &PINK};
    for (int i = 0; i < n; i++) { int c = pts[i].x / CELL, r = (pts[i].y - GY) / CELL; if (pts[i].y >= GY) tile(c, r, *cols[i % 5]); }
    touchMs = (micros() - t0) / 1000.0f; touchPaintN++;
    char s[48]; snprintf(s, sizeof s, "READ+DRAW %.1f MS  FINGERS %d MAX %d", touchMs, n, maxFingers); setHud(s);
  } else if (press && mode == M_FLAPPY && pts[0].y >= HUDY) { vsyncSync = !vsyncSync;
  } else if (press && mode == M_FLAPPY && pts[0].y >= GY) { sps = sps == 4 ? 6 : sps == 6 ? 8 : 4; stepUsSum = stepUsMax = stepN = 0;
  } else if (press && mode == M_SAVE && pts[0].y >= GY) { saveToSd = !saveToSd; saveMs = -1; }
}

// ---------- serial
static void printStats() {
  Serial.printf("{\"t\":\"stats\",\"fw\":\"%s\",\"hz\":%u,\"sps\":%d,\"tiles\":%u,\"stepAvgMs\":%.2f,\"stepMaxMs\":%.2f,\"touchMs\":%.2f,\"maxFingers\":%d,"
                "\"saveMs\":%.1f,\"saveOk\":%s,\"tileUs\":%.1f,\"fullMs\":%.2f,\"textUs\":%.1f,\"psramMBs\":%.0f,\"sramMBs\":%.0f,\"vsync\":%s,\"flashMs\":%.1f,\"sd\":\"%s\",\"sdMs\":%.1f,\"saveTo\":\"%s\"}\n",
                FW, (unsigned)hz, sps, (unsigned)tilesLast, stepAvgMs, stepMaxMs, touchMs, maxFingers, saveMs, saveOk ? "true" : "false",
                bench.tileUs, bench.fullMs, bench.textUs, bench.psramMBs, bench.sramMBs, vsyncSync ? "true" : "false", bench.flashMs, sdMode, sdMs, saveToSd ? "sd" : "flash");
}
static char line[1200]; static int lineN = 0;
static void pollSerial() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c != '\n') { if (lineN < (int)sizeof(line) - 1) line[lineN++] = c; continue; }
    line[lineN] = 0; int n = lineN; lineN = 0;
    if (!strcmp(line, "hello")) Serial.printf("{\"t\":\"hello\",\"device\":\"waveshare-s3-lcd5-800x480\",\"fw\":\"%s\",\"psram\":%u,\"flash\":%u,\"fat\":%s,\"fatFree\":%u,\"sd\":\"%s\"}\n",
                                              FW, (unsigned)ESP.getPsramSize(), (unsigned)ESP.getFlashChipSize(), fatOk ? "true" : "false", fatOk ? (unsigned)(FFat.totalBytes() - FFat.usedBytes()) : 0, sdMode);
    else if (!strcmp(line, "stats")) printStats();
    else if (!strcmp(line, "bench")) enterMode(M_BENCH);
    else if (n >= 2 && line[0] == 'e' && line[1] == ' ') Serial.printf("a %d\n", n - 2);
  }
}

void setup() {
  Serial.setRxBufferSize(8192);
  Serial.begin(115200);
  BG = C565(15, 12, 41); PANEL = C565(31, 27, 69); INK = C565(255, 255, 255); MUTED = C565(150, 145, 200);
  YEL = C565(255, 216, 77); GRN = C565(43, 196, 138); RED = C565(230, 70, 70); BLU = C565(76, 195, 255); PINK = C565(255, 95, 162);
  PIPE = C565(61, 220, 132); SKY = C565(22, 38, 59); DARK = C565(31, 27, 69);
  buf = (uint16_t *)heap_caps_malloc(BUFPX * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  if (!buf) buf = (uint16_t *)ps_malloc(BUFPX * 2);
  saveBuf = (uint8_t *)malloc(16384);
  board = new Board();
  if (!board->begin()) { Serial.println("{\"t\":\"err\",\"code\":\"board\"}"); return; }
  lcd = board->getLCD(); touch = board->getTouch();
  lcd->attachRefreshFinishCallback(onRefresh);
  auto bl = board->getBacklight(); if (bl) bl->on();
  fillRect(0, 0, W, H, BG);
  textCenter(W / 2, 150, "KIDS LAB", 10, YEL, BG);
  textCenter(W / 2, 250, "DAY 1 TEST", 5, INK, BG);
  fatOk = FFat.begin(true);
  mountSd();
  textCenter(W / 2, 330, sdFs ? "SD CARD OK" : "NO SD CARD", 4, sdFs ? GRN : MUTED, BG);
  delay(1200);
  fillRect(0, 0, W, H, BG);
  enterMode(M_TOUCH);
  Serial.println("{\"t\":\"boot\",\"fw\":\"" FW "\"}");
}

static uint32_t lastTouch = 0, lastStatsAt = 0;
void loop() {
  if (!lcd) { delay(1000); return; }
  uint32_t now = millis();
  pollSerial();
  if (now - lastTouch >= 8) { lastTouch = now; pollTouch(); }
  if ((mode == M_FLAPPY || mode == M_SAVE) && now - lastStep >= 1000u / sps) {
    lastStep = now; flappyStep();
    if (mode == M_SAVE && now - lastSave >= 2000) { lastSave = now; saveMs = saveFile(); }
  }
  if (now - lastHzAt >= 1000) {
    uint32_t v = vsyncs; hz = (v - lastVs) * 1000 / (now - lastHzAt); lastVs = v; lastHzAt = now;
    if (stepN) { stepAvgMs = stepUsSum / 1000.0f / stepN; stepMaxMs = stepUsMax / 1000.0f; stepUsSum = stepUsMax = stepN = 0; }
    char s[64];
    if (mode == M_FLAPPY) { snprintf(s, sizeof s, "%d SPS  %u TILES  %.1f MS  SYNC %s", sps, (unsigned)tilesLast, stepAvgMs, vsyncSync ? "ON" : "OFF"); setHud(s); }
    if (mode == M_SAVE) { snprintf(s, sizeof s, "TO %s  %.0f MS  %s", saveToSd ? "SD" : "FLASH", saveMs, saveMs < 0 ? (saveToSd ? (sdFs ? "WAIT" : "NO CARD") : "WAIT") : (saveOk ? "OK" : "FAIL")); setHud(s); }
    hudDirty = true;
  }
  if (hudDirty) drawHud();
  if (now - lastStatsAt >= 5000) { lastStatsAt = now; printStats(); }
}
