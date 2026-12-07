#!/usr/bin/env python3
r"""bd_sim: chay goi board/ (7 scenario) tren mo phong BLOCK DESIGN CUA BOARD (Vivado xsim, PS = VIP).

  python Verify\fpga\tools\bd_sim.py                          # moi test trong board/manifest.json
  python Verify\fpga\tools\bd_sim.py --scenario soc_infra system
  python Verify\fpga\tools\bd_sim.py --only b01_regs madd.w.mm sys58 i8_8x8x8
  python Verify\fpga\tools\bd_sim.py --parse-only             # chi doc lai build/bd_sim/bd_sim.log
  python Verify\fpga\tools\bd_sim.py --vivado D:\Xilinx\Vivado\2022.2\bin\vivado.bat

Block design = kltn/fpga/soc_xif/tcl/build_soc_xif.tcl che do "bd" (dung ban build bitstream, khong chep
cau hinh IP), testbench tb/tb_fpga_bd.sv dong vai phan mem tren ARM qua API cua Zynq UltraScale+ VIP:
moi thao tac di qua HPM0 -> SmartConnect -> thanh ghi / AXI BRAM Controller -> BMG, ket thuc bang chan
pl_ps_irq0. Cung job (tools/build_fpga.py step_line), cung expect.json, cung code kiem (board/fpga_check.py)
voi board; CYCLES duoc so voi sim.json (mo phong Icarus cua SoC).
Can goi board/ da build (tools/build_fpga.py). Chay Vivado mot minh (16 GB RAM).
Ket qua: build/bd_sim/ report.txt (cung dinh dang board_report.txt), results.json, logs/<scenario>/<test>.log
"""
import argparse
import datetime
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
BOARD = os.path.join(ROOT, "board")
WORK = os.path.join(ROOT, "build", "bd_sim")
sys.path.insert(0, HERE)
import build_fpga as BF   # noqa: E402
C = BF.C
WHERE = "block design cua board (xsim, PS VIP + IP that)"
VIVADO = r"E:\Xilinx\Vivado\2022.2\bin\vivado.bat"


def tests(man, scen, want):
    """-> [(scenario, key, thu muc)] theo thu tu C.SCENARIOS; gemm_speedup: 2 ban matrix / rv32if."""
    out = []
    for sc in [s for s in C.SCENARIOS if s in scen]:
        for n in man.get(sc, []):
            if want is not None and n not in want:
                continue
            if sc == "gemm_speedup":
                for tag in ("matrix", "rv32if"):
                    out.append((sc, "%s_%s" % (n, tag), os.path.join(BOARD, sc, n, tag)))
            else:
                out.append((sc, n, os.path.join(BOARD, sc, n)))
    return out


def job_files(exp, d):
    f = exp["files"]
    if "image" in f:
        return [("image", os.path.join(d, f["image"]))]
    return [("imem", os.path.join(d, f["imem"])), ("dmem_file", os.path.join(d, f["dmem"]))]


