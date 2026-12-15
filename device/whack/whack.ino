// Kids Lab · Whack-a-Mole on the device (test build, the game is built in; no USB loading yet)
// Board: Waveshare ESP32-S3-Touch-LCD-5, 800x480. Bar 40 px + 4x3 holes of 200x146 px.
// Rules (the platform's full game, contracts/whack-rules.md, medium level):
//   tap mole -> hide, +1 · tap gold -> +5 · tap bomb -> life -1 · tap empty hole or a peeker -> -1
//   a mole gets away -> life -1 · no lives -> game over · 30 s round · every 10 s the moles get faster
//   moles: fast / medium / slow (x0.8 / x1 / x1.25 of 1.0 s, floor 0.8 s); peekers 25% (come half out: slow / medium / fast)
//   pops: mole 60%, gold 20%, bomb 20%; a new one every 0.5-0.8 s
// Drawing: sprites are built once in RAM; a hole is redrawn only when what it shows changes, right after a refresh.

#include <Arduino.h>
#include <esp_display_panel.hpp>
#include "font5x7.h"

using namespace esp_panel::board;
using namespace esp_panel::drivers;

enum Kind { K_MOLE, K_GOLD, K_BOMB, K_PEEK };
struct Mole { bool on; Kind kind; uint32_t t0; uint16_t upMs; uint16_t riseMs; bool hit; uint32_t hitAt; };
struct Fx { uint32_t until; char text[6]; uint16_t color; };

static const int W = 800, H = 480, BAR = 40, CW = 200, CH = 146, COLS = 4, ROWS = 3;
static const int REGX = 20, RW = 160, RH = 146, HOLEY = 112;        // redraw region inside a cell, hole line
static const int SW = 100, SH = 120;                              // sprite size
static const uint16_t KEY = 0xF81F;                               // transparent sprite pixel
static Board *board = nullptr; static LCD *lcd = nullptr; static Touch *touch = nullptr;
static uint16_t *buf = nullptr; static const int BUFPX = W * 40;
static uint16_t *cellBg, *cellBuf, *spr[5];                       // 0 mole, 1 gold, 2 bomb, 3 dizzy mole, 4 boom
static volatile uint32_t vsyncs = 0;
IRAM_ATTR static bool onRefresh(void *) { vsyncs++; return false; }
static void waitVsync() { uint32_t v = vsyncs, t = millis(); while (vsyncs == v && millis() - t < 40) {} }
static inline uint16_t C(uint32_t hex) { uint8_t r = hex >> 16, g = hex >> 8, b = hex; return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3); }
static uint16_t BAR_BG, INK, MUTED, YEL, RED, GRN, PANEL, GRASS, GRASS2, HOLE, RIM, LIP;

// ---------- text
static const Glyph *glyph(char c) { if (c >= 'a' && c <= 'z') c -= 32; for (auto &g : FONT) if (g.c == c) return &g; return &FONT[0]; }
static int textW(const char *s, int sc) { return max(0, (int)strlen(s) * 6 * sc - sc); }
static void blitText(uint16_t *b, int bw, int bh, int x, int y, const char *s, int sc, uint16_t fg) {
  for (int k = 0, n = strlen(s); k < n; k++) { const Glyph *g = glyph(s[k]);
    for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (g->r[ry] & (1 << (4 - rx)))
      for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) { int X = x + k * 6 * sc + rx * sc + px, Y = y + ry * sc + py; if (X >= 0 && Y >= 0 && X < bw && Y < bh) b[Y * bw + X] = fg; } }
}
static void fillRect(int x, int y, int w, int h, uint16_t c) {
  if (x + w > W) w = W - x; if (y + h > H) h = H - y; if (w <= 0 || h <= 0) return;
  int rows = min(h, BUFPX / w); for (int i = 0; i < w * rows; i++) buf[i] = c;
  for (int yy = 0; yy < h; yy += rows) { int r = min(rows, h - yy); lcd->drawBitmap(x, y + yy, w, r, (const uint8_t *)buf); }
}
static void drawText(int x, int y, const char *s, int sc, uint16_t fg, uint16_t bg, int boxW = 0) {
  int tw = textW(s, sc), w = max(tw, boxW), h = 7 * sc; if (x + w > W) w = W - x; if (w * h > BUFPX) return;
  for (int i = 0; i < w * h; i++) buf[i] = bg;
  blitText(buf, w, h, (w - tw) / 2, 0, s, sc, fg);
  lcd->drawBitmap(x, y, w, h, (const uint8_t *)buf);
}

