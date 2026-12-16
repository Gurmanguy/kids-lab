// Kids Lab · screen showcase: what the Waveshare ESP32-S3-Touch-LCD-5 can do, in 5 tabs.
//   TOUCH   paint with up to 5 fingers at once
//   MOTION  bouncing balls redrawn every refresh; tap to throw more; live FPS
//   SPEED   drawing, memory, processor and SD card speeds as bars
//   RADIO   Wi-Fi networks and Bluetooth devices nearby (it is a small connected computer)
//   SYSTEM  chip, cores, memory, SD card, built-in temperature sensor, refresh rate, uptime
// After the demo, put the Kids Lab player back: the update page, or bash tools/flash_dev.sh
#include <Arduino.h>
#include <esp_display_panel.hpp>
#include <SD_MMC.h>
#include <WiFi.h>
#include <BLE.h>
#include "font5x7.h"
using namespace esp_panel::board;
using namespace esp_panel::drivers;

static const int W = 800, H = 480, TABH = 64, BUFPX = W * 48;
static Board *board; static LCD *lcd; static Touch *touch; static uint16_t *buf;
static volatile uint32_t vsyncs = 0; IRAM_ATTR static bool onRefresh(void *) { vsyncs++; return false; }
static void waitVsync() { uint32_t v = vsyncs, t = millis(); while (vsyncs == v && millis() - t < 40) {} }
static inline uint16_t C(uint32_t h) { uint8_t r = h >> 16, g = h >> 8, b = h; return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3); }
static uint16_t BG, PANEL, PANEL2, INK, MUTED, YEL, GRN, RED, BLU, PINK, PUR;

static void fillRect(int x, int y, int w, int h, uint16_t c) {
  if (x < 0) { w += x; x = 0; } if (y < 0) { h += y; y = 0; } if (x + w > W) w = W - x; if (y + h > H) h = H - y; if (w <= 0 || h <= 0) return;
  int rows = std::min(h, BUFPX / w); for (int i = 0; i < w * rows; i++) buf[i] = c;
  for (int yy = 0; yy < h; yy += rows) lcd->drawBitmap(x, y + yy, w, std::min(rows, h - yy), (const uint8_t *)buf);
}
static const Glyph *glyph(char c) { if (c >= 'a' && c <= 'z') c -= 32; for (auto &g : FONT) if (g.c == c) return &g; return &FONT[0]; }
static int textW(const char *s, int sc) { return std::max(0, (int)strlen(s) * 6 * sc - sc); }
static void text(int x, int y, const char *s, int sc, uint16_t fg, uint16_t bg, int minW = 0) {
  int tw = textW(s, sc), w = std::max(tw, minW), h = 7 * sc; if (x + w > W) w = W - x; if (w <= 0 || w * h > BUFPX) return;
  for (int i = 0; i < w * h; i++) buf[i] = bg;
  for (int k = 0, n = strlen(s); k < n; k++) { const Glyph *g = glyph(s[k]);
    for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (g->r[ry] & (1 << (4 - rx)))
      for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) { int X = k * 6 * sc + rx * sc + px; if (X < w) buf[(ry * sc + py) * w + X] = fg; } }
  lcd->drawBitmap(x, y, w, h, (const uint8_t *)buf);
}
static void textC(int cx, int y, const char *s, int sc, uint16_t fg, uint16_t bg) { text(cx - textW(s, sc) / 2, y, s, sc, fg, bg); }
static void disc(int cx, int cy, int r, uint16_t c) {   // a filled circle, drawn as one small bitmap
  int d = 2 * r + 1; if (d * d > BUFPX) return; int x0 = cx - r, y0 = cy - r;
  int cx0 = std::max(0, x0), cy0 = std::max(TABH, y0), cx1 = std::min(W, x0 + d), cy1 = std::min(H, y0 + d); if (cx1 <= cx0 || cy1 <= cy0) return;
  int w = cx1 - cx0, h = cy1 - cy0;
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { int dx = cx0 + x - cx, dy = cy0 + y - cy; buf[y * w + x] = dx * dx + dy * dy <= r * r ? c : BG; }
  // only paint the circle's own pixels: draw row runs
  for (int y = 0; y < h; y++) { int dy = cy0 + y - cy; if (abs(dy) > r) continue; int hw = (int)sqrtf((float)(r * r - dy * dy)); int a = std::max(cx0, cx - hw), b = std::min(cx1, cx + hw + 1); if (b > a) lcd->drawBitmap(a, cy0 + y, b - a, 1, (const uint8_t *)(buf + y * w + (a - cx0))); }
}

