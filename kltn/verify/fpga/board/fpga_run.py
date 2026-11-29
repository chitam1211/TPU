#!/usr/bin/env python3
r"""fpga_run: chay test 3 scenario tren board Kria (KR260 / KV260) voi bitstream rv32if_xif_soc.

Chep ca thu muc board/ len board (cung cap voi soc_host.py, da co san trong thu muc nay), nap
bitstream (xem README.md cua Verify/fpga_test), roi:

  sudo python3 fpga_run.py                    # ca 3 scenario
  sudo python3 fpga_run.py --scenario 1       # 1, 2 va / hoac 3
  sudo python3 fpga_run.py --only madd.w.mm sys58 i8_8x8x8
  sudo -E python3 fpga_run.py --bit rv32if_xif_soc.bit     # Kria-PYNQ (.hwh cung thu muc)
  sudo python3 fpga_run.py --f-soc 105.4 --f-cpu 154.2      # Fmax dung cho cot [b] cua scenario 3

  1  tung lenh ma tran : s1/<lenh>/   image.hex + expect.json + sim.json   (58 lenh)
  2  he thong          : s2/<ten>/    imem.hex + dmem.hex + expect.json + sim.json + prog.lst
  3  nhan ma tran      : s3/<bai>/{matrix,rv32if}/ image.hex + expect.json + sim.json, bench.json

Moi test: PS nap IMEM / DMEM qua AXI BRAM Controller, chay cac buoc trong expect.json (RUN, cho
IRQ_STATUS, thao tac MREG / reset neu co), doc thanh ghi / MREG / DMEM, so voi golden. So CYCLES
cua board voi CYCLES mo phong (sim.json): khop nghia la so chu ky tung lenh trong sim.json (do
trong mo phong RTL) cung dung cho phan cung nay.

Ket qua (thu muc --out, mac dinh results/):
  board_report.txt    bang tong ket 3 scenario (giong sim_report.txt cua mo phong)
  board_results.json  ket qua tung test, CYCLES board / mo phong
  s1_cycles.csv, s2_cycles.csv, s3_perf.csv
  s1/<lenh>.log, s2/<ten>.log, s3/<bai>_<ban>.log   chi tiet tung case, tung word sai
"""
import argparse
import csv
import datetime
import json
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fpga_check as C  # noqa: E402
import soc_host as H    # noqa: E402

IMEM_WORDS = H.IMEM_BYTES // 4
DMEM_WORDS = H.DMEM_BYTES // 4


class Runner:
    def __init__(self, soc, mhz):
        self.soc, self.mhz = soc, mhz

    # ---- nap chuong trinh ----
    def load(self, d, exp):
        f = exp["files"]
        if "image" in f:
            words = H.read_image(os.path.join(d, f["image"]))
            imem = {i: v for i, v in words.items() if i < IMEM_WORDS}
            dmem = words
        else:
            imem = H.read_image(os.path.join(d, f["imem"]))
            dmem = H.read_image(os.path.join(d, f["dmem"]))
        if max(imem, default=0) >= IMEM_WORDS or max(dmem, default=0) >= DMEM_WORDS:
            raise ValueError("%s: anh chuong trinh vuot IMEM / DMEM" % d)
        s = self.soc
        s.stop()
        for i in range(IMEM_WORDS):
            s.imem.write(4 * i, imem.get(i, 0))
        for i in range(DMEM_WORDS):
            s.dmem.write(4 * i, dmem.get(i, 0))
        for i, v in imem.items():
            if s.imem.read(4 * i) != v:
                raise RuntimeError("doc lai IMEM sai o 0x%x: duong AXI BRAM hong?" % (4 * i))
        for i, v in dmem.items():
            if s.dmem.read(4 * i) != v:
                raise RuntimeError("doc lai DMEM sai o 0x%x: duong AXI BRAM hong?" % (4 * i))

    # ---- cac buoc PS ----
    def execute(self, exp):
        s = self.soc
        ro = C.new_readout()
        mc = exp.get("max_cycles", 3_000_000)
        for st in C.steps(exp):
            op = st[0]
            if op == "run":
                s.stop()
                s.w(H.IRQ_EN, 0)                         # hoi vong IRQ_STATUS, duong irq giu muc thap
                s.w(H.MAX_CYCLES, mc)
                s.w(H.CTRL, 1)
            elif op == "wait_done":
                limit = time.time() + 1.0 + 2.0 * mc / (self.mhz * 1e6)
                irq = 0
                while time.time() < limit:
                    irq = s.r(H.IRQ_STATUS)
                    if irq:
                        break
                ro["host"]["irq_status"] = irq
                if irq:
                    s.w(H.IRQ_STATUS, irq)               # W1C
            elif op == "w":
                s.w(st[1], st[2])
            elif op == "r":
                ro["host"][st[2]] = s.r(st[1])
            elif op == "dmem":
                s.dmem.write(st[1], st[2])
            elif op == "waitpc":
                ok, limit = 0, time.time() + 1.0
                while not ok and time.time() < limit:
                    pc = s.r(H.PC)
                    ok = int(st[1] <= pc <= st[2])
                ro["host"]["waitpc_ok"] = ok
            elif op == "waitcyc":
                limit = time.time() + 1.0
                while s.r(H.CYCLES) < st[1] and time.time() < limit:
                    pass
            elif op == "read_regs":
                for name in C.READ_REGS:
                    ro["reg"][name] = s.r(C.REG_OFF[name])
            elif op == "read_mreg":
                for r in range(8):
                    for i in range(4):
                        for j in range(4):
                            s.w(H.MSEL, (j << 16) | (i << 8) | r)
                            ro["mreg"][(r, i, j)] = s.r(H.MDATA)
            elif op == "read_dmem":
                for k in range(st[2]):
                    a = st[1] + 4 * k
                    ro["dmem"][a] = s.dmem.read(a)
            elif op == "stop":
                s.stop()
            else:
                raise ValueError("buoc khong biet: %r" % (st,))
        return ro

    def run_test(self, d):
        exp = C.load_json(os.path.join(d, "expect.json"))
        sim_p = os.path.join(d, "sim.json")
        sim = C.load_json(sim_p) if os.path.exists(sim_p) else None
        self.load(d, exp)
        ro = self.execute(exp)
        return exp, C.check(exp, ro), ro, sim