// ---------- sprites (built once)
static inline bool inEl(float x, float y, float cx, float cy, float rx, float ry) { float a = (x - cx) / rx, b = (y - cy) / ry; return a * a + b * b <= 1; }
static void buildSprite(uint16_t *s, int which) {
  uint16_t body = which == 1 ? C(0xf2b632) : C(0x8b5a2b), belly = which == 1 ? C(0xffe08a) : C(0xc08a55);
  for (int y = 0; y < SH; y++) for (int x = 0; x < SW; x++) {
    float px = x + .5f, py = y + .5f; uint16_t c = KEY;
    if (which == 2) {          // bomb
      if (inEl(px, py, 50, 74, 40, 40)) c = C(0x23232b);
      if (inEl(px, py, 36, 60, 10, 8)) c = C(0x5a5a6a);
      if (x >= 46 && x < 54 && y >= 22 && y < 38) c = C(0x8a6a3a);
      if (inEl(px, py, 50, 16, 9, 9)) c = C(0xff8a2a); if (inEl(px, py, 50, 16, 4.5, 4.5)) c = C(0xffe27a);
    } else if (which == 4) {   // boom
      float a = atan2f(py - 64, px - 50), r = sqrtf((px - 50) * (px - 50) + (py - 64) * (py - 64)), spike = 34 + 12 * cosf(a * 8);
      if (r < spike) c = C(0xff8a2a); if (r < spike * .6f) c = C(0xffe27a);
    } else {                   // mole (0), gold (1), dizzy (3)
      if (inEl(px, py, 50, 66, 46, 58)) c = body;
      if (inEl(px, py, 50, 92, 28, 30)) c = belly;
      if (inEl(px, py, 18, 30, 9, 9) || inEl(px, py, 82, 30, 9, 9)) c = body;   // ears
      if (which == 3) {
        for (int e = 0; e < 2; e++) { float ex = e ? 66 : 34, dx = px - ex, dy = py - 46; if (fabsf(dx) < 8 && fabsf(dy) < 8 && (fabsf(dx - dy) < 2.2f || fabsf(dx + dy) < 2.2f)) c = C(0x1a1208); }
      } else {
        if (inEl(px, py, 34, 46, 6.5, 6.5) || inEl(px, py, 66, 46, 6.5, 6.5)) c = C(0x1a1208);
        if (inEl(px, py, 36, 44, 2.2, 2.2) || inEl(px, py, 68, 44, 2.2, 2.2)) c = C(0xffffff);
      }
      if (inEl(px, py, 50, 62, 9, 7)) c = C(0xff8fb1);
      if (x >= 45 && x < 55 && y >= 70 && y < 79) c = C(0xffffff);
      if (which == 1 && inEl(px, py, 30, 36, 5, 9)) c = C(0xfff4c4);              // gold shine
    }
    s[y * SW + x] = c;
  }
}
static void buildCellBg() {
  for (int y = 0; y < RH; y++) for (int x = 0; x < RW; x++) {
    float px = x + .5f, py = y + .5f; uint16_t c = ((y / 12) & 1) ? GRASS : GRASS2;
    if (inEl(px, py, 80, HOLEY, 70, 24) && py > HOLEY) c = LIP;                     // front lip
    if (inEl(px, py, 80, HOLEY, 64, 20)) c = HOLE;
    if (!inEl(px, py, 80, HOLEY, 60, 17) && inEl(px, py, 80, HOLEY, 64, 20) && py < HOLEY) c = RIM;
    cellBg[y * RW + x] = c;
  }
}

// ---------- game state
static Mole moles[COLS * ROWS]; static Fx fx[COLS * ROWS];
static int score = 0, lives = 3, faster = 0; static uint32_t gameStart = 0, nextPop = 0, endAt = 0;
static bool started = false, over = false; static const char *overTitle = "";
static const uint32_t ROUND_MS = 30000;
static int lastSig[COLS * ROWS];

static float heightOf(const Mole &m, uint32_t now) {   // 0 = hidden, 1 = fully out
  if (!m.on) return 0;
  uint32_t t = now - m.t0; float top = m.kind == K_PEEK ? 0.5f : 1.0f;
  if (m.hit) { uint32_t h = now - m.hitAt; return h < 220 ? top : max(0.0f, top * (1 - (h - 220) / 140.0f)); }
  if (t < m.riseMs) { float a = t / (float)m.riseMs; return top * (1 - (1 - a) * (1 - a)); }
  if (t < m.riseMs + m.upMs) return top;
  uint32_t s = t - m.riseMs - m.upMs; return s < m.riseMs ? top * (1 - s / (float)m.riseMs) : 0;
}
static void pop(uint32_t now) {
  int free[COLS * ROWS], n = 0; for (int i = 0; i < COLS * ROWS; i++) if (!moles[i].on) free[n++] = i;
  if (!n) return; Mole &m = moles[free[random(n)]];
  int r = random(100);
  if (r < 25) { m.kind = K_PEEK; static const uint16_t P[] = {1000, 600, 300}; m.upMs = P[random(3)]; }
  else { int k = random(100); m.kind = k < 20 ? K_GOLD : k < 40 ? K_BOMB : K_MOLE;
    static const float S[] = {0.8f, 1.0f, 1.25f}; int base = max(800, 1000 - 150 * faster); m.upMs = max(640, (int)(base * S[random(3)])); }
  m.on = true; m.hit = false; m.t0 = now; m.riseMs = 150;
}
static void effect(int i, const char *t, uint16_t c, uint32_t now) { strncpy(fx[i].text, t, 5); fx[i].text[5] = 0; fx[i].color = c; fx[i].until = now + 600; }

