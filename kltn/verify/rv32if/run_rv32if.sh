#!/usr/bin/env bash
# Kiem tra CPU RV32IF (core_if_xif) - chay tat ca cac lop, in bang PASS/FAIL. Chay trong WSL, tu kltn/:
#   bash verify/rv32if/run_rv32if.sh                 # 5 lop (~30-40 phut, ACT4 lau nhat)
#   bash verify/rv32if/run_rv32if.sh unit ctest      # chi mot so lop: unit act4 diff xif ctest
# Log: verify/rv32if/build/<lop>.log, tong hop verify/rv32if/build/summary.txt
# Cac lop goi script / testbench co san trong repo (scripts/, tb/), khong chep sang day.
cd "$(dirname "$0")/../.." || exit 1
B=verify/rv32if/build
mkdir -p "$B"
layers=("$@")
[ ${#layers[@]} -eq 0 ] && layers=(unit act4 diff xif ctest)
S=$B/summary.txt
echo "RV32IF verify  $(date '+%F %T')  commit $(git rev-parse --short HEAD 2>/dev/null)" > "$S"
fail=0

run() {   # run <lop> <marker PASS> <lenh...>
    local name=$1 marker=$2; shift 2
    local t0=$(date +%s)
    "$@" > "$B/$name.log" 2>&1
    local rc=$? dt=$(( $(date +%s) - t0 ))
    local line
    line=$(grep -aE "$marker" "$B/$name.log" | tail -1)
    if [ $rc -eq 0 ] && [ -n "$line" ]; then st=PASS; else st=FAIL; fail=1; fi
    printf "%-6s %-4s %5ds  %s\n" "$name" "$st" "$dt" "${line:-exit=$rc, xem $B/$name.log}" | tee -a "$S"
}

for l in "${layers[@]}"; do
    case $l in
        unit)  run unit  'CORE_IF_.*_TESTS_PASS'  python3 scripts/run_core_if_tests.py --report-dir $B/unit_report ;;
        act4)  run act4  'ACT4_RTL_TESTS_PASS'    python3 scripts/run_act4_rtl.py --all --core_if_xif ;;
        diff)  run diff  'CORE_DIFF_PASS'         python3 scripts/run_core_diff.py --core_if_xif ;;
        xif)   run xif   'XIF_ADAPTER_ALL_PASS'   python3 scripts/run_xif_adapter.py ;;
        ctest) run ctest 'RV32IF_CTEST_PASS'      python3 verify/rv32if/ctest/tools/run_rv32if_ctests.py ;;
        *) echo "lop khong biet: $l (unit act4 diff xif ctest)"; exit 2 ;;
    esac
done
[ $fail -eq 0 ] && echo "RV32IF_VERIFY_PASS" | tee -a "$S" || echo "RV32IF_VERIFY_FAIL" | tee -a "$S"
exit $fail
