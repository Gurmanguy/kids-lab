// Kids Lab player · Whack-a-Mole on the screen: 4x3 holes of 200x146 px under a 40 px bar. The engine steps every 0.1 s;
// the picture runs every refresh: figures rise and sink smoothly, the hammer and the hit effects play at once on a tap.
#pragma once
#include "whack_eng.h"

static const int CW = 200, CH = 146, REGX = 20, RW = 160, RH = 146, HOLEY = 112, SPW = 100, SPH = 120;
static const uint16_t KEY = 0xF81F;
static const uint32_t DIZZY = 380, SINK = 150;
static Game *WHG = nullptr; static WState WS; static uint32_t wSeed = 1, wLast = 0, wEndAt = 0; static int wQ[4], wQn = 0; static bool wStarted = false, wEndShown = false;
static uint16_t *cellBg = nullptr, *spr[5] = {nullptr}; static uint8_t *ham[3] = {nullptr}; static uint16_t HPAL[8];
static int builtArena = -1, builtChar = -1;
struct HoleV { float h; int kind; uint32_t hitAt; int hitKind; uint32_t hamAt; int hamY; char fx[6]; uint16_t fxc; uint32_t fxAt; int sig; };
static HoleV hv[WHOLES];
static uint32_t wMsgUntil = 0; static bool wMsgOn = false;

struct WArena { uint32_t g1, g2, hole, rim, lip; };
static const WArena WAR[4] = {{0x5c9a3f, 0x54913a, 0x3b2210, 0x6e4418, 0x5c9a3f}, {0xf0d9a0, 0xe6cd8e, 0xa8803f, 0xc9a060, 0xe9c98a},
                              {0xa06a3a, 0x93602f, 0x24150a, 0xc9ccd6, 0xa06a3a}, {0x1a1d30, 0x20243a, 0x23273a, 0x5c677d, 0x3a3f52}};
struct WChar { uint32_t body, belly; };
static const WChar WCH[3] = {{0x8b5a2b, 0xc08a55}, {0x6a4cff, 0xa595ff}, {0x2bc48a, 0x9ff0cf}};

