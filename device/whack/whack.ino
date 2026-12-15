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
struct Fx { uint32_t until; char text[6]; uint16_t color; uint32_t at; };
struct Anim { uint32_t hamAt, hitAt; uint8_t hitKind; int8_t hamY; };   // hitKind: 1 mole, 2 gold, 3 bomb, 4 miss

static const int W = 800, H = 480, BAR = 40, CW = 200, CH = 146, COLS = 4, ROWS = 3;
static const int REGX = 20, RW = 160, RH = 146, HOLEY = 112;        // redraw region inside a cell, hole line
static const int SW = 100, SH = 120;                              // sprite size
static const uint16_t KEY = 0xF81F;                               // transparent sprite pixel
static Board *board = nullptr; static LCD *lcd = nullptr; static Touch *touch = nullptr;
static uint16_t *buf = nullptr; static const int BUFPX = W * 24;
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
static Mole moles[COLS * ROWS]; static Fx fx[COLS * ROWS]; static Anim an[COLS * ROWS];
static int score = 0, lives = 3, faster = 0; static uint32_t gameStart = 0, nextPop = 0, endAt = 0;
static bool started = false, over = false; static const char *overTitle = "";
static const uint32_t ROUND_MS = 30000, DIZZY = 380, SINK = 150;
static int lastSig[COLS * ROWS];

