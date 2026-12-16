# Builds the Kids Lab design system files: tokens, brand book, component previews, and the icon SVGs.
import io, json, os, sys
ROOT = os.path.dirname(os.path.abspath(__file__))
P = lambda *a: os.path.join(ROOT, "project", *a)
def w(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    io.open(path, "w", encoding="utf-8", newline="\n").write(text)

# ---------------- colors ----------------
CAT = {  # category -> color (same in both themes: white glyphs sit on them, all pass 4.5:1 with white)
    "event": "#b05a00", "loop": "#b05a00", "condition": "#157a55", "variable": "#a34f00", "list": "#c2410c",
    "random": "#8a4fd6", "time": "#0b6e7c", "order": "#5b3fe6", "move": "#1666b0", "keys": "#0b6e7c",
    "game": "#8a4fd6", "brain": "#c0392b", "design": "#0b7a7a", "end": "#c0392b", "win": "#157a55", "score": "#a34f00",
}
DEVICE = [("night", "#1F1B45"), ("night-light", "#2A2560"), ("white", "#FFFFFF"), ("ink", "#1D1B3A"), ("purple", "#6A4CFF"),
          ("cyan", "#12B5CB"), ("pink", "#FF5FA2"), ("mint", "#2BC48A"), ("orange", "#F2A33A"), ("red", "#E0435B"),
          ("blue", "#1C7ED6"), ("yellow", "#FFD84D"), ("green", "#2F9E44"), ("brown", "#8B5A2B"), ("gray", "#5C677D"), ("light-gray", "#D9DBF0")]

def tok(name, light, dark=None, usage=""):
    return {"name": name, "value": {"light": light, "dark": dark or light}, "usage": usage}

colors = [
    tok("bg", "#eef0fb", "#14122b", "Page background behind every panel."),
    tok("panel", "#ffffff", "#1d1a3d", "Cards and panels: goal, actions, game, Biti's bubble."),
    tok("ws", "#f6f7ff", "#18163a", "Build-area and quiet fills (memory chips, step note)."),
    tok("ink", "#1d1b3a", "#f1efff", "All body text and icons on panel and bg."),
    tok("muted", "#5d5a85", "#a8a4d6", "Labels, hints, secondary text on panel and bg (5.9:1 on panel)."),
    tok("line", "#d9dbf0", "#322e63", "Borders and dividers. Never text."),
    tok("accent", "#5b3fe6", "#8f7bff", "Primary UI accent: selected states, Biti's ring, focus of attention."),
    tok("accent-ink", "#ffffff", "#14122b", "Text on accent."),
    tok("go", "#157a55", "#157a55", "Run button and 'done' fills. White text on it is 5.3:1."),
    tok("good", "#157a55", "#2fae76", "Success messages and goal ticks."),
    tok("bad", "#c0392b", "#e0566e", "Failure messages. Pair with an icon, never color alone."),
    tok("flash", "#ffd84d", "#ffd84d", "The action running right now (yellow outline), changed values in game memory."),
    tok("question", "#0b6e7c", "#5fd3e3", "The predict-before-run question and its ? badge. Only for questions."),
    tok("night", "#1f1b45", "#1f1b45", "The mission (goal) card and the device frame. Same in both themes."),
]
for k, v in CAT.items():
    colors.append(tok("cat-" + k, v, v, f"Category color for {k} icons and action badges. White glyph on it."))
for i, c in enumerate(["#0b7a7a", "#b05a00", "#1666b0", "#b4245b"], 1):
    colors.append(tok(f"stage-{i}", c, c, f"Stage {i} group in the side rail: badge, name and level dots."))
VARS = {"x": "#c2410c", "y": "#1666b0", "direction": "#7048e8", "food-x": "#2b7a3b", "food-y": "#0b6e7c",
        "score": "#a34f00", "length": "#b4245b", "body-length": "#8a4fd6", "edge-x": "#5c677d", "edge-y": "#4a5468"}
for k, v in VARS.items():
    colors.append(tok("var-" + k, v, v, f"The fixed color of the variable '{k}' everywhere: tag, memory chip, code view."))
for n, h in DEVICE:
    colors.append(tok("device-" + n, h, h, "Device palette (16 colors). The only colors game content and device screens may use."))

tokens = {
    "name": "Kids Lab", "version": 1,
    "color": {"themes": [{"id": "light", "name": "Light"}, {"id": "dark", "name": "Dark"}], "tokens": colors},
    "type": {
        "fonts": [],
        "families": {"display": "\"Varela Round\", Rubik, system-ui, sans-serif", "body": "Rubik, system-ui, -apple-system, \"Segoe UI\", sans-serif", "mono": "ui-monospace, Consolas, Menlo, monospace"},
        "groups": [
            {"name": "Display", "family": "display", "styles": [
                {"name": "title-xl", "fontSize": "34px", "lineHeight": "40px", "fontWeight": 400, "sample": "סדנת הבונים", "usage": "Landing title only."},
                {"name": "title-l", "fontSize": "22px", "lineHeight": "28px", "fontWeight": 400, "sample": "אזור הבנייה", "usage": "Panel titles."},
                {"name": "title-m", "fontSize": "18px", "lineHeight": "24px", "fontWeight": 400, "sample": "המטרה", "usage": "Card titles, level name."}]},
            {"name": "Text", "family": "body", "styles": [
                {"name": "body-l", "fontSize": "17px", "lineHeight": "26px", "fontWeight": 500, "sample": "הראש עובר על האוכל ולא קורה כלום.", "usage": "The one-line mission."},
                {"name": "body", "fontSize": "15px", "lineHeight": "22px", "fontWeight": 400, "sample": "שנה נקודות ב-+1", "usage": "Default UI and action text."},
                {"name": "small", "fontSize": "13px", "lineHeight": "19px", "fontWeight": 400, "sample": "מוסיף 1 לנקודות.", "usage": "Tooltips and hints."},
                {"name": "label", "fontSize": "12px", "lineHeight": "16px", "fontWeight": 700, "sample": "חדש בשלב", "usage": "Group labels and chip names."}]},
            {"name": "Numbers", "family": "mono", "styles": [
                {"name": "value", "fontSize": "15px", "lineHeight": "20px", "fontWeight": 700, "sample": "x = 11", "usage": "Variable values and coordinates (tabular)."}]},
        ]},
    "spacing": {"tokens": [
        {"name": "space-1", "value": "4px", "usage": "Inside chips and tags."},
        {"name": "space-2", "value": "8px", "usage": "Between icon and label; between action tiles."},
        {"name": "space-3", "value": "12px", "usage": "Card padding on small laptops; gaps between panels."},
        {"name": "space-4", "value": "16px", "usage": "Card padding; page gutter."},
        {"name": "space-6", "value": "24px", "usage": "Large separations."}]},
    "radius": {"tokens": [
        {"name": "radius-tag", "value": "3px", "usage": "Variable name tags only (square = 'a name', not a button)."},
        {"name": "radius-action", "value": "8px", "usage": "Action tiles, dropdowns inside actions, rule rows."},
        {"name": "radius-button", "value": "12px", "usage": "Buttons and icon buttons (rounded = 'press me')."},
        {"name": "radius-card", "value": "16px", "usage": "Panels and cards."},
        {"name": "radius-round", "value": "999px", "usage": "Level dots and counters."}]},
    "size": {"tokens": [
        {"name": "size-badge", "value": "32px", "usage": "Icon badge (the SVG files): 32x32, glyph drawn in a 24x24 area, 2px strokes."},
        {"name": "size-tile", "value": "44px", "usage": "Action tile height in the actions panel."},
        {"name": "size-tile-strip", "value": "44px", "usage": "Width of the colored icon strip in a panel action tile."},
        {"name": "size-tile-icon", "value": "24px", "usage": "Glyph size inside a panel action tile."},
        {"name": "size-rule-tile", "value": "40px", "usage": "Tile height inside a rule row; its icon strip is 40px wide."},
        {"name": "size-rule-icon", "value": "22px", "usage": "Glyph size inside a rule-row tile. Every icon in the set must fit, including the wide touch icons."},
        {"name": "size-rule-arrow", "value": "32px", "usage": "The WHEN to THEN connector: ink circle, 20px white arrow, 3px stroke."},
        {"name": "size-button", "value": "40px", "usage": "Icon buttons and the minimum touch target on the platform."},
        {"name": "size-button-sm", "value": "34px", "usage": "Small icon buttons inside Biti's bubble."},
        {"name": "size-device-touch", "value": "75px", "usage": "Minimum touch target on the device screen."},
        {"name": "size-memory-tile", "value": "52px", "usage": "Game-memory tile height (fixed, so the page never moves)."}]},
    "shadow": {"tokens": [
        {"name": "shadow-action", "value": "0 2px 0 rgba(29,27,58,.18)", "usage": "The small 'lift' under an action tile."},
        {"name": "shadow-pop", "value": "0 22px 48px rgba(20,18,60,.22)", "usage": "Open side rail and menus."}]},
}
w(P("tokens.json"), json.dumps(tokens, ensure_ascii=False, indent=1))

# ---------------- icons ----------------
# One grammar: 24x24 glyph, 2px round strokes, drawn white on a 32x32 rounded badge in the category color.
G = {
    # code ideas
    "when": '<path d="M13 2L4 14h7l-1 8 9-12h-7z"/>',
    "start": '<path d="M5 21V4M5 4h11l-2 4 2 4H5"/>',
    "loop": '<path d="M17 2l4 4-4 4M3 11V9a3 3 0 0 1 3-3h15M7 22l-4-4 4-4M21 13v2a3 3 0 0 1-3 3H3"/>',
    "every-step": '<path d="M20 12a8 8 0 1 1-2.3-5.7M20 4v5h-5"/><circle cx="12" cy="12" r="1.6" fill="#fff"/>',
    "if": '<path d="M12 3l9 9-9 9-9-9z"/><path d="M10 10a2 2 0 1 1 3 1.7c-.6.4-1 .8-1 1.5M12 16h.01"/>',
    "else": '<path d="M16 3h5v5"/><path d="M8 3H3v5"/><path d="M12 22v-8.3a4 4 0 0 0-1.172-2.872L3 3"/><path d="m15 9 6-6"/>',
    "compare": '<path d="M12 3v17M7 20h10M5 7h14M5 7l-3 6h6zM19 7l-3 6h6z"/>',
    "variable": '<path d="M3 8l9-5 9 5v8l-9 5-9-5z"/><path d="M3 8l9 5 9-5M12 13v8"/>',
    "list": '<path d="M9 6h11M9 12h11M9 18h11"/><circle cx="4.5" cy="6" r="1.2" fill="#fff"/><circle cx="4.5" cy="12" r="1.2" fill="#fff"/><circle cx="4.5" cy="18" r="1.2" fill="#fff"/>',
    "random": '<rect x="4" y="4" width="16" height="16" rx="3"/><circle cx="9" cy="9" r="1.3" fill="#fff"/><circle cx="15" cy="15" r="1.3" fill="#fff"/><circle cx="15" cy="9" r="1.3" fill="#fff"/><circle cx="9" cy="15" r="1.3" fill="#fff"/>',
    "timer": '<circle cx="12" cy="13" r="8"/><path d="M12 9v4l3 2M10 2h4"/>',
    "order": '<path d="M3 4h6v4H3zM9 10h6v4H9zM15 16h6v4h-6zM6 8v4h3M12 14v4h3"/>',
    # snake actions
    "turn-up": '<path d="M12 20V4M6 10l6-6 6 6"/>', "turn-down": '<path d="M12 4v16M6 14l6 6 6-6"/>',
    "turn-left": '<path d="M20 12H4M10 6l-6 6 6 6"/>', "turn-right": '<path d="M4 12h16M14 6l6 6-6 6"/>',
    "turn-safe": '<path d="M12 3l7 3v6c0 4-3 7-7 9-4-2-7-5-7-9V6z"/><path d="M9 12l2 2 4-4"/>',
    "grow": '<rect x="1" y="7" width="10" height="10" rx="4"/><circle cx="7.6" cy="11" r="1.3" fill="#fff" stroke="none"/><path d="M19 8v8M15 12h8"/>',
    "shrink": '<rect x="1" y="7" width="10" height="10" rx="4"/><circle cx="7.6" cy="11" r="1.3" fill="#fff" stroke="none"/><path d="M15 12h8"/>',
    "food-new": '<path d="M9 9c-3-2-7 0-7 5s3 8 5 8c1 0 1.3-.5 2-.5s1 .5 2 .5c2 0 5-3 5-8s-4-7-7-5z"/><path d="M9 9c0-2 1-3.5 2.5-4"/><path d="M19 2v6M16 5h6"/>',
    "speed-up": '<path d="M4 6l6 6-6 6M12 6l6 6-6 6"/>',
    "speed-down": '<path d="M6 6l6 6-6 6M17 6v12"/>',
    "score-add": '<g transform="translate(-1.5 3) scale(.8)" stroke-width="2.45"><path d="M10 3l2.2 4.8 5.1.6-3.8 3.5 1 5.1-4.5-2.6-4.5 2.6 1-5.1L2.7 8.4l5.1-.6z"/></g><path d="M19.5 8v8M15.5 12h8"/>',
    "score-sub": '<g transform="translate(-1.5 3) scale(.8)" stroke-width="2.45"><path d="M10 3l2.2 4.8 5.1.6-3.8 3.5 1 5.1-4.5-2.6-4.5 2.6 1-5.1L2.7 8.4l5.1-.6z"/></g><path d="M15.5 12h8"/>',
    "game-over": '<rect x="6" y="6" width="12" height="12" rx="2" fill="#fff"/>',
    "win": '<path d="M8 4h8v5a4 4 0 0 1-8 0zM8 6H5v2a3 3 0 0 0 3 3M16 6h3v2a3 3 0 0 1-3 3M12 13v4M8 21h8M10 17h4"/>',
    "message": '<path d="M4 5h16v10H9l-5 4z"/><path d="M8 9h8M8 12h5"/>',
    # snake triggers
    "press-up": '<rect x="3" y="3" width="18" height="18" rx="4"/><path d="M12 16V8M8.5 11.5L12 8l3.5 3.5"/>',
    "press-down": '<rect x="3" y="3" width="18" height="18" rx="4"/><path d="M12 8v8M8.5 12.5L12 16l3.5-3.5"/>',
    "press-left": '<rect x="3" y="3" width="18" height="18" rx="4"/><path d="M16 12H8M11.5 8.5L8 12l3.5 3.5"/>',
    "press-right": '<rect x="3" y="3" width="18" height="18" rx="4"/><path d="M8 12h8M12.5 8.5L16 12l-3.5 3.5"/>',
    "food-dir-up": '<path d="M12 21V10M7 15l5-5 5 5"/><circle cx="12" cy="4.5" r="2.5" fill="#fff"/>',
    "food-dir-down": '<path d="M12 3v11M7 9l5 5 5-5"/><circle cx="12" cy="19.5" r="2.5" fill="#fff"/>',
    "food-dir-left": '<path d="M21 12H10M15 7l-5 5 5 5"/><circle cx="4.5" cy="12" r="2.5" fill="#fff"/>',
    "food-dir-right": '<path d="M3 12h11M9 7l5 5-5 5"/><circle cx="19.5" cy="12" r="2.5" fill="#fff"/>',
    "danger-ahead": '<path d="M12 3l10 18H2z"/><path d="M12 10v4M12 17h.01"/>',
    "touch-food": '<rect x="1" y="8" width="9" height="8" rx="3.5"/><circle cx="7" cy="11" r="1.1" fill="#fff" stroke="none"/><path d="M12.2 6.8l.9 1.8M12.4 12h1.6M12.2 17.2l.9-1.8"/><path d="M19.5 9.6c-2-1.3-4.3 0-4.3 3.2s1.8 5.2 3.3 5.2c.6 0 .7-.3 1-.3s.4.3 1 .3c1.5 0 3.3-2 3.3-5.2s-2.3-4.5-4.3-3.2z"/><path d="M19.5 9.6c0-1.2.6-2.1 1.7-2.6"/>',
    "touch-wall": '<rect x="1" y="8" width="9" height="8" rx="3.5"/><circle cx="7" cy="11" r="1.1" fill="#fff" stroke="none"/><path d="M12.2 6.8l.9 1.8M12.4 12h1.6M12.2 17.2l.9-1.8"/><path d="M16 4h7v16h-7zM16 9.3h7M16 14.7h7M19.5 4v5.3M19.5 14.7V20"/>',
    "touch-obstacle": '<rect x="1" y="8" width="9" height="8" rx="3.5"/><circle cx="7" cy="11" r="1.1" fill="#fff" stroke="none"/><path d="M12.2 6.8l.9 1.8M12.4 12h1.6M12.2 17.2l.9-1.8"/><rect x="16" y="7" width="7" height="10" rx="1.5"/><path d="M17.8 9.6l3.4 4.8M21.2 9.6l-3.4 4.8"/>',
    "touch-body": '<rect x="1" y="8" width="9" height="8" rx="3.5"/><circle cx="7" cy="11" r="1.1" fill="#fff" stroke="none"/><path d="M12.2 6.8l.9 1.8M12.4 12h1.6M12.2 17.2l.9-1.8"/><rect x="16" y="8.5" width="3" height="7" rx="1.2"/><rect x="20.3" y="8.5" width="3" height="7" rx="1.2"/>',
    "every-n": '<circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/><path d="M12 3v1.5M21 12h-1.5M12 21v-1.5M3 12h1.5"/>',
    "score-at": '<path d="M12 3l2.2 4.8 5.1.6-3.8 3.5 1 5.1-4.5-2.6-4.5 2.6 1-5.1-3.8-3.5 5.1-.6z"/><path d="M5 21h14"/>',
    "length-at": '<path d="M3 15L15 3l6 6L9 21z"/><path d="M7 11l2 2M10 8l2 2M13 5l2 2"/>',
}
GROUPS = {
    "Code ideas": [("when", "event", "When (an event)"), ("start", "event", "When the game starts"), ("loop", "loop", "Loop (repeat)"),
                   ("every-step", "loop", "Every step (the main loop)"), ("if", "condition", "If (a condition)"), ("else", "condition", "Otherwise"),
                   ("compare", "condition", "Compare (> = <)"), ("variable", "variable", "Variable"), ("list", "list", "List"),
                   ("random", "random", "Random"), ("timer", "time", "Timer / every N"), ("order", "order", "Order of actions")],
    "Snake actions": [("turn-up", "move", "Turn up"), ("turn-down", "move", "Turn down"), ("turn-left", "move", "Turn left"), ("turn-right", "move", "Turn right"),
                      ("turn-safe", "move", "Turn to a safe direction"), ("grow", "list", "Grow by N"), ("shrink", "list", "Shrink by N"),
                      ("food-new", "game", "Food in a new place"), ("speed-up", "time", "Speed +1"), ("speed-down", "time", "Speed -1"),
                      ("score-add", "score", "Points +N"), ("score-sub", "score", "Points -N"), ("game-over", "end", "Game over"),
                      ("win", "win", "Win"), ("message", "order", "Message")],
    "Snake triggers": [("press-up", "keys", "When pressing up"), ("press-down", "keys", "When pressing down"), ("press-left", "keys", "When pressing left"),
                       ("press-right", "keys", "When pressing right"), ("food-dir-up", "brain", "If the food is up"), ("food-dir-down", "brain", "If the food is down"),
                       ("food-dir-left", "brain", "If the food is left"), ("food-dir-right", "brain", "If the food is right"), ("danger-ahead", "brain", "If there is danger ahead"),
                       ("touch-food", "condition", "When the head touches food"), ("touch-wall", "condition", "When the head touches a wall"),
                       ("touch-obstacle", "condition", "When the head touches an obstacle"), ("touch-body", "condition", "When the head touches the body"),
                       ("every-n", "time", "Every N steps"), ("score-at", "score", "When points reach N"), ("length-at", "list", "When length reaches N")],
}
def badge(name, cat):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="32" height="32" viewBox="0 0 32 32">'
            f'<rect width="32" height="32" rx="8" fill="{CAT[cat]}"/>'
            f'<g transform="translate(4 4)" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">{G[name]}</g></svg>\n')
