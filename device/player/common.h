// Kids Lab player · shared core: board, drawing primitives, 1-bit images, CRC, base64.
#pragma once
#include <Arduino.h>
#include <esp_display_panel.hpp>
#include <ArduinoJson.h>
#include <SD_MMC.h>
#include <mbedtls/base64.h>
#include <algorithm>
#include "font5x7.h"
#include "heb.h"
#include "version.h"

using namespace esp_panel::board;
using namespace esp_panel::drivers;

#define FW "player-1"
static const int W = 800, H = 480, BAR = 40;
static Board *board = nullptr; static LCD *lcd = nullptr; static Touch *touch = nullptr;

enum Screen { SC_MENU, SC_PLAY, SC_RECV, SC_GOT, SC_FAIL, SC_LIST, SC_DRAW };
static Screen screen = SC_MENU;
static void openMenu(const char *highlightId);
static void openGame(const char *id);

// ---------- screen buffer and refresh sync
static uint16_t *buf = nullptr; static const int BUFPX = W * 24;
static uint16_t *scratch = nullptr; static const int SCRPX = 160 * 146;     // shared composing area (hole, mini picture)
static volatile uint32_t vsyncs = 0;
IRAM_ATTR static bool onRefresh(void *) { vsyncs++; return false; }
static void waitVsync() { uint32_t v = vsyncs, t = millis(); while (vsyncs == v && millis() - t < 40) {} }
static inline uint16_t C(uint32_t hex) { uint8_t r = hex >> 16, g = hex >> 8, b = hex; return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3); }
static uint16_t INK, MUTED, YEL, RED, GRN, NAVY, PANEL, PANEL2;

static void fillRect(int x, int y, int w, int h, uint16_t c) {
  if (x < 0) { w += x; x = 0; } if (y < 0) { h += y; y = 0; }
  if (x + w > W) w = W - x; if (y + h > H) h = H - y; if (w <= 0 || h <= 0) return;
  int rows = std::min(h, BUFPX / w); for (int i = 0; i < w * rows; i++) buf[i] = c;
  for (int yy = 0; yy < h; yy += rows) { int r = std::min(rows, h - yy); lcd->drawBitmap(x, y + yy, w, r, (const uint8_t *)buf); }
}
// ---------- 5x7 font (digits, Latin)
static const Glyph *glyph(char c) { if (c >= 'a' && c <= 'z') c -= 32; for (auto &g : FONT) if (g.c == c) return &g; return &FONT[0]; }
static int textW(const char *s, int sc) { return std::max(0, (int)strlen(s) * 6 * sc - sc); }
static void blitText(uint16_t *b, int bw, int bh, int x, int y, const char *s, int sc, uint16_t fg) {
  for (int k = 0, n = strlen(s); k < n; k++) { const Glyph *g = glyph(s[k]);
    for (int ry = 0; ry < 7; ry++) for (int rx = 0; rx < 5; rx++) if (g->r[ry] & (1 << (4 - rx)))
      for (int py = 0; py < sc; py++) for (int px = 0; px < sc; px++) { int X = x + k * 6 * sc + rx * sc + px, Y = y + ry * sc + py; if (X >= 0 && Y >= 0 && X < bw && Y < bh) b[Y * bw + X] = fg; } }
}
static void drawText(int x, int y, const char *s, int sc, uint16_t fg, uint16_t bg, int boxW = 0) {
  int tw = textW(s, sc), w = std::max(tw, boxW), h = 7 * sc; if (x + w > W) w = W - x; if (w <= 0 || w * h > BUFPX) return;
  for (int i = 0; i < w * h; i++) buf[i] = bg;
  blitText(buf, w, h, (w - tw) / 2, 0, s, sc, fg);
  lcd->drawBitmap(x, y, w, h, (const uint8_t *)buf);
}
// ---------- 1-bit images (Hebrew text from the platform or from heb.h), scaled by s <= 1
static void blitBits(uint16_t *b, int bw, int bh, int x, int y, int iw, int ih, const uint8_t *d, float s, uint16_t fg) {
  if (!d) return; int ow = iw * s, oh = ih * s, bpr = (iw + 7) / 8;
  for (int yy = 0; yy < oh; yy++) { int Y = y + yy; if (Y < 0 || Y >= bh) continue; int sy = std::min(ih - 1, (int)(yy / s));
    for (int xx = 0; xx < ow; xx++) { int X = x + xx; if (X < 0 || X >= bw) continue; int sx = std::min(iw - 1, (int)(xx / s)); if (d[sy * bpr + (sx >> 3)] & (0x80 >> (sx & 7))) b[Y * bw + X] = fg; } }
}
static void drawBits(int x, int y, int iw, int ih, const uint8_t *d, float s, uint16_t fg, uint16_t bg, int boxW = 0, int boxH = 0) {
  int ow = iw * s, oh = ih * s, w = std::max(ow, boxW), h = std::max(oh, boxH);
  if (x < 0) x = 0; if (x + w > W) w = W - x; if (w <= 0 || h <= 0) return;
  int rows = std::min(h, BUFPX / w);
  for (int y0 = 0; y0 < h; y0 += rows) { int r = std::min(rows, h - y0); for (int i = 0; i < w * r; i++) buf[i] = bg;
    blitBits(buf, w, r, (w - ow) / 2, (h - oh) / 2 - y0, iw, ih, d, s, fg); lcd->drawBitmap(x, y + y0, w, r, (const uint8_t *)buf); }
}
static void drawH(const HImg &im, int cx, int y, uint16_t fg, uint16_t bg, int boxW = 0) { int w = std::max((int)im.w, boxW); drawBits(cx - w / 2, y, im.w, im.h, im.d, 1, fg, bg, boxW); }