static float heightOf(const Mole &m, uint32_t now) {   // 0 = hidden, 1 = fully out
  if (!m.on) return 0;
  uint32_t t = now - m.t0; float top = m.kind == K_PEEK ? 0.5f : 1.0f;
  if (m.hit) { uint32_t h = now - m.hitAt; float at = m.kind == K_BOMB ? 0 : top; return h < DIZZY ? at : max(0.0f, at * (1 - (h - DIZZY) / (float)SINK)); }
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
static void effect(int i, const char *t, uint16_t c, uint32_t now) { strncpy(fx[i].text, t, 5); fx[i].text[5] = 0; fx[i].color = c; fx[i].at = now; fx[i].until = now + 700; }

// ---------- hammer frames (8-bit, built once, in PSRAM)
static const int HW = 96, HHT = 96, PVX = 84, PVY = 70;
static uint8_t *ham[3]; static uint16_t HPAL[8];
static const float HANG[3] = {32, 0, 38};                 // swing in, impact, lift (degrees)
static void buildHammer(uint8_t *d, float deg) {
  float a = deg * PI / 180, ca = cosf(-a), sa = sinf(-a);
  for (int y = 0; y < HHT; y++) for (int x = 0; x < HW; x++) {
    float qx = x + .5f - PVX, qy = y + .5f - PVY, ux = qx * ca - qy * sa, uy = qx * sa + qy * ca; uint8_t c = 0;
    if (ux >= -60 && ux <= 2 && fabsf(uy) <= 4.5f) c = fabsf(uy) > 2.8f ? 2 : 1;
    if (ux >= -82 && ux <= -52 && fabsf(uy) <= 18) { c = 3; if (uy < -13) c = 5; if (uy > 13) c = 4; if (ux >= -69 && ux <= -64) c = 6; }
    d[y * HW + x] = c;
  }
}
static void blitHammer(int f, int ox, int oy) {
  const uint8_t *h = ham[f];
  for (int y = 0; y < HHT; y++) { int Y = oy + y; if (Y < 0 || Y >= RH) continue;
    for (int x = 0; x < HW; x++) { uint8_t c = h[y * HW + x]; int X = ox + x; if (c && X >= 0 && X < RW) cellBuf[Y * RW + X] = HPAL[c]; } }
}
// ---------- small painting helpers on the cell buffer
static void dot(float cx, float cy, float r, uint16_t c) {
  int x0 = max(0, (int)(cx - r)), x1 = min(RW - 1, (int)(cx + r)), y0 = max(0, (int)(cy - r)), y1 = min(RH - 1, (int)(cy + r));
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float dx = x + .5f - cx, dy = y + .5f - cy; if (dx * dx + dy * dy <= r * r) cellBuf[y * RW + x] = c; }
}
static void star(float cx, float cy, float r, uint16_t c) {
  int x0 = max(0, (int)(cx - r)), x1 = min(RW - 1, (int)(cx + r)), y0 = max(0, (int)(cy - r)), y1 = min(RH - 1, (int)(cy + r));
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float dx = x + .5f - cx, dy = y + .5f - cy, d = sqrtf(dx * dx + dy * dy), a = atan2f(dy, dx);
    if (d <= r * (0.55f + 0.45f * fabsf(cosf(a * 2.5f + 1.57f)))) cellBuf[y * RW + x] = c; }
}
// sprite with scale (sx, sy), bottom-centered at (bx, by); only above the hole line
static void blitSprite(const uint16_t *s, float sx, float sy, int bx, int by, int clipY) {
  int dw = SW * sx, dh = SH * sy, x0 = bx - dw / 2, y0 = by - dh;
  for (int y = max(0, y0); y < min(clipY, y0 + dh); y++) { int syy = (int)((y - y0) / sy); if (syy >= SH) continue;
    for (int x = max(0, x0); x < min(RW, x0 + dw); x++) { int sxx = (int)((x - x0) / sx); if (sxx >= SW) continue; uint16_t c = s[syy * SW + sxx]; if (c != KEY) cellBuf[y * RW + x] = c; } }
}
static inline float ease(float t) { t = constrain(t, 0.0f, 1.0f); return 1 - (1 - t) * (1 - t); }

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
static bool animating(int i, uint32_t now) { const Anim &a = an[i]; return (a.hamAt && now - a.hamAt < 260) || (a.hitKind && now - a.hitAt < 600) || fx[i].until > now; }
static void drawCell(int i, uint32_t now) {
  const Mole &m = moles[i]; const Anim &a = an[i]; float h = heightOf(m, now);
  memcpy(cellBuf, cellBg, RW * RH * 2);
  int moleTop = HOLEY + 6 - (int)(h * (SH - 6));
  if (h > 0) {
    int which = m.hit ? (m.kind == K_GOLD ? 1 : 3) : (m.kind == K_GOLD ? 1 : m.kind == K_BOMB ? 2 : 0);
    float sx = 1, sy = 1;
    if (m.hit) { uint32_t t = now - m.hitAt; if (t < 140) { float k = sinf(t / 140.0f * PI); sx = 1 + 0.16f * k; sy = 1 - 0.24f * k; } }   // squash from the blow
    blitSprite(spr[which], sx, sy, 80, moleTop + SH, HOLEY);
  }
  uint32_t ht = a.hitKind ? now - a.hitAt : 99999;
  // dizzy stars around the head
  if (m.on && m.hit && (m.kind == K_MOLE || m.kind == K_GOLD) && ht < DIZZY + SINK)
    for (int k = 0; k < 3; k++) { float ang = ht / 110.0f + k * 2.094f; star(80 + 34 * cosf(ang), moleTop + 6 + 9 * sinf(ang), 7, k == 1 ? INK : YEL); }
  // bomb explosion
  if (a.hitKind == 3 && ht < 420) { float e = ease(ht / 320.0f); blitSprite(spr[4], 0.5f + 0.9f * e, 0.5f + 0.9f * e, 80, (int)(HOLEY - 10 + 64 * (0.5f + 0.9f * e) * 0.47f), RH); }
  // particles: burst (hit / gold / bomb) or dust (miss)
  if (a.hitKind && ht < 380) {
    float e = ease(ht / 380.0f), cy = a.hamY;
    int n = a.hitKind == 2 ? 14 : a.hitKind == 4 ? 6 : 10;
    for (int k = 0; k < n; k++) {
      float ang = k * 6.283f / n + (a.hitKind == 4 ? 3.1416f : 0.3f), r = (a.hitKind == 4 ? 10 + 26 * e : 16 + 52 * e);
      float px = 80 + r * cosf(ang), py = cy + r * sinf(ang) * (a.hitKind == 4 ? 0.35f : 0.8f) - (a.hitKind == 4 ? 10 * e : 0);
      float sz = (a.hitKind == 4 ? 9 : 6) * (1 - e) + 1.5f;
      uint16_t c = a.hitKind == 1 ? (k & 1 ? INK : YEL) : a.hitKind == 2 ? (k & 1 ? C(0xfff4c4) : C(0xffc83d)) : a.hitKind == 3 ? (k & 1 ? C(0xff8a2a) : RED) : C(0xc9b79c);
      if (a.hitKind == 2) star(px, py, sz + 2, c); else dot(px, py, sz, c);
    }
    if (a.hitKind == 1 && ht < 90) star(80, cy, 22 * (1 - ht / 90.0f) + 6, INK);   // impact flash
  }
  // hammer: swing in, hit, lift
  if (a.hamAt && now - a.hamAt < 260) { uint32_t t = now - a.hamAt; int f = t < 45 ? 0 : t < 150 ? 1 : 2; blitHammer(f, 80 - (PVX - 66), a.hamY - PVY); }
  // the score text floats up and fades out
  if (fx[i].until > now) { float e = ease((now - fx[i].at) / 700.0f); int tw = textW(fx[i].text, 5), ty = 34 - (int)(30 * e);
    blitText(cellBuf, RW, RH, (RW - tw) / 2 + 3, ty + 3, fx[i].text, 5, C(0x1a1208)); blitText(cellBuf, RW, RH, (RW - tw) / 2, ty, fx[i].text, 5, fx[i].color); }
  int cx = (i % COLS) * CW, cy0 = BAR + (i / COLS) * CH;
  lcd->drawBitmap(cx + REGX, cy0, RW, RH, (const uint8_t *)cellBuf);
}
static int sigOf(int i, uint32_t now) {
  const Mole &m = moles[i]; int hpx = (int)(heightOf(m, now) * 114);
  int s = (hpx << 8) | (m.on ? (m.hit ? 16 : 0) | m.kind : 0);
  if (animating(i, now)) s ^= (int)(now / 8) << 16;          // effects: redraw every frame
  return s;
}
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
  memset(moles, 0, sizeof moles); memset(fx, 0, sizeof fx); memset(an, 0, sizeof an);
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
  int i = r * COLS + c; Mole &m = moles[i]; Anim &a = an[i];
  float h = heightOf(m, now); int top = HOLEY + 6 - (int)(h * (SH - 6));
  a.hamAt = now; a.hitAt = now;
  if (m.on && !m.hit && m.kind != K_PEEK && h > 0.35f) {
    m.hit = true; m.hitAt = now; a.hamY = top + 34;
    if (m.kind == K_MOLE) { score += 1; a.hitKind = 1; effect(i, "+1", YEL, now); }
    else if (m.kind == K_GOLD) { score += 5; a.hitKind = 2; effect(i, "+5", C(0xffe08a), now); }
    else { lives = max(0, lives - 1); a.hitKind = 3; effect(i, "-1", RED, now); }
  } else { a.hamY = (m.on && h > 0.1f) ? top + 34 : HOLEY - 6; a.hitKind = 4; score = max(0, score - 1); effect(i, "-1", RED, now); }
}