SYMBOLS = {  # colored symbols (no badge), device palette only
    "star": '<path d="M16 3l3.8 8.1 8.8 1-6.5 6 1.8 8.7L16 22.4l-7.9 4.4 1.8-8.7-6.5-6 8.8-1z" fill="#FFD84D" stroke="#8B5A2B" stroke-width="1.5" stroke-linejoin="round"/>',
    "heart": '<path d="M16 27C5 20 3 13 6.5 8.5 9.5 5 14 6 16 9.5 18 6 22.5 5 25.5 8.5 29 13 27 20 16 27z" fill="#E0435B"/>',
    "clock": '<circle cx="16" cy="16" r="12" fill="#12B5CB"/><path d="M16 9v7l5 3" stroke="#FFFFFF" stroke-width="2.6" fill="none" stroke-linecap="round"/>',
    "target": '<rect width="32" height="32" rx="8" fill="#1F1B45"/><circle cx="16" cy="16" r="10" fill="none" stroke="#FFD84D" stroke-width="2.5"/><circle cx="16" cy="16" r="5" fill="none" stroke="#FFD84D" stroke-width="2.5"/><circle cx="16" cy="16" r="1.8" fill="#FFD84D"/>',
    "question": '<rect width="32" height="32" rx="9" fill="#0B6E7C"/><path d="M12.5 12.5a3.5 3.5 0 1 1 5.2 3c-1 .6-1.7 1.3-1.7 2.5v.5M16 22.5h.01" stroke="#FFFFFF" stroke-width="2.8" fill="none" stroke-linecap="round"/>',
    "check": '<rect width="32" height="32" rx="8" fill="#2BC48A"/><path d="M9 16.5l4.5 4.5L23 11.5" stroke="#1F1B45" stroke-width="3" fill="none" stroke-linecap="round" stroke-linejoin="round"/>',
    "trophy": '<path d="M10 4h12v8a6 6 0 0 1-12 0zM10 7H5v3a5 5 0 0 0 5 5M22 7h5v3a5 5 0 0 1-5 5M16 18v5M10 28h12M12.5 23h7" fill="#FFD84D" stroke="#8B5A2B" stroke-width="1.6" stroke-linejoin="round"/>',
    "stop": '<rect x="4" y="4" width="24" height="24" rx="5" fill="#E0435B"/><rect x="11" y="11" width="10" height="10" rx="1.5" fill="#FFFFFF"/>',
    "screen": '<rect x="3" y="6" width="26" height="17" rx="3" fill="#6A4CFF"/><rect x="6" y="9" width="20" height="11" rx="1.5" fill="#1F1B45"/><path d="M11 27h10" stroke="#6A4CFF" stroke-width="2.5" stroke-linecap="round"/>',
    "wall": '<rect x="2" y="4" width="28" height="24" rx="2" fill="#5C677D"/><path d="M2 12h28M2 20h28M10 4v8M22 4v8M16 12v8M6 20v8M26 20v8" stroke="#2A2560" stroke-width="2"/>',
}
FOOD = {
    "apple": '<path d="M16 10c-4-3-11-.5-11 7.5S10 29 13.5 29c1.4 0 1.9-.7 2.5-.7s1.1.7 2.5.7C22 29 27 25 27 17.5S20 7 16 10z" fill="#E0435B"/><path d="M16 10c0-3 1.5-5 4-6" stroke="#8B5A2B" stroke-width="2" fill="none" stroke-linecap="round"/><ellipse cx="21" cy="6.5" rx="3.5" ry="1.7" fill="#2F9E44" transform="rotate(-25 21 6.5)"/>',
    "cherry": '<path d="M10 18C12 10 16 6 20 4M22 19c-1-6-1-10-2-15" stroke="#2F9E44" stroke-width="2" fill="none" stroke-linecap="round"/><circle cx="10" cy="22" r="6" fill="#E0435B"/><circle cx="22" cy="23" r="6" fill="#E0435B"/>',
    "diamond": '<path d="M16 3l11 13-11 13L5 16z" fill="#12B5CB"/><path d="M16 3l4 13h-4z" fill="#FFFFFF" opacity=".6"/>',
    "coin": '<circle cx="16" cy="16" r="12" fill="#FFD84D"/><circle cx="16" cy="16" r="7.5" fill="none" stroke="#F2A33A" stroke-width="2.5"/>',
    "heart": SYMBOLS["heart"],
}
def plain(inner):
    return f'<svg xmlns="http://www.w3.org/2000/svg" width="32" height="32" viewBox="0 0 32 32">{inner}</svg>\n'
