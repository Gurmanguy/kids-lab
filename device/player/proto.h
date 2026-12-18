// Kids Lab player · USB protocol (contracts/usb-protocol.md): one JSON line per message, one request at a time.
// Plus "sim": runs a stored game with given inputs, no screen, and returns state fingerprints (the parity test, A2).
#pragma once
#include "menu.h"

static char line[1400]; static int lineN = 0;
static uint8_t *rx = nullptr; static int rxSize = 0, rxNext = 0; static uint32_t rxCrc = 0, rxAt = 0; static String rxId = ""; static bool receiving = false;
static Screen beforeRecv = SC_MENU; static bool liveRx = false;   // a live send from the 2.0 studio: no receive screens, the world restarts with a short note

static void reply(JsonDocument &d) { serializeJson(d, Serial); Serial.print('\n'); }
static void err(const char *code) { JsonDocument d; d["t"] = "err"; d["code"] = code; reply(d); }
static void abortRecv(bool show) { receiving = false; rxSize = rxNext = 0; if (show) enterFail(); }

static void cmdSim(JsonDocument &q) {
  Game *g = findItem(q["id"] | ""); if (!g) { err("unknown"); return; }
  const char *in = q["inputs"] | ""; int every = q["every"] | 25, n = strlen(in);
  JsonDocument d; d["t"] = "simr"; d["id"] = g->id; JsonArray hs = d["hashes"].to<JsonArray>();
  if (g->snake) { const Game *keep = SG; SG = g; static SState S; sNew(S, g->seed);
    for (int i = 1; i <= n; i++) { char c = in[i - 1]; int inp = c == 'u' ? UP : c == 'd' ? DOWN : c == 'l' ? LEFT : c == 'r' ? RIGHT : -1; sStep(S, inp); if (i % every == 0) hs.add(fnv(sKey(S).c_str())); }
    d["score"] = S.score; d["key"] = sKey(S); SG = keep; }
  else if (g->tpl == T_WORLD) { const WProg *keep = WP; WP = g->wp; static WdState S; wdNewWorld(S, g->seed); int i = 0;   // inputs: '.', u d l r (a swipe), t + 3 digits (a tap on tile y*20+x)
    for (int k = 0; k < n; k++) { char c = in[k]; int inp = -1; if (c == 'u') inp = 0; else if (c == 'd') inp = 1; else if (c == 'l') inp = 2; else if (c == 'r') inp = 3;
      else if (c == 't' && k + 3 < n + 1) { inp = 100 + (in[k + 1] - '0') * 100 + (in[k + 2] - '0') * 10 + (in[k + 3] - '0'); k += 3; }
      wdStep(S, inp); i++; if (i % every == 0) hs.add(fnv(wdKey(S).c_str())); }
    d["score"] = S.score; d["key"] = wdKey(S); WP = keep; }
  else if (g->tpl == T_FLY) { const Game *keep = FG; FG = g; static FState S; fNew(S, g->seed);
    for (int i = 1; i <= n; i++) { fStep(S, in[i - 1] == 't'); if (i % every == 0) hs.add(fnv(fKey(S).c_str())); }
    d["score"] = S.score; d["key"] = fKey(S); FG = keep; }
  else { const Game *keep = WG; WG = g; static WState S; wNew(S, g->seed);
    for (int i = 1; i <= n; i++) { char c = in[i - 1]; int inp = (c >= 'a' && c < 'a' + WHOLES) ? c - 'a' : -1; wStep(S, inp); if (i % every == 0) hs.add(fnv(wKey(S).c_str())); }
    d["score"] = S.score; d["key"] = wKey(S); WG = keep; }
  reply(d);
}
static void handle(const char *ln, int n) {
  JsonDocument q; if (deserializeJson(q, ln, n)) { err("invalid"); return; }
  const char *t = q["t"] | "";
  if (!strcmp(t, "hello")) { JsonDocument d; d["t"] = "hello"; d["device"] = "waveshare-s3-lcd5-800x480"; d["profile"] = 1; d["fw"] = FW; d["version"] = FW_VERSION;
    d["formats"].to<JsonArray>().add(1); JsonObject tp = d["templates"].to<JsonObject>(); tp["snake"] = 1; tp["whack"] = 1; tp["fly"] = 1; tp["world"] = 1;
    d["games"] = nItems; d["free"] = MAXG - nItems; d["sd"] = sdOk; reply(d); return; }
  if (!strcmp(t, "bench")) { Game *g = nullptr; for (int i = 0; i < nItems; i++) if (items[i].tpl == T_FLY) { g = &items[i]; break; }
    if (!g) { err("unknown"); return; } openGame(g->id); fStarted = true; fLast = millis(); fDrawAll(); fBench = true; bStart = millis(); bFrames = bSum = bMax = 0; bVs0 = vsyncs;
    JsonDocument d; d["t"] = "benching"; reply(d); return; }
  if (!strcmp(t, "list")) { JsonDocument d; d["t"] = "list"; JsonArray a = d["games"].to<JsonArray>(); for (int i = 0; i < nItems; i++) { JsonObject o = a.add<JsonObject>(); o["id"] = items[i].id; o["template"] = items[i].snake ? "snake" : items[i].tpl == T_FLY ? "fly" : items[i].tpl == T_WORLD ? "world" : "whack"; } reply(d); return; }
  if (!strcmp(t, "put")) {
    const char *id = q["id"] | ""; int size = q["size"] | 0;
    if (!sdOk) { err("busy"); return; }
    if (size <= 0 || size > FILEMAX || !*id) { err("invalid"); return; }
    if (!findItem(id) && nItems >= MAXG) { err("full"); return; }
    rxId = id; rxSize = size; rxNext = 0; rxCrc = q["crc"] | 0u; rxAt = millis(); receiving = true; liveRx = q["live"] | false;
    if (liveRx) liveAt = millis(); else if (screen != SC_RECV) { beforeRecv = screen; enterRecv(); }
    JsonDocument d; d["t"] = "ready"; reply(d); return; }
  if (!strcmp(t, "chunk")) {
    if (!receiving) { err("invalid"); return; }
    int i = q["i"] | -1; const char *data = q["data"] | "";
    if (i == rxNext - 1) { JsonDocument d; d["t"] = "ack"; d["i"] = i; reply(d); return; }   // a retry of the last chunk
    if (i != rxNext) { err("invalid"); return; }
    size_t got = b64dec(data, rx + i * 512, 600); if (got == (size_t)-1 || i * 512 + (int)got > rxSize) { err("invalid"); return; }
    rxNext++; rxAt = millis(); if (!liveRx) recvProgress((float)std::min(rxSize, rxNext * 512) / rxSize);
    JsonDocument d; d["t"] = "ack"; d["i"] = i; reply(d); return; }
  if (!strcmp(t, "done")) {
    if (!receiving) { err("invalid"); return; }
    receiving = false;
    if (crc32(rx, rxSize) != rxCrc) { err("crc"); if (!liveRx) enterFail(); return; }
    static Game check; const char *bad = parseGame((const char *)rx, rxSize, check, false); freeGame(check);
    if (*bad) { err(bad); if (!liveRx) enterFail(); return; }
    if (strcmp(check.id, rxId.c_str())) { err("invalid"); if (!liveRx) enterFail(); return; }
    if (liveRx) {   // 2.0 live: save, and show the new version at once (the drawing the platform sent wins: it has every stroke)
      if (!writeFile(rxId, rx, rxSize)) { err("busy"); return; } SD_MMC.remove("/games/" + rxId + ".art"); toFront(rxId); saveOrder(); loadItems(); liveAt = millis(); liveId = rxId;
      JsonDocument d; d["t"] = "saved"; d["id"] = rxId; d["updated"] = true; d["games"] = nItems; reply(d);
      Game *g = findItem(rxId.c_str()); if (!g) return;
      if (screen == SC_DRAW && WG2 && !strcmp(WG2->id, g->id)) { WG2 = g; WP = g->wp; return; }
      current = g; screen = SC_PLAY; worldReplaced(g); return; }
    bool updated = SD_MMC.exists(path(rxId));
    if (!writeFile(rxId, rx, rxSize)) { err("busy"); enterFail(); return; }   // the receive screen is still and stays up while writing
    toFront(rxId); saveOrder(); loadItems();
    tagUpdated = updated;
    JsonDocument d; d["t"] = "saved"; d["id"] = rxId; d["updated"] = updated; d["games"] = nItems; reply(d);
    gotId = rxId; gotPendUpd = updated; gotPending = true; return; }   // the check screen comes when the bar has finished (recvTick)
  if (!strcmp(t, "delete")) { const char *id = q["id"] | ""; mConfirm = -1; deleteGame(id);
    JsonDocument d; d["t"] = "deleted"; d["id"] = id; reply(d); if (screen == SC_MENU) openMenu(nullptr); return; }
  if (!strcmp(t, "sim")) { cmdSim(q); return; }
  if (!strcmp(t, "ping")) { liveAt = millis(); JsonDocument d; d["t"] = "pong"; d["screen"] = screen == SC_DRAW ? "draw" : screen == SC_PLAY ? "play" : "menu"; if (screen == SC_PLAY || screen == SC_DRAW) d["id"] = current ? current->id : ""; reply(d); return; }
  if (!strcmp(t, "draw")) {   // the platform asks: open drawing for this sprite, on this world
    Game *g = findItem(q["id"] | ""); int k = wdIdx(q["kind"] | "player", WKIND, 5); if (!g || g->tpl != T_WORLD) { err("unknown"); return; }
    liveAt = millis(); if (!(screen == SC_PLAY && current == g)) { current = g; screen = SC_PLAY; worldOpen(g, g->seed); } drawOpen(k < 0 ? 0 : k);
    JsonDocument d; d["t"] = "drawing"; d["kind"] = WKIND[k < 0 ? 0 : k]; reply(d); return; }
  if (!strcmp(t, "artq")) {   // the drawings this screen has for a world (after drawing while the platform was away)
    Game *g = findItem(q["id"] | ""); JsonDocument d; d["t"] = "arts"; d["id"] = q["id"] | ""; JsonObject a = d["art"].to<JsonObject>();
    if (g && g->wp) for (int k = 0; k < 5; k++) if (g->wp->hasArt[k]) { char out[400]; size_t ol = 0; mbedtls_base64_encode((unsigned char *)out, sizeof out, &ol, (const unsigned char *)g->wp->art[k], 288); out[ol] = 0; a[WKIND[k]] = out; }
    reply(d); return; }
  err("invalid");
}
static void pollSerial() {
  while (Serial.available()) {
    char c = Serial.read(); if (c == '\r') continue;
    if (c != '\n') { if (lineN < (int)sizeof(line) - 1) line[lineN++] = c; continue; }
    line[lineN] = 0; int n = lineN; lineN = 0; if (n) handle(line, n);
  }
  if (receiving && millis() - rxAt > 6000) abortRecv(true);   // the cable was pulled in the middle
}
