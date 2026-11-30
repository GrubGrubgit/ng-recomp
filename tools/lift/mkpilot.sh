#!/bin/sh
# mkpilot.sh -- NG pilot: banks 3+4+5+6+7 -> combined engine.
set -e
cd "$(dirname "$0")"
ROOT="$(cd ../../.. && pwd)"
DIS="$ROOT/ng-disasm"
W="$ROOT/work/banks-ng"
INFO="$DIS/info"
VEC="vec-base.txt"
if [ ! -f "$W/prg5_auto.s" ]; then
  echo "missing; run disasm rebuild.sh first"
  exit 1
fi
echo "== pass 1: snips =="
python3 gen_bank.py "$W/prg3_auto.s" "$INFO/prg3_auto.info" 3 build/bank3.snip build/bank3.c "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg4_auto.s" "$INFO/prg4_auto.info" 4 build/bank4.snip build/bank4.c "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg5_auto.s" "$INFO/prg5_auto.info" 5 build/bank5.snip build/bank5.c "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg6_auto.s" "$INFO/prg6_auto.info" 6 build/bank6.snip build/bank6.c "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg7_auto.s" "$INFO/prg7_auto.info" 7 build/bank7.snip build/bank7.c FFFA-FFFF "VEC:$VEC" > /dev/null
echo "== addrmap/prov =="
python3 gen_addr.py build/addrmap.txt build/prov.txt build/bank3.snip 3 build/bank4.snip 4 build/bank5.snip 5 build/bank6.snip 6 build/bank7.snip 7
echo "== pass 2: final lift =="
AM="ADDRMAP:build/addrmap.txt PROV:build/prov.txt"
python3 gen_bank.py "$W/prg3_auto.s" "$INFO/prg3_auto.info" 3 build/bank3.snip build/bank3.c $AM "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg4_auto.s" "$INFO/prg4_auto.info" 4 build/bank4.snip build/bank4.c $AM "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg5_auto.s" "$INFO/prg5_auto.info" 5 build/bank5.snip build/bank5.c $AM "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg6_auto.s" "$INFO/prg6_auto.info" 6 build/bank6.snip build/bank6.c $AM "VEC:$VEC" > /dev/null
python3 gen_bank.py "$W/prg7_auto.s" "$INFO/prg7_auto.info" 7 build/bank7.snip build/bank7.c FFFA-FFFF $AM "VEC:$VEC" > /dev/null
echo "== combine + build =="
mkdir -p build/eng
python3 - <<'PYEOF'
import os
L = os.path.join(os.getcwd(), "build")
def body(p):
    return open(os.path.join(L, p)).read().replace('#include "runtime.h"', '')
out = '#include "runtime.h"\nstatic void engine_trap(const char *site);\n'
for p in ["bank3.c", "bank4.c", "bank5.c", "bank6.c", "bank7.c"]:
    out += body(p) + "\n"
out += open("../engine/engine_main.c").read()
out = out.replace("__builtin_trap();", "engine_trap(__func__);")
open(os.path.join(L, "eng", "combined_run.c"), "w").write(out)
print("combined bytes:", len(out))
PYEOF
${CC:-cc} -O0 -I. build/eng/combined_run.c -o build/eng/eng_run
echo "OK: build/eng/eng_run"
