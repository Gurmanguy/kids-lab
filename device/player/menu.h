// Kids Lab player · games on the SD card, the "המשחקים שלי" menu and the receive screens.
#pragma once
#include "view_snake.h"
#include "view_whack.h"
#include "view_fly.h"
#include "view_world.h"

// ---------- storage: /games/<id>.json, /games/order.txt (newest first)
static const int MAXG = 50;
static Game *items = nullptr; static int nItems = 0; static bool sdOk = false;
static char *fileBuf = nullptr; static const int FILEMAX = 49152;   // a 2.0 world (blocks, drawings, texts as pictures) can be bigger than a 1.0 game
static String order[MAXG + 4]; static int nOrder = 0;
static String tagId = ""; static bool tagUpdated = false;   // the last game received: its card shows "חדש" or "עודכן"
static String path(const String &id) { return "/games/" + id + ".json"; }
static void loadOrder() {
  nOrder = 0; File f = SD_MMC.open("/games/order.txt"); if (!f) return;
  while (f.available() && nOrder < MAXG) { String l = f.readStringUntil('\n'); l.trim(); if (l.length()) order[nOrder++] = l; } f.close();
}
static void saveOrder() { File f = SD_MMC.open("/games/order.txt", FILE_WRITE); if (!f) return; for (int i = 0; i < nOrder; i++) { f.print(order[i]); f.print('\n'); } f.close(); }
static int orderIdx(const String &id) { for (int i = 0; i < nOrder; i++) if (order[i] == id) return i; return -1; }
static void toFront(const String &id) { int i = orderIdx(id); if (i < 0) { if (nOrder < MAXG) nOrder++; i = nOrder - 1; } for (int k = i; k > 0; k--) order[k] = order[k - 1]; order[0] = id; }
static bool writeFile(const String &id, const uint8_t *d, size_t n) { File f = SD_MMC.open(path(id), FILE_WRITE); if (!f) return false; size_t w = f.write(d, n); f.close(); return w == n; }
static int readFile(const String &id) { File f = SD_MMC.open(path(id)); if (!f) return -1; int n = f.size(); if (n > FILEMAX) { f.close(); return -1; } n = f.read((uint8_t *)fileBuf, n); f.close(); return n; }
static void loadItems() {
  for (int i = 0; i < nItems; i++) freeGame(items[i]); nItems = 0;
  for (int i = 0; i < nOrder && nItems < MAXG; i++) { int n = readFile(order[i]); if (n <= 0) continue; if (!*parseGame(fileBuf, n, items[nItems])) { if (items[nItems].tpl == T_WORLD) dLoad(items[nItems]); nItems++; } }
}
static void storeInit() {
  sdOk = SD_MMC.setPins(12, 11, 13) && SD_MMC.begin("/sdcard", true);
  if (!sdOk) return;
  if (!SD_MMC.exists("/games")) SD_MMC.mkdir("/games");
  loadOrder();
  loadItems();
}
static void deleteGame(const String &id) {
  int k = orderIdx(id); if (k < 0) return; SD_MMC.remove(path(id)); for (int j = k; j < nOrder - 1; j++) order[j] = order[j + 1]; nOrder--; saveOrder(); loadItems();
  if (tagId == id) tagId = "";
}
static Game *findItem(const char *id) { for (int i = 0; i < nItems; i++) if (!strcmp(items[i].id, id)) return &items[i]; return nullptr; }

