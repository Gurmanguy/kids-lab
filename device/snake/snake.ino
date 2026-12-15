// Kids Lab · Snake on the device (test build, the game is built in; no USB loading yet)
// Board: Waveshare ESP32-S3-Touch-LCD-5, 800x480. Layout B from contracts/device-profile.json:
//   top bar 40 px · board 12x10 tiles of 40 px at (0,60) · D-pad on the right (92 px buttons) · swipe on the board.
// Rules (the platform's full Snake): eat -> +1 point, grow, new food; head on body or obstacle -> game over;
// walls off (the snake comes out the other side); speed 4 steps/s, +1 every 5 points, up to 8. Arena: jungle.
// Drawing: each changed tile is composed in RAM and drawn once, right after a screen refresh (Day-1 finding).

#include <Arduino.h>
#include <esp_display_panel.hpp>
#include "font5x7.h"

using namespace esp_panel::board;
using namespace esp_panel::drivers;

struct Cell { int8_t x, y; };
enum Dir { UP, DOWN, LEFT, RIGHT };
enum Kind { EMPTY, OBS, FOOD, BODY, HEAD };

static const int W = 800, H = 480, BAR = 40, T = 40, GW = 12, GH = 10, GX = 0, GY = 60;
static const int PADX = 480, PADW = 320, BTN = 92, GAP = 8;
static Board *board = nullptr; static LCD *lcd = nullptr; static Touch *touch = nullptr;
static uint16_t *buf = nullptr; static const int BUFPX = W * 40;
static uint16_t tb[T * T];
static volatile uint32_t vsyncs = 0;
IRAM_ATTR static bool onRefresh(void *) { vsyncs++; return false; }
static void waitVsync() { uint32_t v = vsyncs, t = millis(); while (vsyncs == v && millis() - t < 40) {} }

static inline uint16_t C(uint32_t hex) { uint8_t r = hex >> 16, g = hex >> 8, b = hex; return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3); }
static uint16_t BG, BAR_BG, INK, MUTED, YEL, JA, JB, TRUNK, LEAF, LEAF2, SNAKE, SNAKE_D, HEADC, EYE, APPLE, APPLE_HI, STEM, PADC, PAD_ON, PANEL;

// ---------- primitives
static void fillRect(int x, int y, int w, int h, uint16_t c) {
  if (x < 0) { w += x; x = 0; } if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x; if (y + h > H) h = H - y; if (w <= 0 || h <= 0) return;
  int rows = min(h, BUFPX / w); for (int i = 0; i < w * rows; i++) buf[i] = c;
  for (int yy = 0; yy < h; yy += rows) { int r = min(rows, h - yy); lcd->drawBitmap(x, y + yy, w, r, (const uint8_t *)buf); }
}
static const Glyph *glyph(char c) { if (c >= 'a' && c <= 'z') c -= 32; for (auto &g : FONT) if (g.c == c) return &g; return &FONT[0]; }
static int textW(const char *s, int sc) { return max(0, (int)strlen(s) * 6 * sc - sc); }
static void drawText(int x, int y, const char *s, int sc, uint16_t fg, uint16_t bg, int boxW = 0) {
  int tw = textW(s, sc), w = max(tw, boxW), h = 7 * sc, off = (w - tw) / 2;
  if (x + w > W) w = W - x; if (w <= 0 || w * h > BUFPX) return;
  for (int i = 0; i < w * h; i++) buf[i] = bg;
  for (int k = 0, n = strlen(s); k < n; k++) { const Glyph *g = glyph(s[k]);
    for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (g->r[ry] & (1 << (4 - rx)))
      for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) { int X = off + k * 6 * sc + rx * sc + px; if (X < w) buf[(ry * sc + py) * w + X] = fg; } }
  lcd->drawBitmap(x, y, w, h, (const uint8_t *)buf);
}
// tile buffer shapes
static void tbFill(uint16_t c) { for (int i = 0; i < T * T; i++) tb[i] = c; }
static void tbRect(int x, int y, int w, int h, uint16_t c) { for (int j = max(0, y); j < min(T, y + h); j++) for (int i = max(0, x); i < min(T, x + w); i++) tb[j * T + i] = c; }
static void tbCircle(float cx, float cy, float r, uint16_t c) { for (int j = 0; j < T; j++) for (int i = 0; i < T; i++) { float dx = i + .5f - cx, dy = j + .5f - cy; if (dx * dx + dy * dy <= r * r) tb[j * T + i] = c; } }
static void tbRound(int x, int y, int w, int h, int rad, uint16_t c) {
  for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++) {
    int dx = i < x + rad ? x + rad - i : (i >= x + w - rad ? i - (x + w - rad - 1) : 0), dy = j < y + rad ? y + rad - j : (j >= y + h - rad ? j - (y + h - rad - 1) : 0);
    if (dx * dx + dy * dy <= rad * rad && i >= 0 && j >= 0 && i < T && j < T) tb[j * T + i] = c; }
}