// ---------- drawing
static void drawHearts() {
  static const uint8_t HEART[7] = {0b01010, 0b11111, 0b11111, 0b11111, 0b01110, 0b00100, 0b00000};
  int x0 = 640, y0 = 6, sc = 4, w = 3 * 7 * sc, h = 7 * sc;
  for (int i = 0; i < w * h; i++) buf[i] = BAR_BG;
  for (int k = 0; k < 3; k++) for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (HEART[ry] & (1 << (4 - rx)))
    for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) buf[(ry * sc + py) * w + k * 7 * sc + rx * sc + px] = k < lives ? RED : C(0x4a4470);
  lcd->drawBitmap(x0, y0, w, h, (const uint8_t *)buf);
}
static int lastSec = -1, lastScore = -1, lastLives = -1;
static void drawBar(bool all) {
  if (all) { fillRect(0, 0, W, BAR, BAR_BG); drawText(14, 6, "WHACK", 4, YEL, BAR_BG); }
  char s[24];
  int sec = started && !over ? max(0, (int)((ROUND_MS - (millis() - gameStart) + 999) / 1000)) : (over ? 0 : ROUND_MS / 1000);
  if (all || score != lastScore) { snprintf(s, sizeof s, "SCORE %d", score); drawText(190, 6, s, 4, INK, BAR_BG, 220); lastScore = score; }
  if (all || sec != lastSec) { snprintf(s, sizeof s, "TIME %d", sec); drawText(430, 6, s, 4, sec <= 5 && started ? RED : MUTED, BAR_BG, 180); lastSec = sec; }
  if (all || lives != lastLives) { drawHearts(); lastLives = lives; }
}
static void drawCell(int i, uint32_t now) {
  const Mole &m = moles[i]; float h = heightOf(m, now);
  memcpy(cellBuf, cellBg, RW * RH * 2);
  if (h > 0) {
    int which = m.hit ? (m.kind == K_BOMB ? 4 : m.kind == K_GOLD ? 1 : 3) : (m.kind == K_GOLD ? 1 : m.kind == K_BOMB ? 2 : 0);
    const uint16_t *s = spr[which];
    int ox = REGX + 30, top = HOLEY + 6 - (int)(h * (SH - 6));          // sprite slides up out of the hole
    for (int y = 0; y < SH; y++) { int Y = top + y; if (Y < 0 || Y >= HOLEY) continue;
      for (int x = 0; x < SW; x++) { uint16_t c = s[y * SW + x]; int X = ox - REGX + x; if (c != KEY && X >= 0 && X < RW) cellBuf[Y * RW + X] = c; } }
  }
  if (fx[i].until > now) { int tw = textW(fx[i].text, 4); blitText(cellBuf, RW, RH, (RW - tw) / 2, 4, fx[i].text, 4, fx[i].color); }
  int cx = (i % COLS) * CW, cy = BAR + (i / COLS) * CH;
  lcd->drawBitmap(cx + REGX, cy, RW, RH, (const uint8_t *)cellBuf);
}
static int sigOf(int i, uint32_t now) { const Mole &m = moles[i]; int hpx = (int)(heightOf(m, now) * 114); return (hpx << 8) | (m.on ? (m.hit ? 16 : 0) | m.kind : 0) | ((fx[i].until > now) ? 32 : 0); }
static void panel(const char *a, const char *b, const char *c) {
  int x = 200, y = BAR + 120, w = 400, h = 200;
  fillRect(x, y, w, h, PANEL);
  drawText(x, y + 30, a, 6, YEL, PANEL, w); drawText(x, y + 100, b, 4, INK, PANEL, w); drawText(x, y + 150, c, 3, MUTED, PANEL, w);
}
static void drawBoard() {
  fillRect(0, BAR, W, H - BAR, GRASS2);
  uint32_t now = millis(); for (int i = 0; i < COLS * ROWS; i++) { drawCell(i, now); lastSig[i] = sigOf(i, now); }
}

