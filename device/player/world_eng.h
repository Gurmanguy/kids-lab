// Kids Lab player · the 2.0 world engine: runs a kid's block program (template "world"), a line-by-line port of studio/engine.js.
// One step: (start, once) → swipe or tap handlers → every-step handlers → timers → touches (each pair once). The check page proves it.
#pragma once
#include "common.h"
#include <ArduinoJson.h>

static const int WW = 20, WHT = 11, WRATE = 5, WLOOP_MAX = 200, WOPS_MAX = 20000, WN_MAX = 900, WH_MAX = 32, WS_POOL = 256, WTRAIL = 60, WVARS = 16, WTEXT = 16;
enum { WK_PLAYER, WK_FOOD, WK_WALL, WK_ENEMY, WK_COIN, WK_TAIL, WK_SELF = 6, WK_OTHER = 7 };
static const char *WKIND[] = {"player", "food", "wall", "enemy", "coin", "tail", "self", "other"};
static const char WKCH[] = {'p', 'f', 'w', 'e', 'c'};
enum { WD_UP, WD_DOWN, WD_LEFT, WD_RIGHT, WD_SWIPE, WD_RANDOM };
static const char *WDIRN[] = {"up", "down", "left", "right", "swipe", "random"};
static const int8_t WDX[4] = {0, 0, -1, 1}, WDY[4] = {-1, 1, 0, 0}; static const uint8_t WOPP[4] = {WD_DOWN, WD_UP, WD_RIGHT, WD_LEFT};
static const char *WBG[] = {"jungle", "desert", "neon", "space"};
enum { WE_START, WE_STEP, WE_EVERY, WE_SWIPE, WE_TAP, WE_TOUCH };
static const char *WEVN[] = {"start", "step", "every", "swipe", "tap", "touch"};
// values (expressions) and statements share one node pool
enum { O_NUM, O_BOOL, O_TEXT, O_JOIN, O_VAR, O_SCORE, O_LIVES, O_COUNT, O_RAND, O_ARITH, O_CMP, O_AND, O_OR, O_NOT, O_TOUCHING, O_POSX, O_POSY, O_TAPX, O_TAPY,
       S_BG, S_CREATE, S_CREATERAND, S_DIR, S_FORWARD, S_GORAND, S_REMOVE, S_TAIL, S_SETXY, S_CHANGEXY, S_SPEED, S_SCORE, S_LIVES, S_SETVAR, S_CHANGEVAR, S_SAY, S_OVER, S_WIN, S_IF, S_CASE, S_REPEAT, S_WHILE };
struct WN { uint8_t op, f1, f2; int32_t v; int16_t a, b, c, body, els, next; };   // f1: kind/sel/o/axis, f2: dir/kind B/until
struct WHd { uint8_t ev, a, b; int16_t n, body; };
struct WProg { WHd h[WH_MAX]; int nh; WN n[WN_MAX]; int nn; int nvars; bool hasArt[5]; uint16_t art[5][144]; };

