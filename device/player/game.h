// Kids Lab player · the game file (contracts/game-format.md): parse and validate, the same checks as the platform.
#pragma once
#include "common.h"
#include "world_eng.h"

// ---------- ids. Order matters: the engines switch on these indexes.
static const char *SN_WHEN[] = {"press_up", "press_down", "press_left", "press_right", "food_dir_up", "food_dir_down", "food_dir_left", "food_dir_right",
                                "danger_ahead", "main_up", "main_down", "main_left", "main_right", "touch_food", "touch_obstacle", "touch_body", "every_step", "score_at", "length_at",
                                "start", "touch_wall", "every_n",   // these 3 are in the contract but the platform never sends them: accepted, never fire
                                "swipe", "var_at"};                    // 2.0: any swipe; the kid's own variable reaches N
static const uint8_t SN_PH[] = {0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 3, 4, 4, 255, 255, 255, 0, 4};
enum { SW_PU, SW_PD, SW_PL, SW_PR, SW_FU, SW_FD, SW_FL, SW_FR, SW_DANGER, SW_MU, SW_MD, SW_ML, SW_MR, SW_TFOOD, SW_TOBS, SW_TBODY, SW_EVERY, SW_SCORE, SW_LEN, SW_START, SW_WALL, SW_EVERYN, SW_SWIPE, SW_VARAT };
static const char *SN_DO[] = {"turn_up", "turn_down", "turn_left", "turn_right", "turn_safe", "score_add", "score_sub", "grow", "shrink", "food_new", "speed_up", "speed_down", "game_over", "win", "message", "turn_swipe", "var_add", "var_sub", "var_zero"};
enum { SD_TU, SD_TD, SD_TL, SD_TR, SD_TSAFE, SD_SADD, SD_SSUB, SD_GROW, SD_SHRINK, SD_FOOD, SD_SPEED, SD_SPEEDDN, SD_OVER, SD_WIN, SD_MSG, SD_TSWIPE, SD_VADD, SD_VSUB, SD_VZERO };
static const char *WH_WHEN[] = {"tap_mole", "tap_empty", "tap_gold", "tap_bomb", "mole_up", "mole_away", "every_n", "time_up", "score_at", "lives_at"};
static const uint8_t WH_PH[] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3};
enum { WW_TMOLE, WW_TEMPTY, WW_TGOLD, WW_TBOMB, WW_UP, WW_AWAY, WW_EVERY, WW_TIMEUP, WW_SCORE, WW_LIVES };
static const char *WH_DO[] = {"mole_hide", "mole_new", "score_add", "score_sub", "life_sub", "time_add", "faster", "message", "game_over", "win"};
enum { WD_HIDE, WD_NEW, WD_SADD, WD_SSUB, WD_LIFE, WD_TIME, WD_FASTER, WD_MSG, WD_OVER, WD_WIN };

static const char *FL_WHEN[] = {"tap", "every_step", "pass_pipe", "hit_pipe", "hit_ground", "hit_coin", "every_n", "score_at", "lives_at"};
static const uint8_t FL_PH[] = {0, 1, 3, 4, 4, 4, 5, 6, 6};   // phases: tap, every step, (the bird moves), pipes, touch, time, checks
enum { FW_TAP, FW_EVERY, FW_PASS, FW_HPIPE, FW_HGROUND, FW_HCOIN, FW_EVERYN, FW_SCORE, FW_LIVES };
static const char *FL_DO[] = {"gravity", "flap", "score_add", "life_sub", "faster", "narrow", "message", "game_over", "win"};
enum { FD_GRAV, FD_FLAP, FD_SADD, FD_LIFE, FD_FASTER, FD_NARROW, FD_MSG, FD_OVER, FD_WIN };
static const char *FL_ARENAS[] = {"sky", "sunset", "night", "sea"};
static const char *FL_CHARS[] = {"bird", "bee", "robot"};
enum { T_SNAKE, T_WHACK, T_FLY, T_WORLD };
static const char *SN_COLORS[] = {"cyan", "mint", "orange", "pink", "purple", "yellow"};
static const char *SN_FOODS[] = {"apple", "cherry", "diamond", "coin", "heart"};
static const char *SN_ARENAS[] = {"jungle", "desert", "neon", "space"};
static const char *WH_ARENAS[] = {"garden", "beach", "ship", "space"};
static const char *WH_CHARS[] = {"mole", "robot", "alien"};
static const char *TIER_IDS[] = {"easy", "medium", "hard"};