// ---------- game state
static Kind grid[GW][GH];
static Cell body[GW * GH]; static int len = 0, headI = 0;   // ring buffer, body[headI] is the head
static Dir dir = RIGHT, q[2]; static int qn = 0;
static Cell food; static int score = 0, sps = 4, grow = 0;
static bool started = false, over = false;
static const Cell OBSTACLES[] = {{3, 2}, {4, 2}, {9, 4}, {10, 4}, {1, 8}, {2, 8}, {7, 8}, {10, 9}};   // jungle (platform ARENAS.jungle)

static Cell seg(int i) { return body[(headI - i + GW * GH) % (GW * GH)]; }   // i = 0 head ... len-1 tail
static Dir segDir(int i) { Cell a = seg(i), b = seg(i - 1); int dx = b.x - a.x, dy = b.y - a.y; if (dx > 1) dx = -1; if (dx < -1) dx = 1; if (dy > 1) dy = -1; if (dy < -1) dy = 1; return dx > 0 ? RIGHT : dx < 0 ? LEFT : dy > 0 ? DOWN : UP; }

static void drawTile(int x, int y) {
  tbFill(((x + y) & 1) ? JA : JB);
  switch (grid[x][y]) {
    case OBS: tbRect(17, 24, 6, 12, TRUNK); tbCircle(20, 17, 14, LEAF); tbCircle(15, 13, 6, LEAF2); tbCircle(25, 19, 5, LEAF2); break;
    case FOOD: tbCircle(20, 23, 13, APPLE); tbCircle(15, 18, 4, APPLE_HI); tbRect(19, 5, 3, 8, STEM); tbCircle(25, 8, 4, LEAF); break;
    case BODY: tbRound(3, 3, 34, 34, 10, SNAKE); tbRound(9, 9, 22, 22, 7, SNAKE_D); break;
    case HEAD: {
      tbRound(2, 2, 36, 36, 12, HEADC);
      int ex1, ey1, ex2, ey2;   // eyes look where the snake goes
      if (dir == RIGHT) { ex1 = 26; ey1 = 12; ex2 = 26; ey2 = 28; } else if (dir == LEFT) { ex1 = 14; ey1 = 12; ex2 = 14; ey2 = 28; }
      else if (dir == UP) { ex1 = 12; ey1 = 14; ex2 = 28; ey2 = 14; } else { ex1 = 12; ey1 = 26; ex2 = 28; ey2 = 26; }
      tbCircle(ex1, ey1, 5.5, INK); tbCircle(ex2, ey2, 5.5, INK);
      int px = dir == RIGHT ? 2 : dir == LEFT ? -2 : 0, py = dir == DOWN ? 2 : dir == UP ? -2 : 0;
      tbCircle(ex1 + px, ey1 + py, 2.6, EYE); tbCircle(ex2 + px, ey2 + py, 2.6, EYE); break; }
    default: break;
  }
  lcd->drawBitmap(GX + x * T, GY + y * T, T, T, (const uint8_t *)tb);
}

static void drawBar() {
  char s[40];
  fillRect(0, 0, W, GY, BAR_BG);
  drawText(16, 16, "SNAKE", 4, YEL, BAR_BG);
  snprintf(s, sizeof s, "SCORE %d", score); drawText(200, 16, s, 4, INK, BAR_BG, 230);
  snprintf(s, sizeof s, "SPEED %d", sps); drawText(560, 16, s, 4, MUTED, BAR_BG, 220);
}
static void scoreOnly() { char s[24]; snprintf(s, sizeof s, "SCORE %d", score); drawText(200, 16, s, 4, INK, BAR_BG, 230); snprintf(s, sizeof s, "SPEED %d", sps); drawText(560, 16, s, 4, MUTED, BAR_BG, 220); }

