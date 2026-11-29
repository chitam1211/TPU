#!/usr/bin/env bash
# Overnight verification of the SoC block design (WSL; Vivado 2022.2 on Windows). Stages, in order:
#   cases    python3 tb/soc_xif/bd_cases.py prepare: test cases + iverilog reference snapshots  (~2 min)
#   timing   timing analysis of the newest routed soc_xif build (fpga/soc_xif/tcl/timing_soc_xif.tcl)  (~10 min)
#   behav    xsim of the real block design (SmartConnect, AXI BRAM Controllers, Block Memory
#            Generators, proc_sys_reset, rv32if_xif_soc), cases_behav.txt, full memory load and
#            read-back, compared with iverilog and the golden model  (~30 s per case)
#   mass     the same simulation for every case (cases_mass.txt, e.g. ~1050 after
#            run_matrix_sw.py --xif --random 500 --random-mix 500), +sparse load / read-back
#            (not in the default stages; a few s per case)
#   netlist  out-of-context implementation of that design + post-implementation functional
#            simulation of the routed netlist, 4 cases, compared with iverilog  (~1.5-2.5 h)
#   sweep    build_soc_xif.tcl in impl mode at each clock of --mhz (default 110 115 120; 105 is added
#            when 110 fails), table of WNS / Fmax, then the timing analysis of the fastest run that
#            met timing  (~45-60 min per clock)
# A failing stage is recorded and the next one still runs.
# Resume: behav, mass and netlist simulate only the cases without a finished snapshot
# (bd_cases.py pending); prepare keeps the snapshots of unchanged cases, --fresh drops them.
# Cases: sim/build/matrix_sw/core_matrix_xif (run_matrix_sw.py --xif) and, when built,
# ops_core_matrix_xif (run_matrix_ops.py --xif).
#   ./scripts/run_soc_xif_overnight.sh
#   ./scripts/run_soc_xif_overnight.sh --stages "cases behav"        # only some stages
#   ./scripts/run_soc_xif_overnight.sh --stages "cases behav mass netlist"   # ~1000-case regression
#   ./scripts/run_soc_xif_overnight.sh --stages "cases behav mass" --mass-max 400   # mass: 400 of them
#   ./scripts/run_soc_xif_overnight.sh --stages mass              # continue a stopped mass stage
#   ./scripts/run_soc_xif_overnight.sh --stages "cases behav mass" --fresh   # rerun every case
#   ./scripts/run_soc_xif_overnight.sh --mhz "105 110 115 120 125"
# Summary: reports/vivado/runs/<yyyyMMdd_HHmmss>_soc_xif_overnight/overnight_summary.txt
# (written after every stage, so it can be read while the night runs).
set -uo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
kltn="$(cd "$script_dir/.." && pwd)"
stages="cases timing behav netlist sweep"
mhz_list="110 115 120"
mass_max=0
fresh=""
while [ $# -gt 0 ]; do
    case "$1" in
        --stages) stages="$2"; shift 2 ;;
        --mhz)    mhz_list="$2"; shift 2 ;;
        --mass-max) mass_max="$2"; shift 2 ;;
        --fresh) fresh="--fresh"; shift ;;
        *) echo "unknown option $1"; exit 2 ;;
    esac
done

out="$kltn/reports/vivado/runs/$(date +%Y%m%d_%H%M%S)_soc_xif_overnight"
mkdir -p "$out"
summary="$out/overnight_summary.txt"
cases_dir="$kltn/tb/soc_xif/build/bd_cases"
ps1="$(wslpath -w "$script_dir/run_soc_xif_verify.ps1")"
{
    echo "SoC block design verification, started $(date '+%Y-%m-%d %H:%M')"
    echo "stages: $stages; sweep clocks: $mhz_list MHz"
    echo "git: $(git -C "$kltn" log -1 --format='%h %s' 2>/dev/null)"
    echo
} > "$summary"