// ---------- flow
static void newGame() {
  memset(moles, 0, sizeof moles); memset(fx, 0, sizeof fx);
  score = 0; lives = 3; faster = 0; started = false; over = false;
  drawBar(true); drawBoard();
  panel("READY", "TAP TO START", "HIT THE MOLES");
}
static void endGame(const char *t) {
  over = true; endAt = millis(); overTitle = t; char s[24]; snprintf(s, sizeof s, "SCORE %d", score);
  drawBar(false); waitVsync(); panel(t, s, "TAP TO PLAY");
}
static void tapAt(int x, int y, uint32_t now) {
  if (over) { if (now - endAt > 600) newGame(); return; }
  if (!started) { started = true; gameStart = now; nextPop = now + 300; drawBoard(); return; }
  if (y < BAR) return;
  int c = x / CW, r = (y - BAR) / CH; if (c < 0 || c >= COLS || r < 0 || r >= ROWS) return;
  int i = r * COLS + c; Mole &m = moles[i];
  float h = heightOf(m, now);
  if (m.on && !m.hit && m.kind != K_PEEK && h > 0.35f) {
    m.hit = true; m.hitAt = now;
    if (m.kind == K_MOLE) { score += 1; effect(i, "+1", YEL, now); }
    else if (m.kind == K_GOLD) { score += 5; effect(i, "+5", C(0xffe08a), now); }
    else { lives = max(0, lives - 1); effect(i, "-1", RED, now); }
  } else { score = max(0, score - 1); effect(i, "-1", RED, now); }
}

static bool wasDown = false;
static void pollTouch(uint32_t now) {
  if (!touch->readRawData(-1, -1, 0)) return;
  TouchPoint p[5]; int n = touch->getPoints(p, 5); bool down = n > 0;
  static int prevN = 0;
  if (n > prevN) for (int k = prevN; k < n; k++) tapAt(p[k].x, p[k].y, now);   // every new finger is a tap
  prevN = n; wasDown = down;
}

void setup() {
  Serial.begin(115200);
  BAR_BG = C(0x1f1b45); INK = C(0xffffff); MUTED = C(0xb8b4e6); YEL = C(0xffd84d); RED = C(0xff5a5a); GRN = C(0x2bc48a); PANEL = C(0x1f1b45);
  GRASS = C(0x5c9a3f); GRASS2 = C(0x54913a); HOLE = C(0x2a1708); RIM = C(0x3b2210); LIP = C(0x6e4418);
  board = new Board();                                   // the screen first: its driver needs internal RAM
  if (!board->begin()) { Serial.println("board failed"); return; }
  auto grab = [](size_t n) { void *p = heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); return (uint16_t *)(p ? p : ps_malloc(n)); };
  buf = grab(BUFPX * 2); cellBuf = grab(RW * RH * 2); cellBg = grab(RW * RH * 2);
  for (int k = 0; k < 5; k++) spr[k] = grab(SW * SH * 2);
  Serial.printf("free internal %u\n", (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
  lcd = board->getLCD(); touch = board->getTouch(); lcd->attachRefreshFinishCallback(onRefresh);
  auto bl = board->getBacklight(); if (bl) bl->on();
  randomSeed(esp_random());
  buildCellBg(); for (int k = 0; k < 5; k++) buildSprite(spr[k], k);
  newGame();
}

static uint32_t lastTouch = 0, lastFrame = 0;
void loop() {
  if (!lcd) { delay(1000); return; }
  uint32_t now = millis();
  if (now - lastTouch >= 8) { lastTouch = now; pollTouch(now); }
  if (!started || over) return;
  // game logic
  uint32_t el = now - gameStart;
  if ((int)(el / 10000) > faster && faster < 2) faster = el / 10000;                       // every 10 s: faster
  if (now >= nextPop) { pop(now); int gap = max(300, 500 - 100 * faster); nextPop = now + gap + random(300); }
  for (int i = 0; i < COLS * ROWS; i++) { Mole &m = moles[i]; if (!m.on) continue;
    bool gone = m.hit ? now - m.hitAt > 360 : now - m.t0 > 2u * m.riseMs + m.upMs;
    if (gone) { if (!m.hit && m.kind == K_MOLE) { lives = max(0, lives - 1); effect(i, "-1", RED, now); } m.on = false; } }
  if (lives == 0) { endGame("GAME OVER"); return; }
  if (el >= ROUND_MS) { endGame("TIME UP"); return; }
  // frame: redraw only holes whose picture changed, right after a refresh
  if (now - lastFrame >= 25) {
    lastFrame = now; bool any = false; int sig[COLS * ROWS];
    for (int i = 0; i < COLS * ROWS; i++) { sig[i] = sigOf(i, now); if (sig[i] != lastSig[i]) any = true; }
    if (any) { waitVsync(); for (int i = 0; i < COLS * ROWS; i++) if (sig[i] != lastSig[i]) { drawCell(i, now); lastSig[i] = sig[i]; } }
    drawBar(false);
  }
}
