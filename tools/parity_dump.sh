#!/usr/bin/env bash
# Dumps the platform's parity cases (#parity) to a JSON file. Usage: bash kids-lab/tools/parity_dump.sh out.json
HERE="$(cd "$(dirname "$0")" && pwd)"; PAGE="$HERE/../platform/index.html"; OUT="$1"; TMP="$(dirname "$OUT")"
"/c/Program Files (x86)/Microsoft/Edge/Application/msedge.exe" --headless=new --disable-gpu --no-first-run --user-data-dir="$TMP/pprof-$RANDOM" --window-size=1366,900 --virtual-time-budget=60000 --dump-dom "file:///$(cygpath -m "$PAGE")#parity" > "$TMP/parity_dom.html" 2>/dev/null
PYTHONIOENCODING=utf-8 python - "$TMP/parity_dom.html" "$OUT" <<'PY'
import re,html,sys,json
s=open(sys.argv[1],encoding='utf-8',errors='replace').read()
m=re.search(r'<pre id="parityOut">(.*?)</pre>',s,re.S)
t=html.unescape(m.group(1)) if m else 'NO OUTPUT'
if not t.startswith('{'): print(t[:2000]); sys.exit(1)
d=json.loads(t); open(sys.argv[2],'w',encoding='utf-8').write(t)
print(len(d['cases']),'cases;', ', '.join(f"{c['pk']}{c['n']}:s{c['score']}{' over' if c['over'] else ''}{' won' if c['won'] else ''}" for c in d['cases']))
print('samples', [x['title'] for x in d['samples']], [len(json.dumps(x,ensure_ascii=False).encode()) for x in d['samples']])
PY