// ---------- D-pad
struct Btn { int x, y; Dir d; };
static Btn btns[4];
static int pressedBtn = -1;
static void drawBtn(int i, bool on) {
  Btn &b = btns[i]; uint16_t bg = on ? PAD_ON : PADC, fg = on ? BAR_BG : INK;
  // compose the button with an arrow in the big buffer, then draw once
  for (int j = 0; j < BTN; j++) for (int k = 0; k < BTN; k++) {
    int dx = k < 16 ? 16 - k : (k >= BTN - 16 ? k - (BTN - 17) : 0), dy = j < 16 ? 16 - j : (j >= BTN - 16 ? j - (BTN - 17) : 0);
    uint16_t c = (dx * dx + dy * dy <= 256) ? bg : BG;
    // arrow: a triangle pointing in b.d
    float u = k - BTN / 2.0f, v = j - BTN / 2.0f, a, s;
    switch (b.d) { case UP: a = -v; s = u; break; case DOWN: a = v; s = u; break; case LEFT: a = -u; s = v; break; default: a = u; s = v; }
    if (a < 20 && a > -14 && fabsf(s) < (20 - a) * 0.75f) c = fg;
    buf[j * BTN + k] = c;
  }
  lcd->drawBitmap(b.x, b.y, BTN, BTN, (const uint8_t *)buf);
}
static void drawPad() {
  fillRect(PADX, BAR + 20, PADW, H - BAR - 20, BG);
  int cx = PADX + PADW / 2, cy = GY + GH * T / 2;
  btns[0] = {cx - BTN / 2, cy - BTN - GAP - BTN / 2, UP}; btns[1] = {cx - BTN / 2, cy + BTN / 2 + GAP, DOWN};
  btns[2] = {cx - BTN - GAP - BTN / 2, cy - BTN / 2, LEFT}; btns[3] = {cx + BTN / 2 + GAP, cy - BTN / 2, RIGHT};
  for (int i = 0; i < 4; i++) drawBtn(i, false);
}

// ---------- game
static void placeFood() {
  int free = 0; for (int x = 0; x < GW; x++) for (int y = 0; y < GH; y++) if (grid[x][y] == EMPTY) free++;
  if (!free) return; int k = random(free);
  for (int x = 0; x < GW; x++) for (int y = 0; y < GH; y++) if (grid[x][y] == EMPTY && k-- == 0) { food = {(int8_t)x, (int8_t)y}; grid[x][y] = FOOD; }
}
static void panel(const char *a, const char *b) {
  fillRect(GX + 2 * T, GY + 3 * T, 8 * T, 4 * T, PANEL);
  drawText(GX + 2 * T, GY + 3 * T + 36, a, 5, YEL, PANEL, 8 * T);
  drawText(GX + 2 * T, GY + 3 * T + 100, b, 3, INK, PANEL, 8 * T);
}
static void newGame() {
  memset(grid, 0, sizeof grid);
  for (auto &o : OBSTACLES) grid[o.x][o.y] = OBS;
  len = 3; headI = 2; body[0] = {0, 5}; body[1] = {1, 5}; body[2] = {2, 5};
  for (int i = 0; i < len; i++) { Cell c = seg(i); grid[c.x][c.y] = i ? BODY : HEAD; }
  dir = RIGHT; qn = 0; score = 0; sps = 4; grow = 0; over = false; started = false;
  placeFood();
  drawBar();
  for (int x = 0; x < GW; x++) for (int y = 0; y < GH; y++) drawTile(x, y);
  panel("READY", "PRESS AN ARROW");
}
static void redrawPanelArea() { for (int x = 2; x < 10; x++) for (int y = 3; y < 7; y++) drawTile(x, y); }

