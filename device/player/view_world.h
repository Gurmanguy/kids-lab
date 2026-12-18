// Kids Lab player · a 2.0 world on the screen: the board (1.0's art, or the kid's drawings), swipes and taps, messages,
// the live link with the platform (a change there restarts the world here; "עודכן מהפלטפורמה"), and drawing mode:
// the screen becomes the drawing board, and every cell drawn goes to the platform at once.
#pragma once
#include "view_snake.h"

static Game *WG2 = nullptr; static WdState WST; static uint32_t wwSeed = 1, wwLast = 0, wwEndAt = 0, wwToastUntil = 0, liveAt = 0; static bool wwEndShown = false, wwToast = false;
static int wwIn[4], wwInN = 0; static uint32_t drawnSig[WW][WHT];
static String liveId = "";
// what play on the screen has shown (the studio ticks its goals from it too): sent while the studio is connected
struct WPlay { int moves, maxScore, maxTail, maxWalls, enemyMoves, coins; uint8_t dirs, made; bool won, over, bgSet; } wpl; static uint32_t wplAt = 0;
static void wPlayReset() { memset(&wpl, 0, sizeof wpl); }
static void wPlayAdd(const WdEv &ev, int px, int py, int ex, int ey) {
  int counts[5] = {0, 0, 0, 0, 0}; const WdSpr *p = nullptr, *e = nullptr;
  for (int i = 0; i < WST.n; i++) { const WdSpr &s = WST.pool[WST.order[i]]; if (s.kind < 5) counts[s.kind]++; if (s.kind == WK_PLAYER && !p) p = &s; if (s.kind == WK_ENEMY && !e) e = &s; }
  for (int k = 0; k < 5; k++) if (counts[k]) wpl.made |= 1 << k;
  if (p) { if (px >= 0 && (p->x != px || p->y != py)) wpl.moves++; wpl.dirs |= 1 << p->dir; wpl.maxTail = std::max(wpl.maxTail, (int)p->tn); }
  if (e && ex >= 0 && (e->x != ex || e->y != ey)) wpl.enemyMoves++;
  wpl.maxScore = std::max(wpl.maxScore, WST.score); wpl.maxWalls = std::max(wpl.maxWalls, counts[WK_WALL]);
  for (int i = 0; i < std::min(8, ev.touches); i++) if (ev.touchA[i] == WK_PLAYER && ev.touchB[i] == WK_COIN) wpl.coins++;
  wpl.won |= WST.won; wpl.over |= WST.over; wpl.bgSet |= WST.bg != 0;
}
static void wPlaySend() { if (!WG2) return; Serial.printf("{\"t\":\"play\",\"id\":\"%s\",\"moves\":%d,\"dirs\":%d,\"maxScore\":%d,\"maxTail\":%d,\"maxWalls\":%d,\"enemyMoves\":%d,\"coins\":%d,\"made\":%d,\"won\":%d,\"over\":%d,\"bgSet\":%d}%c",
  WG2->id, wpl.moves, wpl.dirs, wpl.maxScore, wpl.maxTail, wpl.maxWalls, wpl.enemyMoves, wpl.coins, wpl.made, wpl.won, wpl.over, wpl.bgSet, 10); }
