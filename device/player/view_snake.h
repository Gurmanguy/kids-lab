// Kids Lab player · Snake on the screen: 20x11 tiles of 40 px under a 40 px bar. Only changed tiles are drawn, right after a refresh.
#pragma once
#include "snake_eng.h"

static const int ST = 40, SGY = BAR;
static Game *SNG = nullptr; static SState SNS; static uint32_t sSeed = 1, sLast = 0, sMsgUntil = 0; static int sQ[2], sQn = 0; static bool sStarted = false, sEndShown = false;
static uint16_t tb[ST * ST];
static uint8_t drawn[SW_][SH_];   // what each tile shows now: 0 empty, 1 obstacle, 2 food, 3 body, 4..7 head (dir)
static int sMsgShown = -1;

struct SArena { uint32_t a, b, deco; };
static const SArena SAR[4] = {{0x1e4d2b, 0x235a33, 0x3d8f4f}, {0xe2b56c, 0xd9aa5f, 0xc48f48}, {0x110e2b, 0x141036, 0xff5fa2}, {0x0b0a1f, 0x0e0c26, 0xffffff}};
static const uint32_t SCOL[6] = {0x12b5cb, 0x2bc48a, 0xf2a33a, 0xff5fa2, 0x8a6cff, 0xffd84d};
static uint16_t shade(uint32_t hex, float k) { uint8_t r = (hex >> 16) * k, g = ((hex >> 8) & 255) * k, b = (hex & 255) * k; return C(((uint32_t)r << 16) | (g << 8) | b); }
static uint16_t light(uint32_t hex, float k) { uint8_t r = (hex >> 16), g = (hex >> 8) & 255, b = hex & 255; r += (255 - r) * k; g += (255 - g) * k; b += (255 - b) * k; return C(((uint32_t)r << 16) | (g << 8) | b); }