// ---------- menu
static const int CARDW = 230, CARDH = 330, GAP = 22, CARDY = 92;
static int mFirst = 0; static String mHigh = ""; static uint32_t mAutoAt = 0, mPulseAt = 0, mHighUntil = 0; static bool mPulse = false;
static int cardX(int slot) { return W - 33 - CARDW - slot * (CARDW + GAP); }
static void miniSnake(const Game &g) {
  const int bw = 200, bh = 110, t = 10;
  for (int y = 0; y < 11; y++) for (int x = 0; x < 20; x++) {
    tileBg(scratch, bw, bh, x * t, y * t, t, x, y, g.arena);
    bool ob = false; for (int k = 0; k < g.nobs; k++) if (g.obs[k][0] == x && g.obs[k][1] == y) ob = true;
    if (ob) tileObs(scratch, bw, bh, x * t, y * t, t, g.arena);
    if (y == 5 && x >= 3 && x <= 5) tileSnake(scratch, bw, bh, x * t, y * t, t, g.color, x == 5, RIGHT);
    if (y == 5 && x == 11) tileFood(scratch, bw, bh, x * t, y * t, t, g.food);
  }
}
static void miniWhack(const Game &g) {   // the board at 1/4 size, from the platform's art
  const int bw = 200, bh = 110; const ArtBg &A = ART_WBG[g.warena & 3];
  for (int y = 0; y < bh; y++) for (int x = 0; x < bw; x++) scratch[y * bw + x] = A.pal[A.px[std::min(219, y * 2) * 400 + x * 2]];
  for (int i = 0; i < WHOLES; i++) { float cx = ((i % WCOLS) * CW + 100) / 4.0f, cy = ((i / WCOLS) * (440.0f / 3) + HOLEY) / 4.0f;
    wImg(scratch, bw, bh, ART_WHOLE[g.warena & 3], 12 * 4.8889f, 5 * 4.8889f, cx, cy, .25f, .25f, bh);
    if (i % 5 == 1) wImg(scratch, bw, bh, ART_WFIG[g.wchar], WAX, WAY, cx, cy, .25f, .25f, (int)(cy + 1.5f)); }
}
static void miniFly(const Game &g) {   // the world at 1/4 size, a pipe and the character, from the platform's art
  const int bw = 200, bh = 110; const ArtRle &A = ART_FBG[g.farena & 3];
  for (int y = 0; y < bh; y++) { const uint8_t *r = A.rle + A.row[std::min(219, y * 2)], *e = A.rle + A.row[std::min(219, y * 2) + 1]; int x = 0;
    for (; r < e; r += 2) for (int k = 0; k < r[0]; k++, x++) if (!(x & 1) && x / 2 < bw) scratch[y * bw + x / 2] = A.pal[r[1]]; }
  const ArtImg &BD = ART_FBODY[g.farena & 3], &CP = ART_FCAP[g.farena & 3];
  for (int y = 0; y < 100; y++) { bool cap = (y >= 28 && y < 33) || (y >= 68 && y < 73); if (y >= 33 && y < 68) continue;
    for (int x = 0; x < 21; x++) { const ArtImg &I = cap ? CP : BD; int k = (cap ? 10 : 1) * I.w + x * 4; if (I.a[k] > 128) scratch[y * bw + 120 + x] = I.c[k]; } }
  fImg(scratch, bw, bh, 0, 0, ART_FCHR[(g.fchar % 3) * 2 + 1], 32, 32, 50, 52, .3f, 0);
}
static void miniWorld(Game &g) {   // the world as it starts, at 1/4 size
  static WdState T; const WProg *keep = WP; WP = g.wp; wdNewWorld(T, g.seed); wdStep(T, -1); WP = keep; const int bw = 200, bh = 110, t = 10;
  for (int y = 0; y < 11; y++) for (int x = 0; x < 20; x++) tileBg(scratch, bw, bh, x * t, y * t, t, x, y, T.bg);
  static const uint32_t KC[5] = {0x12b5cb, 0xe0435b, 0x8d93a6, 0x9b59d0, 0xffd84d};
  for (int i = 0; i < T.n; i++) { const WdSpr &s = T.pool[T.order[i]]; bRound(scratch, bw, bh, s.x * t + 1, s.y * t + 1, t - 2, t - 2, 3, C(KC[s.kind])); }
}
static void drawCard(int slot, const Game &g, bool high) {
  int x = cardX(slot), y = CARDY; uint16_t bg = PANEL2;
  fillRect(x, y, CARDW, CARDH, high ? YEL : C(0x3a3478)); fillRect(x + 5, y + 5, CARDW - 10, CARDH - 10, bg);
  if (g.snake) miniSnake(g); else if (g.tpl == T_FLY) miniFly(g); else if (g.tpl == T_WORLD) miniWorld((Game &)g); else miniWhack(g);
  lcd->drawBitmap(x + 15, y + 15, 200, 110, (const uint8_t *)scratch);
  if (g.title.d) { float sc = std::min(1.0f, std::min(200.0f / g.title.w, 44.0f / g.title.h)); drawBits(x + 15, y + 140, g.title.w, g.title.h, g.title.d, sc, INK, bg, 200, 48); }
  drawH(g.snake ? H_SNAKE : g.tpl == T_FLY ? H_FLY : g.tpl == T_WORLD ? H_WORLD : H_WHACK, x + CARDW / 2, y + 200, MUTED, bg);
  { int bw = 120, bh = 56; for (int i = 0; i < bw * bh; i++) buf[i] = bg; bRound(buf, bw, bh, 0, 0, bw, bh, 26, g.snake ? C(0x157a55) : g.tpl == T_FLY ? C(0x1f8fd6) : g.tpl == T_WORLD ? C(0x6a4cff) : C(0x8b5a2b));
    for (int yy = 0; yy < bh; yy++) for (int xx = 0; xx < bw; xx++) { float px = xx + .5f - 62, py = yy + .5f - 28; if (px > -9 && px < 12 && fabsf(py) < (12 - px) * 0.62f) buf[yy * bw + xx] = INK; }
    lcd->drawBitmap(x + (CARDW - bw) / 2, y + 250, bw, bh, (const uint8_t *)buf); }
  if (tagId.length() && tagId == g.id) { const HImg &t = tagUpdated ? H_UPDATED : H_NEW; int tw = t.w + 20, th = t.h + 6; for (int i = 0; i < tw * th; i++) buf[i] = bg;
    bRound(buf, tw, th, 0, 0, tw, th, th / 2, YEL); blitBits(buf, tw, th, 10, 3, t.w, t.h, t.d, 1, C(0x1f1b45)); lcd->drawBitmap(x + CARDW - tw - 10, y + 10 + 0, tw, th, (const uint8_t *)buf); }
}
static const int MGX = 24, MGY = 18, MGW = 140, MGH = 42;
static void drawManageBtn() {   // top-left of the menu: opens the list of all games (with delete)
  uint16_t bg0 = C(0x15123a); for (int i = 0; i < MGW * MGH; i++) buf[i] = bg0; bRound(buf, MGW, MGH, 0, 0, MGW, MGH, 12, PANEL2);
  for (int k = 0; k < 3; k++) { bRect(buf, MGW, MGH, 16, 12 + k * 8, 4, 4, MUTED); bRect(buf, MGW, MGH, 24, 13 + k * 8, 18, 2, MUTED); }
  blitBits(buf, MGW, MGH, 52, (MGH - H_MANAGE.h) / 2, H_MANAGE.w, H_MANAGE.h, H_MANAGE.d, 1, INK);
  lcd->drawBitmap(MGX, MGY, MGW, MGH, (const uint8_t *)buf);
}
static void drawMenu() {
  fillRect(0, 0, W, H, C(0x15123a));
  drawH(H_MENU, W / 2, 26, INK, C(0x15123a));
  drawText(24, 452, FW_VERSION, 2, C(0x6a6698), C(0x15123a));   // the version, to compare with the flashing page
  if (!sdOk) { drawH(H_NOSD, W / 2, 170, RED, C(0x15123a)); drawH(H_NOSD2, W / 2, 240, MUTED, C(0x15123a)); return; }
  for (int s = 0; s < 3; s++) { int i = mFirst + s; if (i >= nItems) break; drawCard(s, items[i], mHigh.length() && mHigh == items[i].id); }
  // more cards on either side: small chevrons
  auto chev = [&](int cx, bool left) { int w = 24, h = 40; for (int i = 0; i < w * h; i++) buf[i] = C(0x15123a);
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float px = left ? x : w - x, d = fabsf(y - 20) * 0.6f; if (fabsf(px - 8 - d) < 3) buf[y * w + x] = MUTED; }
    lcd->drawBitmap(cx, CARDY + CARDH / 2 - 20, w, h, (const uint8_t *)buf); };
  if (mFirst + 3 < nItems) chev(4, true); if (mFirst > 0) chev(W - 28, false);
  if (!nItems) { drawH(H_EMPTY, W / 2, 180, INK, C(0x15123a)); drawH(H_EMPTY2, W / 2, 250, MUTED, C(0x15123a)); return; }
  drawManageBtn();
  // how many games, in a pill next to the title: "<n> משחקים" (or "משחק אחד"); the number on the right, as Hebrew reads
  { char s[8]; snprintf(s, sizeof s, "%d", nItems); const HImg &wd = nItems == 1 ? H_GAME1 : H_GAMES; bool num = nItems != 1;
    int nw = num ? textW(s, 3) : 0, pw = wd.w + (num ? nw + 12 : 0) + 34, ph = 38, bg0 = C(0x15123a);
    for (int i = 0; i < pw * ph; i++) buf[i] = bg0; bRound(buf, pw, ph, 0, 0, pw, ph, ph / 2, PANEL2);
    blitBits(buf, pw, ph, 17, (ph - wd.h) / 2, wd.w, wd.h, wd.d, 1, MUTED);
    if (num) blitText(buf, pw, ph, 17 + wd.w + 12, (ph - 21) / 2, s, 3, YEL);
    lcd->drawBitmap(W - pw - 28, 20, pw, ph, (const uint8_t *)buf); }
}
static void openMenu(const char *highlightId) {
  screen = SC_MENU; mHigh = highlightId ? highlightId : ""; mAutoAt = 0; mHighUntil = highlightId ? millis() + 3000 : 0;   // the menu never opens a game by itself
  if (highlightId) { for (int i = 0; i < nItems; i++) if (!strcmp(items[i].id, highlightId)) { mFirst = std::max(0, std::min(i, nItems - 3)); break; } }
  mFirst = std::max(0, std::min(mFirst, std::max(0, nItems - 3)));
  drawMenu();
}
static Game *current = nullptr;
static void openGame(const char *id) {
  Game *g = findItem(id); if (!g) { openMenu(nullptr); return; }
  current = g; screen = SC_PLAY; mHigh = "";
  if (g->snake) snakeOpen(g, g->seed); else if (g->tpl == T_FLY) flyOpen(g, g->seed); else if (g->tpl == T_WORLD) worldOpen(g, g->seed); else whackOpen(g, g->seed);
}
// ---------- delete: a long press on a card asks first
static int mConfirm = -1;   // the item being asked about, -1 = no question on the screen
static const int DLX = 170, DLY = 110, DLW = 460, DLH = 260;
static void backFromConfirm();
static void drawConfirm() {
  const Game &g = items[mConfirm];
  fillRect(DLX - 4, DLY - 4, DLW + 8, DLH + 8, C(0x3a3478)); fillRect(DLX, DLY, DLW, DLH, PANEL);
  drawH(H_DELQ, W / 2, DLY + 26, INK, PANEL);
  if (g.title.d) { float sc = std::min(1.0f, std::min(400.0f / g.title.w, 44.0f / g.title.h)); drawBits(DLX + 30, DLY + 86, g.title.w, g.title.h, g.title.d, sc, YEL, PANEL, 400, 48); }
  auto btn = [&](int x, uint16_t bg, const HImg &t) { int w = 180, h = 64; for (int i = 0; i < w * h; i++) buf[i] = PANEL; bRound(buf, w, h, 0, 0, w, h, 16, bg);
    blitBits(buf, w, h, (w - t.w) / 2, (h - t.h) / 2, t.w, t.h, t.d, 1, INK); lcd->drawBitmap(x, DLY + DLH - 90, w, h, (const uint8_t *)buf); };
  btn(DLX + 30, C(0x4a4470), H_CANCEL); btn(DLX + DLW - 210, C(0xd64545), H_DEL);   // Hebrew: the action on the right
}
static void menuAskDelete(int item) { if (item < 0 || item >= nItems) return; mConfirm = item; mAutoAt = 0; mHigh = ""; drawConfirm(); }
static void confirmTap(int x, int y) {
  int by = DLY + DLH - 90; bool inRow = y >= by && y < by + 64;
  if (inRow && x >= DLX + DLW - 210 && x < DLX + DLW - 30) { String id = items[mConfirm].id; mConfirm = -1; deleteGame(id); mFirst = std::max(0, std::min(mFirst, std::max(0, nItems - 3))); backFromConfirm(); return; }
  if ((inRow && x >= DLX + 30 && x < DLX + 210) || x < DLX || x > DLX + DLW || y < DLY || y > DLY + DLH) { mConfirm = -1; backFromConfirm(); }
}
static int cardAt(int x, int y) { if (y < CARDY || y > CARDY + CARDH) return -1; for (int s = 0; s < 3; s++) { int cx = cardX(s); if (x >= cx && x < cx + CARDW && mFirst + s < nItems) return mFirst + s; } return -1; }
// ---------- the list of all games: name, project, a red trash button (asks first)
static int lFirst = 0; static const int LROW = 66, LTOP = 60, LROWS = 6;
static void drawList() {
  uint16_t bg0 = C(0x15123a); fillRect(0, 0, W, H, bg0); drawHomeBtn(bg0); drawH(H_LIST, W / 2, 12, INK, bg0);
  if (!nItems) { drawH(H_EMPTY, W / 2, 200, MUTED, bg0); return; }
  for (int r = 0; r < LROWS; r++) { int i = lFirst + r; if (i >= nItems) break; const Game &g = items[i]; int y = LTOP + r * LROW;
    fillRect(24, y, W - 48, LROW - 8, PANEL2);
    if (g.title.d) { float sc = std::min(1.0f, std::min(460.0f / g.title.w, 40.0f / g.title.h)); int tw = (int)(g.title.w * sc); drawBits(W - 44 - tw, y + 8, g.title.w, g.title.h, g.title.d, sc, INK, PANEL2, 0, 42); }
    drawH(g.snake ? H_SNAKE : g.tpl == T_FLY ? H_FLY : g.tpl == T_WORLD ? H_WORLD : H_WHACK, 230, y + 16, MUTED, PANEL2, 90);
    { int w = 70, h = 46; for (int k = 0; k < w * h; k++) buf[k] = PANEL2; bRound(buf, w, h, 0, 0, w, h, 12, C(0xd64545));   // trash can
      bRect(buf, w, h, 24, 10, 22, 4, INK); bRect(buf, w, h, 31, 6, 8, 4, INK); bRect(buf, w, h, 26, 16, 18, 22, INK); for (int k = 0; k < 3; k++) bRect(buf, w, h, 29 + k * 5, 19, 2, 16, C(0xd64545));
      lcd->drawBitmap(40, y + 6, w, h, (const uint8_t *)buf); } }
  if (lFirst > 0 || lFirst + LROWS < nItems) { char s[16]; snprintf(s, sizeof s, "%d-%d / %d", lFirst + 1, std::min(nItems, lFirst + LROWS), nItems); drawText(W / 2 - 80, 456, s, 2, MUTED, bg0, 160); }
}
static void openList() { screen = SC_LIST; mConfirm = -1; mAutoAt = 0; mHigh = ""; lFirst = std::max(0, std::min(lFirst, std::max(0, nItems - LROWS))); drawList(); }
static void listScroll(int d) { int nf = std::max(0, std::min(lFirst + d * 3, std::max(0, nItems - LROWS))); if (nf != lFirst) { lFirst = nf; drawList(); } }
static void listTap(int x, int y) {
  if (homeHit(x, y)) { openMenu(nullptr); return; }
  int r = (y - LTOP) / LROW; if (y < LTOP || r >= LROWS) return; int i = lFirst + r; if (i >= nItems) return;
  if (x >= 30 && x < 120) { mConfirm = i; drawConfirm(); }   // the trash button (a generous target)
}
static void backFromConfirm() { if (screen == SC_LIST) { lFirst = std::max(0, std::min(lFirst, std::max(0, nItems - LROWS))); drawList(); } else drawMenu(); }
static void menuScroll(int d) { int nf = std::max(0, std::min(mFirst + d, std::max(0, nItems - 3))); if (nf != mFirst) { mFirst = nf; mAutoAt = 0; drawMenu(); } }
static void menuTap(int x, int y) {
  if (x >= MGX && x < MGX + MGW && y >= MGY - 8 && y < MGY + MGH + 8) { openList(); return; }
  if (y < CARDY || y > CARDY + CARDH) return;
  for (int s = 0; s < 3; s++) { int cx = cardX(s); if (x >= cx && x < cx + CARDW && mFirst + s < nItems) { openGame(items[mFirst + s].id); return; } }
}
static void menuTick() {
  uint32_t now = millis();
  if (mHigh.length() && now - mPulseAt > 300) { mPulseAt = now; mPulse = !mPulse;
    for (int s = 0; s < 3; s++) { int i = mFirst + s; if (i < nItems && mHigh == items[i].id) { int x = cardX(s); uint16_t c = mPulse ? YEL : C(0xfff4c4);
      fillRect(x, CARDY, CARDW, 5, c); fillRect(x, CARDY + CARDH - 5, CARDW, 5, c); fillRect(x, CARDY, 5, CARDH, c); fillRect(x + CARDW - 5, CARDY, 5, CARDH, c); } } }
  if (mHigh.length() && now > mHighUntil) { mHigh = ""; drawMenu(); }   // the new card glows for 3 s, then the menu rests
}