static const int WT = 40;   // tile size on the screen (20 x 11 tiles under the 40 px bar)
static bool live() { return liveAt && millis() - liveAt < 4000; }
// ---------- one tile, composed: the world's background, tails, then every sprite on it (later on top)
static void wDrawArt(uint16_t *b, const uint16_t *a) { for (int i = 0; i < 144; i++) { uint16_t c = a[i]; if (c == 0xF81F) continue; int x = 2 + (i % 12) * 3, y = 2 + (i / 12) * 3; for (int dy = 0; dy < 3; dy++) for (int dx = 0; dx < 3; dx++) b[(y + dy) * WT + x + dx] = c; } }
static void wDrawKind(uint16_t *tb, int kind, int dir, const WProg &P) {
  if (P.hasArt[kind]) { wDrawArt(tb, P.art[kind]); return; }
  switch (kind) {
    case WK_PLAYER: tileSnake(tb, WT, WT, 0, 0, WT, 0, 1, dir); break;
    case WK_FOOD: tileFood(tb, WT, WT, 0, 0, WT, 0); break;
    case WK_WALL: tileObs(tb, WT, WT, 0, 0, WT, WST.bg); break;
    case WK_ENEMY: bCirc(tb, WT, WT, 20, 17, 14, C(0x9b59d0)); bRect(tb, WT, WT, 6, 17, 28, 16, C(0x9b59d0)); bRect(tb, WT, WT, 12, 13, 5, 7, INK); bRect(tb, WT, WT, 23, 13, 5, 7, INK); break;
    case WK_COIN: bCirc(tb, WT, WT, 20, 20, 14, C(0xb07800)); bCirc(tb, WT, WT, 20, 20, 11, C(0xffd84d)); break;
  }
}
static uint32_t wTileSig(int x, int y) {
  uint32_t h = 2166136261u ^ (WST.bg * 131); auto mix = [&](uint32_t v) { h ^= v; h *= 16777619u; };
  for (int i = 0; i < WST.n; i++) { const WdSpr &s = WST.pool[WST.order[i]];
    for (int t = 0; t < s.tn; t++) if (s.tx[t] == x && s.ty[t] == y) mix(0x100 + s.dir);
    if (s.x == x && s.y == y) mix(0x200 + s.kind * 8 + s.dir); }
  return h;
}
static void wDrawTile(int x, int y) {
  uint16_t *tb = scratch; const WProg &P = *WG2->wp; tileBg(tb, WT, WT, 0, 0, WT, x, y, WST.bg);
  for (int i = 0; i < WST.n; i++) { const WdSpr &s = WST.pool[WST.order[i]]; for (int t = 0; t < s.tn; t++) if (s.tx[t] == x && s.ty[t] == y) tileSnake(tb, WT, WT, 0, 0, WT, 0, 0, s.dir); }
  for (int i = 0; i < WST.n; i++) { const WdSpr &s = WST.pool[WST.order[i]]; if (s.x == x && s.y == y) wDrawKind(tb, s.kind, s.dir, P); }
  lcd->drawBitmap(x * WT, BAR + y * WT, WT, WT, (const uint8_t *)tb);
}
static void wDrawBoard(bool all) { for (int x = 0; x < WW; x++) for (int y = 0; y < WHT; y++) { uint32_t s = wTileSig(x, y); if (all || s != drawnSig[x][y]) { wDrawTile(x, y); drawnSig[x][y] = s; } } }
// ---------- the bar: ⌂, the name, ✏️ צייר, the score, hearts, and a green dot while the platform is connected
static const int DRX = 600, DRW = 74;
static int wwLastScore = -1, wwLastLives = -1; static bool wwLastLive = false;
static void wBarW(bool all) {
  if (all) { fillRect(0, 0, W, BAR, NAVY); drawHomeBtn(NAVY);
    if (WG2->title.d) { float sc = std::min(1.0f, std::min(260.0f / WG2->title.w, 34.0f / WG2->title.h)); drawBits(70, 3, WG2->title.w, WG2->title.h, WG2->title.d, sc, INK, NAVY, 260, 34); }
    { int bw = DRW, bh = 32; for (int i = 0; i < bw * bh; i++) buf[i] = NAVY; bRound(buf, bw, bh, 0, 0, bw, bh, 8, C(0x6a4cff)); lcd->drawBitmap(DRX, 4, bw, bh, (const uint8_t *)buf); drawH(H_DRAW, DRX + DRW / 2, 10, INK, C(0x6a4cff)); }
    wwLastScore = wwLastLives = -1; wwLastLive = !live(); }
  char s[12]; if (WST.score != wwLastScore) { snprintf(s, sizeof s, "%d", WST.score); drawText(500, 8, s, 4, YEL, NAVY, 90); wwLastScore = WST.score; }
  if (WST.lives != wwLastLives) { static const uint8_t HEART[7] = {0b01010, 0b11111, 0b11111, 0b11111, 0b01110, 0b00100, 0}; int sc = 3, hw = 5 * 6 * sc, hh = 7 * sc; for (int i = 0; i < hw * hh; i++) buf[i] = NAVY;
    for (int k = 0; k < 5; k++) for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (HEART[ry] & (1 << (4 - rx))) for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) buf[(ry * sc + py) * hw + k * 6 * sc + rx * sc + px] = k < WST.lives ? RED : C(0x3a3478);
    lcd->drawBitmap(W - hw - 30, 9, hw, hh, (const uint8_t *)buf); wwLastLives = WST.lives; }
  if (live() != wwLastLive) { wwLastLive = live(); int d = 14; for (int i = 0; i < d * d; i++) buf[i] = NAVY; bCirc(buf, d, d, 7, 7, 5.5f, wwLastLive ? GRN : C(0x3a3478)); lcd->drawBitmap(W - 20, 13, d, d, (const uint8_t *)buf); }
}
// a message: its pieces (pictures of Hebrew, and numbers) from right to left, at the top of the board
static void wToastShow(const WdVal &v, const HImg *fixed) {
  int x = W / 2 + 200, y = BAR + 6, w = 400, h = 34; fillRect(W / 2 - 200, y, w, h, INK);
  if (fixed) drawH(*fixed, W / 2, y + 4, NAVY, INK);
  else for (int i = 0; i < v.ns; i++) {
    if (v.sk[i] == 0) { int k = v.sv[i]; if (k >= 0 && k < WG2->nmsg && WG2->msg[k].d) { const Bits &m = WG2->msg[k]; float sc = std::min(1.0f, 28.0f / m.h); int mw = m.w * sc; x -= mw; drawBits(x, y + 3, m.w, m.h, m.d, sc, NAVY, INK, 0, 28); x -= 8; } }
    else { char s[12]; snprintf(s, sizeof s, "%d", (int)v.sv[i]); int tw = textW(s, 3); x -= tw; drawText(x, y + 7, s, 3, NAVY, INK); x -= 8; } }
  wwToast = true; wwToastUntil = millis() + 1700;
}
static void wToastClear() { if (!wwToast) return; wwToast = false; for (int x = 0; x < WW; x++) { drawnSig[x][0] = 0; } wDrawBoard(false); }
static void wPanelW(const HImg &a) { int x = 200, y = BAR + 110, w = 400, h = 220; fillRect(x, y, w, h, PANEL); drawH(a, W / 2, y + 22, YEL, PANEL); char s[12]; snprintf(s, sizeof s, "%d", WST.score); drawText(x, y + 92, s, 6, INK, PANEL, w); drawH(H_AGAIN, W / 2, y + h - 52, MUTED, PANEL); }
static void worldOpen(Game *g, uint32_t seed) {
  WG2 = g; WP = g->wp; wwSeed = seed; wdNewWorld(WST, seed); wwInN = 0; wwEndShown = false; wwToast = false; WST.started = false; wPlayReset();
  { WdEv ev = wdStep(WST, -1); (void)ev; }   // the start blocks run at once (the world appears), the first step too, as the platform's ▶
  wBarW(true); wDrawBoard(true); wwLast = millis();
}
static void worldSwipe(int d) { if (wwInN < 2) wwIn[wwInN++] = d; }
static void worldTap(int x, int y) {
  uint32_t now = millis();
  if (WST.over || WST.won) { if (now - wwEndAt > 600) { wwSeed += 7919; worldOpen(WG2, wwSeed); } return; }
  if (y < BAR) return; int tx = x / WT, ty = (y - BAR) / WT; if (tx < 0 || tx >= WW || ty < 0 || ty >= WHT) return; if (wwInN < 2) wwIn[wwInN++] = 100 + ty * WW + tx;
}
static bool drawBtnHit(int x, int y) { return y < BAR && x >= DRX && x < DRX + DRW; }
static void worldTick() {
  uint32_t now = millis(); if (!WG2 || !WG2->wp) return;
  if (wwToast && now > wwToastUntil) wToastClear();
  if (!(WST.over || WST.won)) {
    uint32_t every = 1000 / std::max(1, WST.speed);
    if (now - wwLast >= every) { wwLast = now; int in = -1; if (wwInN) { in = wwIn[0]; for (int k = 1; k < wwInN; k++) wwIn[k - 1] = wwIn[k]; wwInN--; }
      int px = -1, py = -1, ex = -1, ey = -1; for (int i = 0; i < WST.n; i++) { const WdSpr &s = WST.pool[WST.order[i]]; if (s.kind == WK_PLAYER && px < 0) { px = s.x; py = s.y; } if (s.kind == WK_ENEMY && ex < 0) { ex = s.x; ey = s.y; } }
      WdEv ev = wdStep(WST, in); wPlayAdd(ev, px, py, ex, ey); waitVsync(); wDrawBoard(false); wBarW(false);
      if (live() && (now - wplAt > 400 || WST.over || WST.won)) { wplAt = now; wPlaySend(); }
      if (WST.msgNew) { WST.msgNew = false; wToastShow(WST.msg, nullptr); }
      if ((WST.over || WST.won) && !wwEndShown) { wwEndShown = true; wwEndAt = now; wPanelW(WST.won ? H_WON : H_OVER); } }
  }
  static uint32_t lastBar = 0; if (now - lastBar > 500) { lastBar = now; wBarW(false); }
}
// the platform sent a new version of the world that is on the screen: start it again, and say so
static void worldReplaced(Game *g) { worldOpen(g, g->seed); WdVal v; memset(&v, 0, sizeof v); wToastShow(v, &H_LIVEUPD); }

