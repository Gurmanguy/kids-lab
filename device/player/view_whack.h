// Kids Lab player · Whack-a-Mole on the screen: 4x3 holes of 200x146 px under a 40 px bar. The engine steps every 0.1 s;
// the picture runs every refresh: figures rise and sink smoothly, the hammer and the hit effects play at once on a tap.
#pragma once
#include "whack_eng.h"

static const int CW = 200, CH = 146, REGX = 20, RW = 160, RH = 146, HOLEY = 103;   // the hole center, from the platform (21 units); figures are drawn above it and inside the hole opening below it
static const uint16_t KEY = 0xF81F;
static const uint32_t DIZZY = 380, SINK = 150;
static Game *WHG = nullptr; static WState WS; static uint32_t wSeed = 1, wLast = 0, wEndAt = 0; static int wQ[4], wQn = 0; static bool wStarted = false, wEndShown = false;
static uint8_t *ham[3] = {nullptr}; static uint16_t HPAL[8];
struct HoleV { float h; int kind; uint32_t hitAt; int hitKind; uint32_t hamAt; int hamY; char fx[6]; uint16_t fxc; uint32_t fxAt; int sig; };
static HoleV hv[WHOLES];
static uint32_t wMsgUntil = 0; static bool wMsgOn = false;

// ---------- the platform's art (art.h): the background (400x220, doubled), the hole and the figures at 440/90 px per unit
static const float WAX = 12 * 4.8889f, WAY = 19 * 4.8889f;   // where the hole's center is inside a figure picture (platform units 12, 19)
static void wBg(uint16_t *b, int bw, int bh, int sx0, int sy0, int arena) {   // fills b with the board background; (sx0, sy0) = board position of b's top-left
  const ArtBg &A = ART_WBG[arena & 3];
  for (int y = 0; y < bh; y++) { int by = (sy0 + y) >> 1; if (by > 219) by = 219; const uint8_t *row = A.px + by * 400;
    for (int x = 0; x < bw; x++) { int bx = (sx0 + x) >> 1; if (bx > 399) bx = 399; b[y * bw + x] = A.pal[row[bx]]; } }
}
// a platform picture with soft edges, scaled (sx, sy) around its anchor (ax, ay), which lands on (px, py); only rows above clipY
// below clipY it draws only inside the ellipse (ecx, clipY, erx, ery) when erx > 0: a figure comes up out of the hole's opening (as the platform)
static void wImg(uint16_t *b, int bw, int bh, const ArtImg &I, float ax, float ay, float px, float py, float sx, float sy, int clipY, float ecx = 0, float erx = 0, float ery = 0) {
  int x0 = (int)floorf(px - ax * sx), x1 = (int)ceilf(px + (I.w - ax) * sx), y0 = (int)floorf(py - ay * sy), y1 = (int)ceilf(py + (I.h - ay) * sy);
  int yEnd = erx > 0 ? std::min(bh, (int)ceilf(clipY + ery)) : std::min(bh, clipY);
  for (int y = std::max(0, y0); y < std::min(yEnd, y1); y++) { int iy = (int)((y + .5f - py) / sy + ay); if (iy < 0 || iy >= I.h) continue;
    float ey = y >= clipY ? (y + .5f - clipY) / ery : 0, ew = y >= clipY ? erx * sqrtf(std::max(0.0f, 1 - ey * ey)) : 1e9f;
    for (int x = std::max(0, x0); x < std::min(bw, x1); x++) { if (fabsf(x + .5f - ecx) > ew) continue; int ix = (int)((x + .5f - px) / sx + ax); if (ix < 0 || ix >= I.w) continue; int k = iy * I.w + ix; b[y * bw + x] = blend565(b[y * bw + x], I.c[k], I.a[k]); } }
}
static const ArtImg &wFig(int kind, int ch) { return kind == K_BOMB ? ART_WFIG[6] : kind == K_GOLD ? ART_WFIG[3 + ch] : ART_WFIG[ch]; }
static const int HW = 96, HHT = 96, PVX = 84, PVY = 70; static const float HANG[3] = {32, 0, 38};
static void wBuildHammer(uint8_t *d, float deg) {
  float a = deg * PI / 180, ca = cosf(-a), sa = sinf(-a);
  for (int y = 0; y < HHT; y++) for (int x = 0; x < HW; x++) {
    float qx = x + .5f - PVX, qy = y + .5f - PVY, ux = qx * ca - qy * sa, uy = qx * sa + qy * ca; uint8_t c = 0;
    if (ux >= -60 && ux <= 2 && fabsf(uy) <= 4.5f) c = fabsf(uy) > 2.8f ? 2 : 1;
    if (ux >= -82 && ux <= -52 && fabsf(uy) <= 18) { c = 3; if (uy < -13) c = 5; if (uy > 13) c = 4; if (ux >= -69 && ux <= -64) c = 6; }
    d[y * HW + x] = c; }
}
static void wAssets(Game *) {
  if (ham[0]) return;
  HPAL[1] = C(0xb07a40); HPAL[2] = C(0x8a5a2a); HPAL[3] = C(0xd64545); HPAL[4] = C(0x9e2f2f); HPAL[5] = C(0xff8a8a); HPAL[6] = C(0xd9d9e0);
  for (int f = 0; f < 3; f++) { ham[f] = (uint8_t *)ps_malloc(HW * HHT); wBuildHammer(ham[f], HANG[f]); }
}
static inline float easeO(float t) { t = constrain(t, 0.0f, 1.0f); return 1 - (1 - t) * (1 - t); }
static void wBlitHammer(uint16_t *cb, int f, int ox, int oy) {
  const uint8_t *h = ham[f];
  for (int y = 0; y < HHT; y++) { int Y = oy + y; if (Y < 0 || Y >= RH) continue; for (int x = 0; x < HW; x++) { uint8_t c = h[y * HW + x]; int X = ox + x; if (c && X >= 0 && X < RW) cb[Y * RW + X] = HPAL[c]; } }
}
static bool wAnimating(int i, uint32_t now) { const HoleV &v = hv[i]; return (v.hamAt && now - v.hamAt < 260) || (v.hitKind && now - v.hitAt < 600) || (v.fxAt && now - v.fxAt < 700); }
static void wDrawCell(int i, uint32_t now) {
  HoleV &v = hv[i]; uint16_t *cb = scratch; int cx0 = (i % WCOLS) * CW + REGX, cy0 = (i / WCOLS) * CH;
  wBg(cb, RW, RH, cx0, cy0, WHG->warena);
  { const ArtImg &Hh = ART_WHOLE[WHG->warena & 3]; wImg(cb, RW, RH, Hh, 12 * 4.8889f, 5 * 4.8889f, 80, HOLEY, 1, 1, RH); }
  int top = HOLEY - (int)(v.h * 66); uint32_t ht = v.hitKind ? now - v.hitAt : 99999;   // top = the top of the figure's head
  bool dizzy = v.hitKind && v.hitKind <= 2 && ht < DIZZY + SINK;
  if (v.h > 0.01f) {
    float sx = 1, sy = 1; if (dizzy && ht < 160) { float k = sinf(ht / 160.0f * PI); sx = 1 + 0.3f * k; sy = 1 - 0.45f * k; }   // the platform's squash
    wImg(cb, RW, RH, wFig(v.kind, WHG->wchar), WAX, WAY, 80, HOLEY + (1 - v.h) * WAY, sx, sy, HOLEY, 80, 10 * 4.8889f, 3.9f * 4.8889f);
  }
  if (dizzy) for (int k = 0; k < 3; k++) { float a = ht / 110.0f + k * 2.094f; bStar(cb, RW, RH, 80 + 34 * cosf(a), top + 6 + 9 * sinf(a), 7, k == 1 ? INK : YEL); }
  if (v.hitKind == 3 && ht < 480) { float e = easeO(ht / 480.0f); bCirc(cb, RW, RH, 80, HOLEY - 30, 15 + 68 * e * (1 - e * .3f), C(0xff8a3d)); bCirc(cb, RW, RH, 80, HOLEY - 30, 10 + 40 * e * (1 - e * .4f), C(0xffd84d)); }   // the bomb goes off (as the platform)
  if (v.hitKind && ht < 380) {
    float e = easeO(ht / 380.0f), cy = v.hamY; int n = v.hitKind == 2 ? 14 : v.hitKind == 4 ? 6 : 10;
    for (int k = 0; k < n; k++) {
      float a = k * 6.283f / n + (v.hitKind == 4 ? 3.1416f : 0.3f), r = v.hitKind == 4 ? 10 + 26 * e : 16 + 52 * e;
      float px = 80 + r * cosf(a), py = cy + r * sinf(a) * (v.hitKind == 4 ? 0.35f : 0.8f) - (v.hitKind == 4 ? 10 * e : 0), sz = (v.hitKind == 4 ? 9 : 6) * (1 - e) + 1.5f;
      uint16_t c = v.hitKind == 1 ? (k & 1 ? INK : YEL) : v.hitKind == 2 ? (k & 1 ? C(0xfff4c4) : C(0xffc83d)) : v.hitKind == 3 ? (k & 1 ? C(0xff8a2a) : RED) : C(0xc9b79c);
      if (v.hitKind == 2) bStar(cb, RW, RH, px, py, sz + 2, c); else bCirc(cb, RW, RH, px, py, sz, c); }
    if (v.hitKind == 1 && ht < 90) bStar(cb, RW, RH, 80, cy, 22 * (1 - ht / 90.0f) + 6, INK);
  }
  if (v.hamAt && now - v.hamAt < 260) { uint32_t t = now - v.hamAt; wBlitHammer(cb, t < 45 ? 0 : t < 150 ? 1 : 2, 80 - (PVX - 66), v.hamY - PVY); }
  if (v.fxAt && now - v.fxAt < 700) { float e = easeO((now - v.fxAt) / 700.0f); int tw = textW(v.fx, 5), ty = 34 - (int)(30 * e);
    blitText(cb, RW, RH, (RW - tw) / 2 + 3, ty + 3, v.fx, 5, C(0x1a1208)); blitText(cb, RW, RH, (RW - tw) / 2, ty, v.fx, 5, v.fxc); }
  lcd->drawBitmap((i % WCOLS) * CW + REGX, BAR + (i / WCOLS) * CH, RW, RH, (const uint8_t *)cb);
}
static int wSig(int i, uint32_t now) { int s = ((int)(hv[i].h * 114) << 8) | hv[i].kind; if (wAnimating(i, now)) s ^= (int)(now / 8) << 16; return s; }
static void wHearts() {
  static const uint8_t HEART[7] = {0b01010, 0b11111, 0b11111, 0b11111, 0b01110, 0b00100, 0};
  int sc = 4, w = 3 * 7 * sc, h = 7 * sc; for (int i = 0; i < w * h; i++) buf[i] = NAVY;
  for (int k = 0; k < 3; k++) for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (HEART[ry] & (1 << (4 - rx)))
    for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) buf[(ry * sc + py) * w + k * 7 * sc + rx * sc + px] = k < WS.lives ? RED : C(0x4a4470);
  lcd->drawBitmap(W - w - 10, 6, w, h, (const uint8_t *)buf);
}
static int wLastScore = -1, wLastSec = -1, wLastLives = -1;
static void wBar(bool all) {
  if (all) { fillRect(0, 0, W, BAR, NAVY); drawHomeBtn(NAVY);
    if (WHG->title.d) { float sc = std::min(1.0f, std::min(300.0f / WHG->title.w, 36.0f / WHG->title.h)); drawBits(70, 2, WHG->title.w, WHG->title.h, WHG->title.d, sc, INK, NAVY, 300, 36); }
    wLastScore = wLastSec = wLastLives = -1; }
  char s[16];
  if (WS.score != wLastScore) { snprintf(s, sizeof s, "%d", WS.score); drawText(390, 8, s, 4, YEL, NAVY, 100); wLastScore = WS.score; }
  if (WHG->pTime) { int sec = (WS.time + 9) / 10; if (!wStarted) sec = wLimit() / 10; if (sec != wLastSec) { snprintf(s, sizeof s, "%d", sec); drawText(520, 8, s, 4, sec <= 5 && wStarted ? RED : MUTED, NAVY, 90); wLastSec = sec; } }
  if (WHG->pLives && WS.lives != wLastLives) { wHearts(); wLastLives = WS.lives; }
}
static void wPanel(const HImg &a, const HImg *b, bool score) {
  int x = 200, y = BAR + 110, w = 400, h = 220; fillRect(x, y, w, h, PANEL);
  drawH(a, W / 2, y + 22, YEL, PANEL);
  if (score) { char s[12]; snprintf(s, sizeof s, "%d", WS.score); drawText(x, y + 92, s, 6, INK, PANEL, w); }
  if (b) drawH(*b, W / 2, y + h - 52, MUTED, PANEL);
}
static void wDrawAll() { for (int y = 0; y < H - BAR; y += 24) { int r = std::min(24, H - BAR - y); wBg(buf, W, r, 0, y, WHG->warena); lcd->drawBitmap(0, BAR + y, W, r, (const uint8_t *)buf); } uint32_t now = millis(); for (int i = 0; i < WHOLES; i++) { wDrawCell(i, now); hv[i].sig = wSig(i, now); } }
static void whackOpen(Game *g, uint32_t seed) {
  WHG = g; WG = g; wSeed = seed; wNew(WS, seed); wQn = 0; wStarted = false; wEndShown = false; wMsgOn = false; memset(hv, 0, sizeof hv);
  wAssets(g); wBar(true); wDrawAll(); wPanel(H_START, nullptr, false);
}
static void wSetFx(int i, const char *t, uint16_t c, uint32_t now) { strncpy(hv[i].fx, t, 5); hv[i].fx[5] = 0; hv[i].fxc = c; hv[i].fxAt = now; }
static void whackTap(int x, int y) {
  uint32_t now = millis();
  if (WS.over || WS.won) { if (now - wEndAt > 600) { wSeed += 7919; whackOpen(WHG, wSeed); } return; }
  if (!wStarted) { wStarted = true; wLast = now; wDrawAll(); return; }
  if (y < BAR) return;
  int c = x / CW, r = (y - BAR) / CH; if (c < 0 || c >= WCOLS || r < 0 || r >= WROWS) return;
  int i = r * WCOLS + c; HoleV &v = hv[i];
  int top = HOLEY - (int)(v.h * 66); v.hamAt = now; v.hamY = v.h > 0.1f ? top + 22 : HOLEY - 6;
  if (wQn < 4) wQ[wQn++] = i;   // the engine takes it on its next step (as the platform's tap queue)
}
static void whackTick() {
  uint32_t now = millis();
  if (wMsgOn && now > wMsgUntil) { wMsgOn = false; wBar(true); }
  if (!wStarted || WS.over || WS.won) return;
  // engine: one step per 0.1 s
  while (now - wLast >= 100) {
    wLast += 100; int input = -1; if (wQn) { input = wQ[0]; for (int k = 1; k < wQn; k++) wQ[k - 1] = wQ[k]; wQn--; }
    WEv ev = wStep(WS, input);
    if (ev.hidden && ev.hiddenHole >= 0) { HoleV &v = hv[ev.hiddenHole]; v.hitAt = now; v.hitKind = ev.hiddenKind == K_BOMB ? 3 : ev.hiddenKind == K_GOLD ? 2 : 1; v.kind = ev.hiddenKind;
      if (!v.hamAt || now - v.hamAt > 260) { v.hamY = HOLEY - (int)(v.h * 66) + 22; } }
    if (input >= 0) {
      char t[6]; if (ev.scoreGain > 0) { snprintf(t, sizeof t, "+%d", ev.scoreGain); wSetFx(input, t, YEL, now); }
      else if (ev.lost || ev.scoreGain < 0) wSetFx(input, "-1", RED, now);
      else if (ev.lifeLost) wSetFx(input, "-1", RED, now);
      if (ev.tap == -1 && !ev.hidden) { hv[input].hitKind = 4; hv[input].hitAt = now; }
    }
    if (ev.msg >= 0 && ev.msg < WHG->nmsg) { const Bits &m = WHG->msg[ev.msg]; float sc = std::min(1.0f, 600.0f / m.w); drawBits(100, 2, m.w, m.h, m.d, sc, INK, PANEL, 600, 36); wMsgOn = true; wMsgUntil = now + 1600; }
    if (WS.over || WS.won) break;
  }
  // picture: each hole eases toward what the engine says
  static uint32_t lastF = 0; float dt = std::min<uint32_t>(60u, now - lastF) / 150.0f; lastF = now;
  for (int i = 0; i < WHOLES; i++) {
    HoleV &v = hv[i]; float target = 0; int kind = -1;
    for (int k = 0; k < WS.n; k++) { const WMole &m = WS.pool[WS.order[k]]; if (m.hole == i) { kind = m.kind; target = m.seg[m.si] == SEG_UP ? 1 : m.seg[m.si] == SEG_PEEK ? 0.45f : 0; break; } }
    if (v.hitKind && v.hitKind <= 3 && now - v.hitAt < DIZZY + SINK) { if (v.hitKind == 3) v.h = 0; else if (now - v.hitAt > DIZZY) v.h = std::max(0.0f, v.h - dt * 1.4f); continue; }
    if (kind >= 0 && v.h < 0.02f) v.kind = kind;
    if (kind >= 0 && kind != v.kind && v.h < 0.05f) v.kind = kind;
    if (v.h < target) v.h = std::min(target, v.h + dt); else if (v.h > target) v.h = std::max(target, v.h - dt);
  }
  int sig[WHOLES], n = 0; for (int i = 0; i < WHOLES; i++) { sig[i] = wSig(i, now); if (sig[i] != hv[i].sig) n++; }
  if (n) { waitVsync(); for (int i = 0; i < WHOLES; i++) if (sig[i] != hv[i].sig) { wDrawCell(i, now); hv[i].sig = sig[i]; } }
  if (!wMsgOn) wBar(false);
  if ((WS.over || WS.won) && !wEndShown) { wEndShown = true; wEndAt = now; wBar(false); wPanel(WS.won ? H_WON : H_OVER, &H_AGAIN, true); }
  // a game with no clock rule would never end on the screen: the round ends after 60 s (the screen only; the rules are not changed)
  if (!WHG->pTime && !wEndShown && WS.elapsed >= 600) { WS.over = true; wEndShown = true; wEndAt = now; wBar(false); wPanel(H_ROUND, &H_AGAIN, true); }
}
