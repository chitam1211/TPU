#!/usr/bin/env python3
"""Table of SoC builds at several clocks (scripts/run_vivado_soc_xif.sh <mhz> impl), from the
soc_summary.txt of each run folder.

  python3 scripts/soc_xif_sweep_table.py reports/vivado/runs/*_soc_xif_*MHz
Prints one row per run (requested / actual pl_clk0, WNS, TNS, failing endpoints, WHS, Fmax estimate,
LUTs, run time) and the highest clock that met timing.
"""
import re
import sys
from pathlib import Path


def parse(d):
    f = Path(d) / "soc_summary.txt"
    row = {"run": Path(d).name}
    if not f.is_file():
        row["note"] = "no soc_summary.txt (build failed or still running)"
        return row
    t = f.read_text(errors="replace")
    m = re.search(r"requested (\S+) MHz, actual (\S+) MHz", t) or re.search(r"pl_clk0 (\S+) MHz \(actual (\S+) MHz\)", t)
    if m:
        row["req"], row["act"] = m.group(1), m.group(2)
    m = re.search(r"WNS (\S+) ns\s+TNS (\S+) ns\s+failing endpoints (\S+)\s+WHS (\S+) ns", t)
    if m:
        row["wns"], row["tns"], row["fail"], row["whs"] = m.groups()
    else:
        m = re.search(r"WNS (\S+) ns", t)
        if m:
            row["wns"] = m.group(1)
    m = re.search(r"approximate Fmax of the whole SoC: (\S+) MHz", t)
    if m:
        row["fmax"] = m.group(1)
    m = re.search(r"CLB LUTs\s+(\d+)", t)
    if m:
        row["luts"] = m.group(1)
    m = re.search(r"run time: (\d+) min", t)
    if m:
        row["min"] = m.group(1)
    m = re.search(r"worst setup path \((\d+) logic levels\):\s*\n\s*from (\S+)", t)
    if m:
        row["levels"], row["from"] = m.groups()
    return row


def main():
    dirs = sorted(set(sys.argv[1:]))
    rows = [parse(d) for d in dirs if Path(d).is_dir()]
    hdr = f"{'requested':>9} {'actual':>8} {'WNS ns':>7} {'TNS ns':>9} {'fail':>5} {'WHS ns':>7} {'Fmax~':>6} {'LUTs':>6} {'min':>4}  run"
    print(hdr)
    best = None
    for r in rows:
        print(f"{r.get('req', '?'):>9} {r.get('act', '?'):>8} {r.get('wns', '?'):>7} {r.get('tns', '?'):>9} "
              f"{r.get('fail', '?'):>5} {r.get('whs', '?'):>7} {r.get('fmax', '?'):>6} {r.get('luts', '?'):>6} "
              f"{r.get('min', '?'):>4}  {r['run']}  {r.get('note', '')}")
        try:
            if float(r["wns"]) >= 0 and float(r.get("whs", "0")) >= 0:
                if best is None or float(r["act"]) > float(best["act"]):
                    best = r
        except (KeyError, ValueError):
            pass
    print()
    for r in rows:
        if "from" in r:
            print(f"  {r.get('req', '?')} MHz worst path ({r['levels']} levels) from {r['from']}")
    print()
    if best:
        print(f"Highest clock that met timing: {best['act']} MHz (requested {best['req']}), WNS {best['wns']} ns ({best['run']})")
    else:
        print("No run met timing")


if __name__ == "__main__":
    main()
