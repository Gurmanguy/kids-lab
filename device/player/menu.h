// Kids Lab player · games on the SD card, the "המשחקים שלי" menu and the receive screens.
#pragma once
#include "view_snake.h"
#include "view_whack.h"

// ---------- storage: /games/<id>.json, /games/order.txt (newest first)
static const int MAXG = 50;
static Game *items = nullptr; static int nItems = 0; static bool sdOk = false;
static char *fileBuf = nullptr; static const int FILEMAX = 16384;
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
  for (int i = 0; i < nOrder && nItems < MAXG; i++) { int n = readFile(order[i]); if (n <= 0) continue; if (!*parseGame(fileBuf, n, items[nItems])) nItems++; }
}
static void storeInit() {
  sdOk = SD_MMC.setPins(12, 11, 13) && SD_MMC.begin("/sdcard", true);
  if (!sdOk) return;
  if (!SD_MMC.exists("/games")) SD_MMC.mkdir("/games");
  loadOrder();
  loadItems();
}
static Game *findItem(const char *id) { for (int i = 0; i < nItems; i++) if (!strcmp(items[i].id, id)) return &items[i]; return nullptr; }

// ---------- menu
static const int CARDW = 230, CARDH = 330, GAP = 22, CARDY = 92;
static int mFirst = 0; static String mHigh = ""; static uint32_t mAutoAt = 0, mPulseAt = 0; static bool mPulse = false;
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
static void miniWhack(const Game &g) {
  const int bw = 200, bh = 110; const WArena &A = WAR[g.warena];
  for (int i = 0; i < bw * bh; i++) scratch[i] = C(((i / bw / 9) & 1) ? A.g1 : A.g2);
  for (int r = 0; r < 3; r++) for (int c = 0; c < 4; c++) {
    float cx = 25 + 50 * c, cy = 26 + 34 * r; bool up = (r * 4 + c) % 5 == 1;
    for (int y = 0; y < bh; y++) for (int x = 0; x < bw; x++) if (inEl(x + .5f, y + .5f, cx, cy, 17, 6)) scratch[y * bw + x] = shade(A.hole, .7f);
    if (up) { for (int y = 0; y < bh; y++) for (int x = 0; x < bw; x++) { float px = x + .5f, py = y + .5f; if (py < cy && inEl(px, py, cx, cy - 4, 11, 14)) scratch[y * bw + x] = C(WCH[g.wchar].body); }
      bCirc(scratch, bw, bh, cx - 4, cy - 10, 1.8f, C(0x1a1208)); bCirc(scratch, bw, bh, cx + 4, cy - 10, 1.8f, C(0x1a1208)); bCirc(scratch, bw, bh, cx, cy - 6, 2, C(0xff8fb1)); }
  }
}
static void drawCard(int slot, const Game &g, bool high) {
  int x = cardX(slot), y = CARDY; uint16_t bg = PANEL2;
  fillRect(x, y, CARDW, CARDH, high ? YEL : C(0x3a3478)); fillRect(x + 5, y + 5, CARDW - 10, CARDH - 10, bg);
  if (g.snake) miniSnake(g); else miniWhack(g);
  lcd->drawBitmap(x + 15, y + 15, 200, 110, (const uint8_t *)scratch);
  if (g.title.d) { float sc = std::min(1.0f, std::min(200.0f / g.title.w, 44.0f / g.title.h)); drawBits(x + 15, y + 140, g.title.w, g.title.h, g.title.d, sc, INK, bg, 200, 48); }
  drawH(g.snake ? H_SNAKE : H_WHACK, x + CARDW / 2, y + 200, MUTED, bg);
  { int bw = 120, bh = 56; for (int i = 0; i < bw * bh; i++) buf[i] = bg; bRound(buf, bw, bh, 0, 0, bw, bh, 26, g.snake ? C(0x157a55) : C(0x8b5a2b));
    for (int yy = 0; yy < bh; yy++) for (int xx = 0; xx < bw; xx++) { float px = xx + .5f - 62, py = yy + .5f - 28; if (px > -9 && px < 12 && fabsf(py) < (12 - px) * 0.62f) buf[yy * bw + xx] = INK; }
    lcd->drawBitmap(x + (CARDW - bw) / 2, y + 250, bw, bh, (const uint8_t *)buf); }
  if (tagId.length() && tagId == g.id) { const HImg &t = tagUpdated ? H_UPDATED : H_NEW; int tw = t.w + 20, th = t.h + 6; for (int i = 0; i < tw * th; i++) buf[i] = bg;
    bRound(buf, tw, th, 0, 0, tw, th, th / 2, YEL); blitBits(buf, tw, th, 10, 3, t.w, t.h, t.d, 1, C(0x1f1b45)); lcd->drawBitmap(x + CARDW - tw - 10, y + 10 + 0, tw, th, (const uint8_t *)buf); }
}
static void drawMenu() {
  fillRect(0, 0, W, H, C(0x15123a));
  drawH(H_MENU, W / 2, 26, INK, C(0x15123a));
  if (!sdOk) { drawText(0, 200, "NO SD CARD", 5, RED, C(0x15123a), W); return; }
  for (int s = 0; s < 3; s++) { int i = mFirst + s; if (i >= nItems) break; drawCard(s, items[i], mHigh.length() && mHigh == items[i].id); }
  // more cards on either side: small chevrons
  auto chev = [&](int cx, bool left) { int w = 24, h = 40; for (int i = 0; i < w * h; i++) buf[i] = C(0x15123a);
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float px = left ? x : w - x, d = fabsf(y - 20) * 0.6f; if (fabsf(px - 8 - d) < 3) buf[y * w + x] = MUTED; }
    lcd->drawBitmap(cx, CARDY + CARDH / 2 - 20, w, h, (const uint8_t *)buf); };
  if (mFirst + 3 < nItems) chev(4, true); if (mFirst > 0) chev(W - 28, false);
  if (!nItems) { drawH(H_EMPTY, W / 2, 180, INK, C(0x15123a)); drawH(H_EMPTY2, W / 2, 250, MUTED, C(0x15123a)); return; }
  // how many games, in a pill next to the title: "<n> משחקים" (or "משחק אחד"); the number on the right, as Hebrew reads
  { char s[8]; snprintf(s, sizeof s, "%d", nItems); const HImg &wd = nItems == 1 ? H_GAME1 : H_GAMES; bool num = nItems != 1;
    int nw = num ? textW(s, 3) : 0, pw = wd.w + (num ? nw + 12 : 0) + 34, ph = 38, bg0 = C(0x15123a);
    for (int i = 0; i < pw * ph; i++) buf[i] = bg0; bRound(buf, pw, ph, 0, 0, pw, ph, ph / 2, PANEL2);
    blitBits(buf, pw, ph, 17, (ph - wd.h) / 2, wd.w, wd.h, wd.d, 1, MUTED);
    if (num) blitText(buf, pw, ph, 17 + wd.w + 12, (ph - 21) / 2, s, 3, YEL);
    lcd->drawBitmap(W - pw - 28, 20, pw, ph, (const uint8_t *)buf); }
}
static void openMenu(const char *highlightId) {
  screen = SC_MENU; mHigh = highlightId ? highlightId : ""; mAutoAt = highlightId ? millis() + 2000 : 0;
  if (highlightId) { for (int i = 0; i < nItems; i++) if (!strcmp(items[i].id, highlightId)) { mFirst = std::max(0, std::min(i, nItems - 3)); break; } }
  mFirst = std::max(0, std::min(mFirst, std::max(0, nItems - 3)));
  drawMenu();
}
static Game *current = nullptr;
static void openGame(const char *id) {
  Game *g = findItem(id); if (!g) { openMenu(nullptr); return; }
  current = g; screen = SC_PLAY; mHigh = "";
  if (g->snake) snakeOpen(g, g->seed); else whackOpen(g, g->seed);
}
static void menuScroll(int d) { int nf = std::max(0, std::min(mFirst + d, std::max(0, nItems - 3))); if (nf != mFirst) { mFirst = nf; mAutoAt = 0; drawMenu(); } }
static void menuTap(int x, int y) {
  if (y < CARDY || y > CARDY + CARDH) return;
  for (int s = 0; s < 3; s++) { int cx = cardX(s); if (x >= cx && x < cx + CARDW && mFirst + s < nItems) { openGame(items[mFirst + s].id); return; } }
}
static void menuTick() {
  uint32_t now = millis();
  if (mHigh.length() && now - mPulseAt > 300) { mPulseAt = now; mPulse = !mPulse;
    for (int s = 0; s < 3; s++) { int i = mFirst + s; if (i < nItems && mHigh == items[i].id) { int x = cardX(s); uint16_t c = mPulse ? YEL : C(0xfff4c4);
      fillRect(x, CARDY, CARDW, 5, c); fillRect(x, CARDY + CARDH - 5, CARDW, 5, c); fillRect(x, CARDY, 5, CARDH, c); fillRect(x + CARDW - 5, CARDY, 5, CARDH, c); } } }
  if (mAutoAt && now >= mAutoAt) { String id = mHigh; mAutoAt = 0; openGame(id.c_str()); }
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