// ---------- the file's program → nodes
static int wdIdx(const char *s, const char *const *list, int n) { if (!s) return -1; for (int i = 0; i < n; i++) if (!strcmp(s, list[i])) return i; return -1; }
static int wdNode(WProg &P) { if (P.nn >= WN_MAX) return -1; WN &x = P.n[P.nn]; memset(&x, 0, sizeof x); x.a = x.b = x.c = x.body = x.els = x.next = -1; return P.nn++; }
static int wdExpr(WProg &P, JsonVariantConst e);
static int wdList(WProg &P, JsonArrayConst a);
static const char *EOPS[] = {"num", "bool", "text", "join", "var", "score", "lives", "count", "rand", "arith", "cmp", "and", "or", "not", "touching", "posX", "posY", "tapX", "tapY"};
static const char *SOPS[] = {"bg", "create", "createRand", "dir", "forward", "goRand", "remove", "tail", "setXY", "changeXY", "speed", "score", "lives", "setVar", "changeVar", "say", "over", "win", "if", "case", "repeat", "while"};
static const char *ARITH[] = {"+", "-", "*", "/", "%"}; static const char *CMPS[] = {"=", "!=", "<", "<=", ">", ">="};
static int wdSel(const char *s) { int k = wdIdx(s, WKIND, 8); return k < 0 ? 0 : k; }
static int wdExpr(WProg &P, JsonVariantConst e) {
  if (e.isNull()) return -1; int op = wdIdx(e["op"] | "", EOPS, 19); if (op < 0) return -2; int i = wdNode(P); if (i < 0) return -2; WN &x = P.n[i]; x.op = op;
  switch (op) {
    case O_NUM: x.v = e["v"] | 0; break; case O_BOOL: x.v = (e["v"] | false) ? 1 : 0; break;
    case O_TEXT: case O_VAR: x.v = e["i"] | 0; break;
    case O_COUNT: x.f1 = wdSel(e["kind"]); break;
    case O_RAND: case O_JOIN: case O_AND: case O_OR: { int a = wdExpr(P, e["a"]), b = wdExpr(P, e["b"]); P.n[i].a = a; P.n[i].b = b; break; }
    case O_ARITH: case O_CMP: { int a = wdExpr(P, e["a"]), b = wdExpr(P, e["b"]); P.n[i].a = a; P.n[i].b = b; P.n[i].f1 = std::max(0, op == O_ARITH ? wdIdx(e["o"], ARITH, 5) : wdIdx(e["o"], CMPS, 6)); break; }
    case O_NOT: { int a = wdExpr(P, e["a"]); P.n[i].a = a; break; }
    case O_TOUCHING: x.f1 = wdSel(e["a"]); x.f2 = wdSel(e["b"]); break;
    case O_POSX: case O_POSY: x.f1 = wdSel(e["sel"]); break;
  }
  return i;
}
static int wdStmt(WProg &P, JsonObjectConst s) {
  int op = wdIdx(s["op"] | "", SOPS, 22); if (op < 0) return -2; int i = wdNode(P); if (i < 0) return -2; P.n[i].op = S_BG + op; int o = S_BG + op;
  auto E = [&](const char *k) { return wdExpr(P, s[k]); };
  switch (o) {
    case S_BG: P.n[i].f1 = std::max(0, wdIdx(s["name"], WBG, 4)); break;
    case S_CREATE: { P.n[i].f1 = wdSel(s["kind"]); int a = E("x"), b = E("y"); P.n[i].a = a; P.n[i].b = b; break; }
    case S_CREATERAND: P.n[i].f1 = wdSel(s["kind"]); break;
    case S_DIR: P.n[i].f1 = wdSel(s["sel"]); P.n[i].f2 = std::max(0, wdIdx(s["dir"], WDIRN, 6)); break;
    case S_FORWARD: case S_GORAND: case S_REMOVE: P.n[i].f1 = wdSel(s["sel"]); break;
    case S_TAIL: { P.n[i].f1 = wdSel(s["sel"]); int a = E("n"); P.n[i].a = a; break; }
    case S_SETXY: { P.n[i].f1 = wdSel(s["sel"]); int a = E("x"), b = E("y"); P.n[i].a = a; P.n[i].b = b; break; }
    case S_CHANGEXY: { P.n[i].f1 = wdSel(s["sel"]); P.n[i].f2 = !strcmp(s["axis"] | "x", "y"); int a = E("n"); P.n[i].a = a; break; }
    case S_SPEED: case S_SCORE: case S_LIVES: { int a = E("n"); P.n[i].a = a; break; }
    case S_SETVAR: case S_CHANGEVAR: { P.n[i].v = s["i"] | 0; int a = E("v"); P.n[i].a = a; break; }
    case S_SAY: { int a = E("v"); P.n[i].a = a; break; }
    case S_REPEAT: { int a = E("n"); P.n[i].a = a; int b = wdList(P, s["body"]); P.n[i].body = b; break; }
    case S_WHILE: { P.n[i].f2 = (s["until"] | false) ? 1 : 0; int a = E("cond"); P.n[i].a = a; int b = wdList(P, s["body"]); P.n[i].body = b; break; }
    case S_IF: { int first = -1, last = -1;
      for (JsonObjectConst c : s["cases"].as<JsonArrayConst>()) { int k = wdNode(P); if (k < 0) return -2; P.n[k].op = S_CASE; int cd = wdExpr(P, c["cond"]); P.n[k].a = cd; int bd = wdList(P, c["body"]); P.n[k].body = bd;
        if (last < 0) first = k; else P.n[last].next = k; last = k; }
      P.n[i].a = first; if (!s["else"].isNull()) { int el = wdList(P, s["else"]); P.n[i].els = el; P.n[i].f2 = 1; } break; }
  }
  return i;
}
static int wdList(WProg &P, JsonArrayConst a) { int first = -1, last = -1; for (JsonObjectConst s : a) { int k = wdStmt(P, s); if (k < -1) return -2; if (k < 0) continue; if (last < 0) first = k; else P.n[last].next = k; last = k; } return first; }
// returns "" when fine
static const char *wdParse(JsonDocument &doc, WProg &P) {
  memset(&P, 0, sizeof(WProg)); P.nvars = std::min(WVARS, (int)(doc["vars"] | 0));
  for (JsonObjectConst h : doc["program"]["handlers"].as<JsonArrayConst>()) {
    if (P.nh >= WH_MAX) return "invalid"; WHd &H = P.h[P.nh]; int ev = wdIdx(h["ev"] | "", WEVN, 6); if (ev < 0) return "invalid";
    H.ev = ev; H.n = h["n"] | 0; H.a = wdSel(h["a"]); H.b = wdSel(h["b"]); int b = wdList(P, h["body"]); if (b < -1) return "invalid"; H.body = b; P.nh++; }
  // the kid's drawings: 144 RGB565 each, little end first; 0xF81F = nothing there
  JsonObjectConst art = doc["art"];
  for (int k = 0; k < 5; k++) { const char *d = art[WKIND[k]]; if (!d) continue; uint8_t raw[300]; size_t n = b64dec(d, raw, sizeof raw); if (n != 288) continue;
    for (int i = 0; i < 144; i++) P.art[k][i] = raw[i * 2] | (raw[i * 2 + 1] << 8); P.hasArt[k] = true; }
  return "";
}

