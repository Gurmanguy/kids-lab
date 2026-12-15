// Kids Lab player · Whack-a-Mole engine. A line-by-line port of the platform's whEngineStep / whSpawn / whDoAct.
// A step is 0.1 s. Moles live in a pool so a mole removed during a step keeps its slot until the step ends (as the JS snapshot does).
#pragma once
#include "game.h"

static const int WCOLS = 4, WROWS = 3, WHOLES = 12, POOL = 64;
static const int TIER_UP[3] = {13, 10, 8}, TIER_MIN[3] = {12, 8, 7};
static const int PEEK_N[3] = {10, 6, 3};
static const double MOLE_SP[3] = {0.8, 1, 1.25};
enum { SEG_PEEK, SEG_DOWN, SEG_UP };
enum { K_MOLE, K_GOLD, K_BOMB, K_PEEK };
static const char KCH[4] = {'m', 'g', 'b', 'p'};
struct WMole { int id, hole, kind, nseg, si, sl, upAge, age; uint8_t seg[5], segn[5]; };
struct WState {
  WMole pool[POOL]; int order[WHOLES + 4], n; int nextSlot;
  int score, lives, time, elapsed, bonus; bool timeUpDone; double upSteps; int gap, nextPop, steps; bool over, won; uint32_t rng; int ctx; int idSeq, speed;
};
struct WEv { int tap; bool peekTap, hidden, plus5, lost, lifeLost, faster, timeAdd, timeUp, over, win; int hiddenHole, hiddenKind, away, msg, scoreGain; };