ASSETS = {}  # group -> list of (file, label)
for gname, items in GROUPS.items():
    ASSETS[gname] = []
    for name, cat, label in items:
        w(os.path.join(ROOT, "upload", gname, name + ".svg"), badge(name, cat)); ASSETS[gname].append((name + ".svg", label, cat))
ASSETS["Symbols"] = []
for name, inner in SYMBOLS.items():
    w(os.path.join(ROOT, "upload", "Symbols", name + ".svg"), plain(inner)); ASSETS["Symbols"].append((name + ".svg", name, None))
ASSETS["Food"] = []
for name, inner in FOOD.items():
    w(os.path.join(ROOT, "upload", "Food", name + ".svg"), plain(inner)); ASSETS["Food"].append((name + ".svg", name, None))
json.dump({g: [f for f, _, _ in v] for g, v in ASSETS.items()}, io.open(os.path.join(ROOT, "assets-list.json"), "w"), indent=1)

# group READMEs (text files under assets/)
w(P("assets", "Code ideas", "README.md"), "# Code ideas\nOne icon per programming idea, the same in every project (Snake, Whack-a-Mole, Flappy). White glyph on the category color badge, 32×32. On the device the same badge is drawn with device colors.\n")
w(P("assets", "Snake actions", "README.md"), "# Snake actions\nThe DO side of Snake's rule menu (`contracts/snake-rules.md` §5). Badge color = the action's category: move blue, body/list orange, score brown-orange, speed teal, end red, win green.\n")
w(P("assets", "Snake triggers", "README.md"), "# Snake triggers\nThe WHEN side of Snake's rule menu (§4). Button presses are teal key-caps; brain checks are red with an arrow toward a dot (the food); touches are green, the snake's head (rounded square) meeting the thing.\n")
w(P("assets", "Symbols", "README.md"), "# Symbols\nThe symbol dictionary (`contracts/symbols.md`): one symbol per idea, everywhere. Star = points only. Device palette colors only.\n")
w(P("assets", "Food", "README.md"), "# Food\nSnake food choices. Star is not a food (D5).\n")