/* ---------- drawing mode: the screen is the drawing board */
static const int GX = 280, GY = 64, GC = 32;            // the 12 x 12 grid, cells of 32 px
static const int PX0 = 24, PY0 = 64, PS = 50, PG = 6;   // 16 colors, 4 x 4
static uint32_t DPAL[16] = {0x1d1b3a, 0xffffff, 0xff4d5e, 0xff8a3d, 0xffd84d, 0x2bd17e, 0x12b5cb, 0x3f8cff, 0x6a4cff, 0xd6336c, 0x8b5a2b, 0x8d93a6, 0x5fe0a0, 0xffb3c7, 0xb4245b, 0xFFFFFFFF};   // the last = nothing
static int dKind = 0, dCol = 2, dTool = 0; static uint16_t dGrid[144], dUndo[144]; static bool dDown = false; static int dLastCell = -1;
static const HImg *DKN[5] = {&H_KP, &H_KF, &H_KW, &H_KE, &H_KC};
static uint16_t dColor(int i) { return DPAL[i] == 0xFFFFFFFF ? 0xF81F : C(DPAL[i]); }
static void dStart(int kind) {   // the drawing the kid starts from: the one they made, or the world's own look
  dKind = kind; WProg &P = *WG2->wp;
  if (P.hasArt[kind]) memcpy(dGrid, P.art[kind], sizeof dGrid);
  else { uint16_t *tb = scratch; for (int i = 0; i < WT * WT; i++) tb[i] = 0xF81F; bool had = P.hasArt[kind]; P.hasArt[kind] = false;
    if (kind == WK_PLAYER) tileSnake(tb, WT, WT, 0, 0, WT, 0, 1, WD_RIGHT); else if (kind == WK_FOOD) tileFood(tb, WT, WT, 0, 0, WT, 0); else if (kind == WK_WALL) tileObs(tb, WT, WT, 0, 0, WT, WST.bg); else wDrawKind(tb, kind, WD_RIGHT, P);
    P.hasArt[kind] = had; for (int i = 0; i < 144; i++) dGrid[i] = tb[(2 + (i / 12) * 3 + 1) * WT + 2 + (i % 12) * 3 + 1]; }
  memcpy(dUndo, dGrid, sizeof dGrid);
}
static void dCell(int i) { int x = GX + (i % 12) * GC, y = GY + (i / 12) * GC; uint16_t c = dGrid[i]; uint16_t bg = ((i % 12 + i / 12) & 1) ? C(0x2a2560) : C(0x231f52);
  for (int k = 0; k < GC * GC; k++) buf[k] = c == 0xF81F ? bg : c; for (int k = 0; k < GC; k++) { buf[k] = C(0x15132b); buf[k * GC] = C(0x15132b); } lcd->drawBitmap(x, y, GC, GC, (const uint8_t *)buf); }
