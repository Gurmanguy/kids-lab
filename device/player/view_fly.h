// Kids Lab player · the jumping bird on the screen. The engine steps every 0.05 s; the picture runs every refresh and slides
// between steps (as the platform). Only what moved is redrawn: each pipe's column and the bird's box, composed in buf from
// the world (decoded once into PSRAM), the pipes, the coins, the bird and the effects. All pictures come from the platform (#art).
#pragma once
#include "fly_eng.h"

static Game *FLG = nullptr; static FState FS; static uint32_t fSeed = 1, fLast = 0, fEndAt = 0; static bool fStarted = false, fEndShown = false, fTapQ = false; static int fTapN = 0;
static uint16_t *fBg = nullptr; static int fBgArena = -1;       // the world at full size, 800 x 440
static uint32_t fMsgUntil = 0; static bool fMsgOn = false;
// bench (USB "bench"): the bird flies by itself like the platform's QA player, and the screen reports its frame times
static bool fBench = false; static uint32_t bStart = 0, bFrames = 0, bSum = 0, bMax = 0, bVs0 = 0;
static const int PH_ = 440;                                     // play area height (below the 40 px bar)
static inline float U2P(float tenths) { return tenths * 0.4f; } // tenths of a unit -> px
struct FFx { uint8_t k; float x, y; uint32_t at; char t[5]; uint16_t c; };   // k: 1 puff, 2 pop, 3 burst
static FFx ffx[8]; static int fNfx = 0;
static void fAddFx(uint8_t k, float x, float y, const char *t, uint16_t c) { if (fNfx >= 8) { memmove(ffx, ffx + 1, sizeof(FFx) * 7); fNfx = 7; } FFx &e = ffx[fNfx++]; e.k = k; e.x = x; e.y = y; e.at = millis(); e.c = c; strncpy(e.t, t ? t : "", 4); e.t[4] = 0; }
static uint32_t fxDur(uint8_t k) { return k == 1 ? 350 : k == 2 ? 700 : 500; }