static void wBuildBg(int arena) {
  const WArena &A = WAR[arena];
  for (int y = 0; y < RH; y++) for (int x = 0; x < RW; x++) {
    float px = x + .5f, py = y + .5f; uint16_t c = C(((y / 12) & 1) ? A.g1 : A.g2);
    if (arena == 2) c = C(((x / 32) & 1) ? A.g1 : A.g2);
    if (arena == 3 && ((x * 7 + y * 13) % 97 == 0)) c = C(0xffffff);
    if (inEl(px, py, 80, HOLEY, 70, 24) && py > HOLEY) c = C(A.rim);
    if (inEl(px, py, 80, HOLEY, 64, 20)) c = shade(A.hole, .7f);
    if (!inEl(px, py, 80, HOLEY, 60, 17) && inEl(px, py, 80, HOLEY, 64, 20) && py < HOLEY) c = C(A.hole);
    cellBg[y * RW + x] = c;
  }
  builtArena = arena;
}
static void wBuildSprite(uint16_t *s, int which, int ch) {
  uint16_t body = which == 1 ? C(0xf2b632) : C(WCH[ch].body), belly = which == 1 ? C(0xffe08a) : C(WCH[ch].belly);
  for (int y = 0; y < SPH; y++) for (int x = 0; x < SPW; x++) {
    float px = x + .5f, py = y + .5f; uint16_t c = KEY;
    if (which == 2) {
      if (inEl(px, py, 50, 74, 40, 40)) c = C(0x23232b); if (inEl(px, py, 36, 60, 10, 8)) c = C(0x5a5a6a);
      if (x >= 46 && x < 54 && y >= 22 && y < 38) c = C(0x8a6a3a); if (inEl(px, py, 50, 16, 9, 9)) c = C(0xff8a2a); if (inEl(px, py, 50, 16, 4.5, 4.5)) c = C(0xffe27a);
    } else if (which == 4) {
      float a = atan2f(py - 64, px - 50), r = sqrtf((px - 50) * (px - 50) + (py - 64) * (py - 64)), spike = 34 + 12 * cosf(a * 8);
      if (r < spike) c = C(0xff8a2a); if (r < spike * .6f) c = C(0xffe27a);
    } else {
      if (inEl(px, py, 50, 66, 46, 58)) c = body;
      if (inEl(px, py, 50, 92, 28, 30)) c = belly;
      if (which != 1 && ch == 1) { if (x >= 48 && x < 52 && y >= 0 && y < 12) c = C(0xc9ccd6); if (inEl(px, py, 50, 3, 4, 4)) c = C(0xff5fa2); }
      else if (which != 1 && ch == 2) { if (inEl(px, py, 30, 6, 4, 4) || inEl(px, py, 70, 6, 4, 4)) c = C(0xffd84d); if (fabsf(px - 33 - (py - 6) * 0.2f) < 1.6f && py > 6 && py < 16) c = body; if (fabsf(px - 67 + (py - 6) * 0.2f) < 1.6f && py > 6 && py < 16) c = body; }
      else if (inEl(px, py, 18, 30, 9, 9) || inEl(px, py, 82, 30, 9, 9)) c = body;
      if (which == 3) { for (int e = 0; e < 2; e++) { float ex = e ? 66 : 34, dx = px - ex, dy = py - 46; if (fabsf(dx) < 8 && fabsf(dy) < 8 && (fabsf(dx - dy) < 2.2f || fabsf(dx + dy) < 2.2f)) c = C(0x1a1208); } }
      else if (ch == 1 && which != 1) { if (x >= 27 && x < 41 && y >= 40 && y < 52) c = C(0x9fe8f2); if (x >= 59 && x < 73 && y >= 40 && y < 52) c = C(0x9fe8f2); }
      else { if (inEl(px, py, 34, 46, 6.5, 6.5) || inEl(px, py, 66, 46, 6.5, 6.5)) c = C(0x1a1208); if (inEl(px, py, 36, 44, 2.2, 2.2) || inEl(px, py, 68, 44, 2.2, 2.2)) c = C(0xffffff); }
      if (ch != 1 || which == 1) { if (inEl(px, py, 50, 62, 9, 7)) c = C(0xff8fb1); if (x >= 45 && x < 55 && y >= 70 && y < 79) c = C(0xffffff); }
      else if (x >= 38 && x < 62 && y >= 66 && y < 70) c = C(0x2a2560);
      if (which == 1 && inEl(px, py, 30, 36, 5, 9)) c = C(0xfff4c4);
    }
    s[y * SPW + x] = c;
  }
}
static const int HW = 96, HHT = 96, PVX = 84, PVY = 70; static const float HANG[3] = {32, 0, 38};
static void wBuildHammer(uint8_t *d, float deg) {
  float a = deg * PI / 180, ca = cosf(-a), sa = sinf(-a);
  for (int y = 0; y < HHT; y++) for (int x = 0; x < HW; x++) {
    float qx = x + .5f - PVX, qy = y + .5f - PVY, ux = qx * ca - qy * sa, uy = qx * sa + qy * ca; uint8_t c = 0;
    if (ux >= -60 && ux <= 2 && fabsf(uy) <= 4.5f) c = fabsf(uy) > 2.8f ? 2 : 1;
    if (ux >= -82 && ux <= -52 && fabsf(uy) <= 18) { c = 3; if (uy < -13) c = 5; if (uy > 13) c = 4; if (ux >= -69 && ux <= -64) c = 6; }
    d[y * HW + x] = c; }
}
static void wAssets(Game *g) {
  if (!cellBg) { cellBg = (uint16_t *)heap_caps_malloc(RW * RH * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); if (!cellBg) cellBg = (uint16_t *)ps_malloc(RW * RH * 2);
    for (int k = 0; k < 5; k++) { spr[k] = (uint16_t *)heap_caps_malloc(SPW * SPH * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); if (!spr[k]) spr[k] = (uint16_t *)ps_malloc(SPW * SPH * 2); }
    HPAL[1] = C(0xb07a40); HPAL[2] = C(0x8a5a2a); HPAL[3] = C(0xd64545); HPAL[4] = C(0x9e2f2f); HPAL[5] = C(0xff8a8a); HPAL[6] = C(0xd9d9e0);
    for (int f = 0; f < 3; f++) { ham[f] = (uint8_t *)ps_malloc(HW * HHT); wBuildHammer(ham[f], HANG[f]); }
    builtChar = -1; builtArena = -1; }
  if (builtArena != g->warena) wBuildBg(g->warena);
  if (builtChar != g->wchar) { for (int k = 0; k < 5; k++) wBuildSprite(spr[k], k, g->wchar); builtChar = g->wchar; }
}
static inline float easeO(float t) { t = constrain(t, 0.0f, 1.0f); return 1 - (1 - t) * (1 - t); }
static void wBlitSprite(uint16_t *cb, const uint16_t *s, float sx, float sy, int bx, int by, int clipY) {
  int dw = SPW * sx, dh = SPH * sy, x0 = bx - dw / 2, y0 = by - dh;
  for (int y = std::max(0, y0); y < std::min(clipY, y0 + dh); y++) { int syy = (int)((y - y0) / sy); if (syy >= SPH) continue;
    for (int x = std::max(0, x0); x < std::min(RW, x0 + dw); x++) { int sxx = (int)((x - x0) / sx); if (sxx >= SPW) continue; uint16_t c = s[syy * SPW + sxx]; if (c != KEY) cb[y * RW + x] = c; } }
}
static void wBlitHammer(uint16_t *cb, int f, int ox, int oy) {
  const uint8_t *h = ham[f];
  for (int y = 0; y < HHT; y++) { int Y = oy + y; if (Y < 0 || Y >= RH) continue; for (int x = 0; x < HW; x++) { uint8_t c = h[y * HW + x]; int X = ox + x; if (c && X >= 0 && X < RW) cb[Y * RW + X] = HPAL[c]; } }
}
static bool wAnimating(int i, uint32_t now) { const HoleV &v = hv[i]; return (v.hamAt && now - v.hamAt < 260) || (v.hitKind && now - v.hitAt < 600) || (v.fxAt && now - v.fxAt < 700); }
static void wDrawCell(int i, uint32_t now) {
  HoleV &v = hv[i]; uint16_t *cb = scratch; memcpy(cb, cellBg, RW * RH * 2);
  int top = HOLEY + 6 - (int)(v.h * (SPH - 6)); uint32_t ht = v.hitKind ? now - v.hitAt : 99999;
  bool dizzy = v.hitKind && v.hitKind <= 2 && ht < DIZZY + SINK;
  if (v.h > 0.01f) {
    int which = dizzy ? (v.kind == K_GOLD ? 1 : 3) : (v.kind == K_GOLD ? 1 : v.kind == K_BOMB ? 2 : 0);
    float sx = 1, sy = 1; if (dizzy && ht < 140) { float k = sinf(ht / 140.0f * PI); sx = 1 + 0.16f * k; sy = 1 - 0.24f * k; }
    wBlitSprite(cb, spr[which], sx, sy, 80, top + SPH, HOLEY);
  }
  if (dizzy) for (int k = 0; k < 3; k++) { float a = ht / 110.0f + k * 2.094f; bStar(cb, RW, RH, 80 + 34 * cosf(a), top + 6 + 9 * sinf(a), 7, k == 1 ? INK : YEL); }
  if (v.hitKind == 3 && ht < 420) { float e = easeO(ht / 320.0f), sc = 0.5f + 0.9f * e; wBlitSprite(cb, spr[4], sc, sc, 80, (int)(HOLEY - 10 + 64 * sc * 0.47f), RH); }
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
static void wDrawAll() { fillRect(0, BAR, W, H - BAR, C(WAR[WHG->warena].g2)); uint32_t now = millis(); for (int i = 0; i < WHOLES; i++) { wDrawCell(i, now); hv[i].sig = wSig(i, now); } }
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
  int top = HOLEY + 6 - (int)(v.h * (SPH - 6)); v.hamAt = now; v.hamY = v.h > 0.1f ? top + 34 : HOLEY - 6;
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
      if (!v.hamAt || now - v.hamAt > 260) { v.hamY = HOLEY + 6 - (int)(v.h * (SPH - 6)) + 34; } }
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
    for (int k = 0; k < WS.n; k++) { const WMole &m = WS.pool[WS.order[k]]; if (m.hole == i) { kind = m.kind; target = m.seg[m.si] == SEG_UP ? 1 : m.seg[m.si] == SEG_PEEK ? 0.5f : 0; break; } }
    if (v.hitKind && v.hitKind <= 3 && now - v.hitAt < DIZZY + SINK) { if (v.hitKind == 3) v.h = 0; else if (now - v.hitAt > DIZZY) v.h = std::max(0.0f, v.h - dt * 1.4f); continue; }
    if (kind >= 0 && v.h < 0.02f) v.kind = kind;
    if (kind >= 0 && kind != v.kind && v.h < 0.05f) v.kind = kind;
    if (v.h < target) v.h = std::min(target, v.h + dt); else if (v.h > target) v.h = std::max(target, v.h - dt);
  }
  int sig[WHOLES], n = 0; for (int i = 0; i < WHOLES; i++) { sig[i] = wSig(i, now); if (sig[i] != hv[i].sig) n++; }
  if (n) { waitVsync(); for (int i = 0; i < WHOLES; i++) if (sig[i] != hv[i].sig) { wDrawCell(i, now); hv[i].sig = sig[i]; } }
  if (!wMsgOn) wBar(false);
  if ((WS.over || WS.won) && !wEndShown) { wEndShown = true; wEndAt = now; wBar(false); wPanel(WS.won ? H_WON : H_OVER, &H_AGAIN, true); }
}