struct Act { uint8_t id; int16_t n; int8_t msg; };
struct Rule { uint8_t when, ph; int16_t n; uint8_t na, var; Act a[3]; };
struct Bits { uint16_t w = 0, h = 0; uint8_t *d = nullptr; };
static const int MAXMSG = 16;
struct Game {
  bool snake; uint8_t tpl; bool usesVars; char id[16]; uint32_t seed; Rule rules[24]; uint8_t nr;
  uint8_t arena, color, food, nobs; int8_t obs[20][2];                 // Snake design
  uint8_t warena, wchar, tier; bool pTime, pLives, pPeek, pSpec, pDouble;  // Whack design
  uint8_t farena, fchar; bool fPipes, fCoins, fLives;                    // the jumping bird design
  Bits title; Bits msg[MAXMSG]; uint8_t nmsg;
  WProg *wp;                                                            // 2.0 world: the program and the drawings (texts are msg[])
};
static void freeGame(Game &g) { if (g.title.d) free(g.title.d); for (int i = 0; i < g.nmsg; i++) if (g.msg[i].d) free(g.msg[i].d); g.title = Bits(); g.nmsg = 0; if (g.wp) { free(g.wp); g.wp = nullptr; } }
static int idx(const char *s, const char *const *list, int n) { if (!s) return -1; for (int i = 0; i < n; i++) if (!strcmp(s, list[i])) return i; return -1; }
#define NOF(a) (int)(sizeof(a) / sizeof(a[0]))
static bool loadBits(JsonVariantConst v, Bits &b) {
  int w = v["w"] | 0, h = v["h"] | 0; const char *d = v["d"]; if (w <= 0 || h <= 0 || w > 800 || h > 120 || !d) return false;
  size_t need = (size_t)((w + 7) / 8) * h; uint8_t *p = (uint8_t *)ps_malloc(need + 4); if (!p) return false;
  size_t n = b64dec(d, p, need + 4); if (n != need) { free(p); return false; }
  b.w = w; b.h = h; b.d = p; return true;
}
// returns "" when fine, else the contract's error code: "invalid" or "version"
static const char *parseGame(const char *json, size_t len, Game &g, bool images = true) {
  memset(&g, 0, sizeof(Game));
  JsonDocument doc; if (deserializeJson(doc, json, len)) return "invalid";
  if ((doc["formatVersion"] | 0) != 1 || (doc["templateVersion"] | 0) != 1) return "version";
  const char *tpl = doc["template"]; if (!tpl) return "invalid";
  if (!strcmp(tpl, "snake")) { g.snake = true; g.tpl = T_SNAKE; } else if (!strcmp(tpl, "whack")) g.tpl = T_WHACK; else if (!strcmp(tpl, "fly")) g.tpl = T_FLY; else if (!strcmp(tpl, "world")) g.tpl = T_WORLD; else return "version";
  if (g.tpl == T_WORLD) {   // 2.0: a world the kid built from blocks
    const char *id = doc["id"]; if (!id || strlen(id) < 1 || strlen(id) > 12) return "invalid"; strcpy(g.id, id); g.seed = doc["seed"] | 1u; if (!g.seed) g.seed = 1;
    g.wp = (WProg *)ps_malloc(sizeof(WProg)); if (!g.wp) return "invalid"; const char *e = wdParse(doc, *g.wp); if (*e) { free(g.wp); g.wp = nullptr; return e; }
    JsonObjectConst im = doc["img"]; if (!im.isNull()) { loadBits(im["title"], g.title); for (JsonVariantConst t : im["text"].as<JsonArrayConst>()) { if (g.nmsg >= MAXMSG) break; if (!loadBits(t, g.msg[g.nmsg])) g.msg[g.nmsg] = Bits(); g.nmsg++; } }
    return "";
  }
  const char *id = doc["id"]; if (!id || strlen(id) < 1 || strlen(id) > 12) return "invalid";
  for (const char *c = id; *c; c++) if (!((*c >= 'a' && *c <= 'z') || (*c >= '0' && *c <= '9') || *c == '-')) return "invalid";
  strcpy(g.id, id);
  const char *title = doc["title"]; if (!title || !*title) return "invalid";
  g.seed = doc["seed"] | 1u; if (!g.seed) g.seed = 1;
  JsonObjectConst d = doc["design"];
  if (g.snake) {
    int c = idx(d["snakeColor"], SN_COLORS, NOF(SN_COLORS)), f = idx(d["food"], SN_FOODS, NOF(SN_FOODS)), a = idx(d["arena"], SN_ARENAS, NOF(SN_ARENAS));
    g.color = c < 0 ? 0 : c; g.food = f < 0 ? 0 : f; g.arena = a < 0 ? 0 : a;
    JsonArrayConst ob = d["obstacles"]; if (ob.size() > 20) return "invalid";
    for (JsonArrayConst o : ob) { int x = o[0] | -1, y = o[1] | -1; if (x < 0 || x >= 20 || y < 0 || y >= 11 || y == 5) return "invalid"; g.obs[g.nobs][0] = x; g.obs[g.nobs][1] = y; g.nobs++; }
  } else if (g.tpl == T_FLY) {
    int a = idx(d["arena"], FL_ARENAS, NOF(FL_ARENAS)), ch = idx(d["character"], FL_CHARS, NOF(FL_CHARS));
    g.farena = a < 0 ? 0 : a; g.fchar = ch < 0 ? 0 : ch;
    JsonObjectConst p = d["play"]; g.fPipes = p["pipes"] | true; g.fCoins = p["coins"] | true; g.fLives = p["lives"] | true;
  } else {
    int a = idx(d["arena"], WH_ARENAS, NOF(WH_ARENAS)), ch = idx(d["character"], WH_CHARS, NOF(WH_CHARS)), t = idx(d["level"], TIER_IDS, 3);
    g.warena = a < 0 ? 0 : a; g.wchar = ch < 0 ? 0 : ch; g.tier = t < 0 ? 1 : t;
    JsonObjectConst p = d["play"];
    g.pTime = p["time"] | true; g.pLives = p["lives"] | true; g.pPeek = p["peekers"] | true; g.pSpec = p["specials"] | true; g.pDouble = p["doublePeek"] | true;
  }
  // message images first, so rules can point at them
  JsonObjectConst im = doc["img"];
  if (images && !im.isNull()) { loadBits(im["title"], g.title); for (JsonPairConst kv : im["msg"].as<JsonObjectConst>()) if (g.nmsg < MAXMSG && loadBits(kv.value(), g.msg[g.nmsg])) g.nmsg++; }
  JsonArrayConst rs = doc["rules"]; if (rs.size() > 24) return "invalid";
  JsonObjectConst msgObj = im["msg"];
  for (JsonObjectConst r : rs) {
    Rule &R = g.rules[g.nr]; const char *w = r["when"];
    int wi = g.snake ? idx(w, SN_WHEN, NOF(SN_WHEN)) : g.tpl == T_FLY ? idx(w, FL_WHEN, NOF(FL_WHEN)) : idx(w, WH_WHEN, NOF(WH_WHEN)); if (wi < 0) return "invalid";
    R.when = wi; R.ph = g.snake ? SN_PH[wi] : g.tpl == T_FLY ? FL_PH[wi] : WH_PH[wi]; R.n = r["n"] | 0; R.var = std::min(2, (int)(r["var"] | 0));
    if (g.snake && wi == SW_VARAT) g.usesVars = true;
    JsonArrayConst ds = r["do"]; if (ds.size() < 1 || ds.size() > 3) return "invalid";
    for (JsonArrayConst a : ds) {
      const char *ai = a[0]; int k = g.snake ? idx(ai, SN_DO, NOF(SN_DO)) : g.tpl == T_FLY ? idx(ai, FL_DO, NOF(FL_DO)) : idx(ai, WH_DO, NOF(WH_DO)); if (k < 0) return "invalid";
      Act &A = R.a[R.na++]; A.id = k; A.msg = -1; A.n = a[1].is<int>() ? (int)a[1] : 1;
      if (g.snake && k >= SD_VADD) { A.n = (int16_t)std::min(2, std::max(0, (int)A.n)); g.usesVars = true; }
      if ((g.snake && k == SD_MSG) || (g.tpl == T_WHACK && k == WD_MSG) || (g.tpl == T_FLY && k == FD_MSG)) { const char *txt = a[1]; int j = 0; if (txt && !msgObj.isNull()) for (JsonPairConst kv : msgObj) { if (!strcmp(kv.key().c_str(), txt)) { A.msg = j < g.nmsg ? j : -1; break; } j++; } }
    }
    g.nr++;
  }
  return "";
}