// ---------- tabs
enum { T_TOUCH, T_MOTION, T_SPEED, T_RADIO, T_SYSTEM, NT };
static const char *TAB[NT] = {"TOUCH", "MOTION", "SPEED", "RADIO", "SYSTEM"};
static int tab = -1;
static void drawTabs() { int tw = W / NT; for (int i = 0; i < NT; i++) { uint16_t bg = i == tab ? PUR : PANEL; fillRect(i * tw, 0, tw - 2, TABH - 4, bg); textC(i * tw + tw / 2, 18, TAB[i], 4, i == tab ? INK : MUTED, bg); } fillRect(0, TABH - 4, W, 4, BG); }
static void clearBody() { fillRect(0, TABH, W, H - TABH, BG); }
static void footer(const char *s) { fillRect(0, H - 36, W, 36, PANEL); textC(W / 2, H - 28, s, 3, MUTED, PANEL); }

// TOUCH
static const uint16_t *FCOL; static uint16_t fcol[5]; static int lastX[5], lastY[5]; static bool had[5]; static int maxF = 0;
static void touchEnter() { clearBody(); footer("PAINT WITH UP TO 5 FINGERS  -  TAP TOUCH TO CLEAR"); maxF = 0; memset(had, 0, sizeof had); }
static void touchPoint(int i, int x, int y) {
  if (y < TABH + 10 || y > H - 50) { had[i] = false; return; }
  if (had[i]) { int dx = x - lastX[i], dy = y - lastY[i], n = std::max(1, (int)(sqrtf(dx * dx + dy * dy) / 5)); for (int k = 1; k <= n; k++) disc(lastX[i] + dx * k / n, lastY[i] + dy * k / n, 11, fcol[i]); }
  else disc(x, y, 11, fcol[i]);
  lastX[i] = x; lastY[i] = y; had[i] = true;
}
// MOTION
struct Ball { float x, y, vx, vy; int r; uint16_t c; int ox, oy; };
static Ball balls[120]; static int nb = 0; static uint32_t mFrames = 0, mAt = 0; static int mFps = 0;
static void addBall(float x, float y) { if (nb >= 120) return; Ball &b = balls[nb++]; b.x = x; b.y = y; float a = random(628) / 100.0f, s = 3 + random(50) / 10.0f; b.vx = cosf(a) * s; b.vy = sinf(a) * s; b.r = 8 + random(10); const uint16_t cs[5] = {YEL, GRN, BLU, PINK, RED}; b.c = cs[random(5)]; b.ox = -999; }
static void motionEnter() { clearBody(); footer("TAP TO THROW MORE BALLS"); nb = 0; for (int i = 0; i < 30; i++) addBall(400, 260); mFrames = 0; mAt = millis(); }
static void motionTick() {
  waitVsync();
  for (int i = 0; i < nb; i++) { Ball &b = balls[i]; b.vy += 0.15f; b.x += b.vx; b.y += b.vy;
    if (b.x < b.r) { b.x = b.r; b.vx = -b.vx; } if (b.x > W - b.r) { b.x = W - b.r; b.vx = -b.vx; }
    if (b.y < TABH + b.r) { b.y = TABH + b.r; b.vy = -b.vy; } if (b.y > H - 40 - b.r) { b.y = H - 40 - b.r; b.vy = -b.vy * 0.92f; if (fabsf(b.vy) < 2) b.vy = -6 - random(4); } }
  for (int i = 0; i < nb; i++) { Ball &b = balls[i]; if (b.ox > -999) disc(b.ox, b.oy, b.r + 1, BG); }
  for (int i = 0; i < nb; i++) { Ball &b = balls[i]; disc((int)b.x, (int)b.y, b.r, b.c); b.ox = (int)b.x; b.oy = (int)b.y; }
  mFrames++; uint32_t now = millis();
  if (now - mAt >= 1000) { mFps = mFrames * 1000 / (now - mAt); mFrames = 0; mAt = now; char s[48]; snprintf(s, sizeof s, "%d BALLS  %d FPS", nb, mFps); fillRect(0, H - 36, W, 36, PANEL); textC(W / 2, H - 28, s, 3, YEL, PANEL); }
}
// SPEED
static void bar(int y, const char *label, float v, float full, const char *unit, uint16_t c) {
  char s[40]; text(30, y, label, 3, INK, BG); int bw = (int)(460 * std::min(1.0f, v / full)); fillRect(260, y - 4, 460, 30, PANEL); fillRect(260, y - 4, std::max(4, bw), 30, c);
  snprintf(s, sizeof s, "%.0f %s", v, unit); text(270, y + 1, s, 3, BG, c, 0);
}
static void speedEnter() {
  clearBody(); textC(W / 2, 220, "MEASURING...", 5, YEL, BG); delay(100);
  uint32_t t0 = micros(); for (int i = 0; i < 10; i++) fillRect(0, TABH, W, H - TABH, i & 1 ? BG : PANEL); float fullFps = 10 / ((micros() - t0) / 1e6f);
  uint8_t *ps = (uint8_t *)ps_malloc(1 << 20); float psr = 0; if (ps) { t0 = micros(); for (int i = 0; i < 10; i++) memset(ps, i, 1 << 20); psr = 10 / ((micros() - t0) / 1e6f); free(ps); }
  uint8_t *in = (uint8_t *)heap_caps_malloc(65536, MALLOC_CAP_INTERNAL); float sr = 0; if (in) { t0 = micros(); for (int i = 0; i < 320; i++) memset(in, i, 65536); sr = 20 / ((micros() - t0) / 1e6f); free(in); }
  volatile float acc = 1; t0 = micros(); for (int i = 0; i < 2000000; i++) acc = acc * 1.0000001f + 0.5f; float mflops = 4.0f / ((micros() - t0) / 1e6f);
  float sdw = 0, sdr = 0; uint8_t *blk = (uint8_t *)malloc(32768);
  if (blk && SD_MMC.cardType() != CARD_NONE) { memset(blk, 7, 32768);
    File f = SD_MMC.open("/speed.tmp", FILE_WRITE); t0 = micros(); if (f) { for (int i = 0; i < 32; i++) f.write(blk, 32768); f.close(); sdw = 1024 / ((micros() - t0) / 1e6f); }
    f = SD_MMC.open("/speed.tmp"); t0 = micros(); if (f) { while (f.read(blk, 32768) > 0) {} f.close(); sdr = 1024 / ((micros() - t0) / 1e6f); } SD_MMC.remove("/speed.tmp"); }
  if (blk) free(blk);
  clearBody(); int y = TABH + 24;
  bar(y, "FULL SCREEN", fullFps, 60, "PER SEC", GRN); y += 58;
  bar(y, "FAST MEMORY", sr, 1000, "MB/S", BLU); y += 58;
  bar(y, "BIG MEMORY", psr, 200, "MB/S", BLU); y += 58;
  bar(y, "PROCESSOR", mflops, 400, "M OPS/S", YEL); y += 58;
  bar(y, "SD WRITE", sdw, 4000, "KB/S", PINK); y += 58;
  bar(y, "SD READ", sdr, 8000, "KB/S", PINK);
  footer("TAP SPEED TO MEASURE AGAIN");
}
// RADIO
static void radioEnter() {
  clearBody(); textC(W / 2, 200, "LISTENING FOR WI-FI...", 4, YEL, BG);
  WiFi.mode(WIFI_STA); int n = WiFi.scanNetworks();
  clearBody(); char s[64]; snprintf(s, sizeof s, "WI-FI NETWORKS: %d", std::max(0, n)); text(30, TABH + 16, s, 4, YEL, BG);
  for (int i = 0; i < std::min(n, 6); i++) { int y = TABH + 64 + i * 40, rssi = WiFi.RSSI(i), lv = rssi > -55 ? 4 : rssi > -67 ? 3 : rssi > -78 ? 2 : 1;
    for (int k = 0; k < 4; k++) fillRect(30 + k * 12, y + 24 - k * 7, 8, 4 + k * 7, k < lv ? GRN : PANEL);
    String nm = WiFi.SSID(i); if (!nm.length()) nm = "(HIDDEN)"; if (nm.length() > 24) nm = nm.substring(0, 24); snprintf(s, sizeof s, "%s  %d DBM", nm.c_str(), rssi); text(90, y + 4, s, 3, INK, BG); }
  WiFi.scanDelete(); WiFi.mode(WIFI_OFF);
  fillRect(0, H - 110, W, 70, BG); textC(W / 2, H - 100, "LISTENING FOR BLUETOOTH...", 3, YEL, BG);
  static bool bleUp = false; if (!bleUp) bleUp = (bool)BLE.begin("KidsLab"); int nb2 = 0;
  if (bleUp) { BLEScan sc = BLE.getScan(); if (sc) { sc.setActiveScan(true); sc.setFilterDuplicates(true); BLEScan::Results r = sc.startBlocking(4000); nb2 = r.size(); } }
  fillRect(0, H - 110, W, 70, BG); snprintf(s, sizeof s, "BLUETOOTH DEVICES NEARBY: %d", nb2); textC(W / 2, H - 100, s, 4, BLU, BG);
  footer("TAP RADIO TO SCAN AGAIN");
}
// SYSTEM
static void sysEnter() {
  clearBody(); char s[64]; int y = TABH + 20; auto line = [&](const char *k, const char *v) { text(40, y, k, 3, MUTED, BG); text(330, y, v, 3, INK, BG); y += 42; };
  snprintf(s, sizeof s, "%s  %d CORES  %d MHZ", ESP.getChipModel(), ESP.getChipCores(), ESP.getCpuFreqMHz()); line("PROCESSOR", s);
  snprintf(s, sizeof s, "%u MB", (unsigned)(ESP.getFlashChipSize() >> 20)); line("FLASH", s);
  snprintf(s, sizeof s, "%u MB  (%u MB FREE)", (unsigned)(ESP.getPsramSize() >> 20), (unsigned)(ESP.getFreePsram() >> 20)); line("BIG MEMORY", s);
  snprintf(s, sizeof s, "%u KB FREE", (unsigned)(heap_caps_get_free_size(MALLOC_CAP_INTERNAL) >> 10)); line("FAST MEMORY", s);
  if (SD_MMC.cardType() != CARD_NONE) snprintf(s, sizeof s, "%u MB  (%u MB USED)", (unsigned)(SD_MMC.cardSize() >> 20), (unsigned)(SD_MMC.usedBytes() >> 20)); else strcpy(s, "NONE"); line("SD CARD", s);
  snprintf(s, sizeof s, "800 X 480  5 TOUCH POINTS"); line("SCREEN", s);
  { uint32_t v = vsyncs; delay(500); snprintf(s, sizeof s, "%u HZ", (unsigned)((vsyncs - v) * 2)); line("REFRESH", s); }
  snprintf(s, sizeof s, "%.1f C", temperatureRead()); line("CHIP TEMPERATURE", s);
  snprintf(s, sizeof s, "%lu MIN %lu SEC", millis() / 60000, (millis() / 1000) % 60); line("UPTIME", s);
  footer("WI-FI  BLUETOOTH  USB  SD  BATTERY  CAN  RS485  I2C");
}
static void enter(int t) { tab = t; drawTabs(); if (t == T_TOUCH) touchEnter(); else if (t == T_MOTION) motionEnter(); else if (t == T_SPEED) speedEnter(); else if (t == T_RADIO) radioEnter(); else sysEnter(); }