// ---------- shapes into any buffer
static inline bool inEl(float x, float y, float cx, float cy, float rx, float ry) { float a = (x - cx) / rx, b = (y - cy) / ry; return a * a + b * b <= 1; }
static void bRect(uint16_t *b, int bw, int bh, int x, int y, int w, int h, uint16_t c) { for (int j = std::max(0, y); j < std::min(bh, y + h); j++) for (int i = std::max(0, x); i < std::min(bw, x + w); i++) b[j * bw + i] = c; }
static void bCirc(uint16_t *b, int bw, int bh, float cx, float cy, float r, uint16_t c) {
  int x0 = std::max(0, (int)(cx - r)), x1 = std::min(bw - 1, (int)(cx + r)), y0 = std::max(0, (int)(cy - r)), y1 = std::min(bh - 1, (int)(cy + r));
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float dx = x + .5f - cx, dy = y + .5f - cy; if (dx * dx + dy * dy <= r * r) b[y * bw + x] = c; } }
static void bRound(uint16_t *b, int bw, int bh, int x, int y, int w, int h, int rad, uint16_t c) {
  for (int j = std::max(0, y); j < std::min(bh, y + h); j++) for (int i = std::max(0, x); i < std::min(bw, x + w); i++) {
    int dx = i < x + rad ? x + rad - i : (i >= x + w - rad ? i - (x + w - rad - 1) : 0), dy = j < y + rad ? y + rad - j : (j >= y + h - rad ? j - (y + h - rad - 1) : 0);
    if (dx * dx + dy * dy <= rad * rad) b[j * bw + i] = c; } }
static void bStar(uint16_t *b, int bw, int bh, float cx, float cy, float r, uint16_t c) {
  int x0 = std::max(0, (int)(cx - r)), x1 = std::min(bw - 1, (int)(cx + r)), y0 = std::max(0, (int)(cy - r)), y1 = std::min(bh - 1, (int)(cy + r));
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { float dx = x + .5f - cx, dy = y + .5f - cy, d = sqrtf(dx * dx + dy * dy), a = atan2f(dy, dx);
    if (d <= r * (0.55f + 0.45f * fabsf(cosf(a * 2.5f + 1.57f)))) b[y * bw + x] = c; } }
static void bLine(uint16_t *b, int bw, int bh, float x0, float y0, float x1, float y1, float th, uint16_t c) {
  float len = std::max(1.0f, hypotf(x1 - x0, y1 - y0)); for (float t = 0; t <= 1; t += 0.5f / len) bCirc(b, bw, bh, x0 + (x1 - x0) * t, y0 + (y1 - y0) * t, th / 2, c); }
// the "home" button in the top bar (top-left), drawn the same in every game
static void drawHomeBtn(uint16_t bg) {
  const int w = 56, h = BAR; for (int i = 0; i < w * h; i++) buf[i] = bg;
  bRound(buf, w, h, 6, 4, 44, 32, 9, PANEL2);
  for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { float px = x + .5f, py = y + .5f;
    bool roof = py >= 10 && py <= 21 && fabsf(px - 28) <= (py - 10) * 1.1f + 1 && fabsf(px - 28) >= (py - 10) * 1.1f - 3;
    bool body = px >= 19 && px <= 37 && py >= 19 && py <= 31 && !(px >= 25 && px <= 31 && py >= 24);
    if (roof || body) buf[y * w + x] = INK; }
  lcd->drawBitmap(0, 0, w, h, (const uint8_t *)buf);
}
static bool homeHit(int x, int y) { return x < 64 && y < BAR + 6; }

// ---------- CRC-32 (zip) and base64
static uint32_t crcTable[256];
static void crcInit() { for (uint32_t n = 0; n < 256; n++) { uint32_t c = n; for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1; crcTable[n] = c; } }
static uint32_t crc32(const uint8_t *p, size_t n) { uint32_t c = 0xFFFFFFFFu; while (n--) c = crcTable[(c ^ *p++) & 255] ^ (c >> 8); return c ^ 0xFFFFFFFFu; }
static size_t b64dec(const char *s, uint8_t *out, size_t cap) { size_t olen = 0; if (mbedtls_base64_decode(out, cap, &olen, (const unsigned char *)s, strlen(s)) != 0) return (size_t)-1; return olen; }
static uint32_t fnv(const char *s) { uint32_t h = 0x811c9dc5u; while (*s) { h ^= (uint8_t)*s++; h *= 0x01000193u; } return h; }
static inline uint32_t xorshift(uint32_t &x) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return x; }