static void fDecodeBg(int arena) {
  if (!fBg) fBg = (uint16_t *)ps_malloc(W * PH_ * 2);
  if (fBgArena == arena) return; fBgArena = arena; const ArtRle &A = ART_FBG[arena & 3];
  for (int y = 0; y < 220; y++) { const uint8_t *r = A.rle + A.row[y], *e = A.rle + A.row[y + 1]; int x = 0; uint16_t *d0 = fBg + (y * 2) * W;
    for (; r < e; r += 2) { uint16_t c = A.pal[r[1]]; for (int k = 0; k < r[0] && x < 400; k++, x++) { d0[x * 2] = c; d0[x * 2 + 1] = c; } }
    memcpy(fBg + (y * 2 + 1) * W, d0, W * 2); }
}
// a picture with soft edges into b (bw x bh, its top-left at screen (ox, oy)): scaled sx around its anchor, turned by deg
static void fImg(uint16_t *b, int bw, int bh, int ox, int oy, const ArtImg &I, float ax, float ay, float px, float py, float sx, float deg) {
  float ca = cosf(deg * PI / 180), sa = sinf(deg * PI / 180), R = sqrtf((float)(I.w * I.w + I.h * I.h)) * std::max(1.0f, sx) * 0.5f + 2;
  int x0 = std::max(ox, (int)(px - R)), x1 = std::min(ox + bw, (int)(px + R) + 1), y0 = std::max(oy, (int)(py - R)), y1 = std::min(oy + bh, (int)(py + R) + 1);
  for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) {
    float dx = x + .5f - px, dy = y + .5f - py, ux = (dx * ca + dy * sa) / sx, uy = -dx * sa + dy * ca;
    int ix = (int)floorf(ux + ax), iy = (int)floorf(uy + ay); if (ix < 0 || iy < 0 || ix >= I.w || iy >= I.h) continue;
    int k = iy * I.w + ix; if (I.a[k]) { uint16_t &d = b[(y - oy) * bw + (x - ox)]; d = blend565(d, I.c[k], I.a[k]); } }
}
// what the picture shows at time now: f = how far between the last step and the next
struct FView { float by; int tilt, wing; float px[FPIPES]; };
static FView fView(uint32_t now) {
  FView v; float f = fStarted && !FS.over && !FS.won ? std::min(1.0f, (now - fLast) / 50.0f) : 1;
  v.by = U2P(FS.py + (FS.y - FS.py) * f); v.tilt = FS.vy < -6 ? -1 : FS.vy > 14 ? 1 : 0; v.wing = (FS.vy < -10 || (now / 140) % 2 == 0) ? 1 : 0;
  for (int i = 0; i < FS.np; i++) v.px[i] = U2P(FS.p[i].x + FS.speed * (1 - f));
  return v;
}
static void fCompose(int x0, int y0, int w, int h, const FView &v, uint32_t now) {   // play-area coords; draws to the screen
  if (x0 < 0) { w += x0; x0 = 0; } if (y0 < 0) { h += y0; y0 = 0; } if (x0 + w > W) w = W - x0; if (y0 + h > PH_) h = PH_ - y0; if (w <= 0 || h <= 0) return;
  int rows = std::min(h, BUFPX / w); const int a = FLG->farena & 3; const ArtImg &BD = ART_FBODY[a], &CP = ART_FCAP[a];
  for (int yy = 0; yy < h; yy += rows) {
    int r = std::min(rows, h - yy), oy = y0 + yy;
    for (int j = 0; j < r; j++) memcpy(buf + j * w, fBg + (oy + j) * W + x0, w * 2);
    for (int i = 0; i < FS.np; i++) { const FPipe &q = FS.p[i]; float lx = v.px[i] - 6;   // the pictures start 1.5 units left of the body
      if (lx + BD.w < x0 || lx > x0 + w) continue;
      int top = (int)U2P(q.gy - q.gap / 2), bot = (int)U2P(q.gy + q.gap / 2), ix0 = (int)floorf(lx);
      for (int j = 0; j < r; j++) { int sy = oy + j; bool body = sy < top - 18 || (sy >= bot + 18 && sy < 400); if (!body) continue;
        for (int x = std::max(x0, ix0); x < std::min(x0 + w, ix0 + BD.w); x++) { int k = 1 * BD.w + (x - ix0); if (BD.a[k]) { uint16_t &d = buf[j * w + x - x0]; d = blend565(d, BD.c[k], BD.a[k]); } } }
      for (int j = 0; j < r; j++) { int sy = oy + j; bool inTop = sy >= top - 18 && sy < top, inBot = sy >= bot && sy < bot + 18 && sy < 400; if (!inTop && !inBot) continue;
        int cy = inTop ? sy - (top - 18) : sy - bot; int k0 = (cy + 1) * CP.w; if (cy + 1 >= CP.h) continue;
        for (int x = std::max(x0, ix0); x < std::min(x0 + w, ix0 + CP.w); x++) { int k = k0 + (x - ix0); if (CP.a[k]) { uint16_t &d = buf[j * w + x - x0]; d = blend565(d, CP.c[k], CP.a[k]); } } }
      if (q.coin == 0) fImg(buf, w, r, x0, oy, ART_FCOIN, 20, 20, v.px[i] + 36, U2P(q.gy), .35f + .65f * fabsf(cosf(now / 260.0f)), 0);
    }
    fImg(buf, w, r, x0, oy, ART_FCHR[(FLG->fchar % 3) * 2 + v.wing], 32, 32, U2P(FBX), v.by, 1, v.tilt < 0 ? -20 : v.tilt > 0 ? 40 : 0);
    for (int i = 0; i < fNfx; i++) { const FFx &e = ffx[i]; float p = std::min(1.0f, (now - e.at) / (float)fxDur(e.k)), ez = 1 - (1 - p) * (1 - p);
      if (e.k == 1) for (int c = 0; c < 3; c++) { static const int8_t D[3][2] = {{-2, 1}, {-3, -1}, {-1, 2}}; if (p < 1) bCirc(buf, w, r, e.x + D[c][0] * 4 * (1 + ez * 2) - x0, e.y + D[c][1] * 4 + ez * 8 - oy, 4 + ez * 6, C(0xe8f4ff)); }
      if (e.k == 3 && p < 1) for (int c = 0; c < 8; c++) { float an = c * PI / 4 + p, rr = 12 + 36 * ez; bCirc(buf, w, r, e.x + rr * cosf(an) - x0, e.y + rr * sinf(an) - oy, 5.6f * (1 - p) + 1.2f, e.c); }
      if (e.k == 2 && p < 1) { int tw = textW(e.t, 4), tx = (int)e.x - tw / 2 - x0, ty = (int)(e.y - 32 * ez) - oy; blitText(buf, w, r, tx + 2, ty + 2, e.t, 4, C(0x1d1b3a)); blitText(buf, w, r, tx, ty, e.t, 4, e.c); } }
    lcd->drawBitmap(x0, BAR + oy, w, r, (const uint8_t *)buf);
  }
}
static int fLastScore = -1, fLastLives = -1;
static void fHearts() {
  static const uint8_t HEART[7] = {0b01010, 0b11111, 0b11111, 0b11111, 0b01110, 0b00100, 0};
  int sc = 4, w = 3 * 7 * sc, h = 7 * sc; for (int i = 0; i < w * h; i++) buf[i] = NAVY;
  for (int k = 0; k < 3; k++) for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (HEART[ry] & (1 << (4 - rx)))
    for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) buf[(ry * sc + py) * w + k * 7 * sc + rx * sc + px] = k < FS.lives ? RED : C(0x4a4470);
  lcd->drawBitmap(W - w - 10, 6, w, h, (const uint8_t *)buf);
}
static void fBar(bool all) {
  if (all) { fillRect(0, 0, W, BAR, NAVY); drawHomeBtn(NAVY);
    if (FLG->title.d) { float sc = std::min(1.0f, std::min(300.0f / FLG->title.w, 36.0f / FLG->title.h)); drawBits(70, 2, FLG->title.w, FLG->title.h, FLG->title.d, sc, INK, NAVY, 300, 36); }
    fLastScore = fLastLives = -1; }
  char s[16]; if (FS.score != fLastScore) { snprintf(s, sizeof s, "%d", FS.score); drawText(390, 8, s, 4, YEL, NAVY, 100); fLastScore = FS.score; }
  if (FLG->fLives && FS.lives != fLastLives) { fHearts(); fLastLives = FS.lives; }
}
static void fPanel(const HImg &a, const HImg *b, bool score) {
  int x = 200, y = BAR + 110, w = 400, h = 220; fillRect(x, y, w, h, PANEL); drawH(a, W / 2, y + 22, YEL, PANEL);
  if (score) { char s[12]; snprintf(s, sizeof s, "%d", FS.score); drawText(x, y + 92, s, 6, INK, PANEL, w); }
  if (b) drawH(*b, W / 2, y + h - 52, MUTED, PANEL);
}
// what was drawn last: each pipe's column (by id) and the bird's box
static int fOldId[FPIPES], fOldX[FPIPES], fNOld = 0; static float fOldBy = 0; static bool fOldFx = false;
static void fRemember(const FView &v) { fNOld = FS.np; for (int i = 0; i < FS.np; i++) { fOldId[i] = FS.p[i].id; fOldX[i] = (int)v.px[i]; } fOldBy = v.by; fOldFx = fNfx > 0; }
static void fDrawAll() { uint32_t now = millis(); FView v = fView(now); fCompose(0, 0, W, PH_, v, now); fRemember(v); }
static void flyOpen(Game *g, uint32_t seed) {
  FLG = g; FG = g; fSeed = seed; fNew(FS, seed); fStarted = false; fEndShown = false; fTapN = 0; fNfx = 0; fMsgOn = false;
  fDecodeBg(g->farena); fBar(true); fDrawAll(); fPanel(H_FLYGO, nullptr, false);
}
static void flyTap(int x, int y) {
  uint32_t now = millis();
  if (FS.over || FS.won) { if (now - fEndAt > 600) { fSeed += 7919; flyOpen(FLG, fSeed); } return; }
  if (!fStarted) { fStarted = true; fLast = now; fDrawAll(); return; }
  if (fTapN < 2) fTapN++;   // the engine takes it on its next step (as the platform's tap queue)
}
static void flyTick() {
  uint32_t now = millis();
  if (fMsgOn && now > fMsgUntil) { fMsgOn = false; fBar(true); }
  if (!fStarted || FS.over || FS.won) return;
  while (now - fLast >= 50) {
    fLast += 50;
    if (fBench) { int target = 550; for (int i = 0; i < FS.np; i++) if (FS.p[i].x + FPW > FBX - FBR - 10) { target = FS.p[i].gy; break; } if (FS.y > target + 10 && FS.vy >= 0) fTapN = 1; }
    bool tap = fTapN > 0; if (tap) fTapN--;
    FEv ev = fStep(FS, tap); float by = U2P(FS.y);
    if (ev.flap) fAddFx(1, U2P(FBX) - 16, by + 12, nullptr, INK);
    if (ev.passed && ev.scoreGain) { char t[5]; snprintf(t, sizeof t, "+%d", ev.plus5 ? ev.scoreGain - 5 : ev.scoreGain); if (strcmp(t, "+0")) fAddFx(2, U2P(FBX), by - 32, t, INK); }
    if (ev.coin) { fAddFx(3, U2P(FBX), by, nullptr, YEL); if (ev.plus5) fAddFx(2, U2P(FBX) + 16, by - 40, "+5", YEL); }
    if (ev.hitPipe && (ev.over || ev.lifeLost)) fAddFx(3, U2P(FBX), by, nullptr, RED);
    if (ev.landed && ev.over) fAddFx(3, U2P(FBX), by + 12, nullptr, C(0xc9b79c));
    if (ev.msg >= 0 && ev.msg < FLG->nmsg) { const Bits &m = FLG->msg[ev.msg]; float sc = std::min(1.0f, 600.0f / m.w); drawBits(100, 2, m.w, m.h, m.d, sc, INK, PANEL, 600, 36); fMsgOn = true; fMsgUntil = now + 1600; }
    if (FS.over || FS.won) break;
  }
  { int k = 0; for (int i = 0; i < fNfx; i++) if (now - ffx[i].at < fxDur(ffx[i].k) + 40) ffx[k++] = ffx[i]; fNfx = k; }
  // redraw what moved: each pipe's column (old and new place), pipes that left, and the bird's box (with its effects)
  // wait for the refresh, then take the time: every frame shows exactly where things are at the moment it starts
  waitVsync(); uint32_t t0 = micros(); now = millis(); FView v = fView(now);
  struct Rc { int x, y, w, h; } rc[2 * FPIPES + 1]; int nr = 0;
  for (int i = 0; i < FS.np; i++) { int nx = (int)v.px[i] - 8, ox = nx; for (int j = 0; j < fNOld; j++) if (fOldId[j] == FS.p[i].id) ox = fOldX[j] - 8;
    int a = std::min(nx, ox), b = std::max(nx, ox) + 84 + 16; rc[nr++] = {a, 0, b - a, 400}; }
  for (int j = 0; j < fNOld; j++) { bool still = false; for (int i = 0; i < FS.np; i++) if (FS.p[i].id == fOldId[j]) still = true; if (!still) rc[nr++] = {fOldX[j] - 8, 0, 100, 400}; }
  { int bx = (int)U2P(FBX), top = (int)std::min(v.by, fOldBy) - 48 - (fNfx || fOldFx ? 70 : 0), bot = (int)std::max(v.by, fOldBy) + 48; rc[nr++] = {bx - 70, top, 150, bot - top}; }
  // top to bottom in bands across all of them, staying ahead of the screen's scan (no tearing)
  for (int by = 0; by < PH_; by += 40) for (int k = 0; k < nr; k++) { int y0 = std::max(by, rc[k].y), y1 = std::min(by + 40, rc[k].y + rc[k].h); if (y1 > y0) fCompose(rc[k].x, y0, rc[k].w, y1 - y0, v, now); }
  fRemember(v);
  if (fBench) { uint32_t d = micros() - t0; bFrames++; bSum += d; bMax = std::max(bMax, d);
    if (now - bStart > 10000) { fBench = false; Serial.printf("{\"t\":\"bench\",\"frames\":%u,\"fps\":%.1f,\"drawAvgMs\":%.1f,\"drawMaxMs\":%.1f,\"refreshHz\":%.1f,\"score\":%d}%c",
      (unsigned)bFrames, bFrames / 10.0f, bSum / 1000.0f / bFrames, bMax / 1000.0f, (vsyncs - bVs0) / 10.0f, FS.score, 10); } }
  if (!fMsgOn) fBar(false);
  if ((FS.over || FS.won) && !fEndShown) { fEndShown = true; fEndAt = now; fBar(false); fPanel(FS.won ? H_WON : H_OVER, &H_AGAIN, true); }
}