static const Game *WG = nullptr;
static bool wIsUp(const WMole &m) { return m.seg[m.si] == SEG_UP; }
static int wLimit() { for (int i = 0; i < WG->nr; i++) if (WG->rules[i].when == WW_TIMEUP) return (WG->rules[i].n ? WG->rules[i].n : 30) * 10; return 300; }
static void wNew(WState &S, uint32_t seed) {
  memset(&S, 0, sizeof S); S.lives = 3; S.time = 300; S.upSteps = TIER_UP[WG->tier]; S.gap = 5; S.nextPop = 3; S.rng = seed ? seed : 2026; S.ctx = -1; S.idSeq = 1; S.speed = 1;
}
static int wFind(const WState &S, int slot) { for (int i = 0; i < S.n; i++) if (S.order[i] == slot) return i; return -1; }
static void wRemove(WState &S, int slot) { int i = wFind(S, slot); if (i < 0) return; for (int k = i; k < S.n - 1; k++) S.order[k] = S.order[k + 1]; S.n--; }
static inline long jsRound(double x) { return (long)floor(x + 0.5); }
static int wSpawn(WState &S) {
  int fr[WHOLES], nf = 0;
  for (int h = 0; h < WHOLES; h++) { bool used = false; for (int i = 0; i < S.n; i++) if (S.pool[S.order[i]].hole == h) used = true; if (!used) fr[nf++] = h; }
  if (!nf) return -1;
  int hole = fr[xorshift(S.rng) % nf];
  WMole m; memset(&m, 0, sizeof m); m.kind = K_MOLE;
  if (WG->pPeek && xorshift(S.rng) % 100 < 25) { m.kind = K_PEEK; int pk = xorshift(S.rng) % 3; m.nseg = 1; m.seg[0] = SEG_PEEK; m.segn[0] = PEEK_N[pk]; }
  else {
    if (WG->pSpec) { int r = xorshift(S.rng) % 10; m.kind = r < 2 ? K_GOLD : r < 4 ? K_BOMB : K_MOLE; }
    if (WG->pDouble && m.kind != K_BOMB && xorshift(S.rng) % 10 < 3) { int pk = xorshift(S.rng) % 3, n = PEEK_N[pk];
      m.nseg = 5; uint8_t s[5] = {SEG_PEEK, SEG_DOWN, SEG_PEEK, SEG_DOWN, SEG_UP}; uint8_t ns[5] = {(uint8_t)n, 3, (uint8_t)n, 3, (uint8_t)jsRound(S.upSteps)};
      memcpy(m.seg, s, 5); memcpy(m.segn, ns, 5); }
    else { m.nseg = 1; m.seg[0] = SEG_UP; m.segn[0] = (uint8_t)std::max(jsRound(TIER_MIN[WG->tier] * 0.8), jsRound(S.upSteps * MOLE_SP[xorshift(S.rng) % 3])); }
  }
  m.id = S.idSeq++; m.hole = hole; m.si = 0; m.sl = m.segn[0];
  int slot = S.nextSlot; S.nextSlot = (S.nextSlot + 1) % POOL; S.pool[slot] = m; S.order[S.n++] = slot; return slot;
}
static void wDo(WState &S, const Act &a, WEv &ev) {
  switch (a.id) {
    case WD_HIDE: if (S.ctx >= 0 && wFind(S, S.ctx) >= 0) { ev.hidden = true; ev.hiddenHole = S.pool[S.ctx].hole; ev.hiddenKind = S.pool[S.ctx].kind; wRemove(S, S.ctx); } break;
    case WD_NEW: wSpawn(S); break;
    case WD_SADD: if (a.n == 5) { S.score = std::min(999, S.score + 5); ev.plus5 = true; } else S.score = std::min(999, S.score + 1); break;
    case WD_SSUB: S.score = std::max(0, S.score - 1); ev.lost = true; break;
    case WD_LIFE: S.lives = std::max(0, S.lives - 1); ev.lifeLost = true; break;
    case WD_TIME: S.bonus += 50; S.time += 50; ev.timeAdd = true; break;
    case WD_FASTER: S.upSteps = std::max((double)TIER_MIN[WG->tier], S.upSteps - 1.5); S.gap = std::max(3, S.gap - 1); S.speed++; ev.faster = true; break;
    case WD_MSG: ev.msg = a.msg; break;
    case WD_OVER: S.over = true; ev.over = true; break;
    case WD_WIN: S.won = true; ev.win = true; break;
  }
}
template <typename F> static void wFire(WState &S, int ph, F test, WEv &ev) {
  for (int i = 0; i < WG->nr; i++) { const Rule &r = WG->rules[i];
    if (r.ph != ph || !r.na || !test(r)) continue;
    for (int k = 0; k < r.na; k++) { wDo(S, r.a[k], ev); if (S.over || S.won) return; } }
}
static WEv wStep(WState &S, int input) {
  WEv ev; memset(&ev, 0, sizeof ev); ev.tap = -2; ev.msg = -1; ev.hiddenHole = -1;
  if (S.over || S.won) return ev;
  int score0 = S.score, lives0 = S.lives;
  auto end = [&]() { return S.over || S.won; };
  if (input >= 0) {                                                                                     // 1 tap
    int slot = -1; for (int i = 0; i < S.n; i++) if (S.pool[S.order[i]].hole == input) { slot = S.order[i]; break; }
    if (slot >= 0 && wIsUp(S.pool[slot])) { int k = S.pool[slot].kind; ev.tap = k; S.ctx = slot; int want = k == K_MOLE ? WW_TMOLE : k == K_GOLD ? WW_TGOLD : WW_TBOMB;
      wFire(S, 0, [&](const Rule &r) { return r.when == want; }, ev); }
    else { ev.tap = -1; if (slot >= 0) ev.peekTap = true; S.ctx = -1; wFire(S, 0, [&](const Rule &r) { return r.when == WW_TEMPTY; }, ev); }
    if (end()) return ev;
  }
  S.steps++; S.elapsed++;                                                                               // 2 moles
  int snap[WHOLES + 4], ns = S.n; memcpy(snap, S.order, sizeof(int) * ns);
  for (int q = 0; q < ns; q++) { WMole &m = S.pool[snap[q]];
    m.age++; if (wIsUp(m)) m.upAge++;
    if (--m.sl > 0) continue;
    m.si++;
    if (m.si >= m.nseg) { wRemove(S, snap[q]);
      if (m.kind != K_BOMB && m.kind != K_PEEK && m.upAge > 0) { ev.away++; S.ctx = snap[q]; wFire(S, 1, [&](const Rule &r) { return r.when == WW_AWAY; }, ev); if (end()) return ev; }
      m.si = m.nseg - 1; continue; }
    m.sl = m.segn[m.si];
    if (m.seg[m.si] == SEG_UP) { S.ctx = snap[q]; wFire(S, 1, [&](const Rule &r) { return r.when == WW_UP; }, ev); if (end()) return ev; }
  }
  if (--S.nextPop <= 0) { int slot = wSpawn(S); S.nextPop = S.gap + xorshift(S.rng) % 4;
    if (slot >= 0 && wIsUp(S.pool[slot])) { S.ctx = slot; wFire(S, 1, [&](const Rule &r) { return r.when == WW_UP; }, ev); if (end()) return ev; } }
  if (WG->pTime && !S.timeUpDone) {                                                                     // 3 time
    S.time = std::max(0, wLimit() + S.bonus - S.elapsed);
    wFire(S, 2, [&](const Rule &r) { return r.when == WW_EVERY && r.n > 0 && S.elapsed % (r.n * 10) == 0; }, ev); if (end()) return ev;
    if (S.time == 0) { S.timeUpDone = true; ev.timeUp = true; wFire(S, 2, [&](const Rule &r) { return r.when == WW_TIMEUP; }, ev); if (end()) return ev; }
  }
  wFire(S, 3, [&](const Rule &r) { return r.when == WW_SCORE ? (score0 < r.n && S.score >= r.n) : r.when == WW_LIVES ? (lives0 > 0 && S.lives == 0) : false; }, ev);   // 4 checks
  ev.scoreGain = S.score - score0;
  return ev;
}
static String wKey(const WState &S) {
  String k; k.reserve(300); char ub[16];
  if (S.upSteps == floor(S.upSteps)) snprintf(ub, sizeof ub, "%d", (int)S.upSteps); else snprintf(ub, sizeof ub, "%g", S.upSteps);
  k += S.score; k += '|'; k += S.lives; k += '|'; k += S.elapsed; k += '|'; k += S.bonus; k += '|'; k += ub; k += '|'; k += S.gap; k += '|'; k += S.nextPop; k += '|';
  k += S.over ? '1' : '0'; k += S.won ? '1' : '0'; k += '|';
  for (int i = 0; i < S.n; i++) { const WMole &m = S.pool[S.order[i]]; if (i) k += ';'; k += m.hole; k += KCH[m.kind]; k += m.si; k += '.'; k += m.sl; k += '.'; k += m.upAge; }
  return k;
}
