#!/usr/bin/env bash
# Kids Lab QA: syntax pre-check, then the platform's self-test (#selftest) in headless Edge at 1366x900.
# Usage: bash tools/qa.sh [out-dir]   -> prints the report's first line; the full report is in <out-dir>/qa.txt
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"; PAGE="${QA_PAGE:-$HERE/../platform/index.html}"
OUT="${1:-${TMPDIR:-/tmp}/kidslab-qa}"; mkdir -p "$OUT"
export PYTHONIOENCODING=utf-8
python - "$PAGE" "$OUT/chk.js" <<'EOF'
import re,sys
s=open(sys.argv[1],encoding='utf-8').read()
m=re.findall(r'<script>(.*?)</script>',s,re.S); open(sys.argv[2],'w',encoding='utf-8').write(m[0] if m else '')   # a page with only script files has nothing to pre-check here
EOF
if ! node --check "$OUT/chk.js" 2> "$OUT/syntax.txt"; then echo "QA FAIL - SYNTAX ERROR: $(head -5 "$OUT/syntax.txt" | tr '\n' ' ')" | tee "$OUT/qa.txt"; exit 1; fi
# every local script file the page loads (not vendor/) must parse too: a syntax error there would only show as "NO REPORT"
python - "$PAGE" > "$OUT/scripts.txt" <<'EOF'
import re,sys,os
s=open(sys.argv[1],encoding='utf-8').read(); d=os.path.dirname(os.path.abspath(sys.argv[1]))
for f in re.findall(r'<script src="([^":]+\.js)"',s):
    if not f.startswith('vendor/'): print(os.path.join(d,f))
EOF
while IFS= read -r js; do js="${js%$'\r'}"
  if ! node --check "$js" 2> "$OUT/syntax.txt"; then echo "QA FAIL - SYNTAX ERROR in $(basename "$js"): $(head -5 "$OUT/syntax.txt" | tr '\n' ' ')" | tee "$OUT/qa.txt"; exit 1; fi
done < "$OUT/scripts.txt"
URL="file:///$(cygpath -m "$PAGE" 2>/dev/null || echo "$PAGE")${QA_QS:-}#selftest"
EDGE="/c/Program Files (x86)/Microsoft/Edge/Application/msedge.exe"
"$EDGE" --headless=new --disable-gpu --no-first-run --user-data-dir="$OUT/prof-$RANDOM" --window-size=1366,900 --virtual-time-budget=120000 --dump-dom "$URL" > "$OUT/dom.html" 2>/dev/null
python - "$OUT/dom.html" "$OUT/qa.txt" <<'EOF'
import re,html,sys
s=open(sys.argv[1],encoding='utf-8',errors='replace').read()
m=re.search(r'<pre id="qaOut">(.*?)</pre>',s,re.S)
r=html.unescape(m.group(1)) if m else 'NO REPORT; title='+str(re.findall(r'<title>(.*?)</title>',s))
open(sys.argv[2],'w',encoding='utf-8').write(r)
EOF
head -1 "$OUT/qa.txt"; grep -a "^FAIL\|CRASH" "$OUT/qa.txt" | head -60