static void push(Dir d) {
  if (over) return;
  if (!started) { started = true; redrawPanelArea(); }
  Dir last = qn ? q[qn - 1] : dir;
  bool opp = (d == UP && last == DOWN) || (d == DOWN && last == UP) || (d == LEFT && last == RIGHT) || (d == RIGHT && last == LEFT);
  if (d == last || opp || qn >= 2) return;
  q[qn++] = d;
}
static void step() {
  if (qn) { dir = q[0]; q[0] = q[1]; qn--; }
  Cell h = seg(0), n = {(int8_t)((h.x + (dir == RIGHT) - (dir == LEFT) + GW) % GW), (int8_t)((h.y + (dir == DOWN) - (dir == UP) + GH) % GH)};
  Cell tail = seg(len - 1);
  Kind k = grid[n.x][n.y];
  bool eats = k == FOOD;
  bool tailMoves = !eats && grow == 0;
  if (k == OBS || (k == BODY && !(tailMoves && n.x == tail.x && n.y == tail.y))) {   // game over
    over = true;
    char s[24]; snprintf(s, sizeof s, "SCORE %d  TAP TO PLAY", score);
    waitVsync(); panel("GAME OVER", s); return;
  }
  waitVsync();
  if (tailMoves) { grid[tail.x][tail.y] = EMPTY; len--; drawTile(tail.x, tail.y); } else if (grow) grow--;
  grid[h.x][h.y] = BODY; drawTile(h.x, h.y);
  headI = (headI + 1) % (GW * GH); body[headI] = n; len++;
  grid[n.x][n.y] = HEAD; drawTile(n.x, n.y);
  if (eats) { score++; if (score % 5 == 0 && sps < 8) sps++; placeFood(); drawTile(food.x, food.y); scoreOnly(); }
}

// ---------- touch: D-pad press, swipe on the board, tap to restart
static bool wasDown = false; static int sx, sy; static bool swiped = false;
static void pollTouch() {
  if (!touch->readRawData(-1, -1, 0)) return;
  TouchPoint p[1]; int n = touch->getPoints(p, 1); bool down = n > 0;
  if (down && !wasDown) {
    sx = p[0].x; sy = p[0].y; swiped = false;
    if (over) { newGame(); wasDown = down; return; }
    for (int i = 0; i < 4; i++) if (sx >= btns[i].x - 6 && sx < btns[i].x + BTN + 6 && sy >= btns[i].y - 6 && sy < btns[i].y + BTN + 6) { pressedBtn = i; drawBtn(i, true); push(btns[i].d); }
  }
  if (down && pressedBtn < 0 && !swiped && sx < PADX) {
    int dx = p[0].x - sx, dy = p[0].y - sy;
    if (abs(dx) > 30 || abs(dy) > 30) { swiped = true; push(abs(dx) > abs(dy) ? (dx > 0 ? RIGHT : LEFT) : (dy > 0 ? DOWN : UP)); }
  }
  if (!down && wasDown && pressedBtn >= 0) { drawBtn(pressedBtn, false); pressedBtn = -1; }
  wasDown = down;
}

void setup() {
  Serial.begin(115200);
  BG = C(0x0f0c29); BAR_BG = C(0x1f1b45); INK = C(0xffffff); MUTED = C(0xb8b4e6); YEL = C(0xffd84d); PANEL = C(0x1f1b45);
  JA = C(0x1e4d2b); JB = C(0x235a33); TRUNK = C(0x6b3f1d); LEAF = C(0x2e8b3e); LEAF2 = C(0x3fae52);
  SNAKE = C(0x12b5cb); SNAKE_D = C(0x0e94a7); HEADC = C(0x3fd4e6); EYE = C(0x0f0c29);
  APPLE = C(0xe5483f); APPLE_HI = C(0xff9a8f); STEM = C(0x6b3f1d); PADC = C(0x2b2660); PAD_ON = C(0xffd84d);
  buf = (uint16_t *)heap_caps_malloc(BUFPX * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  board = new Board();
  if (!board->begin()) { Serial.println("board failed"); return; }
  lcd = board->getLCD(); touch = board->getTouch(); lcd->attachRefreshFinishCallback(onRefresh);
  auto bl = board->getBacklight(); if (bl) bl->on();
  randomSeed(esp_random());
  fillRect(0, 0, W, H, BG);
  drawPad(); newGame();
}

static uint32_t lastStep = 0, lastTouch = 0;
void loop() {
  if (!lcd) { delay(1000); return; }
  uint32_t now = millis();
  if (now - lastTouch >= 8) { lastTouch = now; pollTouch(); }
  if (started && !over && now - lastStep >= 1000u / sps) { lastStep = now; step(); }
}
