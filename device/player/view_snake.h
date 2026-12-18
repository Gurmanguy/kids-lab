// Kids Lab player · Snake on the screen: 20x11 tiles of 40 px under a 40 px bar. Only changed tiles are drawn, right after a refresh.
#pragma once
#include "snake_eng.h"
#include "art.h"

static const int ST = 40, SGY = BAR;
static Game *SNG = nullptr; static SState SNS; static uint32_t sSeed = 1, sLast = 0, sMsgUntil = 0; static int sQ[2], sQn = 0; static bool sStarted = false, sEndShown = false;
static uint16_t tb[ST * ST];
static uint8_t drawn[SW_][SH_];   // what each tile shows now: 0 empty, 1 obstacle, 2 food, 3 body, 4..7 head (dir)
static int sMsgShown = -1; static bool sAuto = false;   // the snake plays by itself (the game has brain rules)

// ---------- score effects: a burst at the head, the change floats up ("+1" / "-1"), the bar's star and score react
struct SFx { uint8_t kind; float x, y; uint32_t t0; uint16_t dur; char txt[6]; uint16_t col; };   // kind 0 gold burst, 1 text, 2 red burst
static SFx sfx[10]; static int nfx = 0; static bool fxPrev[20][11]; static uint32_t sFxAt = 0, sBarFxAt = 0; static bool sBarLoss = false;
static inline float sEase(float t) { t = t < 0 ? 0 : t > 1 ? 1 : t; return 1 - (1 - t) * (1 - t); }
static void sAddFx(uint8_t k, float x, float y, uint16_t dur, const char *t, uint16_t col) {
  if (nfx >= 10) { memmove(sfx, sfx + 1, sizeof(SFx) * 9); nfx = 9; }
  SFx &f = sfx[nfx++]; f.kind = k; f.x = x; f.y = y; f.t0 = millis(); f.dur = dur; strncpy(f.txt, t ? t : "", 5); f.txt[5] = 0; f.col = col;
}
static void fxBox(const SFx &f, int &x0, int &y0, int &x1, int &y1) {
  if (f.kind == 1) { int tw = textW(f.txt, 4) + 6; x0 = f.x - tw / 2 - 2; x1 = f.x + tw / 2 + 4; y0 = f.y - 36; y1 = f.y + 34; }
  else { x0 = f.x - 48; x1 = f.x + 48; y0 = f.y - 48; y1 = f.y + 48; }
}
static void fxPaint(uint16_t *b, int ox, int oy, uint32_t now) {   // paints every effect onto a tile whose top-left is (ox, oy) on the board
  for (int i = 0; i < nfx; i++) { const SFx &f = sfx[i]; uint32_t t = now - f.t0; if (t >= f.dur) continue; float e = sEase(t / (float)f.dur);
    if (f.kind == 1) { int tw = textW(f.txt, 4), tx = (int)f.x - tw / 2 - ox, ty = (int)(f.y - 30 * e) - 14 - oy;
      blitText(b, ST, ST, tx + 2, ty + 2, f.txt, 4, C(0x1a1208)); blitText(b, ST, ST, tx, ty, f.txt, 4, f.col); continue; }
    bool red = f.kind == 2; float r = 8 + 36 * e;
    for (int k = 0; k < 10; k++) { float a = k * 0.6283f + 0.3f, sz = 5.5f * (1 - e) + 1.5f; uint16_t c = red ? (k & 1 ? C(0xff8a2a) : RED) : (k & 1 ? INK : YEL);
      bCirc(b, ST, ST, f.x + r * cosf(a) - ox, f.y + r * sinf(a) - oy, sz, c); }
    if (!red && t < 130) bStar(b, ST, ST, f.x - ox, f.y - oy, 20 * (1 - t / 130.0f) + 6, INK);
    if (red && t < 160) { float rr = 10 + 18 * (t / 160.0f); for (int k = 0; k < 4; k++) { float a = k * 1.5708f + 0.785f; bLine(b, ST, ST, f.x + 6 * cosf(a) - ox, f.y + 6 * sinf(a) - oy, f.x + rr * cosf(a) - ox, f.y + rr * sinf(a) - oy, 3, RED); } }
  }
}