static bool wasDown = false;
static void pollTouch(uint32_t now) {
  if (!touch->readRawData(-1, -1, 0)) return;
  TouchPoint p[5]; int n = touch->getPoints(p, 5); bool down = n > 0;
  static int prevN = 0;
  if (n > prevN) for (int k = prevN; k < n; k++) tapAt(p[k].x, p[k].y, now);   // every new finger is a tap
  prevN = n; wasDown = down;
}

// ---------- render meter: how much of each second goes to drawing
static uint32_t mFrames = 0, mCells = 0, mDrawUs = 0, mMaxUs = 0, mAt = 0, mMaxCells = 0;
static void meter(uint32_t now) {
  if (now - mAt < 1000) return;
  if (mFrames) Serial.printf("{\"t\":\"render\",\"fps\":%u,\"cellsPerFrame\":%.1f,\"maxCells\":%u,\"drawMsAvg\":%.2f,\"drawMsMax\":%.2f,\"busyPct\":%.0f}\n",
      (unsigned)mFrames, mCells / (float)mFrames, (unsigned)mMaxCells, mDrawUs / 1000.0f / mFrames, mMaxUs / 1000.0f, mDrawUs / 10.0f / (now - mAt));
  mFrames = mCells = mDrawUs = mMaxUs = mMaxCells = 0; mAt = now;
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
  HPAL[1] = C(0xb07a40); HPAL[2] = C(0x8a5a2a); HPAL[3] = C(0xd64545); HPAL[4] = C(0x9e2f2f); HPAL[5] = C(0xff8a8a); HPAL[6] = C(0xd9d9e0);
  for (int f = 0; f < 3; f++) { ham[f] = (uint8_t *)ps_malloc(HW * HHT); buildHammer(ham[f], HANG[f]); }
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
    bool gone = m.hit ? now - m.hitAt > DIZZY + SINK : now - m.t0 > 2u * m.riseMs + m.upMs;
    if (gone) { if (!m.hit && m.kind == K_MOLE) { lives = max(0, lives - 1); effect(i, "-1", RED, now); } m.on = false; } }
  if (lives == 0) { endGame("GAME OVER"); return; }
  if (el >= ROUND_MS) { endGame("TIME UP"); return; }
  // frame: redraw only holes whose picture changed, right after a refresh
  if (now - lastFrame >= 20) {
    lastFrame = now; int sig[COLS * ROWS], n = 0;
    for (int i = 0; i < COLS * ROWS; i++) { sig[i] = sigOf(i, now); if (sig[i] != lastSig[i]) n++; }
    if (n) { waitVsync(); uint32_t t0 = micros(), t = millis();
      for (int i = 0; i < COLS * ROWS; i++) if (sig[i] != lastSig[i]) { drawCell(i, t); lastSig[i] = sig[i]; }
      uint32_t us = micros() - t0; mFrames++; mCells += n; mDrawUs += us; if (us > mMaxUs) mMaxUs = us; if ((uint32_t)n > mMaxCells) mMaxCells = n; }
    drawBar(false);
  }
  meter(now);
}