# ---------------- brand book ----------------
def row(items):
    return "\n".join(f"| `{f[:-4]}` | {label} | {('`cat-' + cat + '`') if cat else '—'} |" for f, label, cat in items)
readme = f"""# Kids Lab

The design system for **סדנת הבונים** (Kids Lab): the platform where kids aged 8–12 build games with actions, and **Biti OS**, the 5″ screen they play them on. One system for both: the device uses the same symbols and the 16-color device palette.

## Principles
1. **Icons first, few words.** Every action, trigger and code idea has its own icon. Text is one short Hebrew verb; explanations live in tooltips.
2. **One symbol per idea, everywhere.** A star always means points. A diamond with "?" always means "if". The same icon on the platform, the device and in Biti's messages.
3. **Shape tells you what it is.** Rounded = press me (buttons, 12px). Square-ish with a grip = pick me up (actions, 8px). Square tag with a hole = a name (variables, 3px).
4. **Color tells you the category**, and never alone: every color comes with an icon or a word.
5. **What you see is what the device shows.** The preview shows the same game art the device shows: it is drawn once, on the platform, and exported.

## Voice
- Kid-facing text is Hebrew, addressing a boy, short and direct: "גרור", "לחץ", "נסה".
- A failure says what happened and what to try, never blame: "הראש יצא מהלוח! איזה קיר חסר?"
- A success says what the kid built: "בנית את זה עם רשימה!"
- The same word in the mission, Biti and the action label. Never two names for one thing.
- The toolbox items are called **פעולות** (actions).

## Color
- **Platform**: `bg`, `panel`, `ink`, `muted`, `line`, `accent`. Light and dark themes.
- **Categories** (`cat-*`): one color per kind of idea. All pass 4.5:1 with white, so badges always carry white glyphs.
- **Variables** (`var-*`): each variable keeps one color everywhere: tag, memory chip, code view.
- **Stages** (`stage-1`…`stage-4`): teal, orange, blue, pink in the side rail. Done stages turn `go` green.
- **Questions** use `question` teal, and only questions.
- **Device** (`device-*`): the 16 colors of the device's own interface and icons. Game art is exported from the platform and may use more.

## Type
`display` (Varela Round) for titles, `body` (Rubik) for everything else, `mono` for values and coordinates. Both are Google Fonts (Hebrew + Latin). The device has no Hebrew font: Hebrew reaches it as small pictures, and digits use a 5×7 bitmap font.

## Iconography
**Grammar:** a 24×24 glyph with 2px round strokes, drawn white on a 32×32 badge (radius 8) in its category color. One idea per icon, no text inside, readable at 32px. The device draws the same badges with device colors.

**Ordinary UI icons** (play, stop, settings, close) come from **Lucide** (ISC license), pinned to one version, drawn in `ink`. Everything that teaches code, and every game action, is our own icon from the sets below.

### Code ideas (every project)
| Icon | Idea | Category |
|---|---|---|
{row(ASSETS["Code ideas"])}

### Snake actions (DO)
| Icon | Action | Category |
|---|---|---|
{row(ASSETS["Snake actions"])}

### Snake triggers (WHEN)
| Icon | Trigger | Category |
|---|---|---|
{row(ASSETS["Snake triggers"])}

### Symbols
star (points), heart (lives), clock (time), target (goal), question (predict), check (done), trophy (win), stop (game over), screen (runs on the device), wall (obstacle).

**New projects** (Whack-a-Mole, the jumping bird) add their own action and trigger sets in the same grammar, reusing the code-idea icons and the category colors.

## Measurements
| Thing | Size |
|---|---|
| Icon badge (SVG) | 32×32, glyph in a 24×24 area, 2px round strokes, badge radius 8 |
| Action tile (panel) | 44 high, 44-wide icon strip, 24px icon, radius 10 |
| Rule-row tile | 40 high, 40-wide icon strip, 22px icon (fits every icon, including the wide touch icons) |
| Rule-row arrow | 32px ink circle, 20px white arrow, 3px stroke |
| Icon button | 40×40 (34 inside Biti's bubble), radius 12 |
| Game-memory tile | 52 high, fixed width |
| Touch targets | 40px on the platform, 75px on the device |
| Spacing | 4 · 8 · 12 · 16 · 24 |
| Radius | tag 3 · action 8 · tile 10 · button 12 · card 16 · round 999 |

The same values are the `size-*`, `space-*` and `radius-*` tokens.

## Components
Action tile · Rule row · Variable tag · Memory chip · Icon button · Run button · Predict card · Goal card · Biti bubble · Stage badge. Each has a live preview and its rules on the Components page.

## Accessibility
Text 4.5:1 on its ground in both themes. Touch targets at least 40px on the platform and 75px on the device. Every icon-only button has a label and a tooltip. Motion respects `prefers-reduced-motion`.

## Credits
The "otherwise" icon (else.svg) is the "split" icon from Lucide (lucide.dev), ISC License, Copyright (c) Lucide Contributors.
"""
w(P("README.md"), readme)