note() { echo "$*" | tee -a "$summary"; }
has() { case " $stages " in *" $1 "*) return 0 ;; *) return 1 ;; esac; }
run_folder() {   # Windows run folder printed by run_soc_xif_verify.ps1, as a WSL path
    local w
    w="$(grep -a 'RUN_FOLDER' "$1" | tail -1 | sed 's/.*RUN_FOLDER //; s/\r$//')"
    [ -n "$w" ] && wslpath -u "$w" 2>/dev/null
}
verify() {   # verify <stage> <log> [extra args]: run_soc_xif_verify.ps1, return its exit status
    local st="$1" log="$2"; shift 2
    powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$ps1" -Stage "$st" "$@" > "$log" 2>&1
}
stage_time() { echo "$(( ($(date +%s) - $1) / 60 )) min"; }

cases_ok=1
if has cases; then
    t=$(date +%s)
    note "== cases: test cases and iverilog reference"
    if python3 "$kltn/tb/soc_xif/bd_cases.py" prepare --mass-max "$mass_max" $fresh > "$out/cases.log" 2>&1 && grep -q BD_CASES_READY "$out/cases.log"; then
        note "   OK ($(stage_time $t)): $(grep -c . "$cases_dir/cases_behav.txt") behavioral cases, $(grep -c . "$cases_dir/cases_mass.txt" 2>/dev/null || echo 0) mass cases, $(grep -c . "$cases_dir/cases_netlist.txt") netlist cases"
        grep -aE '^(sw/matrix cases from|golden C )' "$out/cases.log" | sed 's/^/   | /' | tee -a "$summary"
    else
        cases_ok=0
        note "   FAILED ($(stage_time $t)): see $out/cases.log"
        tail -5 "$out/cases.log" | sed 's/^/   | /' | tee -a "$summary"
    fi
fi
[ -f "$cases_dir/cases_behav.txt" ] || cases_ok=0

if has timing; then
    t=$(date +%s)
    note "== timing: analysis of the newest routed soc_xif build"
    if verify timing "$out/timing.log"; then
        rf="$(run_folder "$out/timing.log")"
        note "   OK ($(stage_time $t)): $rf/timing_analysis.txt"
        sed -n '1,12p' "$rf/timing_analysis.txt" | sed 's/^/   | /' | tee -a "$summary"
    else
        note "   FAILED ($(stage_time $t)): see $out/timing.log"
        grep -aE '^(ERROR|FAILED|CRITICAL)' "$out/timing.log" | head -5 | sed 's/^/   | /' | tee -a "$summary"
    fi
fi

sim_stage() {   # sim_stage behav|mass|netlist: simulate the cases without a finished snapshot, compare all
    local st="$1" t rf n_todo sim_ok=1
    t=$(date +%s)
    note "== $st: Vivado simulation of the block design"
    if [ "$cases_ok" != 1 ]; then note "   SKIPPED: no case lists (stage cases failed)"; return; fi
    python3 "$kltn/tb/soc_xif/bd_cases.py" pending "$st" > "$out/pending_$st.log" 2>&1
    n_todo="$(grep -a '^PENDING' "$out/pending_$st.log" | awk '{print $2}')"
    note "   | $(head -1 "$out/pending_$st.log")"
    if [ "${n_todo:-x}" = 0 ]; then
        note "   | no case to simulate (all snapshots kept from earlier runs; --fresh reruns them)"
    else
        verify "$st" "$out/$st.log" -Cases "$(wslpath -w "$cases_dir/cases_${st}_todo.txt")"
        rf="$(run_folder "$out/$st.log")"
        if [ -z "$rf" ] || [ ! -f "$rf/bd_sim_$st.txt" ]; then
            note "   FAILED ($(stage_time $t)): Vivado did not finish the simulation, see $out/$st.log and ${rf:-the run folder}/vivado.log"
            grep -aE '^(ERROR|FAILED|CRITICAL)' "$out/$st.log" | head -8 | sed 's/^/   | /' | tee -a "$summary"
            return
        fi
        grep -aE 'BD_TB_DONE|missing|NO_LOG|synthesis' "$rf/bd_sim_$st.txt" | sed 's/^/   | /' | tee -a "$summary"
        grep -a 'CHECK FAIL' "$rf/bd_sim_$st.txt" | head -10 | sed 's/^/   | /' | tee -a "$summary"
        grep -aq 'fail=0' "$rf/bd_sim_$st.txt" || sim_ok=0
    fi
    python3 "$kltn/tb/soc_xif/bd_cases.py" compare "$st" > "$out/compare_$st.log" 2>&1
    if [ "$(wc -l < "$out/compare_$st.log")" -le 80 ]; then
        sed 's/^/   | /' "$out/compare_$st.log" | tee -a "$summary" > /dev/null
    else   # long list: only the failing cases and the result line (all of them in compare_$st.log)
        grep -avE '^[^ ]+ +PASS ' "$out/compare_$st.log" | head -40 | sed 's/^/   | /' | tee -a "$summary" > /dev/null
        note "   | ($(grep -acE '^[^ ]+ +PASS ' "$out/compare_$st.log") PASS lines in $out/compare_$st.log)"
    fi
    if [ "$sim_ok" = 1 ] && grep -q BD_COMPARE_PASS "$out/compare_$st.log"; then
        ng="$(grep -ac 'golden C .* equal' "$out/compare_$st.log")"
        note "   PASS ($(stage_time $t)): testbench checks and snapshots equal to iverilog, matrix C equal to the golden model in $ng case(s); ${rf:-no new simulation}"
    else
        note "   FAIL ($(stage_time $t)): ${rf:+$rf (bd_sim_$st.txt, xsim_$st.log), }$out/compare_$st.log"
    fi
}
has behav && sim_stage behav
has mass && sim_stage mass
has netlist && sim_stage netlist