static void dTools() {
  for (int i = 0; i < 16; i++) { int x = PX0 + (i % 4) * (PS + PG), y = PY0 + (i / 4) * (PS + PG); fillRect(x - 3, y - 3, PS + 6, PS + 6, i == dCol ? INK : C(0x15132b));
    if (DPAL[i] == 0xFFFFFFFF) { for (int k = 0; k < PS * PS; k++) buf[k] = ((k % PS / 10 + k / PS / 10) & 1) ? C(0x777777) : C(0xbbbbbb); lcd->drawBitmap(x, y, PS, PS, (const uint8_t *)buf); } else fillRect(x, y, PS, PS, C(DPAL[i])); }
  const HImg *T[4] = {&H_PEN, &H_FILL, &H_ERASE, &H_UNDO};
  for (int i = 0; i < 4; i++) { int x = PX0 + (i % 2) * 112, y = 300 + (i / 2) * 56; fillRect(x, y, 104, 48, i == dTool && i < 3 ? C(0x6a4cff) : C(0x2a2560)); drawH(*T[i], x + 52, y + 12, INK, i == dTool && i < 3 ? C(0x6a4cff) : C(0x2a2560)); }
  fillRect(PX0, 418, 216, 54, GRN); drawH(H_DONE, PX0 + 108, 430, INK, GRN);
  for (int k = 0; k < 5; k++) { int x = 690, y = 64 + k * 80; fillRect(x, y, 100, 72, k == dKind ? YEL : C(0x2a2560)); fillRect(x + 3, y + 3, 94, 66, C(0x1f1b45));
    uint16_t *tb = scratch; tileBg(tb, WT, WT, 0, 0, WT, 0, 0, WST.bg); wDrawKind(tb, k, WD_RIGHT, *WG2->wp); lcd->drawBitmap(x + 30, y + 6, WT, WT, (const uint8_t *)tb); drawH(*DKN[k], x + 50, y + 48, INK, C(0x1f1b45)); }
}
static void drawOpen(int kind) {
  screen = SC_DRAW; dTool = 0; dStart(kind); fillRect(0, 0, W, H, C(0x15132b)); fillRect(0, 0, W, BAR, NAVY); drawHomeBtn(NAVY); drawH(H_DRAWING, 140, 8, INK, NAVY); drawH(*DKN[kind], 220, 8, YEL, NAVY);
  for (int i = 0; i < 144; i++) dCell(i); dTools();
}
// one cell changed: the platform hears of it at once
static void dSend(int i) { Serial.printf("{\"t\":\"art\",\"id\":\"%s\",\"kind\":\"%s\",\"i\":%d,\"c\":%u}\n", WG2->id, WKIND[dKind], i, (unsigned)dGrid[i]); }
static void dApply() { WProg &P = *WG2->wp; memcpy(P.art[dKind], dGrid, sizeof dGrid); P.hasArt[dKind] = true; }
static void dPaint(int i) { uint16_t c = dTool == 2 ? 0xF81F : dColor(dCol); if (dGrid[i] == c) return; dGrid[i] = c; dCell(i); dApply(); dSend(i); }
static void dFill(int i) { uint16_t from = dGrid[i], to = dColor(dCol); if (from == to) return; int st[144], n = 0; st[n++] = i;
  while (n) { int j = st[--n]; if (dGrid[j] != from) continue; dGrid[j] = to; dCell(j); dSend(j); int x = j % 12, y = j / 12; if (x > 0) st[n++] = j - 1; if (x < 11) st[n++] = j + 1; if (y > 0) st[n++] = j - 12; if (y < 11) st[n++] = j + 12; }
  dApply(); }
