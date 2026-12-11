#!/usr/bin/env bash
# WSL front end of scripts/run_vivado_soc_xif.ps1 (Windows Vivado 2022.2).
#   ./scripts/run_vivado_soc_xif.sh                     # 100 MHz, full (bitstream + .bin/.hwh/.xsa)
#   ./scripts/run_vivado_soc_xif.sh 100 impl            # timing / utilization only
#   ./scripts/run_vivado_soc_xif.sh 100 bd              # project + block design for the GUI
#   ./scripts/run_vivado_soc_xif.sh 100 full --board kv260 --strategy Performance_Explore
#   ./scripts/run_vivado_soc_xif.sh 100 full --uncertainty 1.7      # constrain to 8.3 ns (~121 MHz) on the 100 MHz clock
#   ./scripts/run_vivado_soc_xif.sh 100 impl --variant cpu_only     # SoC with the RV32IF core only (baseline)
set -euo pipefail
script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
runner_win="$(wslpath -w "${script_dir}/run_vivado_soc_xif.ps1")"
args=()
for a in "$@"; do
    case "$a" in
        --board)    args+=("-Board") ;;
        --strategy) args+=("-Strategy") ;;
        --vivado)   args+=("-VivadoBat") ;;
        --variant)  args+=("-Variant") ;;
        --uncertainty) args+=("-Uncertainty") ;;
        *)          args+=("$a") ;;
    esac
done
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "${runner_win}" "${args[@]}"