# ---------------- components (static previews) ----------------
def ic(name, cat, size=30):
    return (f'<span style="width:{size}px;height:{size}px;border-radius:8px;background:var(--cat-{cat});display:inline-grid;place-items:center;flex:none">'
            f'<svg viewBox="0 0 24 24" width="{size-12}" height="{size-12}" fill="none" stroke="#fff" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">{G[name]}</svg></span>')
FONTS = '<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Rubik:wght@400;500;700&family=Varela+Round&display=swap">'
BASE = FONTS + '<style>body{margin:0;font:15px/1.5 var(--font-body);color:var(--ink);background:var(--bg)}.wrap{padding:16px;display:flex;gap:12px;flex-wrap:wrap;align-items:center;direction:rtl}</style>'
def comp(name, group, height, html, readme_text):
    w(P("components", name, "preview.html"), f'<!-- @dsCard group="{group}" height={height} -->\n<!doctype html><html lang="he" dir="rtl"><head><meta charset="utf-8">{BASE}</head><body><div class="wrap">{html}</div></body></html>\n')
    w(P("components", name, "README.md"), readme_text)
def tile(name, cat, label, extra=""):
    glyph = '<svg viewBox="0 0 24 24" width="24" height="24" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">' + G[name] + '</svg>'
    grip = '<span aria-hidden="true" style="width:8px;height:16px;align-self:center;margin-inline:10px 8px;opacity:.35;background-image:radial-gradient(var(--ink) 1.4px,transparent 1.5px);background-size:4px 5.3px;flex:none"></span>'
    return ('<div style="display:inline-flex;align-items:stretch;height:44px;border-radius:10px;background:var(--panel);'
            'border:1.5px solid color-mix(in srgb,var(--cat-' + cat + ') 45%,var(--line));box-shadow:0 2px 0 color-mix(in srgb,var(--cat-' + cat + ') 35%,transparent);overflow:hidden' + extra + '">'
            '<span style="width:44px;flex:none;display:grid;place-items:center;background:var(--cat-' + cat + ')">' + glyph + '</span>'
            '<span style="display:flex;align-items:center;padding-inline-start:10px;font:500 15px/1 var(--font-body);color:var(--ink);white-space:nowrap">' + label + '</span>' + grip + '</div>')
