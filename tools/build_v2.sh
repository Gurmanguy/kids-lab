#!/usr/bin/env bash
# Builds platform-v2/index.html = the 1.0 platform + the 2.0 layer (platform-v2/v2_layer.js, v2.css). Usage: bash tools/build_v2.sh
set -e; KL="$(cd "$(dirname "$0")/.." && pwd)"; cd "$KL"
python - <<'PY'
s=open('platform/index.html',encoding='utf-8').read(); layer=open('platform-v2/v2_layer.js',encoding='utf-8').read(); css=open('platform-v2/v2.css',encoding='utf-8').read()
def rep(a,b):
    global s; assert s.count(a)==1,(a[:70],s.count(a)); s=s.replace(a,b)
rep('if(LV.n<6) return "obsghost";','if(LV.n<(P.key==="snake"?OBS_N:6)) return "obsghost";')
rep('if(LV.n===6 && !rules.some(r=>r.when==="touch_obstacle"&&r.do.length))','if(LV.n===(P.key==="snake"?OBS_N:6) && !rules.some(r=>r.when==="touch_obstacle"&&r.do.length))')
rep('lv.n<6 ? "ghost" : lv.n===6 ? "glow" : "normal";','lv.n<OBS_N ? "ghost" : lv.n===OBS_N ? "glow" : "normal";')
rep('case "press_up": return input==="up";','case "swipe": return !!input; case "press_up": return input==="up";')
rep('const score0=S.score, len0=S.snake.length+S.grow, dir0=S.dir;','const score0=S.score, len0=S.snake.length+S.grow, dir0=S.dir, vars0=[...(S.vars||[0,0,0])];')
rep('fire(S,rules,"check",r=> r.when==="score_at" ? (score0<r.n && S.score>=r.n) : (len0<r.n && len>=r.n), ev, lvl);','fire(S,rules,"check",r=> r.when==="score_at" ? (score0<r.n && S.score>=r.n) : /^v_at_\\d$/.test(r.when) ? (vars0[+r.when.slice(-1)]<r.n && (S.vars||[])[+r.when.slice(-1)]>=r.n) : (len0<r.n && len>=r.n), ev, lvl);')
i=s.index('</style>'); s=s[:i]+css+s[i:]
rep('{ const m=location.hash.match(/^#lv=(\d)$/)', layer+'\n{ const m=location.hash.match(/^#lv=(\d+)$/)')
rep('useProject(m?"snake":fl?"fly":"whack");','useProject(m?"snake":fl?"fly":w?"whack":"snake");')   # 2.0 opens on Snake
open('platform-v2/index.html','w',encoding='utf-8').write(s)
PY
echo "built platform-v2/index.html"