// ---------- receive screens
static int recvShown = 0; static uint32_t gotAt = 0, failAt = 0, recvStart = 0; static String gotId = ""; static float recvReal = 0; static bool gotPending = false, gotPendUpd = false, recvChecking = false;
static void drawBiti(int cx, int cy) {
  const int w = 140, h = 140; uint16_t bg = NAVY; for (int i = 0; i < w * h; i++) scratch[i] = bg;
  bLine(scratch, w, h, 70, 10, 70, 28, 4, C(0xc9ccd6)); bCirc(scratch, w, h, 70, 10, 7, C(0xff5fa2));
  bRound(scratch, w, h, 16, 30, 108, 90, 34, C(0x6a4cff)); bRound(scratch, w, h, 34, 52, 72, 42, 21, C(0x1f1b45));
  bCirc(scratch, w, h, 54, 73, 9, C(0x9fe8f2)); bCirc(scratch, w, h, 86, 73, 9, C(0x9fe8f2));
  for (int y = 100; y < 112; y++) for (int x = 52; x < 88; x++) { float dx = (x - 70) / 18.0f, yy = 102 + 7 * (1 - dx * dx); if (fabsf(y - yy) < 2) scratch[y * w + x] = INK; }
  lcd->drawBitmap(cx - w / 2, cy - h / 2, w, h, (const uint8_t *)scratch);
}
static void enterGot(const char *id, bool updated);
static void enterRecv() { recvShown = 0;
  screen = SC_RECV; fillRect(0, 0, W, H, NAVY); drawBiti(W / 2, 150);
  drawH(H_RECV, W / 2, 250, INK, NAVY);
  fillRect(190, 330, 420, 34, C(0x3a3478)); fillRect(195, 335, 410, 24, C(0x15123a));
  recvStart = millis(); recvReal = 0; gotPending = false; recvChecking = false;
}
static void recvProgress(float p) { recvReal = p; }
static void recvTick() {   // the data is fast; the bar takes its time so the kid sees the game travel (the platform shows the same)
  uint32_t t = millis() - recvStart; float vis = std::min(recvReal, t / 1800.0f); int w = (int)(410 * std::min(1.0f, vis));
  if (w > recvShown) { fillRect(195 + recvShown, 335, w - recvShown, 24, GRN); recvShown = w; }
  if (gotPending && t >= 1860 && !recvChecking) { recvChecking = true; fillRect(0, 240, W, 70, NAVY); drawH(H_CHECK, W / 2, 250, INK, NAVY); }
  if (gotPending && t >= 2360) { gotPending = false; enterGot(gotId.c_str(), gotPendUpd); }
}
static void enterGot(const char *id, bool updated) {
  screen = SC_GOT; gotAt = millis(); gotId = id; fillRect(0, 0, W, H, NAVY);
  const int w = 150, h = 150; float cx = 75, cy = 75;
  for (int f = 0; f <= 12; f++) {   // the green check draws itself (as on the platform)
    for (int i = 0; i < w * h; i++) scratch[i] = NAVY; float e = easeO(f / 12.0f);
    bCirc(scratch, w, h, cx, cy, 50 + 18 * std::min(1.0f, e * 1.4f), GRN);
    float t = std::min(1.0f, e * 1.3f); float ax = 45, ay = 78, bx = 66, by = 98, ex = 108, ey = 54;
    if (t <= 0.4f) bLine(scratch, w, h, ax, ay, ax + (bx - ax) * t / 0.4f, ay + (by - ay) * t / 0.4f, 12, INK);
    else { bLine(scratch, w, h, ax, ay, bx, by, 12, INK); float u = (t - 0.4f) / 0.6f; bLine(scratch, w, h, bx, by, bx + (ex - bx) * u, by + (ey - by) * u, 12, INK); }
    waitVsync(); lcd->drawBitmap(W / 2 - 75, 70, w, h, (const uint8_t *)scratch); delay(20);
  }
  drawH(updated ? H_UPDATED : H_GOT, W / 2, 250, GRN, NAVY);
  Game *g = findItem(id); if (g && g->title.d) { float sc = std::min(1.0f, 600.0f / g->title.w); drawBits(100, 330, g->title.w, g->title.h, g->title.d, sc, INK, NAVY, 600, 50); }
}
static void enterFail() {
  screen = SC_FAIL; failAt = millis(); fillRect(0, 0, W, H, NAVY);
  const int w = 150, h = 150; for (int i = 0; i < w * h; i++) scratch[i] = NAVY; bCirc(scratch, w, h, 75, 75, 66, RED);
  bLine(scratch, w, h, 50, 50, 100, 100, 13, INK); bLine(scratch, w, h, 100, 50, 50, 100, 13, INK); lcd->drawBitmap(W / 2 - 75, 70, w, h, (const uint8_t *)scratch);
  drawH(H_FAIL, W / 2, 250, INK, NAVY); drawH(H_TRYAGAIN, W / 2, 320, MUTED, NAVY);
}
static void screensTick() {
  uint32_t now = millis();
  if (screen == SC_RECV) recvTick();
  if (screen == SC_GOT && now - gotAt > 1500) { tagId = gotId; openMenu(gotId.c_str()); }
  if (screen == SC_FAIL && now - failAt > 2600) openMenu(nullptr);
}