def list_dirs(root):
    return sorted(x for x in os.listdir(root) if os.path.isdir(os.path.join(root, x))) if os.path.isdir(root) else []


def main(argv=None, soc=None, where="board"):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--scenario", nargs="+", type=int, choices=[1, 2, 3], default=[1, 2, 3])
    ap.add_argument("--only", nargs="+", help="chi chay cac test / bai co ten nay")
    ap.add_argument("--bit", help="nap bitstream bang PYNQ (Overlay) va dung PYNQ MMIO")
    ap.add_argument("--mhz", type=float, default=None, help="clock PL cua board (mac dinh trong manifest.json: 100)")
    ap.add_argument("--f-soc", type=float, default=None, help="Fmax SoC co core ma tran, MHz (cot [b] scenario 3)")
    ap.add_argument("--f-cpu", type=float, default=None, help="Fmax RV32IF mot minh, MHz (cot [b] scenario 3)")
    ap.add_argument("--out", default=os.path.join(HERE, "results"))
    a = ap.parse_args(argv)

    man = C.load_json(os.path.join(HERE, "manifest.json"))
    mhz = a.mhz or man.get("f_board", 100.0)
    f_soc = a.f_soc or man.get("f_soc")
    f_cpu = a.f_cpu or man.get("f_cpu")
    if soc is None:
        bus = H.DevMem
        if a.bit:
            from pynq import Overlay
            Overlay(a.bit)
            bus = H.PynqMem
        soc = H.Soc(bus, mhz)                         # kiem tra ID / CONFIG (bitstream dung chua)
        where = "board (pl_clk0 %.1f MHz)" % mhz
    run = Runner(soc, mhz)
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    os.makedirs(a.out, exist_ok=True)
    want = set(a.only) if a.only else None
    allres, report = [], ["#" * 118,
                          " KET QUA FPGA TEST  -  %s  -  %s" % (where, stamp),
                          " Goi test build luc %s, RTL %s" % (man.get("built"), man.get("rtl")),
                          "#" * 118]
    summary = []

    def one(d, logname):
        exp, res, ro, sim = run.run_test(d)
        os.makedirs(os.path.dirname(logname), exist_ok=True)
        with open(logname, "w", encoding="utf-8") as f:
            f.write(C.test_log(exp, res, ro, where, sim, stamp))
        same = sim is not None and sim.get("cycles") == res["cycles"]
        allres.append(dict(C.summary_json(res), sim_cycles=(sim or {}).get("cycles"), cycles_match=same, dir=d))
        print("  %-16s %-5s case %3d/%-3d diem %6d/%-6d CYCLES %9s (mo phong %s%s)" % (
            exp["name"], res["status"], res["case_pass"], res["case_total"], res["checks"] - res["bad"],
            res["checks"], res["cycles"], (sim or {}).get("cycles"), "" if same else ", KHAC"))
        return exp, res, sim

    if 1 in a.scenario:
        print("Scenario 1: tung lenh ma tran")
        items = [one(os.path.join(HERE, "s1", n), os.path.join(a.out, "s1", n + ".log"))
                 for n in man.get("s1", []) if want is None or n in want]
        if items:
            L, ok = C.report_s1(items, where)
            report += L
            summary.append("Scenario 1: %d / %d lenh PASS" % (ok, len(items)))
            with open(os.path.join(a.out, "s1_cycles.csv"), "w", newline="") as f:
                w = csv.writer(f)
                w.writerow(["lenh", "case", "kind", "case_status", "lenh_chay", "EX_chu_ky", "core_chu_ky", "accepted"])
                for exp, res, sim in items:
                    st = {c["id"]: c["status"] for c in res["cases"]}
                    kinds = {c["id"]: c["kind"] for c in exp["cases"]}
                    for i in (sim or {}).get("insns", []):
                        if i.get("role") == "test":
                            w.writerow([exp["name"], i["case"], kinds.get(i["case"]), st.get(i["case"]), i["asm"],
                                        i["ex"], i["core"], i["acc"]])
    if 2 in a.scenario:
        print("Scenario 2: he thong RV32IF + core ma tran (CV-X-IF)")
        items = [one(os.path.join(HERE, "s2", n), os.path.join(a.out, "s2", n + ".log"))
                 for n in man.get("s2", []) if want is None or n in want]
        if items:
            L, ok = C.report_s2(items, where)
            report += L
            summary.append("Scenario 2: %d / %d chuong trinh PASS" % (ok, len(items)))
            with open(os.path.join(a.out, "s2_cycles.csv"), "w", newline="") as f:
                w = csv.writer(f)
                w.writerow(["chuong_trinh", "lan_chay", "pc", "lenh", "t_vao_EX", "EX_chu_ky", "core_chu_ky", "accepted"])
                for exp, res, sim in items:
                    for i in (sim or {}).get("insns", []):
                        w.writerow([exp["name"], i.get("run", 1), "0x%04x" % i["pc"], i["asm"], i["t"], i["ex"],
                                    i["core"], i["acc"]])
    if 3 in a.scenario:
        print("Scenario 3: nhan ma tran, co / khong co core ma tran")
        pairs = []
        for n in man.get("s3", []):
            if want is not None and n not in want:
                continue
            meta = C.load_json(os.path.join(HERE, "s3", n, "bench.json"))
            _, rm, _ = one(os.path.join(HERE, "s3", n, "matrix"), os.path.join(a.out, "s3", n + "_matrix.log"))
            _, rs, _ = one(os.path.join(HERE, "s3", n, "rv32if"), os.path.join(a.out, "s3", n + "_rv32if.log"))
            pairs.append((meta, rm, rs))
        if pairs:
            L, rows = C.report_s3(pairs, where, mhz, f_soc, f_cpu)
            report += L
            ok = sum(r["status"] == "PASS" for r in rows)
            tm = sum(r["cycles_matrix"] for r in rows)
            ts = sum(r["cycles_rv32if"] for r in rows)
            summary.append("Scenario 3: %d / %d bai PASS, tong chu ky co %d / khong %d -> x%.1f, giam %.2f%% thoi gian"
                           " (cung clock)" % (ok, len(rows), tm, ts, ts / tm if tm else 0, (1 - tm / ts) * 100 if ts else 0))
            with open(os.path.join(a.out, "s3_perf.csv"), "w", newline="") as f:
                w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
                w.writeheader()
                w.writerows(rows)

    mism = [r["name"] for r in allres if r["sim_cycles"] is not None and not r["cycles_match"]]
    report += ["", "#" * 118] + [" " + s for s in summary]
    report.append(" CYCLES board = mo phong: %d / %d test%s" % (
        len(allres) - len(mism), len(allres), "" if not mism else "  (khac: %s)" % ", ".join(mism)))
    fails = [r["name"] for r in allres if r["status"] != "PASS"]
    report.append(" KET QUA CHUNG: %s" % ("PASS" if not fails else "FAIL (%s)" % ", ".join(fails)))
    report.append("#" * 118)
    text = "\n".join(report) + "\n"
    name = "board_report.txt" if where.startswith("board") else "report.txt"
    with open(os.path.join(a.out, name), "w", encoding="utf-8") as f:
        f.write(text)
    with open(os.path.join(a.out, name.replace("report.txt", "results.json")), "w", encoding="utf-8") as f:
        json.dump(allres, f, indent=1)
    print("\n".join(report[-(len(summary) + 3):]))
    print("Bao cao: %s" % os.path.join(a.out, name))
    return 0 if not fails else 1


if __name__ == "__main__":
    sys.exit(main())