static void tileBg(uint16_t *b, int bw, int bh, int ox, int oy, int t, int x, int y, int arena) {
  const SArena &A = SAR[arena]; bRect(b, bw, bh, ox, oy, t, t, C(((x + y) & 1) ? A.b : A.a));
  uint32_t h = (x * 73856093u) ^ (y * 19349663u) ^ (arena * 83492791u); float s = t / 40.0f;
  if (arena == 0 && h % 5 == 0) { for (int k = 0; k < 3; k++) bLine(b, bw, bh, ox + (12 + k * 6) * s, oy + 30 * s, ox + (14 + k * 6) * s, oy + 22 * s, 1.6f * s, C(A.deco)); }
  if (arena == 1 && h % 4 == 0) bLine(b, bw, bh, ox + 8 * s, oy + 26 * s, ox + 30 * s, oy + 24 * s, 1.6f * s, C(A.deco));
  if (arena == 2) { bRect(b, bw, bh, ox, oy, t, 1, shade(0xff5fa2, .35f)); bRect(b, bw, bh, ox, oy, 1, t, shade(0x12b5cb, .35f)); }
  if (arena == 3 && h % 3 == 0) bCirc(b, bw, bh, ox + (h % 31 + 4) * s, oy + ((h >> 8) % 31 + 4) * s, (h % 2 ? 1.2f : 0.8f) * s, C(0xffffff));
}
static void tileObs(uint16_t *b, int bw, int bh, int ox, int oy, int t, int arena) {
  float s = t / 40.0f;
  if (arena == 0) { bRect(b, bw, bh, ox + 17 * s, oy + 24 * s, 6 * s, 12 * s, C(0x6b3f1d)); bCirc(b, bw, bh, ox + 20 * s, oy + 17 * s, 14 * s, C(0x2e8b3e)); bCirc(b, bw, bh, ox + 15 * s, oy + 13 * s, 6 * s, C(0x3fae52)); bCirc(b, bw, bh, ox + 25 * s, oy + 19 * s, 5 * s, C(0x3fae52)); }
  if (arena == 1) { bRect(b, bw, bh, ox + 8 * s, oy + 4 * s, 24 * s, 32 * s, C(0xb9854a)); bRect(b, bw, bh, ox + 5 * s, oy + 3 * s, 30 * s, 5 * s, C(0x8a5a2b)); bRect(b, bw, bh, ox + 5 * s, oy + 32 * s, 30 * s, 5 * s, C(0x8a5a2b)); bRect(b, bw, bh, ox + 14 * s, oy + 8 * s, 3 * s, 24 * s, C(0xd9a86a)); }
  if (arena == 2) { bRound(b, bw, bh, ox + 4 * s, oy + 4 * s, 32 * s, 32 * s, 6 * s, C(0xff5fa2)); bRound(b, bw, bh, ox + 7 * s, oy + 7 * s, 26 * s, 26 * s, 4 * s, C(0x2a1640)); bRound(b, bw, bh, ox + 12 * s, oy + 12 * s, 16 * s, 16 * s, 3 * s, C(0x12b5cb)); bRound(b, bw, bh, ox + 14 * s, oy + 14 * s, 12 * s, 12 * s, 2 * s, C(0x110e2b)); }
  if (arena == 3) { bCirc(b, bw, bh, ox + 20 * s, oy + 21 * s, 15 * s, C(0x7a7f99)); bCirc(b, bw, bh, ox + 15 * s, oy + 16 * s, 4 * s, C(0x5c6178)); bCirc(b, bw, bh, ox + 26 * s, oy + 26 * s, 3 * s, C(0x5c6178)); bCirc(b, bw, bh, ox + 14 * s, oy + 13 * s, 2 * s, C(0xa9aec4)); }
}
static void tileFood(uint16_t *b, int bw, int bh, int ox, int oy, int t, int food) {
  float s = t / 40.0f;
  switch (food) {
    case 1: bLine(b, bw, bh, ox + 13 * s, oy + 22 * s, ox + 22 * s, oy + 6 * s, 2.2f * s, C(0x2f9e44)); bLine(b, bw, bh, ox + 27 * s, oy + 23 * s, ox + 22 * s, oy + 6 * s, 2.2f * s, C(0x2f9e44));
            bCirc(b, bw, bh, ox + 13 * s, oy + 26 * s, 8 * s, C(0xe0435b)); bCirc(b, bw, bh, ox + 27 * s, oy + 27 * s, 8 * s, C(0xe0435b)); bCirc(b, bw, bh, ox + 11 * s, oy + 23 * s, 2.5f * s, C(0xff9aa8)); break;
    case 2: for (int y = 0; y < t; y++) for (int x = 0; x < t; x++) { float px = (x + .5f) / s, py = (y + .5f) / s; if (fabsf(px - 20) / 15 + fabsf(py - 20) / 17 <= 1) b[(oy + y) * bw + ox + x] = (px > 20 && py < 20) ? C(0x9fe8f2) : C(0x12b5cb); } break;
    case 3: bCirc(b, bw, bh, ox + 20 * s, oy + 20 * s, 14 * s, C(0xffc83d)); bCirc(b, bw, bh, ox + 20 * s, oy + 20 * s, 10 * s, C(0xf2a33a)); bRect(b, bw, bh, ox + 18 * s, oy + 13 * s, 4 * s, 14 * s, C(0xffe08a)); break;
    case 4: bCirc(b, bw, bh, ox + 14 * s, oy + 16 * s, 8 * s, C(0xff5fa2)); bCirc(b, bw, bh, ox + 26 * s, oy + 16 * s, 8 * s, C(0xff5fa2));
            for (int y = 0; y < t; y++) for (int x = 0; x < t; x++) { float px = (x + .5f) / s, py = (y + .5f) / s; if (py >= 16 && py <= 34 && fabsf(px - 20) <= (34 - py) * 0.85f) b[(oy + y) * bw + ox + x] = C(0xff5fa2); } break;
    default: bCirc(b, bw, bh, ox + 20 * s, oy + 23 * s, 13 * s, C(0xe0435b)); bCirc(b, bw, bh, ox + 15 * s, oy + 18 * s, 4 * s, C(0xff9a8f)); bRect(b, bw, bh, ox + 19 * s, oy + 5 * s, 3 * s, 8 * s, C(0x8b5a2b)); bCirc(b, bw, bh, ox + 25 * s, oy + 8 * s, 4 * s, C(0x2f9e44)); break;
  }
}
static void tileSnake(uint16_t *b, int bw, int bh, int ox, int oy, int t, int color, int head, int dir) {
  float s = t / 40.0f; uint32_t c = SCOL[color];
  if (!head) { bRound(b, bw, bh, ox + 3 * s, oy + 3 * s, 34 * s, 34 * s, 10 * s, C(c)); bRound(b, bw, bh, ox + 10 * s, oy + 10 * s, 20 * s, 20 * s, 7 * s, shade(c, .82f)); return; }
  bRound(b, bw, bh, ox + 2 * s, oy + 2 * s, 36 * s, 36 * s, 12 * s, light(c, .25f));
  float e1x, e1y, e2x, e2y;
  if (dir == RIGHT) { e1x = 26; e1y = 12; e2x = 26; e2y = 28; } else if (dir == LEFT) { e1x = 14; e1y = 12; e2x = 14; e2y = 28; } else if (dir == UP) { e1x = 12; e1y = 14; e2x = 28; e2y = 14; } else { e1x = 12; e1y = 26; e2x = 28; e2y = 26; }
  bCirc(b, bw, bh, ox + e1x * s, oy + e1y * s, 5.5f * s, INK); bCirc(b, bw, bh, ox + e2x * s, oy + e2y * s, 5.5f * s, INK);
  float px = DXS[dir] * 2, py = DYS[dir] * 2;
  bCirc(b, bw, bh, ox + (e1x + px) * s, oy + (e1y + py) * s, 2.6f * s, C(0x0f0c29)); bCirc(b, bw, bh, ox + (e2x + px) * s, oy + (e2y + py) * s, 2.6f * s, C(0x0f0c29));
}
static uint8_t sWant(int x, int y) {
  if (SNS.x[0] == x && SNS.y[0] == y) return 4 + SNS.dir;
  for (int i = 1; i < SNS.len; i++) if (SNS.x[i] == x && SNS.y[i] == y) return 3;
  if (SNS.fx == x && SNS.fy == y) return 2;
  if (sObs(x, y)) return 1;
  return 0;
}
static void sDrawTile(int x, int y, uint8_t k) {
  tileBg(tb, ST, ST, 0, 0, ST, x, y, SNG->arena);
  if (k == 1) tileObs(tb, ST, ST, 0, 0, ST, SNG->arena);
  if (k == 2) tileFood(tb, ST, ST, 0, 0, ST, SNG->food);
  if (k == 3) tileSnake(tb, ST, ST, 0, 0, ST, SNG->color, 0, 0);
  if (k >= 4) tileSnake(tb, ST, ST, 0, 0, ST, SNG->color, 1, k - 4);
  lcd->drawBitmap(x * ST, SGY + y * ST, ST, ST, (const uint8_t *)tb);
  drawn[x][y] = k;
}
static void sDrawChanged(bool all) { for (int x = 0; x < SW_; x++) for (int y = 0; y < SH_; y++) { uint8_t k = sWant(x, y); if (all || k != drawn[x][y]) sDrawTile(x, y, k); } }
static void sBarScore() { char s[12]; snprintf(s, sizeof s, "%d", SNS.score); drawText(690, 8, s, 4, YEL, NAVY, 96); }
static void sDrawBar() {
  fillRect(0, 0, W, BAR, NAVY); drawHomeBtn(NAVY);
  if (SNG->title.d) { float sc = std::min(1.0f, std::min(500.0f / SNG->title.w, 36.0f / SNG->title.h)); drawBits(150, 2, SNG->title.w, SNG->title.h, SNG->title.d, sc, INK, NAVY, 500, 36); }
  { const int w = 30, h = 30; for (int i = 0; i < w * h; i++) buf[i] = NAVY; bStar(buf, w, h, 15, 15, 13, YEL); lcd->drawBitmap(656, 5, w, h, (const uint8_t *)buf); }
  sBarScore();
}
static void sPanel(const HImg &a, const HImg *b, bool score) {
  int x = 200, y = SGY + 110, w = 400, h = 220; fillRect(x, y, w, h, PANEL);
  drawH(a, W / 2, y + 22, YEL, PANEL);
  if (score) { char s[12]; snprintf(s, sizeof s, "%d", SNS.score); drawText(x, y + 92, s, 6, INK, PANEL, w); }
  if (b) drawH(*b, W / 2, y + h - 52, MUTED, PANEL);
}
static void sRedrawUnderPanel() { for (int x = 5; x < 15; x++) for (int y = 2; y < 9; y++) sDrawTile(x, y, sWant(x, y)); }
static void sToastClear() { for (int x = 0; x < SW_; x++) sDrawTile(x, 0, sWant(x, 0)); sMsgShown = -1; }