struct SArena { uint32_t a, b, deco; };
static const SArena SAR[4] = {{0x1e4d2b, 0x235a33, 0x3d8f4f}, {0xe2b56c, 0xd9aa5f, 0xc48f48}, {0x110e2b, 0x141036, 0xff5fa2}, {0x0b0a1f, 0x0e0c26, 0xffffff}};
static const uint32_t SCOL[6] = {0x12b5cb, 0x2bc48a, 0xf2a33a, 0xff5fa2, 0x8a6cff, 0xffd84d};   // cyan, mint, orange, pink = the platform's COLORS
static uint16_t shade(uint32_t hex, float k) { uint8_t r = (hex >> 16) * k, g = ((hex >> 8) & 255) * k, b = (hex & 255) * k; return C(((uint32_t)r << 16) | (g << 8) | b); }
static uint16_t light(uint32_t hex, float k) { uint8_t r = (hex >> 16), g = (hex >> 8) & 255, b = hex & 255; r += (255 - r) * k; g += (255 - g) * k; b += (255 - b) * k; return C(((uint32_t)r << 16) | (g << 8) | b); }

// ---------- the platform's own art (art.h, from device/tools/make_art.py): backgrounds, obstacles, foods. The snake is drawn as the platform draws it.
static inline uint16_t blend565(uint16_t d, uint16_t s, uint8_t a) {
  if (a > 250) return s; if (a < 6) return d;
  // each channel apart (green moved to the high half), so no channel spills into its neighbor at soft edges
  uint32_t a5 = (a + 4) >> 3, xs = (s | ((uint32_t)s << 16)) & 0x07E0F81Fu, xd = (d | ((uint32_t)d << 16)) & 0x07E0F81Fu;
  uint32_t r = ((xs * a5 + xd * (32 - a5)) >> 5) & 0x07E0F81Fu; return (uint16_t)(r | (r >> 16));
}
// t = 40: full size; t = 10: the menu's mini picture (every 4th pixel)
// the world's background, unpacked once from its rows of runs into the big memory (800 x 440 color numbers)
static uint8_t *bgPx[4] = {nullptr, nullptr, nullptr, nullptr};
static const uint8_t *snakeBg(int arena) {
  arena &= 3; if (bgPx[arena]) return bgPx[arena];
  uint8_t *p = (uint8_t *)ps_malloc(800 * 440); if (!p) return nullptr; const ArtRle800 &A = ART_BG[arena];
  for (int y = 0; y < 440; y++) { const uint8_t *r = A.rle + A.row[y], *e = A.rle + A.row[y + 1]; uint8_t *d = p + y * 800; int x = 0;
    for (; r < e && x < 800; r += 2) { int n = std::min((int)r[0], 800 - x); memset(d + x, r[1], n); x += n; } }
  return bgPx[arena] = p;
}
static void tileBg(uint16_t *b, int bw, int bh, int ox, int oy, int t, int x, int y, int arena) {
  const ArtRle800 &A = ART_BG[arena & 3]; const uint8_t *px = snakeBg(arena); if (!px) return; int st = 40 / t;
  for (int j = 0; j < t; j++) { int Y = oy + j; if (Y < 0 || Y >= bh) continue; const uint8_t *row = px + (y * 40 + j * st + st / 2) * 800 + x * 40 + st / 2;
    for (int i = 0; i < t; i++) { int X = ox + i; if (X >= 0 && X < bw) b[Y * bw + X] = A.pal[row[i * st]]; } }
}
static void blitArt(uint16_t *b, int bw, int bh, int ox, int oy, int t, const ArtSpr &S) {
  int st = 40 / t;
  for (int j = 0; j < t; j++) { int Y = oy + j; if (Y < 0 || Y >= bh) continue; int sy = j * st + st / 2;
    for (int i = 0; i < t; i++) { int X = ox + i; if (X < 0 || X >= bw) continue; int k = sy * 40 + i * st + st / 2; b[Y * bw + X] = blend565(b[Y * bw + X], S.c[k], S.a[k]); } }
}
static void tileObs(uint16_t *b, int bw, int bh, int ox, int oy, int t, int arena) { blitArt(b, bw, bh, ox, oy, t, ART_OBS[arena & 3]); }
static void tileFood(uint16_t *b, int bw, int bh, int ox, int oy, int t, int food) { blitArt(b, bw, bh, ox, oy, t, ART_FOOD[food < 3 ? food : 0]); }
// as the platform: a rounded square (inset 7%, corners 30%) in the snake's color; the head has two eyes looking ahead
static void tileSnake(uint16_t *b, int bw, int bh, int ox, int oy, int t, int color, int head, int dir) {
  float C_ = t, pad = C_ * .07f; bRound(b, bw, bh, ox + (int)pad, oy + (int)pad, (int)(C_ - 2 * pad + .5f), (int)(C_ - 2 * pad + .5f), (int)(C_ * .3f), C(SCOL[color]));
  if (!head) return;
  int dx = DXS[dir], dy = DYS[dir];
  for (int k = -1; k <= 1; k += 2) { float cx = ox + C_ / 2 + dx * C_ * .15f + (dy ? k * C_ * .18f : 0), cy = oy + C_ / 2 + dy * C_ * .15f + (dx ? k * C_ * .18f : 0);
    bCirc(b, bw, bh, cx, cy, C_ * .13f, INK); bCirc(b, bw, bh, cx + dx * C_ * .06f, cy + dy * C_ * .06f, C_ * .06f + .4f, C(0x1d1b3a)); }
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
  if (nfx) fxPaint(tb, x * ST, y * ST, millis());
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

static void sFxFrame(bool force) {
  uint32_t now = millis(); if (!force && now - sFxAt < 20) return; sFxAt = now;
  bool cur[20][11]; memset(cur, 0, sizeof cur); int k = 0;
  for (int i = 0; i < nfx; i++) { const SFx &f = sfx[i]; if (now - f.t0 >= f.dur) continue; sfx[k++] = f;
    int x0, y0, x1, y1; fxBox(f, x0, y0, x1, y1);
    for (int tx = std::max(0, x0 / ST); tx <= std::min(SW_ - 1, x1 / ST); tx++) for (int ty = std::max(0, y0 / ST); ty <= std::min(SH_ - 1, y1 / ST); ty++) cur[tx][ty] = true; }
  nfx = k; bool any = false; for (int x = 0; x < SW_; x++) for (int y = 0; y < SH_; y++) if (cur[x][y] || fxPrev[x][y]) any = true;
  if (!any) return;
  waitVsync(); for (int x = 0; x < SW_; x++) for (int y = 0; y < SH_; y++) if (cur[x][y] || fxPrev[x][y]) sDrawTile(x, y, sWant(x, y));
  memcpy(fxPrev, cur, sizeof cur);
}
static void sBarAnim() {
  if (!sBarFxAt) return; uint32_t t = millis() - sBarFxAt; bool done = t >= 520;
  float k = t < 380 ? sinf(t / 380.0f * PI) : 0;
  { const int w = 40, h = 40; for (int i = 0; i < w * h; i++) buf[i] = NAVY; bStar(buf, w, h, 20, 20, 13 * (1 + 0.5f * k), sBarLoss && !done ? RED : YEL); lcd->drawBitmap(651, 0, w, h, (const uint8_t *)buf); }
  int xoff = sBarLoss && !done ? (int)(7 * sinf(t / 28.0f) * (1 - t / 520.0f)) : 0; char s[12]; snprintf(s, sizeof s, "%d", SNS.score);
  { const int w = 110, h = 28; for (int i = 0; i < w * h; i++) buf[i] = NAVY; int tw = textW(s, 4); blitText(buf, w, h, (w - tw) / 2 + xoff, 0, s, 4, sBarLoss && !done ? RED : (k > 0.2f ? INK : YEL)); lcd->drawBitmap(683, 8, w, h, (const uint8_t *)buf); }
  if (done) sBarFxAt = 0;
}
static void sFxClear() {   // before an end panel: effects stop, their tiles are drawn clean
  nfx = 0; for (int x = 0; x < SW_; x++) for (int y = 0; y < SH_; y++) if (fxPrev[x][y]) sDrawTile(x, y, sWant(x, y)); memset(fxPrev, 0, sizeof fxPrev);
  if (sBarFxAt) { sBarFxAt = millis() - 1000; sBarAnim(); }
}
static void snakeOpen(Game *g, uint32_t seed) {
  nfx = 0; memset(fxPrev, 0, sizeof fxPrev); sBarFxAt = 0;
  SNG = g; SG = g; sSeed = seed; sNew(SNS, sSeed); sQn = 0; sStarted = false; sEndShown = false; sMsgShown = -1;
  sAuto = false; for (int i = 0; i < g->nr; i++) if (g->rules[i].ph == 1) sAuto = true;
  sDrawBar(); sDrawChanged(true); sPanel(sAuto ? H_START : H_SWIPE, nullptr, false);
}
static void snakeSwipe(int d) {
  if (!sStarted) { if (SNS.over || SNS.won) return; sStarted = true; sLast = millis(); sRedrawUnderPanel(); }
  if (sQn < 2) sQ[sQn++] = d;   // as the platform: up to 2 presses wait for the next steps
}
static void snakeTap() { if (!sStarted && sAuto && !SNS.over && !SNS.won) { sStarted = true; sLast = millis(); sRedrawUnderPanel(); return; }
  if (SNS.over || SNS.won) { if (millis() - sLast > 500) { sSeed += 7919; sNew(SNS, sSeed); sQn = 0; sStarted = false; sEndShown = false; sBarScore(); sDrawChanged(true); sPanel(sAuto ? H_START : H_SWIPE, nullptr, false); } } }
static void snakeTick() {
  uint32_t now = millis();
  if (sMsgShown >= 0 && now > sMsgUntil) sToastClear();
  if (nfx || sBarFxAt) { sFxFrame(false); sBarAnim(); }
  if (!sStarted || SNS.over || SNS.won) return;
  uint32_t iv = std::max(110, 560 - SNS.speed * 55);
  if (now - sLast < iv) return;
  sLast = now;
  int input = NODIR; if (sQn) { input = sQ[0]; sQ[0] = sQ[1]; sQn--; }
  int sc0 = SNS.score; SEv ev = sStep(SNS, input == NODIR ? -1 : input);
  waitVsync(); sDrawChanged(false);
  { int gain = SNS.score - sc0; float cx = SNS.x[0] * ST + ST / 2, cy = SNS.y[0] * ST + ST / 2; char t[6];
    if (gain > 0) { sAddFx(0, cx, cy, 400, nullptr, 0); snprintf(t, sizeof t, "+%d", gain); sAddFx(1, cx, cy - 22, 760, t, YEL); sBarFxAt = now; sBarLoss = false; }
    else if (gain < 0) { sAddFx(2, cx, cy, 420, nullptr, 0); snprintf(t, sizeof t, "%d", gain); sAddFx(1, cx, cy - 22, 760, t, RED); sBarFxAt = now; sBarLoss = true; }
    else if (ev.ate) sAddFx(0, cx, cy, 300, nullptr, 0);
    if (gain) { sFxFrame(true); sBarAnim(); } }
  if (ev.msg >= 0 && ev.msg < SNG->nmsg) { const Bits &m = SNG->msg[ev.msg]; float sc = std::min(1.0f, 760.0f / m.w); drawBits(20, SGY + 2, m.w, m.h, m.d, sc, INK, PANEL, 760, 36); sMsgShown = ev.msg; sMsgUntil = now + 1600; }
  if ((SNS.over || SNS.won) && !sEndShown) { sEndShown = true; sFxClear(); sPanel(SNS.won ? H_WON : H_OVER, &H_AGAIN, true); }
}