comp("ActionTile", "Actions", 120,
     tile("score-add", "score", "נקודות +1") + tile("turn-right", "move", "פנה ימינה") + tile("grow", "list", "הנחש גדל ב-1") + tile("game-over", "end", "סוף המשחק", ";outline:3px solid var(--flash);outline-offset:2px"),
     "# ActionTile\nOne action the kid drags or taps into a rule: a solid category-color strip with the icon on the start side, one short Hebrew verb, and a grip on the end.\n\n- White body, a border and a small lift in the category color, radius 10.\n- A yellow `flash` outline means 'running now'.\n- The explanation is a tooltip, never text on the tile.\n- A purple border marks an action that's new in this level.\n")
def mtile(name, cat, label):
    glyph = '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">' + G[name] + '</svg>'
    return ('<span style="display:inline-flex;align-items:stretch;height:40px;border-radius:9px;background:var(--panel);overflow:hidden;flex:none;'
            'border:1.5px solid color-mix(in srgb,var(--cat-' + cat + ') 45%,var(--line));box-shadow:0 2px 0 color-mix(in srgb,var(--cat-' + cat + ') 30%,transparent)">'
            '<span style="width:40px;flex:none;display:grid;place-items:center;background:var(--cat-' + cat + ')">' + glyph + '</span>'
            '<span style="display:flex;align-items:center;padding:0 10px;font:500 14px/1 var(--font-body);color:var(--ink);white-space:nowrap">' + label + '</span></span>')
LBL = lambda t: '<span style="font:700 12px var(--font-body);color:var(--muted);flex:none">' + t + '</span>'
def rrow(n, trig, acts, cond=None, running=False, slot=False):
    num = '<span style="width:22px;height:22px;border-radius:50%;border:1.5px solid var(--line);color:var(--muted);display:grid;place-items:center;font:700 11px var(--font-body);flex:none">' + str(n) + '</span>'
    cnd = ''
    if cond:
        cnd = ('<span style="display:inline-flex;align-items:center;gap:6px;height:30px;padding:0 10px 0 6px;border-radius:999px;background:color-mix(in srgb,var(--cat-condition) 10%,var(--panel));border:1.5px solid color-mix(in srgb,var(--cat-condition) 40%,var(--line));font:500 13px var(--font-body);flex:none">'
               '<span style="width:20px;height:20px;border-radius:6px;background:var(--cat-condition);display:grid;place-items:center"><svg viewBox="0 0 24 24" width="14" height="14" fill="none" stroke="#fff" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round">' + G["if"] + '</svg></span>' + cond + '</span>')
    arrow = '<span aria-hidden="true" style="width:32px;height:32px;border-radius:50%;background:var(--ink);display:grid;place-items:center;flex:none;box-shadow:0 2px 0 rgba(0,0,0,.18)"><svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="var(--panel)" stroke-width="3" stroke-linecap="round" stroke-linejoin="round"><path d="M19 12H5M11 6l-6 6 6 6"/></svg></span>'
    empty = '<span style="display:inline-flex;align-items:center;gap:6px;height:40px;padding:0 12px;border-radius:9px;border:1.5px dashed var(--line);color:var(--muted);font:500 13px var(--font-body);flex:none;background:var(--panel)">+ פעולה</span>' if slot else ''
    ring = 'outline:3px solid var(--flash);outline-offset:2px;' if running else ''
    tag = '<span style="position:absolute;top:-10px;left:14px;padding:1px 8px;border-radius:999px;background:var(--flash);color:var(--ink);font:700 11px var(--font-body)">רץ עכשיו</span>' if running else ''
    sep = '<svg aria-hidden="true" width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="var(--muted)" stroke-width="3" stroke-linecap="round" stroke-linejoin="round" style="flex:none"><path d="M15 6l-6 6 6 6"/></svg>'
    items = sep.join(mtile(*x) for x in acts) + ((sep + empty) if empty else '')
    # the THEN zone: one container the arrow points into; actions that wrap stay inside it, in order
    then = ('<div style="flex:1 1 0;min-width:170px;display:flex;flex-wrap:wrap;align-items:center;gap:8px;padding:7px 10px;border-radius:12px;background:var(--ws);border:1.5px solid var(--line)">'
            + LBL("אז") + items + '</div>')
    return ('<div style="position:relative;display:flex;align-items:center;gap:10px;flex-wrap:nowrap;padding:10px 12px;border-radius:12px;background:var(--panel);border:1px solid var(--line);width:100%;box-sizing:border-box;' + ring + '">' + tag +
            num + LBL("כאשר") + mtile(*trig) + cnd + arrow + then + '</div>')
comp("RuleRow", "Actions", 360,
     '<div style="display:flex;flex-direction:column;gap:14px;width:100%">'
     + rrow(1, ("touch-food", "condition", "הראש נוגע באוכל"), [("score-add", "score", "נקודות +1"), ("grow", "list", "גדל ב-1"), ("food-new", "game", "אוכל חדש")], running=True)
     + rrow(2, ("press-up", "keys", "לוחצים ↑"), [("turn-up", "move", "פנה ↑")])
     + rrow(3, ("touch-food", "condition", "הראש נוגע באוכל"), [("speed-up", "time", "מהירות +1")], cond="אם נקודות ≥ 10", slot=True)
     + '<div style="max-width:620px">' + rrow(4, ("touch-food", "condition", "הראש נוגע באוכל"), [("score-add", "score", "נקודות +1"), ("grow", "list", "גדל ב-1"), ("food-new", "game", "אוכל חדש")]) + '</div>'
     + '</div>',
     "# RuleRow\nOne rule: WHEN (one trigger, optionally one condition) then DO (1-3 actions), built from the same tiles as the actions panel. The DO actions sit in one THEN container that the arrow points into, with small arrows between them showing their order; when there is no room they wrap inside the container, so they always stay part of the flow. A quiet number shows its order inside its phase; an empty dashed slot takes the next action; the rule that just fired gets the yellow outline and the 'running now' tag. No nesting.\n")