static void snakeOpen(Game *g, uint32_t seed) {
  SNG = g; SG = g; sSeed = seed; sNew(SNS, sSeed); sQn = 0; sStarted = false; sEndShown = false; sMsgShown = -1;
  sDrawBar(); sDrawChanged(true); sPanel(H_SWIPE, nullptr, false);
}
static void snakeSwipe(int d) {
  if (!sStarted) { if (SNS.over || SNS.won) return; sStarted = true; sLast = millis(); sRedrawUnderPanel(); }
  if (sQn < 2) sQ[sQn++] = d;   // as the platform: up to 2 presses wait for the next steps
}
static void snakeTap() { if (SNS.over || SNS.won) { if (millis() - sLast > 500) { sSeed += 7919; sNew(SNS, sSeed); sQn = 0; sStarted = false; sEndShown = false; sBarScore(); sDrawChanged(true); sPanel(H_SWIPE, nullptr, false); } } }
static void snakeTick() {
  uint32_t now = millis();
  if (sMsgShown >= 0 && now > sMsgUntil) sToastClear();
  if (!sStarted || SNS.over || SNS.won) return;
  uint32_t iv = std::max(110, 560 - SNS.speed * 55);
  if (now - sLast < iv) return;
  sLast = now;
  int input = NODIR; if (sQn) { input = sQ[0]; sQ[0] = sQ[1]; sQn--; }
  int sc0 = SNS.score; SEv ev = sStep(SNS, input == NODIR ? -1 : input);
  waitVsync(); sDrawChanged(false);
  if (SNS.score != sc0) sBarScore();
  if (ev.msg >= 0 && ev.msg < SNG->nmsg) { const Bits &m = SNG->msg[ev.msg]; float sc = std::min(1.0f, 760.0f / m.w); drawBits(20, SGY + 2, m.w, m.h, m.d, sc, INK, PANEL, 760, 36); sMsgShown = ev.msg; sMsgUntil = now + 1600; }
  if ((SNS.over || SNS.won) && !sEndShown) { sEndShown = true; sPanel(SNS.won ? H_WON : H_OVER, &H_AGAIN, true); }
}
