// Kids Lab · device player (go-live plan A1, A3, A5, A6, A7)
// Runs the game files the platform builds (Snake, Whack-a-Mole) with the kid's own rules, stores them on the SD card,
// shows them in "המשחקים שלי", and receives new ones over USB (contracts/usb-protocol.md).
// Board: Waveshare ESP32-S3-Touch-LCD-5 · build: see device/README.md
#include "proto.h"

// ---------- touch: taps (every new finger), swipes (the first finger), releases
static int tPrev = 0, tsx = 0, tsy = 0, tlx = 0, tly = 0; static bool tScrolled = false, tLong = false; static uint32_t tDownAt = 0; static int tCard = -1;
static Screen tScreen = SC_MENU; static bool tWMoved = false;   // a 2.0 world: did this touch slide (a swipe) or stay (a tap)   // the screen the touch started on: a touch never acts on the screen it opened (⌂ used to land on "ניהול")
static void onPress(int x, int y, bool first) {
  if (screen == SC_PLAY) {
    if (homeHit(x, y)) { openMenu(nullptr); return; }
    if (current && current->tpl == T_WORLD) { if (first && drawBtnHit(x, y)) drawOpen(0); return; }   // a tap is taken when the finger lifts
    if (current && current->snake) { if (first) snakeTap(); }
    else if (current && current->tpl == T_FLY) flyTap(x, y);
    else whackTap(x, y);
  } else if (screen == SC_MENU || screen == SC_LIST) { if (mConfirm >= 0) { if (first) confirmTap(x, y); tLong = true; return; } tLong = false; if (mAutoAt) { mAutoAt = 0; } }
  else if (screen == SC_GOT) { tagId = gotId; openGame(gotId.c_str()); }
  else if (screen == SC_DRAW) { if (first) drawPress(x, y); }
}
static void onMove(int x, int y) {
  if (screen != tScreen) return;
  int dx = x - tsx, dy = y - tsy;
  if (screen == SC_DRAW) { drawMove(x, y); return; }
  if (screen == SC_PLAY && current && current->tpl == T_WORLD) {
    if (abs(dx) > 28 || abs(dy) > 28) { tWMoved = true; worldSwipe(abs(dx) > abs(dy) ? (dx > 0 ? WD_RIGHT : WD_LEFT) : (dy > 0 ? WD_DOWN : WD_UP)); tsx = x; tsy = y; }
    return; }
  if (screen == SC_PLAY && current && current->snake) {
    if (abs(dx) > 28 || abs(dy) > 28) { snakeSwipe(abs(dx) > abs(dy) ? (dx > 0 ? RIGHT : LEFT) : (dy > 0 ? DOWN : UP)); tsx = x; tsy = y; }
  } else if (screen == SC_MENU && !tScrolled && abs(dx) > 50 && abs(dx) > abs(dy)) { tScrolled = true; menuScroll(dx > 0 ? 1 : -1); }
  else if (screen == SC_LIST && !tScrolled && abs(dy) > 50 && abs(dy) > abs(dx)) { tScrolled = true; listScroll(dy < 0 ? 1 : -1); }
}
static void onRelease() {
  if (screen == SC_DRAW) { drawRelease(); return; }
  if (screen != tScreen) return;
  if (screen == SC_PLAY && current && current->tpl == T_WORLD) { if (!tWMoved && abs(tlx - tsx) < 20 && abs(tly - tsy) < 20) worldTap(tsx, tsy); return; }
  if (screen == SC_LIST && !tScrolled && !tLong && mConfirm < 0 && abs(tlx - tsx) < 24 && abs(tly - tsy) < 24) { listTap(tsx, tsy); return; }
  if (screen == SC_MENU && !tScrolled && !tLong && mConfirm < 0 && abs(tlx - tsx) < 20 && abs(tly - tsy) < 20) {
    if (mHigh.length() && mAutoAt == 0) { /* the kid stopped the auto-open: a tap opens what they pick */ }
    menuTap(tsx, tsy);
  }
}
static void pollTouch() {
  if (!touch->readRawData(-1, -1, 0)) return;
  TouchPoint p[5]; int n = touch->getPoints(p, 5); if (n < 0) n = 0;
  if (n > tPrev) for (int k = tPrev; k < n; k++) { bool first = tPrev == 0 && k == 0; if (first) { tsx = tlx = p[0].x; tsy = tly = p[0].y; tScrolled = false; tWMoved = false; tScreen = screen; } onPress(p[k].x, p[k].y, first); if (screen != SC_PLAY && screen != SC_MENU && screen != SC_LIST && screen != SC_DRAW) break; }
  else if (n > 0) { tlx = p[0].x; tly = p[0].y; onMove(p[0].x, p[0].y); }
  if (n == 0 && tPrev > 0) onRelease();

  tPrev = n;
}

void setup() {
  Serial.setRxBufferSize(16384);
  Serial.begin(115200);
  board = new Board();                       // the screen first: its driver needs internal RAM
  if (!board->begin()) { Serial.println("{\"t\":\"log\",\"m\":\"board failed\"}"); return; }
  lcd = board->getLCD(); touch = board->getTouch(); lcd->attachRefreshFinishCallback(onRefresh);
  auto grab = [](size_t n) { void *p = heap_caps_malloc(n, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); return (uint16_t *)(p ? p : ps_malloc(n)); };
  buf = grab(BUFPX * 2); scratch = grab(SCRPX * 2);
  INK = C(0xffffff); MUTED = C(0xb8b4e6); YEL = C(0xffd84d); RED = C(0xff5a5a); GRN = C(0x2bc48a); NAVY = C(0x1f1b45); PANEL = C(0x1f1b45); PANEL2 = C(0x2a2560);
  crcInit();
  items = (Game *)ps_malloc(sizeof(Game) * MAXG); memset(items, 0, sizeof(Game) * MAXG);
  fileBuf = (char *)ps_malloc(FILEMAX + 8); rx = (uint8_t *)ps_malloc(FILEMAX + 1024);
  auto bl = board->getBacklight(); if (bl) bl->on();
  fillRect(0, 0, W, H, NAVY); drawBiti(W / 2, 200);
  storeInit();
  openMenu(nullptr);
  Serial.printf("{\"t\":\"boot\",\"fw\":\"%s\",\"games\":%d,\"sd\":%s,\"freeInternal\":%u}\n", FW, nItems, sdOk ? "true" : "false", (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
}

static uint32_t lastTouch = 0;
void loop() {
  if (!lcd) { delay(1000); return; }
  pollSerial();
  uint32_t now = millis();
  if (now - lastTouch >= 8) { lastTouch = now; if (screen != SC_RECV) pollTouch(); }
  switch (screen) {
    case SC_PLAY: if (current && current->snake) snakeTick(); else if (current && current->tpl == T_FLY) flyTick(); else if (current && current->tpl == T_WORLD) worldTick(); else whackTick(); break;
    case SC_DRAW: break;
    case SC_MENU: menuTick(); break;
    case SC_LIST: break;
    default: screensTick(); break;
  }
}
