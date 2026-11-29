#!/usr/bin/env bash
# Check tb_soc_xif_bd.sv (the Vivado block design testbench) without Vivado: iverilog with
# bd_stub_wrapper.sv in place of the block design, on the cases of bd_cases.py prepare.
#   bash tb/soc_xif/run_bd_stub.sh          # 3 netlist cases (+sparse), then the 14 behavioral cases
# Expect BD_COMPARE_PASS twice. Logs in tb/soc_xif/build/bd_stub/.
set -e
here="$(cd "$(dirname "$0")" && pwd)"
kltn="$(cd "$here/../.." && pwd)"
py=python3; "$py" -c "" 2>/dev/null || py=python
cases="$here/build/bd_cases"
[ -f "$cases/cases_behav.txt" ] || "$py" "$here/bd_cases.py" prepare > /dev/null
build="$here/build/bd_stub"
mkdir -p "$build"
files="$("$py" -c "
import sys; sys.path.insert(0, sys.argv[1]); import host_sim
print(' '.join(f for f in host_sim.sources() if not f.endswith('tb_soc_image.sv')))" "$here")"
iverilog -g2012 -s tb_soc_xif_bd -o "$build/tb.vvp" $files "$here/bd_stub_wrapper.sv" "$here/tb_soc_xif_bd.sv" \
    2>&1 | grep -v 'sorry: ' || true
list="$cases/cases_netlist.txt"
command -v cygpath > /dev/null && list="$(cygpath -m "$list")"
vvp -n "$build/tb.vvp" +cases="$list" +tag=stub_sparse +sparse > "$build/sparse.log" 2>&1
grep -E 'CHECK FAIL|BD_TB_DONE' "$build/sparse.log"
"$py" "$here/bd_cases.py" compare stub_sparse cases_netlist.txt
list="$cases/cases_behav.txt"
command -v cygpath > /dev/null && list="$(cygpath -m "$list")"
vvp -n "$build/tb.vvp" +cases="$list" +tag=stub > "$build/full.log" 2>&1
grep -E 'CHECK FAIL|BD_TB_DONE' "$build/full.log"
"$py" "$here/bd_cases.py" compare stub
