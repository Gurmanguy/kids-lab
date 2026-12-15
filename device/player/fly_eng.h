// Kids Lab player · the jumping bird engine. A line-by-line port of the platform's flyEngineStep / flySpawn / flyDoAct.
// A step is 0.05 s. Positions are in tenths of a board unit (the board is 200 x 110 units = 800 x 440 px, 1 unit = 4 px).
#pragma once
#include "game.h"

static const int FW_ = 2000, FGROUND = 1000, FBX = 500, FBR = 40, FPW = 180, FSPACE = 760, FJUMP = 22, FGRAV = 2, FMAXV = 30, FGAP = 420, FPACE = 16, FMAXPACE = 20, FMINGAP = 360;
static const int FPIPES = 8;
struct FPipe { int id, x, gy, gap; bool passed, hit; int8_t coin; };   // coin: -1 none, 0 there, 1 taken
struct FState {
  int y, vy, py, score, lives, speed, gap, steps, air, lastGy, nextPipe, idSeq; bool over, won, ground; uint32_t rng;
  FPipe p[FPIPES]; int np;
};
struct FEv { bool tap, flap, plus5, lifeLost, faster, over, win, hitPipe, landed, coin; int passed, msg, scoreGain; };

static const Game *FG = nullptr;
static void fNew(FState &S, uint32_t seed) {
  memset(&S, 0, sizeof S); S.y = 550; S.py = 550; S.lives = 3; S.speed = FPACE; S.gap = FGAP; S.rng = seed ? seed : 2026; S.lastGy = 550; S.nextPipe = 300; S.idSeq = 1;
}
static void fSpawn(FState &S) {
  int lo = std::max(150 + S.gap / 2, S.lastGy - 260), hi = std::min(FGROUND - 60 - S.gap / 2, S.lastGy + 260);
  int gy = lo + (int)(xorshift(S.rng) % (uint32_t)std::max(1, hi - lo + 1)); S.lastGy = gy;
  if (S.np >= FPIPES) return;
  FPipe &q = S.p[S.np++]; q.id = S.idSeq++; q.x = FW_ + 10; q.gy = gy; q.gap = S.gap; q.passed = q.hit = false; q.coin = -1;
  if (FG->fCoins && xorshift(S.rng) % 10 < 4) q.coin = 0;
}
static bool fHitsPipe(const FState &S, const FPipe &q) { return FBX + FBR > q.x && FBX - FBR < q.x + FPW && (S.y - FBR < q.gy - q.gap / 2 || S.y + FBR > q.gy + q.gap / 2); }
static bool fHitsCoin(const FState &S, const FPipe &q) { if (q.coin != 0) return false; int dx = q.x + FPW / 2 - FBX, dy = q.gy - S.y; return dx * dx + dy * dy <= (FBR + 45) * (FBR + 45); }
static void fDo(FState &S, const Act &a, FEv &ev) {
  switch (a.id) {
    case FD_GRAV: S.vy = std::min(FMAXV, S.vy + FGRAV); break;
    case FD_FLAP: S.vy = -FJUMP; ev.flap = true; break;
    case FD_SADD: if (a.n == 5) { S.score = std::min(999, S.score + 5); ev.plus5 = true; } else S.score = std::min(999, S.score + 1); break;
    case FD_LIFE: S.lives = std::max(0, S.lives - 1); ev.lifeLost = true; break;
    case FD_FASTER: S.speed = std::min(FMAXPACE, S.speed + 2); ev.faster = true; break;
    case FD_NARROW: S.gap = std::max(FMINGAP, S.gap - 20); break;
    case FD_MSG: ev.msg = a.msg; break;
    case FD_OVER: S.over = true; ev.over = true; break;
    case FD_WIN: S.won = true; ev.win = true; break;
  }
}
template <typename F> static void fFire(FState &S, int ph, F test, FEv &ev) {
  for (int i = 0; i < FG->nr; i++) { const Rule &r = FG->rules[i];
    if (r.ph != ph || !r.na || !test(r)) continue;
    for (int k = 0; k < r.na; k++) { fDo(S, r.a[k], ev); if (S.over || S.won) return; } }
}
static FEv fStep(FState &S, bool tap) {
  FEv ev; memset(&ev, 0, sizeof ev); ev.msg = -1;
  if (S.over || S.won) return ev;
  int score0 = S.score, lives0 = S.lives; auto end = [&]() { return S.over || S.won; };
  if (tap) { ev.tap = true; fFire(S, 0, [](const Rule &r) { return r.when == FW_TAP; }, ev); if (end()) return ev; }       // 1 tap
  fFire(S, 1, [](const Rule &r) { return r.when == FW_EVERY; }, ev); if (end()) return ev;                               // 2 every step
  S.py = S.y; S.y += S.vy; S.steps++;                                                                                     // 3 move
  if (S.y < FBR) { S.y = FBR; S.vy = 0; }
  bool was = S.ground; S.ground = false;
  if (S.y >= FGROUND - FBR) { S.y = FGROUND - FBR; S.vy = 0; S.ground = true; }
  S.air = S.ground ? 0 : S.air + 1;
  if (FG->fPipes) {                                                                                                       // 4 pipes
    for (int i = 0; i < S.np; i++) S.p[i].x -= S.speed;
    { int k = 0; for (int i = 0; i < S.np; i++) if (S.p[i].x + FPW > -40) S.p[k++] = S.p[i]; S.np = k; }
    S.nextPipe -= S.speed; if (S.nextPipe <= 0) { fSpawn(S); S.nextPipe += FSPACE; }
    for (int i = 0; i < S.np; i++) if (!S.p[i].passed && S.p[i].x + FPW < FBX - FBR) { S.p[i].passed = true; ev.passed++; fFire(S, 3, [](const Rule &r) { return r.when == FW_PASS; }, ev); if (end()) return ev; }
    for (int i = 0; i < S.np; i++) if (!S.p[i].hit && fHitsPipe(S, S.p[i])) { S.p[i].hit = true; ev.hitPipe = true; fFire(S, 4, [](const Rule &r) { return r.when == FW_HPIPE; }, ev); if (end()) return ev; }
    for (int i = 0; i < S.np; i++) if (fHitsCoin(S, S.p[i])) { S.p[i].coin = 1; ev.coin = true; fFire(S, 4, [](const Rule &r) { return r.when == FW_HCOIN; }, ev); if (end()) return ev; }
  }
  if (S.ground && !was) { ev.landed = true; fFire(S, 4, [](const Rule &r) { return r.when == FW_HGROUND; }, ev); if (end()) return ev; }
  fFire(S, 5, [&](const Rule &r) { return r.when == FW_EVERYN && r.n > 0 && S.steps % (r.n * 20) == 0; }, ev); if (end()) return ev;   // 6 time
  fFire(S, 6, [&](const Rule &r) { return r.when == FW_SCORE ? (score0 < r.n && S.score >= r.n) : r.when == FW_LIVES ? (lives0 > 0 && S.lives == 0) : false; }, ev);   // 7 checks
  ev.scoreGain = S.score - score0;
  return ev;
}
static String fKey(const FState &S) {
  String k; k.reserve(300);
  k += S.y; k += '|'; k += S.vy; k += '|'; k += S.score; k += '|'; k += S.lives; k += '|'; k += S.speed; k += '|'; k += S.gap; k += '|'; k += S.nextPipe; k += '|'; k += S.lastGy; k += '|';
  k += S.ground ? '1' : '0'; k += S.air; k += '|'; k += S.over ? '1' : '0'; k += S.won ? '1' : '0'; k += '|'; k += S.steps; k += '|';
  for (int i = 0; i < S.np; i++) { const FPipe &q = S.p[i]; if (i) k += ';'; k += q.x; k += ','; k += q.gy; k += ','; k += q.gap; k += ','; k += q.passed ? '1' : '0'; k += q.hit ? '1' : '0'; k += q.coin < 0 ? 'n' : q.coin ? 't' : 'c'; }
  return k;
}