static int tPrev = 0;
static void pollTouch() {
  if (!touch->readRawData(-1, -1, 0)) return; TouchPoint p[5]; int n = touch->getPoints(p, 5); if (n < 0) n = 0;
  if (n > 0 && tPrev == 0 && p[0].y < TABH) { enter(std::min(NT - 1, p[0].x / (W / NT))); tPrev = n; return; }
  if (tab == T_TOUCH) { maxF = std::max(maxF, n); for (int i = 0; i < 5; i++) if (i < n) touchPoint(i, p[i].x, p[i].y); else had[i] = false;
    if (n > 0) { char s[40]; snprintf(s, sizeof s, "FINGERS %d   MOST AT ONCE %d", n, maxF); fillRect(0, H - 36, W, 36, PANEL); textC(W / 2, H - 28, s, 3, YEL, PANEL); } }
  if (tab == T_MOTION && n > tPrev) for (int k = tPrev; k < n; k++) for (int j = 0; j < 6; j++) addBall(p[k].x, p[k].y);
  tPrev = n;
}
void setup() {
  Serial.begin(115200);
  board = new Board(); if (!board->begin()) return;
  lcd = board->getLCD(); touch = board->getTouch(); lcd->attachRefreshFinishCallback(onRefresh);
  buf = (uint16_t *)heap_caps_malloc(BUFPX * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); if (!buf) buf = (uint16_t *)ps_malloc(BUFPX * 2);
  BG = C(0x0f0c29); PANEL = C(0x1f1b45); PANEL2 = C(0x2a2560); INK = C(0xffffff); MUTED = C(0xb8b4e6); YEL = C(0xffd84d); GRN = C(0x2bc48a); RED = C(0xff5a5a); BLU = C(0x4cc3ff); PINK = C(0xff5fa2); PUR = C(0x6a4cff);
  fcol[0] = YEL; fcol[1] = PINK; fcol[2] = BLU; fcol[3] = GRN; fcol[4] = RED;
  auto bl = board->getBacklight(); if (bl) bl->on();
  { auto ex = board->getIO_Expander(); if (ex) ex->getBase()->digitalWrite(4, 1); } SD_MMC.setPins(12, 11, 13); SD_MMC.begin("/sdcard", true);
  fillRect(0, 0, W, H, BG); textC(W / 2, 170, "KIDS LAB", 10, YEL, BG); textC(W / 2, 270, "WHAT THIS SCREEN CAN DO", 4, INK, BG); delay(1500);
  enter(T_SYSTEM);
}
static uint32_t lastT = 0;
void loop() {
  if (!lcd) { delay(1000); return; }
  uint32_t now = millis(); if (now - lastT >= 8) { lastT = now; pollTouch(); }
  if (tab == T_MOTION) motionTick();
}