// ---------- the world while it runs
struct WdSpr { int id; uint8_t kind, dir, tail, tn; int8_t x, y; bool alive; int8_t tx[WTRAIL], ty[WTRAIL]; };
struct WdVal { bool txt; int n; uint8_t ns; uint8_t sk[8]; int16_t sv[8]; };   // a number, or a text made of pieces (a picture of Hebrew, or a number)
struct WdCtx { int self, other, swipe, tapx, tapy; };
struct WdState { WdSpr pool[WS_POOL]; int order[WS_POOL]; int n, nextSlot; int vars[WVARS]; int score, lives, speed, steps, ops, bg, nextId; bool over, won, started; uint32_t rng;
  bool msgNew; WdVal msg; };
struct WdEv { bool moved, scored, over, win, msg; int touches; uint8_t touchA[8], touchB[8]; };
static const WProg *WP = nullptr;
static inline uint32_t wdRnd(WdState &S) { return xorshift(S.rng); }
static void wdNewWorld(WdState &S, uint32_t seed) { memset(&S, 0, sizeof S); S.rng = seed ? seed : 2026; S.lives = 3; S.speed = 5; S.nextId = 1; }
static inline void wdWrap(int &x, int &y) { x = ((x % WW) + WW) % WW; y = ((y % WHT) + WHT) % WHT; }
static bool wdOnTrail(const WdSpr &s, int x, int y) { for (int i = 0; i < s.tn; i++) if (s.tx[i] == x && s.ty[i] == y) return true; return false; }
static void wdFree(WdState &S, int &fx, int &fy) {
  for (int k = 0; k < 400; k++) { int x = wdRnd(S) % WW, y = wdRnd(S) % WHT; bool used = false;
    for (int i = 0; i < S.n && !used; i++) { const WdSpr &s = S.pool[S.order[i]]; if ((s.x == x && s.y == y) || wdOnTrail(s, x, y)) used = true; }
    if (!used) { fx = x; fy = y; return; } }
  fx = 0; fy = 0;
}
static int wdSpawn(WdState &S, int kind, int x, int y) {
  if (S.n >= WS_POOL - 8) return -1; int slot = -1;
  for (int k = 0; k < WS_POOL; k++) { int c = (S.nextSlot + k) % WS_POOL; if (!S.pool[c].alive) { slot = c; break; } } if (slot < 0) return -1;
  S.nextSlot = (slot + 1) % WS_POOL; WdSpr &s = S.pool[slot]; memset(&s, 0, sizeof s); s.alive = true; s.id = S.nextId++; s.kind = kind; s.x = x; s.y = y; s.dir = WD_RIGHT;
  S.order[S.n++] = slot; return slot;
}
static void wdKill(WdState &S, int slot) { int k = -1; for (int i = 0; i < S.n; i++) if (S.order[i] == slot) k = i; if (k < 0) return; S.pool[slot].alive = false; for (int i = k; i < S.n - 1; i++) S.order[i] = S.order[i + 1]; S.n--; }
// the sprites a block means, in the world's order
static int wdSelect(WdState &S, int sel, const WdCtx &c, int *out) {
  if (sel == WK_SELF) { if (c.self >= 0) { out[0] = c.self; return 1; } return 0; }
  if (sel == WK_OTHER) { if (c.other >= 0) { out[0] = c.other; return 1; } return 0; }
  int n = 0; for (int i = 0; i < S.n; i++) if (S.pool[S.order[i]].kind == sel) out[n++] = S.order[i]; return n;
}
static WdVal wdNum(int n) { WdVal v; memset(&v, 0, sizeof v); v.n = n; return v; }
static int wdTruth(const WdVal &v) { return v.txt ? (v.ns > 0) : (v.n != 0); }
static WdVal wdVal(WdState &S, int e, const WdCtx &c);
static int wdInt(WdState &S, int e, const WdCtx &c) { WdVal v = wdVal(S, e, c); return v.txt ? 0 : v.n; }
static WdVal wdVal(WdState &S, int e, const WdCtx &c) {
  if (e < 0) return wdNum(0); S.ops++; const WN &x = WP->n[e];
  switch (x.op) {
    case O_NUM: return wdNum(x.v); case O_BOOL: return wdNum(x.v ? 1 : 0);
    case O_TEXT: { WdVal v = wdNum(0); v.txt = true; v.ns = 1; v.sk[0] = 0; v.sv[0] = x.v; return v; }
    case O_JOIN: { WdVal a = wdVal(S, x.a, c), b = wdVal(S, x.b, c), r = wdNum(0); r.txt = true;
      for (const WdVal *p : {&a, &b}) { if (p->txt) { for (int i = 0; i < p->ns && r.ns < 8; i++) { r.sk[r.ns] = p->sk[i]; r.sv[r.ns++] = p->sv[i]; } } else if (r.ns < 8) { r.sk[r.ns] = 1; r.sv[r.ns++] = p->n; } }
      return r; }
    case O_VAR: return wdNum(x.v >= 0 && x.v < WVARS ? S.vars[x.v] : 0);
    case O_SCORE: return wdNum(S.score); case O_LIVES: return wdNum(S.lives);
    case O_COUNT: { int n = 0; for (int i = 0; i < S.n; i++) if (S.pool[S.order[i]].kind == x.f1) n++; return wdNum(n); }
    case O_RAND: { int a = wdInt(S, x.a, c), b = wdInt(S, x.b, c), lo = std::min(a, b), hi = std::max(a, b); return wdNum(lo + (int)(wdRnd(S) % (uint32_t)(hi - lo + 1))); }
    case O_ARITH: { int a = wdInt(S, x.a, c), b = wdInt(S, x.b, c);
      switch (x.f1) { case 0: return wdNum(a + b); case 1: return wdNum(a - b); case 2: return wdNum(a * b); case 3: return wdNum(b ? a / b : 0); case 4: return wdNum(b ? ((a % b) + b) % b : 0); } return wdNum(0); }
    case O_CMP: { int a = wdInt(S, x.a, c), b = wdInt(S, x.b, c);
      switch (x.f1) { case 0: return wdNum(a == b); case 1: return wdNum(a != b); case 2: return wdNum(a < b); case 3: return wdNum(a <= b); case 4: return wdNum(a > b); default: return wdNum(a >= b); } }
    case O_AND: return wdNum(wdTruth(wdVal(S, x.a, c)) && wdTruth(wdVal(S, x.b, c)));
    case O_OR: return wdNum(wdTruth(wdVal(S, x.a, c)) || wdTruth(wdVal(S, x.b, c)));
    case O_NOT: return wdNum(!wdTruth(wdVal(S, x.a, c)));
    case O_TOUCHING: { for (int i = 0; i < S.n; i++) { const WdSpr &a = S.pool[S.order[i]]; if (a.kind != x.f1) continue;
        for (int j = 0; j < S.n; j++) { const WdSpr &b = S.pool[S.order[j]];
          if (x.f2 == WK_TAIL) { if (wdOnTrail(b, a.x, a.y)) return wdNum(1); } else if (&a != &b && b.kind == x.f2 && b.x == a.x && b.y == a.y) return wdNum(1); } }
      return wdNum(0); }
    case O_POSX: case O_POSY: { int sel[WS_POOL]; int n = wdSelect(S, x.f1, c, sel); if (!n) return wdNum(0); return wdNum(x.op == O_POSX ? S.pool[sel[0]].x : S.pool[sel[0]].y); }
    case O_TAPX: return wdNum(c.tapx >= 0 ? c.tapx : 0); case O_TAPY: return wdNum(c.tapy >= 0 ? c.tapy : 0);
  }
  return wdNum(0);
}
static void wdRun(WdState &S, int st, const WdCtx &c, WdEv &ev) {
  for (; st >= 0; st = WP->n[st].next) {
    if (S.over || S.won || S.ops > WOPS_MAX) return; S.ops++; const WN &x = WP->n[st]; int sel[WS_POOL];
    switch (x.op) {
      case S_BG: S.bg = x.f1; break;
      case S_CREATE: { int px = wdInt(S, x.a, c), py = wdInt(S, x.b, c); wdWrap(px, py); wdSpawn(S, x.f1, px, py); break; }
      case S_CREATERAND: { int px, py; wdFree(S, px, py); wdSpawn(S, x.f1, px, py); break; }
      case S_DIR: { int n = wdSelect(S, x.f1, c, sel); for (int k = 0; k < n; k++) { WdSpr &s = S.pool[sel[k]]; int d = x.f2;
          if (d == WD_SWIPE) d = c.swipe; else if (d == WD_RANDOM) d = wdRnd(S) % 4;
          if (d >= 0 && d < 4 && !(s.tail > 0 && d == WOPP[s.dir])) s.dir = d; } break; }
      case S_FORWARD: { int n = wdSelect(S, x.f1, c, sel); for (int k = 0; k < n; k++) { WdSpr &s = S.pool[sel[k]];
          if (s.tail > 0) { for (int i = std::min((int)s.tn, WTRAIL - 1); i > 0; i--) { s.tx[i] = s.tx[i - 1]; s.ty[i] = s.ty[i - 1]; } s.tx[0] = s.x; s.ty[0] = s.y; s.tn = std::min(WTRAIL, s.tn + 1); }
          int nx = s.x + WDX[s.dir], ny = s.y + WDY[s.dir]; wdWrap(nx, ny); s.x = nx; s.y = ny; s.tn = std::min(s.tn, s.tail); ev.moved = true; } break; }
      case S_GORAND: { int n = wdSelect(S, x.f1, c, sel); for (int k = 0; k < n; k++) { int fx, fy; wdFree(S, fx, fy); S.pool[sel[k]].x = fx; S.pool[sel[k]].y = fy; } break; }
      case S_REMOVE: { int n = wdSelect(S, x.f1, c, sel); for (int k = 0; k < n; k++) wdKill(S, sel[k]); break; }
      case S_TAIL: { int n = wdSelect(S, x.f1, c, sel); for (int k = 0; k < n; k++) { WdSpr &s = S.pool[sel[k]]; s.tail = std::max(0, std::min(WTRAIL, wdInt(S, x.a, c))); s.tn = std::min(s.tn, s.tail); } break; }
      case S_SETXY: { int n = wdSelect(S, x.f1, c, sel); for (int k = 0; k < n; k++) { int px = wdInt(S, x.a, c), py = wdInt(S, x.b, c); wdWrap(px, py); S.pool[sel[k]].x = px; S.pool[sel[k]].y = py; } break; }
      case S_CHANGEXY: { int n = wdSelect(S, x.f1, c, sel); for (int k = 0; k < n; k++) { WdSpr &s = S.pool[sel[k]]; int d = wdInt(S, x.a, c), px = s.x + (x.f2 ? 0 : d), py = s.y + (x.f2 ? d : 0); wdWrap(px, py); s.x = px; s.y = py; } break; }
      case S_SPEED: S.speed = std::max(1, std::min(10, wdInt(S, x.a, c))); break;
      case S_SCORE: S.score = std::max(0, std::min(9999, S.score + wdInt(S, x.a, c))); ev.scored = true; break;
      case S_LIVES: S.lives = std::max(0, std::min(99, S.lives + wdInt(S, x.a, c))); break;
      case S_SETVAR: if (x.v >= 0 && x.v < WVARS) S.vars[x.v] = wdInt(S, x.a, c); break;
      case S_CHANGEVAR: if (x.v >= 0 && x.v < WVARS) S.vars[x.v] += wdInt(S, x.a, c); break;
      case S_SAY: { WdVal v = wdVal(S, x.a, c); if (!v.txt) { WdVal t = wdNum(0); t.txt = true; t.ns = 1; t.sk[0] = 1; t.sv[0] = v.n; v = t; } S.msg = v; S.msgNew = true; ev.msg = true; break; }
      case S_OVER: S.over = true; ev.over = true; break;
      case S_WIN: S.won = true; ev.win = true; break;
      case S_IF: { bool done = false; for (int k = x.a; k >= 0; k = WP->n[k].next) { if (wdTruth(wdVal(S, WP->n[k].a, c))) { wdRun(S, WP->n[k].body, c, ev); done = true; break; } }
        if (!done && x.f2) wdRun(S, x.els, c, ev); break; }
      case S_REPEAT: { int n = std::max(0, std::min(WLOOP_MAX, wdInt(S, x.a, c))); for (int i = 0; i < n && !S.over && !S.won; i++) wdRun(S, x.body, c, ev); break; }
      case S_WHILE: { for (int k = 0; k < WLOOP_MAX && !S.over && !S.won && (wdTruth(wdVal(S, x.a, c)) != 0) != (x.f2 != 0); k++) wdRun(S, x.body, c, ev); break; }
    }
  }
}
// input: -1 nothing, 0..3 a swipe, 100 + y*20 + x a tap on that tile
static WdEv wdStep(WdState &S, int input) {
  WdEv ev; memset(&ev, 0, sizeof ev); if (S.over || S.won) return ev; S.ops = 0;
  WdCtx c0 = {-1, -1, -1, -1, -1};
  if (!S.started) { S.started = true; for (int i = 0; i < WP->nh; i++) if (WP->h[i].ev == WE_START) wdRun(S, WP->h[i].body, c0, ev); }
  if (input >= 0 && input < 4) { WdCtx c = c0; c.swipe = input; for (int i = 0; i < WP->nh; i++) if (WP->h[i].ev == WE_SWIPE) wdRun(S, WP->h[i].body, c, ev); }
  if (input >= 100) { WdCtx c = c0; c.tapx = (input - 100) % WW; c.tapy = (input - 100) / WW; for (int i = 0; i < WP->nh; i++) if (WP->h[i].ev == WE_TAP) wdRun(S, WP->h[i].body, c, ev); }
  for (int i = 0; i < WP->nh; i++) { if (S.over || S.won) break; if (WP->h[i].ev == WE_STEP) wdRun(S, WP->h[i].body, c0, ev); }
  S.steps++;
  for (int i = 0; i < WP->nh; i++) { const WHd &h = WP->h[i]; if (h.ev != WE_EVERY) continue; int n = std::max(1, (int)h.n); if (!S.over && !S.won && S.steps % (n * WRATE) == 0) wdRun(S, h.body, c0, ev); }
  bool anyTouch = false; for (int i = 0; i < WP->nh; i++) if (WP->h[i].ev == WE_TOUCH) anyTouch = true;
  if (anyTouch) { static int snap[WS_POOL]; int ns = S.n; memcpy(snap, S.order, sizeof(int) * ns);
    auto alive = [&](int slot) { for (int i = 0; i < S.n; i++) if (S.order[i] == slot) return true; return false; };
    for (int ia = 0; ia < ns; ia++) for (int ib = 0; ib < ns; ib++) { if (S.over || S.won) break; int A = snap[ia], B = snap[ib]; if (!alive(A)) continue;
      const WdSpr &a = S.pool[A], &b = S.pool[B]; int kinds[2], others[2], nk = 0;
      if (A != B && b.x == a.x && b.y == a.y && alive(B)) { kinds[nk] = b.kind; others[nk++] = B; }
      if (wdOnTrail(b, a.x, a.y)) { kinds[nk] = WK_TAIL; others[nk++] = B; }
      for (int k = 0; k < nk; k++) for (int i = 0; i < WP->nh; i++) { const WHd &h = WP->h[i];
        if (h.ev == WE_TOUCH && h.a == a.kind && h.b == kinds[k]) { if (ev.touches < 8) { ev.touchA[ev.touches] = a.kind; ev.touchB[ev.touches] = kinds[k]; } ev.touches++; WdCtx c = c0; c.self = A; c.other = others[k]; wdRun(S, h.body, c, ev); } } } }
  return ev;
}
// studio/engine.js stateKey(), character for character (all ASCII)
static String wdKey(const WdState &S) {
  String k; k.reserve(2000); k += S.steps; k += '|'; k += S.score; k += '|'; k += S.lives; k += "|sp"; k += S.speed; k += '|'; k += S.over ? '1' : '0'; k += S.won ? '1' : '0'; k += '|'; k += WBG[S.bg]; k += '|';
  for (int i = 0; i < WP->nvars; i++) { if (i) k += ','; k += S.vars[i]; } k += '|';
  for (int i = 0; i < S.n; i++) { const WdSpr &s = S.pool[S.order[i]]; if (i) k += '/'; k += s.id; k += WKCH[s.kind]; k += (int)s.x; k += ','; k += (int)s.y; k += WDIRN[s.dir][0]; k += (int)s.tail; k += ':';
    for (int t = 0; t < s.tn; t++) { if (t) k += ';'; k += (int)s.tx[t]; k += ','; k += (int)s.ty[t]; } }
  return k;
}