static int dCellAt(int x, int y) { if (x < GX || x >= GX + 12 * GC || y < GY || y >= GY + 12 * GC) return -1; return ((y - GY) / GC) * 12 + (x - GX) / GC; }
// the drawing stays with the world on the card: /games/<id>.art (5 drawings, 288 bytes each, and which ones exist)
static void dSave() { File f = SD_MMC.open("/games/" + String(WG2->id) + ".art", FILE_WRITE); if (!f) return; const WProg &P = *WG2->wp;
  for (int k = 0; k < 5; k++) { uint8_t on = P.hasArt[k]; f.write(&on, 1); f.write((const uint8_t *)P.art[k], 288); } f.close(); }
static void dLoad(Game &g) { if (!g.wp) return; File f = SD_MMC.open("/games/" + String(g.id) + ".art"); if (!f) return;
  for (int k = 0; k < 5; k++) { uint8_t on = 0; if (f.read(&on, 1) != 1) break; uint16_t a[144]; if (f.read((uint8_t *)a, 288) != 288) break; if (on) { memcpy(g.wp->art[k], a, 288); g.wp->hasArt[k] = true; } } f.close(); }
static void drawPress(int x, int y) {
  if (homeHit(x, y)) { dSave(); screen = SC_PLAY; worldOpen(WG2, wwSeed); return; }
  int c = dCellAt(x, y); if (c >= 0) { memcpy(dUndo, dGrid, sizeof dGrid); if (dTool == 1) dFill(c); else { dDown = true; dLastCell = c; dPaint(c); } return; }
  for (int i = 0; i < 16; i++) { int px = PX0 + (i % 4) * (PS + PG), py = PY0 + (i / 4) * (PS + PG); if (x >= px && x < px + PS && y >= py && y < py + PS) { dCol = i; if (dTool == 2) dTool = 0; dTools(); return; } }
  for (int i = 0; i < 4; i++) { int px = PX0 + (i % 2) * 112, py = 300 + (i / 2) * 56; if (x >= px && x < px + 104 && y >= py && y < py + 48) {
      if (i == 3) { for (int k = 0; k < 144; k++) if (dGrid[k] != dUndo[k]) { dGrid[k] = dUndo[k]; dCell(k); dSend(k); } dApply(); } else dTool = i; dTools(); return; } }
  if (x >= PX0 && x < PX0 + 216 && y >= 418) { dSave(); screen = SC_PLAY; worldOpen(WG2, wwSeed); return; }
  for (int k = 0; k < 5; k++) { int py = 64 + k * 80; if (x >= 690 && y >= py && y < py + 72) { dSave(); drawOpen(k); return; } }
}
static void drawMove(int x, int y) { if (!dDown || dTool == 1) return; int c = dCellAt(x, y); if (c >= 0 && c != dLastCell) { dLastCell = c; dPaint(c); } }
static void drawRelease() { dDown = false; dLastCell = -1; }