tag = lambda k, he: f'<span style="display:inline-flex;align-items:center;padding:2px 8px 2px 17px;position:relative;border-radius:var(--radius-tag);background:var(--var-{k});color:#fff;font-weight:700;font-size:13px">{he}<i style="position:absolute;left:6px;top:50%;width:5px;height:5px;margin-top:-2.5px;border-radius:50%;background:var(--panel)"></i></span>'
comp("VariableTag", "Variables", 80, tag("score", "נקודות") + tag("x", "x") + tag("y", "y") + tag("direction", "כיוון") + tag("length", "אורך"),
     "# VariableTag\nA variable's name: a square tag with a punched hole, in the variable's fixed `var-*` color.\n\n- Never rounded (rounded means a button).\n- Same color in the actions, the build area, game memory and the code view.\n")
# game memory: one neutral panel; each variable is a fixed tile (muted name + color dot, big steady number)
def mtile(k, he, v, old=None, star=False):
    lab = ('<svg width="13" height="13" viewBox="0 0 32 32" aria-hidden="true">' + SYMBOLS["star"] + '</svg>') if star else '<i style="width:7px;height:7px;border-radius:50%;background:var(--var-' + k + ')"></i>'
    hl = old is not None
    was = '<small style="font:500 11px var(--font-body);color:var(--muted)">היה ' + str(old) + '</small>' if hl else ''
    return ('<div style="display:flex;flex-direction:column;justify-content:center;gap:2px;height:52px;padding:0 12px;border-radius:10px;'
            'background:' + ('color-mix(in srgb,var(--flash) 22%,var(--panel))' if hl else 'var(--panel)') + ';border:1px solid ' + ('color-mix(in srgb,var(--flash) 70%,var(--line))' if hl else 'var(--line)') + ';min-width:0">'
            '<span style="display:flex;align-items:center;gap:6px;font:500 12px var(--font-body);color:var(--muted);white-space:nowrap">' + lab + he + '</span>'
            '<span style="display:flex;align-items:baseline;gap:8px"><b style="font:700 18px/1 var(--font-mono);font-variant-numeric:tabular-nums;color:var(--ink)">' + str(v) + '</b>' + was + '</span></div>')
def memory_panel():
    tiles = mtile("score", "נקודות", 3, star=True) + mtile("x", "x", 9, old=8) + mtile("y", "y", 5) + mtile("direction", "כיוון", "ימינה") + mtile("length", "אורך", 4)
    return ('<div style="width:520px;background:var(--ws);border:1px solid var(--line);border-radius:14px;padding:10px 12px;display:flex;flex-direction:column;gap:8px">'
            '<div style="display:flex;align-items:center;gap:8px;font:700 12px var(--font-body);color:var(--muted);letter-spacing:.02em">'
            '<svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">' + G["variable"] + '</svg>זיכרון המשחק</div>'
            '<div style="display:grid;grid-template-columns:repeat(5,minmax(0,1fr));gap:6px">' + tiles + '</div></div>')
comp("MemoryChip", "Variables", 120, memory_panel(), "# MemoryChip\nGame memory: what each variable holds right now, as a row of fixed tiles in one quiet panel. Each tile has the name in muted text with the variable color dot, and the value large and steady. Score comes first with the star. A changed value gets a soft highlight and its old value beside it. Fixed sizes, so the page below never moves.\n")
ibtn = lambda inner, label, on=False: f'<button aria-label="{label}" style="width:40px;height:40px;border-radius:var(--radius-button);border:2px solid {"var(--accent)" if on else "var(--line)"};background:{"var(--accent)" if on else "var(--panel)"};color:{"var(--accent-ink)" if on else "var(--ink)"};display:grid;place-items:center"><svg viewBox="0 0 24 24" width="20" height="20" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">{inner}</svg></button>'
comp("IconButton", "Buttons", 80, ibtn('<rect x="6" y="6" width="12" height="12" rx="2" fill="currentColor"/>', "עצור") + ibtn('<path d="M6 5l9 7-9 7z" fill="currentColor"/><path d="M18 5v14"/>', "צעד") + ibtn('<circle cx="12" cy="6" r="3.5"/><rect x="5" y="12" width="14" height="8" rx="1.5"/><path d="M3 22h18"/>', "מצב מתכנת", True),
     "# IconButton\nA 40px rounded button with one Lucide-style icon; its words live in the tooltip and `aria-label`.\n\n- Pressed/on state fills with `accent`.\n- 34px small variant inside Biti's bubble.\n")
comp("RunButton", "Buttons", 80, '<button style="display:inline-flex;align-items:center;gap:6px;background:var(--go);color:#fff;border:0;border-radius:var(--radius-button);padding:8px 18px;font:700 15px var(--font-body);box-shadow:0 3px 0 #0e5a3e"><svg width="14" height="14" viewBox="0 0 24 24"><path d="M7 5l11 7-11 7z" fill="#fff"/></svg>הרץ</button><button style="display:inline-flex;align-items:center;gap:6px;background:var(--go);color:#fff;border:0;border-radius:var(--radius-button);padding:8px 18px;font:700 15px var(--font-body);box-shadow:0 3px 0 #0e5a3e"><svg width="14" height="14" viewBox="0 0 24 24"><path d="M7 5l11 7-11 7z" fill="#fff"/></svg>הרץ<span style="width:20px;height:20px;border-radius:6px;background:#12b5cb;display:grid;place-items:center;font-weight:700">?</span></button>',
     "# RunButton\nThe one primary action: `go` green, white text (5.3:1).\n\n- While the predict question is open it carries a teal `?`: answer first, then run.\n")
comp("PredictCard", "Feedback", 170, '<div style="border:2px solid var(--question);border-radius:14px;padding:10px 12px;background:color-mix(in srgb,#12b5cb 9%,var(--panel));display:flex;flex-direction:column;gap:8px;width:420px"><div style="display:flex;align-items:center;gap:10px"><span style="width:34px;height:34px;border-radius:10px;background:var(--question);color:#fff;display:grid;place-items:center;font:700 20px var(--font-display)">?</span><span><small style="display:block;font-size:12px;font-weight:700;color:var(--question)">נחש לפני שמריצים</small><b>מה יקרה כשהראש יעבור על האוכל?</b></span></div><div style="display:flex;gap:6px"><button style="flex:1;min-height:40px;border:2px solid var(--question);border-radius:8px;background:color-mix(in srgb,#12b5cb 18%,var(--panel))">אקבל נקודה</button><button style="flex:1;min-height:40px;border:2px solid var(--line);border-radius:8px;background:var(--panel)">לא יקרה כלום</button></div></div>',
     "# PredictCard\nThe question before Run (PRIMM's 'predict'). Teal, with the `?` badge; only questions use this color.\n\n- Sits right under Run; folds to one line once answered; lights up when Run is pressed without an answer.\n")
