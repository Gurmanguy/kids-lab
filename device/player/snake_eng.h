// Kids Lab player · Snake engine. A line-by-line port of the platform's snakeEngineStep (platform/index.html):
// the same phases, the same rule order, the same random numbers. The parity test (A2) proves it.
#pragma once
#include "game.h"

static const int SW_ = 20, SH_ = 11, SMAX = SW_ * SH_;
enum { UP, DOWN, LEFT, RIGHT, NODIR = 255 };
static const int8_t DXS[4] = {0, 0, -1, 1}, DYS[4] = {-1, 1, 0, 0};
static const uint8_t OPPD[4] = {DOWN, UP, RIGHT, LEFT};
static const char *DIRN[4] = {"up", "down", "left", "right"};

struct SState {
  int8_t x[SMAX + 2], y[SMAX + 2]; int len;       // [0] = head
  int8_t fx, fy; int score, speed, grow, steps; uint8_t dir, next; bool over, won; uint32_t rng; int vars[3];   // vars: the kid's own variables (2.0)
};
struct SEv { bool ate, grew, over, win, hitBody, hitObs; int msg; int scoreGain; };

static const Game *SG = nullptr;   // the game being run
static int sInput = -1;            // this step's swipe (for "turn toward the swipe")
static bool sObs(int x, int y) { for (int i = 0; i < SG->nobs; i++) if (SG->obs[i][0] == x && SG->obs[i][1] == y) return true; return false; }
static void sAhead(const SState &S, int d, int &x, int &y) { x = (S.x[0] + DXS[d] + SW_) % SW_; y = (S.y[0] + DYS[d] + SH_) % SH_; }
static bool sBodyAt(const SState &S, int x, int y) { int n = S.grow > 0 ? S.len : S.len - 1; for (int i = 0; i < n; i++) if (S.x[i] == x && S.y[i] == y) return true; return false; }
static void sFreeCell(SState &S, int &cx, int &cy) {
  for (int k = 0; k < 500; k++) {
    int x = xorshift(S.rng) % SW_, y = xorshift(S.rng) % SH_; bool bad = (x == S.fx && y == S.fy) || sObs(x, y);
    for (int i = 0; i < S.len && !bad; i++) if (S.x[i] == x && S.y[i] == y) bad = true;
    if (!bad) { cx = x; cy = y; return; }
  }
  cx = 0; cy = 0;
}
static void sNew(SState &S, uint32_t seed) {
  memset(&S, 0, sizeof S); S.len = 3; S.x[0] = 2; S.x[1] = 1; S.x[2] = 0; S.y[0] = S.y[1] = S.y[2] = 5;
  S.dir = S.next = RIGHT; S.fx = S.fy = -1; S.speed = 3; S.rng = seed ? seed : 2026;
  int x, y; sFreeCell(S, x, y); S.fx = x; S.fy = y;
}
static int sMainDir(const SState &S) { int dx = S.fx - S.x[0], dy = S.fy - S.y[0]; if (!dx && !dy) return -1; return abs(dx) >= abs(dy) ? (dx > 0 ? RIGHT : LEFT) : (dy > 0 ? DOWN : UP); }
static bool sTrig(const SState &S, const Rule &r, int input) {
  switch (r.when) {
    case SW_SWIPE: return input >= 0;
    case SW_PU: return input == UP; case SW_PD: return input == DOWN; case SW_PL: return input == LEFT; case SW_PR: return input == RIGHT;
    case SW_FU: return S.fy < S.y[0]; case SW_FD: return S.fy > S.y[0]; case SW_FL: return S.fx < S.x[0]; case SW_FR: return S.fx > S.x[0];
    case SW_DANGER: { int x, y; sAhead(S, S.next, x, y); return sBodyAt(S, x, y) || sObs(x, y); }
    case SW_MU: return sMainDir(S) == UP; case SW_MD: return sMainDir(S) == DOWN; case SW_ML: return sMainDir(S) == LEFT; case SW_MR: return sMainDir(S) == RIGHT;
  }
  return false;
}
static void sDo(SState &S, const Act &a, SEv &ev) {
  switch (a.id) {
    case SD_TU: case SD_TD: case SD_TL: case SD_TR: { uint8_t d = a.id - SD_TU; if (d != OPPD[S.dir]) S.next = d; break; }
    case SD_TSAFE: {
      uint8_t opts[4]; int n = 0;
      for (uint8_t d = 0; d < 4; d++) { if (d == OPPD[S.dir]) continue; int x, y; sAhead(S, d, x, y); if (!sBodyAt(S, x, y) && !sObs(x, y)) opts[n++] = d; }
      if (!n) break;
      auto dist = [&](uint8_t d) { int x, y; sAhead(S, d, x, y); int dx = abs(x - S.fx), dy = abs(y - S.fy); return std::min(dx, SW_ - dx) + std::min(dy, SH_ - dy); };
      std::stable_sort(opts, opts + n, [&](uint8_t p, uint8_t q) { int c = dist(p) - dist(q); if (c) return c < 0; return (int)(q == S.next) - (int)(p == S.next) < 0; });
      if (n > 1 && xorshift(S.rng) % 4 == 0) S.next = opts[1 + xorshift(S.rng) % (n - 1)]; else S.next = opts[0];
      break; }
    case SD_GROW: S.grow += 1; ev.grew = true; break;
    case SD_SHRINK: if (S.len > 2) S.len--; break;
    case SD_FOOD: { int x, y; sFreeCell(S, x, y); S.fx = x; S.fy = y; break; }
    case SD_SADD: S.score = std::min(999, S.score + 1); break;
    case SD_SSUB: S.score = std::max(0, S.score - 1); break;
    case SD_SPEED: S.speed = std::min(8, S.speed + 1); break;
    case SD_MSG: ev.msg = a.msg; break;
    case SD_OVER: S.over = true; ev.over = true; break;
    case SD_WIN: S.won = true; ev.win = true; break;
    case SD_TSWIPE: if (sInput >= 0 && sInput != OPPD[S.dir]) S.next = sInput; break;
    case SD_VADD: S.vars[a.n] = std::min(999, S.vars[a.n] + 1); break;
    case SD_VSUB: S.vars[a.n] = std::max(0, S.vars[a.n] - 1); break;
    case SD_VZERO: S.vars[a.n] = 0; break;
  }
}
template <typename F> static void sFire(SState &S, int ph, F test, SEv &ev) {
  for (int i = 0; i < SG->nr; i++) { const Rule &r = SG->rules[i];
    if (r.ph != ph || !r.na || !test(r)) continue;
    for (int k = 0; k < r.na; k++) { sDo(S, r.a[k], ev); if (S.over || S.won) return; } }
}
static SEv sStep(SState &S, int input) {
  SEv ev; memset(&ev, 0, sizeof ev); ev.msg = -1;
  if (S.over || S.won) return ev;
  int score0 = S.score, len0 = S.len + S.grow, v0[3] = {S.vars[0], S.vars[1], S.vars[2]}; sInput = input;
  sFire(S, 0, [&](const Rule &r) { return sTrig(S, r, input); }, ev); if (S.over || S.won) return ev;            // 1 press
  sFire(S, 1, [&](const Rule &r) { return sTrig(S, r, input); }, ev); if (S.over || S.won) return ev;            // 2 brain
  S.dir = S.next; int nx, ny; sAhead(S, S.dir, nx, ny);                                                         // 3 move
  for (int i = S.len; i > 0; i--) { S.x[i] = S.x[i - 1]; S.y[i] = S.y[i - 1]; } S.x[0] = nx; S.y[0] = ny; S.len++;
  if (S.grow > 0) S.grow--; else S.len--; S.steps++;
  if (nx == S.fx && ny == S.fy) { ev.ate = true; sFire(S, 2, [&](const Rule &r) { return r.when == SW_TFOOD; }, ev); }   // 4 touch
  if (!S.over && !S.won && sObs(nx, ny)) { ev.hitObs = true; sFire(S, 2, [&](const Rule &r) { return r.when == SW_TOBS; }, ev); }
  if (!S.over && !S.won) { bool hb = false; for (int i = 1; i < S.len; i++) if (S.x[i] == nx && S.y[i] == ny) hb = true;
    if (hb) { ev.hitBody = true; sFire(S, 2, [&](const Rule &r) { return r.when == SW_TBODY; }, ev); } }
  if (S.over || S.won) return ev;
  sFire(S, 3, [&](const Rule &) { return true; }, ev); if (S.over || S.won) return ev;                          // 5 every step
  int len = S.len + S.grow;                                                                                     // 6 checks
  sFire(S, 4, [&](const Rule &r) { return r.when == SW_SCORE ? (score0 < r.n && S.score >= r.n) : r.when == SW_VARAT ? (v0[r.var] < r.n && S.vars[r.var] >= r.n) : (len0 < r.n && len >= r.n); }, ev);
  ev.scoreGain = S.score - score0;
  return ev;
}
// the platform's stateKey() for Snake, character for character
static String sKey(const SState &S) {
  String k; k.reserve(1600);
  for (int i = 0; i < S.len; i++) { if (i) k += ';'; k += (int)S.x[i]; k += ','; k += (int)S.y[i]; }
  k += '|'; k += (int)S.fx; k += ','; k += (int)S.fy; k += '|'; k += S.score; k += '|'; k += S.speed; k += '|'; k += S.grow; k += '|';
  k += DIRN[S.dir]; k += '|'; k += DIRN[S.next]; k += '|'; k += S.over ? '1' : '0'; k += S.won ? '1' : '0'; k += '|'; k += S.steps;
  if (SG->usesVars) { k += "|v"; k += S.vars[0]; k += ','; k += S.vars[1]; k += ','; k += S.vars[2]; }   // as 2.0's stateKey, only for games with own variables
  return k;
}