if has sweep; then
    note "== sweep: SoC build (impl) at $mhz_list MHz"
    runs=()
    sweep_one() {
        local f="$1" t rf
        t=$(date +%s)
        "$script_dir/run_vivado_soc_xif.sh" "$f" impl > "$out/sweep_${f}MHz.log" 2>&1
        rf="$(grep -a 'Run folder' "$out/sweep_${f}MHz.log" | head -1 | sed 's/^Run folder *: *//; s/\r$//')"
        rf="$(wslpath -u "$rf" 2>/dev/null)"
        if [ -n "$rf" ] && [ -f "$rf/soc_summary.txt" ]; then
            runs+=("$rf")
            note "   $f MHz ($(stage_time $t)): $(grep -a -m1 'WNS' "$rf/soc_summary.txt" | sed 's/^ *//')"
        else
            note "   $f MHz FAILED ($(stage_time $t)): see $out/sweep_${f}MHz.log"
        fi
    }
    for f in $mhz_list; do
        n_before=${#runs[@]}
        sweep_one "$f"
        met=0
        if [ ${#runs[@]} -gt "$n_before" ] && grep -aq 'timing met' "${runs[-1]}/soc_summary.txt"; then met=1; fi
        if [ "$f" = 110 ] && [ "$met" = 0 ] && [[ " $mhz_list " != *" 105 "* ]]; then
            note "   110 MHz did not meet timing: adding 105 MHz"
            sweep_one 105
        fi
    done
    old="$(ls -d "$kltn"/reports/vivado/runs/*_soc_xif_full_100MHz 2>/dev/null | tail -1)"
    python3 "$script_dir/soc_xif_sweep_table.py" $old "${runs[@]}" > "$out/sweep_table.txt" 2>&1
    sed 's/^/   | /' "$out/sweep_table.txt" | tee -a "$summary"
    best="" best_mhz=0
    for rf in "${runs[@]}"; do
        if grep -aq 'timing met' "$rf/soc_summary.txt"; then
            m="$(grep -ao 'requested [0-9]*' "$rf/soc_summary.txt" | head -1 | awk '{print $2}')"
            [ "${m:-0}" -gt "$best_mhz" ] && { best="$rf"; best_mhz="$m"; }
        fi
    done
    if [ -n "$best" ]; then
        dcp="$kltn/build/vivado/runs/$(basename "$best")/proj/soc.runs/impl_1/system_wrapper_routed.dcp"
        t=$(date +%s)
        if verify timing "$out/timing_${best_mhz}MHz.log" -Dcp "$(wslpath -w "$dcp")"; then
            rf="$(run_folder "$out/timing_${best_mhz}MHz.log")"
            note "   timing analysis of the $best_mhz MHz build ($(stage_time $t)): $rf/timing_analysis.txt"
        else
            note "   timing analysis of the $best_mhz MHz build FAILED: $out/timing_${best_mhz}MHz.log"
        fi
    fi
fi

note ""
note "finished $(date '+%Y-%m-%d %H:%M')"
note "OVERNIGHT_DONE: $summary"