comp("GoalCard", "Feedback", 150, '<div style="background:var(--night);color:#fff;border-radius:16px;padding:14px 16px;width:300px"><div style="display:flex;align-items:center;gap:10px;margin-bottom:8px"><svg width="30" height="30" viewBox="0 0 32 32">' + SYMBOLS["target"] + '</svg><span style="font:400 19px var(--font-display)">המטרה</span><b style="margin-right:auto;background:rgba(255,255,255,.14);border-radius:999px;padding:2px 10px;font-size:13px">1/2</b></div><div style="display:flex;align-items:center;gap:10px"><span style="width:22px;height:22px;border-radius:6px;background:#2bc48a;display:grid;place-items:center"><svg width="14" height="14" viewBox="0 0 24 24"><path d="M5 12.5l4.5 4.5L19 7.5" stroke="#1f1b45" stroke-width="3" fill="none" stroke-linecap="round"/></svg></span>קיבלת נקודה ראשונה</div><div style="display:flex;align-items:center;gap:10px;margin-top:6px;color:#e9e6ff"><span style="width:22px;height:22px;border-radius:6px;border:2px solid rgba(255,255,255,.4)"></span>3 נקודות</div></div>',
     "# GoalCard\nThe mission: a dark `night` card with the target symbol and a live checklist. Same look in both themes.\n\n- Done items turn mint with a check; the card gets a green ring when everything is done.\n")
comp("BitiBubble", "Feedback", 150, '<div style="display:flex;gap:12px;align-items:flex-start;width:440px"><svg width="64" height="64" viewBox="0 0 52 52" role="img" aria-label="ביטי"><rect x="8" y="12" width="36" height="30" rx="12" fill="#6A4CFF"/><rect x="14" y="19" width="24" height="14" rx="7" fill="#1F1B45"/><circle cx="21" cy="26" r="3" fill="#9FE8F2"/><circle cx="31" cy="26" r="3" fill="#9FE8F2"/><path d="M21 37q5 3 10 0" stroke="#fff" stroke-width="2" fill="none" stroke-linecap="round"/><line x1="26" y1="12" x2="26" y2="5" stroke="#6A4CFF" stroke-width="3" stroke-linecap="round"/><circle cx="26" cy="5" r="3.5" fill="#FF5FA2"/></svg><div style="flex:1;border:3px solid var(--accent);border-radius:16px;padding:10px 12px;background:color-mix(in srgb,var(--accent) 8%,var(--panel))"><small style="color:var(--muted)">שלב א׳ · משימה 4</small><div style="font:400 17px var(--font-display)">אוכלים</div><div style="font-weight:500">הראש עובר על האוכל ולא קורה כלום. תקן.</div></div></div>',
     "# BitiBubble\nBiti speaks in one place: a tinted bubble with `accent` border, pointing at him. One line of mission; concept, hint and more sit behind small icon buttons.\n\n- Glows briefly when he says something new.\n")
sb = lambda face, col, cls="": f'<span style="width:36px;height:36px;border-radius:10px;border:2px solid {col};background:{col if cls else "color-mix(in srgb," + col + " 12%,var(--panel))"};color:{"#fff" if cls else col};display:grid;place-items:center;font:700 16px var(--font-display);position:relative">{face}</span>'
comp("StageBadge", "Navigation", 90, sb("1", "var(--go)", "done") + sb("5", "var(--stage-2)", "now") + sb('<svg width="17" height="17" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="5" y="5" width="14" height="14" rx="3"/><rect x="9" y="9" width="6" height="6" rx="1"/></svg>', "var(--stage-3)") + sb('<svg width="17" height="17" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M12 3l2 6.5L20.5 12 14 14l-2 7-2-7-6.5-2L10 9.5z"/></svg>', "var(--stage-4)"),
     "# StageBadge\nA stage in the closed side rail. Done: green with its number and a check. Current: filled in the stage color, showing the current LEVEL number. Later: the stage's icon.\n")

# ---------------- cover ----------------
w(P("components", "Cover", "preview.html"), """<!-- @dsCard height=300 -->
<!doctype html><html><head><meta charset="utf-8"><style>
body{margin:0;background:var(--bg)}
.c{position:relative;width:960px;height:300px;overflow:hidden;background:var(--bg)}
.a{fill:var(--accent)}.o{fill:var(--cat-event)}.t{fill:var(--stage-1)}.p{fill:var(--stage-4)}.n{fill:var(--night)}.y{fill:var(--flash)}
.name{position:absolute;left:40px;bottom:66px;font:400 96px/.95 var(--font-display);color:var(--ink);margin:0;max-width:440px}
.tag{position:absolute;left:42px;bottom:38px;font:400 14px var(--font-body);color:var(--muted);margin:0;max-width:440px}
</style></head><body><div class="c">
<svg width="960" height="300" viewBox="0 0 960 300" aria-hidden="true">
<!-- blocks: accent 240x180, night 200x140, cat-event 120x120, stage-1 160x80, stage-4 80x80 (multiples of space-4 = 16px... rounded to 8px grid)
     arrangement: a staggered stack of action tiles leaning off the top-right edge, like actions dropped into a rule
     pattern: soft, friendly, rounded (README: 'rounded = press me', radius-action 8 / radius-card 16) -> discs and pills at an 8px pitch, like grip dots
     steps and radii: 8, 16, 24 px; rx = radius-action (8) and radius-card (16); pills rx = half their height -->
<rect class="a" x="560" y="-20" width="240" height="180" rx="16"/>
<rect class="n" x="720" y="120" width="200" height="140" rx="16"/>
<rect class="o" x="520" y="176" width="120" height="120" rx="16"/>
<rect class="t" x="824" y="-16" width="160" height="96" rx="16"/>
<rect class="p" x="656" y="200" width="56" height="56" rx="8"/>
<g class="y"><rect x="592" y="24" width="88" height="24" rx="12"/><rect x="592" y="64" width="136" height="24" rx="12"/><rect x="592" y="104" width="64" height="24" rx="12"/></g>
<g class="y"><circle cx="752" cy="160" r="5"/><circle cx="768" cy="160" r="5"/><circle cx="752" cy="176" r="5"/><circle cx="768" cy="176" r="5"/><circle cx="752" cy="192" r="5"/><circle cx="768" cy="192" r="5"/></g>
</svg>
<p class="name">Kids Lab</p><p class="tag">One set of icons and shapes for every project, on the platform and the screen.</p>
</div></body></html>
""")
print("built", sum(len(v) for v in ASSETS.values()), "icons")