def parse(log):
    """-> {key: (ro, errs)} tu cac doan BD_JOB ... CT_JOB_END cua simulate.log."""
    jobs, cur, key = {}, None, None
    for line in open(log, encoding="utf-8", errors="replace"):
        t = line.split()
        if not t:
            continue
        if t[0] == "BD_JOB":
            key, cur = t[1], (C.new_readout(), [])
            jobs[key] = cur
        elif cur is None:
            continue
        elif t[0] == "RO" and len(t) >= 4:
            ro = cur[0]
            if t[1] == "reg":
                ro["reg"][t[2]] = int(t[3], 16)
            elif t[1] == "mreg":
                ro["mreg"][(int(t[2]), int(t[3]), int(t[4]))] = int(t[5], 16)
            elif t[1] == "dmem":
                ro["dmem"][int(t[2], 16)] = int(t[3], 16)
            elif t[1] == "host":
                ro["host"][t[2]] = int(t[3], 16)
        elif t[0] == "CT_ERROR":
            cur[1].append(line.strip())
        elif t[0] == "CT_JOB_END":
            cur[1].append("__end__")
    return jobs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--scenario", nargs="+", choices=C.SCENARIOS, default=list(C.SCENARIOS))
    ap.add_argument("--only", nargs="+")
    ap.add_argument("--vivado", default=VIVADO)
    ap.add_argument("--parse-only", action="store_true")
    a = ap.parse_args()
    man = C.load_json(os.path.join(BOARD, "manifest.json"))
    want = set(a.only) if a.only else None
    todo = tests(man, a.scenario, want)
    if not todo:
        sys.exit("khong co test nao (build goi board/ truoc: tools/build_fpga.py)")
    os.makedirs(os.path.join(WORK, "jobs"), exist_ok=True)
    jl = os.path.join(WORK, "jobs.txt")
    with open(jl, "w", newline="\n") as f:
        for sc, key, d in todo:
            exp = C.load_json(os.path.join(d, "expect.json"))
            jf = os.path.join(WORK, "jobs", "%s_%s.txt" % (sc, key))
            with open(jf, "w", newline="\n") as g:
                g.write(BF.job_text(exp, job_files(exp, d)))
            f.write("%s/%s %s\n" % (sc, key, jf.replace("\\", "/")))
    log = os.path.join(WORK, "bd_sim.log")
    if not a.parse_only:
        if os.path.exists(log):
            os.remove(log)
        # compile.bat cua xsim khong chay ("not recognized") khi co bien nay; os.environ tren Windows viet hoa ten
        env = {k: v for k, v in os.environ.items() if k.upper() != "NODEFAULTCURRENTDIRECTORYINEXEPATH"}
        tcl = os.path.join(ROOT, "bd", "sim_board_bd.tcl")
        tb = os.path.join(ROOT, "tb", "tb_fpga_bd.sv")
        print("Vivado xsim: block design cua board, %d job (vai chuc phut) ..." % len(todo))
        r = subprocess.run([a.vivado, "-mode", "batch", "-nojournal", "-log", os.path.join(WORK, "vivado.log"),
                            "-source", tcl, "-tclargs", BF.REPO, WORK, jl, tb], cwd=WORK, env=env,
                           capture_output=True, text=True)
        with open(os.path.join(WORK, "vivado.out"), "w", encoding="utf-8") as f:
            f.write(r.stdout + r.stderr)
        if not os.path.exists(log):
            sys.exit("Vivado khong tao bd_sim.log (rc %d), xem %s" % (r.returncode, os.path.join(WORK, "vivado.out")))
    got = parse(log)
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    results, byscen = [], {sc: ({} if sc == "gemm_speedup" else []) for sc in C.SCENARIOS}
    for sc, key, d in todo:
        exp = C.load_json(os.path.join(d, "expect.json"))
        sim_p = os.path.join(d, "sim.json")
        sim = C.load_json(sim_p) if os.path.exists(sim_p) else None
        ro, errs = got.get("%s/%s" % (sc, key), (C.new_readout(), ["job khong chay (xem bd_sim.log)"]))
        res = C.check(exp, ro)
        ended = "__end__" in errs
        errs = [e for e in errs if e != "__end__"]
        if errs or not ended:
            res["status"] = "FAIL"
            res["end_msg"] = "; ".join(errs + ([] if ended else ["job khong chay het"]))
            res["end_ok"] = False
        logd = os.path.join(WORK, "logs", sc)
        os.makedirs(logd, exist_ok=True)
        with open(os.path.join(logd, key + ".log"), "w", encoding="utf-8") as f:
            f.write(C.test_log(exp, res, ro, WHERE, sim, stamp))
        comp = C.cycles_comparable(exp)
        same = sim is not None and sim.get("cycles") == res["cycles"]
        results.append(dict(C.summary_json(res), sim_cycles=(sim or {}).get("cycles") if comp else None,
                            cycles_match=same))
        print("  %-12s %-22s %-5s case %3d/%-3d diem %6d/%-6d CYCLES %9s (Icarus %s%s)%s" % (
            sc, key, res["status"], res["case_pass"], res["case_total"], res["checks"] - res["bad"], res["checks"],
            res["cycles"], (sim or {}).get("cycles"), "" if same or not comp else ", KHAC",
            "  [%s]" % res["end_msg"] if res["status"] != "PASS" and res["end_msg"] else ""))
        if sc == "gemm_speedup":
            byscen[sc][key] = res
        else:
            byscen[sc].append((exp, res, sim))
    rep = ["#" * 118, " KET QUA MO PHONG BLOCK DESIGN CUA BOARD  -  %s" % stamp,
           " Goi test build luc %s, RTL %s" % (man.get("built"), man.get("rtl")), "#" * 118]
    summ = []
    for sc, fn in (("soc_infra", C.report_soc_infra), ("matrix_insn", C.report_matrix_insn),
                   ("rv32if_insn", C.report_rv32if_insn), ("xif", C.report_xif), ("system", C.report_system)):
        if byscen[sc]:
            L, ok = fn(byscen[sc], WHERE)
            rep += L
            summ.append("%s: %d / %d PASS" % (sc, ok, len(byscen[sc])))
    gs = byscen["gemm_speedup"]
    if gs:
        pairs = []
        for n in man.get("gemm_speedup", []):
            if n + "_matrix" in gs and n + "_rv32if" in gs:
                meta = C.load_json(os.path.join(BOARD, "gemm_speedup", n, "bench.json"))
                pairs.append((meta, gs[n + "_matrix"], gs[n + "_rv32if"]))
        if pairs:
            L, rows = C.report_gemm_speedup(pairs, WHERE, man.get("f_board", 100.0), man.get("f_soc"), man.get("f_cpu"))
            rep += L
            summ.append("gemm_speedup: %d / %d bai PASS" % (sum(r["status"] == "PASS" for r in rows), len(rows)))
    if byscen["random"]:
        L, ok = C.report_random(byscen["random"], WHERE)
        rep += L
        summ.append("random: %d / %d PASS" % (ok, len(byscen["random"])))
    mism = [r["name"] for r in results if r["sim_cycles"] is not None and not r["cycles_match"]]
    fails = [r["name"] for r in results if r["status"] != "PASS"]
    rep += ["", "#" * 118] + [" " + s for s in summ]
    ncomp = sum(1 for r in results if r["sim_cycles"] is not None)
    rep.append(" CYCLES block design = Icarus: %d / %d test%s (khong so: soc_infra, t08 - phu thuoc thoi diem PS)" % (
        ncomp - len(mism), ncomp, "" if not mism else "  (khac: %s)" % ", ".join(mism)))
    rep.append(" KET QUA BLOCK DESIGN: %s" % ("PASS" if not fails else "FAIL (%s)" % ", ".join(fails)))
    rep.append("#" * 118)
    with open(os.path.join(WORK, "report.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(rep) + "\n")
    with open(os.path.join(WORK, "results.json"), "w", encoding="utf-8") as f:
        json.dump(results, f, indent=1)
    print("\n".join(rep[-(len(summ) + 4):]))
    print("Bao cao: %s" % os.path.join(WORK, "report.txt"))
    sys.exit(1 if fails or mism else 0)


if __name__ == "__main__":
    main()
