#!/usr/bin/env python3
r"""fpga_run: chay cac scenario test tren board Kria (KR260 / KV260) voi bitstream rv32if_xif_soc.

Chep ca thu muc board/ len board (cung cap voi soc_host.py, da co san trong thu muc nay), nap
bitstream (xem Verify/fpga/README.md), roi:

  sudo python3 fpga_run.py                                  # ca 7 scenario, theo thu tu duoi day
  sudo python3 fpga_run.py --scenario gemm_speedup          # 1 hoac vai scenario (theo ten)
  sudo python3 fpga_run.py --only madd.w.mm fadd.s sys58 i8_8x8x8 hazard_03
  sudo -E python3 fpga_run.py --bit rv32if_xif_soc.bit     # Kria-PYNQ (.hwh cung thu muc)
  sudo python3 fpga_run.py --f-soc 105.4 --f-cpu 154.2      # Fmax dung de tinh thoi gian gemm_speedup

  soc_infra     phan quanh SoC     : soc_infra/<test>/   image.hex (hoac imem / dmem.hex) + expect.json + sim.json
                                     thanh ghi, BRAM qua AXI BRAM Controller (mau, byte / halfword), 2 cong BRAM,
                                     watchdog, IRQ (chan irq doc qua GIC, SKIP neu Linux chan), clock pl_clk0
  matrix_insn   tung lenh ma tran  : matrix_insn/<lenh>/ image.hex + expect.json + sim.json   (58 lenh)
  rv32if_insn   tung lenh RV32IF   : rv32if_insn/<lenh>/ image.hex + expect.json + sim.json   (64 test: 37 RV32I,
                                     26 RV32F + fcsr; ket qua + fflags, 5 rm tinh + dyn; MDONE_CNT = 0)
  xif           giao dien CV-X-IF  : xif/<ten>/          imem.hex + dmem.hex + expect.json + sim.json + prog.lst
                                     (issue / tu choi, register, result, memory, flush; case XIF_BUS chi mo phong -> SKIP)
  system        he thong CV-X-IF   : system/<ten>/       imem.hex + dmem.hex + expect.json + sim.json + prog.lst
  gemm_speedup  co / khong core MT : gemm_speedup/<bai>/{matrix,rv32if}/ image.hex + expect.json + sim.json, bench.json
  random        ngau nhien         : random/<nhom>_<k>/  imem.hex + dmem.hex + expect.json + sim.json + prog.lst
                                     (nhom: mix, int8_mac, fp32_mac, ew, tile_cfg, hazard, branch; seed trong expect.json)

Moi test: PS nap IMEM / DMEM qua AXI BRAM Controller, chay cac buoc trong expect.json (RUN, cho
IRQ_STATUS, thao tac MREG / reset neu co), doc thanh ghi / MREG / DMEM, so voi golden. So CYCLES
cua board voi CYCLES mo phong (sim.json): khop nghia la so chu ky tung lenh trong sim.json (do
trong mo phong RTL) cung dung cho phan cung nay.

Ket qua (thu muc --out, mac dinh results/):
  board_report.txt    bang tong ket cac scenario (giong sim_report.txt cua mo phong)
  board_results.json  ket qua tung test, CYCLES board / mo phong
  matrix_insn_cycles.csv, xif_cycles.csv, system_cycles.csv, gemm_speedup_perf.csv
  <scenario>/<test>.log   chi tiet tung case, tung word sai (gemm_speedup: <bai>_<ban>.log)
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

# Chan irq cua SoC -> pl_ps_irq0[0] = GIC ID 121 (SPI 89). Co pending cua ngat muc (level) bang muc chan
# khi ngat chua duoc driver nao bat: GICD_ISPENDR3 bit 25 (GIC-400, distributor 0xF9010000).
GICD_BASE, GICD_ISPENDR, IRQ_ID = 0xF9010000, 0x200, 121


class GicPin:
    """Doc muc chan irq qua GIC; None neu Linux khong cho map (CONFIG_IO_STRICT_DEVMEM) -> case IRQ_PIN SKIP."""

    def __init__(self):
        self.mem = None
        try:
            self.mem = H.DevMem(GICD_BASE, 0x1000)
        except (OSError, ValueError):
            self.mem = None

    def read(self):
        if self.mem is None:
            return None
        try:
            return (self.mem.read(GICD_ISPENDR + 4 * (IRQ_ID // 32)) >> (IRQ_ID % 32)) & 1
        except (OSError, ValueError):
            return None


class Runner:
    def __init__(self, soc, mhz):
        self.soc, self.mhz = soc, mhz
        self.gic = None
        self.sub = {}                                  # truy cap 8 / 16 bit vao IMEM / DMEM (WSTRB that)
        for sp, bus in (("i", getattr(soc, "imem", None)), ("d", getattr(soc, "dmem", None))):
            m = getattr(bus, "m", None)
            try:
                if hasattr(m, "array"):                # PYNQ MMIO (numpy)
                    self.sub[sp] = {1: m.array.view("uint8"), 2: m.array.view("uint16")}
                elif m is not None:                    # soc_host.DevMem: mmap cua /dev/mem
                    mv = memoryview(m)
                    self.sub[sp] = {1: mv.cast("B"), 2: mv.cast("H")}
            except (TypeError, ValueError, AttributeError):
                pass

    def mem(self, sp):
        return self.soc.imem if sp == "i" else self.soc.dmem

    def write_sub(self, sp, addr, val, n):
        """PS ghi n byte (1 / 2 / 4): lenh ghi 8 / 16 / 32 bit that -> AXI WSTRB tuong ung."""
        if n == 4:
            self.mem(sp).write(addr, val)
            return
        if sp not in self.sub:
            raise RuntimeError("bus nay khong ghi duoc %d byte (chi DevMem / PYNQ)" % n)
        self.sub[sp][n][addr // n] = val & ((1 << (8 * n)) - 1)

    def irq_pin(self):
        if hasattr(self.soc, "irq_pin"):              # mo phong (neu co)
            return self.soc.irq_pin()
        if self.gic is None:
            self.gic = GicPin()
        return self.gic.read()

    def poll_irqst(self, mc):
        limit = time.time() + 1.0 + 2.0 * mc / (self.mhz * 1e6)
        v = 0
        while time.time() < limit:
            v = self.soc.r(H.IRQ_STATUS)
            if v:
                break
        return v

    def clock_khz(self, n):
        """pl_clk0 (kHz) = n chu ky watchdog / thoi gian tu RUN = 1 toi luc IRQ_STATUS bao timeout."""
        s = self.soc
        s.stop()
        s.w(H.IRQ_EN, 0)
        s.w(H.MAX_CYCLES, n)
        t0 = time.perf_counter()
        s.w(H.CTRL, 1)
        limit = t0 + 5.0 * n / (self.mhz * 1e6) + 1.0
        while not s.r(H.IRQ_STATUS) & 2:
            if time.perf_counter() > limit:
                s.stop()
                return None
        dt = time.perf_counter() - t0
        s.w(H.IRQ_STATUS, 3)
        s.stop()
        return int(round(n / dt / 1000.0))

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
            elif op in ("fill", "verify"):                  # soc_infra: mau toan bo IMEM / DMEM
                sp, words = st[1], C.pattern(st[1], st[2], st[3])
                m = self.mem(sp)
                if op == "fill":
                    for i, w in enumerate(words):
                        m.write(4 * i, w)
                else:
                    bad = [4 * i for i, w in enumerate(words) if m.read(4 * i) != w]
                    ro["host"][st[4]] = len(bad)
                    if bad:
                        ro["host"][st[4] + "_at"] = bad[0]
            elif op == "wmem":
                self.write_sub(st[1], st[2], st[3], st[4])
            elif op == "rmem":
                ro["host"][st[3]] = self.mem(st[1]).read(st[2] & ~3)
            elif op == "irq":
                v = self.irq_pin()
                if v is not None:
                    ro["host"][st[1]] = v
            elif op == "poll_irqst":
                ro["host"][st[1]] = self.poll_irqst(mc)
            elif op == "clock":
                v = self.clock_khz(st[1])
                if v is not None:
                    ro["host"][st[2]] = v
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
    ap.add_argument("--scenario", nargs="+", choices=C.SCENARIOS, default=list(C.SCENARIOS),
                    help="scenario can chay (mac dinh: ca 7)")
    ap.add_argument("--only", nargs="+", help="chi chay cac test / bai co ten nay")
    ap.add_argument("--bit", help="nap bitstream bang PYNQ (Overlay) va dung PYNQ MMIO")
    ap.add_argument("--mhz", type=float, default=None, help="clock PL cua board (mac dinh trong manifest.json: 100)")
    ap.add_argument("--f-soc", type=float, default=None, help="Fmax SoC co core ma tran, MHz (thoi gian gemm_speedup)")
    ap.add_argument("--f-cpu", type=float, default=None, help="Fmax RV32IF mot minh, MHz (thoi gian gemm_speedup)")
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
        comp = C.cycles_comparable(exp)
        same = sim is not None and sim.get("cycles") == res["cycles"]
        allres.append(dict(C.summary_json(res), sim_cycles=(sim or {}).get("cycles") if comp else None,
                           cycles_match=same, dir=d))
        print("  %-16s %-5s case %3d/%-3d diem %6d/%-6d CYCLES %9s (mo phong %s%s)" % (
            exp["name"], res["status"], res["case_pass"], res["case_total"], res["checks"] - res["bad"],
            res["checks"], res["cycles"], (sim or {}).get("cycles"), "" if same or not comp else ", KHAC"))
        return exp, res, sim

    def simple(sc):
        """scenario co 1 thu muc / test: board/<sc>/<test>/ -> results/<sc>/<test>.log"""
        print("Scenario %s: %s" % (sc, C.SCEN_TITLE[sc]))
        return [one(os.path.join(HERE, sc, n), os.path.join(a.out, sc, n + ".log"))
                for n in man.get(sc, []) if want is None or n in want]

    if "soc_infra" in a.scenario:
        items = simple("soc_infra")
        if items:
            L, ok = C.report_soc_infra(items, where)
            report += L
            summary.append("soc_infra: %d / %d test PASS" % (ok, len(items)))
    if "matrix_insn" in a.scenario:
        items = simple("matrix_insn")
        if items:
            L, ok = C.report_matrix_insn(items, where)
            report += L
            summary.append("matrix_insn: %d / %d lenh PASS" % (ok, len(items)))
            with open(os.path.join(a.out, "matrix_insn_cycles.csv"), "w", newline="") as f:
                w = csv.writer(f)
                w.writerow(["lenh", "case", "kind", "case_status", "lenh_chay", "EX_chu_ky", "core_chu_ky", "accepted"])
                for exp, res, sim in items:
                    st = {c["id"]: c["status"] for c in res["cases"]}
                    kinds = {c["id"]: c["kind"] for c in exp["cases"]}
                    for i in (sim or {}).get("insns", []):
                        if i.get("role") == "test":
                            w.writerow([exp["name"], i["case"], kinds.get(i["case"]), st.get(i["case"]), i["asm"],
                                        i["ex"], i["core"], i["acc"]])
    if "rv32if_insn" in a.scenario:
        items = simple("rv32if_insn")
        if items:
            L, ok = C.report_rv32if_insn(items, where)
            report += L
            summary.append("rv32if_insn: %d / %d lenh PASS" % (ok, len(items)))
    if "xif" in a.scenario:
        items = simple("xif")
        if items:
            L, ok = C.report_xif(items, where)
            report += L
            summary.append("xif: %d / %d chuong trinh PASS" % (ok, len(items)))
            with open(os.path.join(a.out, "xif_cycles.csv"), "w", newline="") as f:
                w = csv.writer(f)
                w.writerow(["chuong_trinh", "pc", "lenh", "t_vao_EX", "EX_chu_ky", "core_chu_ky", "accepted"])
                for exp, res, sim in items:
                    for i in (sim or {}).get("insns", []):
                        w.writerow([exp["name"], "0x%04x" % i["pc"], i["asm"], i["t"], i["ex"], i["core"], i["acc"]])
    if "system" in a.scenario:
        items = simple("system")
        if items:
            L, ok = C.report_system(items, where)
            report += L
            summary.append("system: %d / %d chuong trinh PASS" % (ok, len(items)))
            with open(os.path.join(a.out, "system_cycles.csv"), "w", newline="") as f:
                w = csv.writer(f)
                w.writerow(["chuong_trinh", "lan_chay", "pc", "lenh", "t_vao_EX", "EX_chu_ky", "core_chu_ky", "accepted"])
                for exp, res, sim in items:
                    for i in (sim or {}).get("insns", []):
                        w.writerow([exp["name"], i.get("run", 1), "0x%04x" % i["pc"], i["asm"], i["t"], i["ex"],
                                    i["core"], i["acc"]])
    if "gemm_speedup" in a.scenario:
        sc = "gemm_speedup"
        print("Scenario %s: %s" % (sc, C.SCEN_TITLE[sc]))
        pairs = []
        for n in man.get(sc, []):
            if want is not None and n not in want:
                continue
            meta = C.load_json(os.path.join(HERE, sc, n, "bench.json"))
            _, rm, _ = one(os.path.join(HERE, sc, n, "matrix"), os.path.join(a.out, sc, n + "_matrix.log"))
            _, rs, _ = one(os.path.join(HERE, sc, n, "rv32if"), os.path.join(a.out, sc, n + "_rv32if.log"))
            pairs.append((meta, rm, rs))
        if pairs:
            L, rows = C.report_gemm_speedup(pairs, where, mhz, f_soc, f_cpu)
            report += L
            ok = sum(r["status"] == "PASS" for r in rows)
            um = sum(r["us_matrix"] for r in rows)
            us = sum(r["us_rv32if"] for r in rows)
            summary.append("gemm_speedup: %d / %d bai PASS, tong thoi gian theo Fmax co %.2f us / khong %.2f us -> x%.1f, "
                           "giam %.2f%%" % (ok, len(rows), um, us, us / um if um else 0, (1 - um / us) * 100 if us else 0))
            with open(os.path.join(a.out, "gemm_speedup_perf.csv"), "w", newline="") as f:
                w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
                w.writeheader()
                w.writerows(rows)

    if "random" in a.scenario:
        items = simple("random")
        if items:
            L, ok = C.report_random(items, where)
            report += L
            summary.append("random: %d / %d chuong trinh ngau nhien PASS" % (ok, len(items)))
    mism = [r["name"] for r in allres if r["sim_cycles"] is not None and not r["cycles_match"]]
    report += ["", "#" * 118] + [" " + s for s in summary]
    ncomp = sum(1 for r in allres if r["sim_cycles"] is not None)
    report.append(" CYCLES board = mo phong: %d / %d test%s (khong so: soc_infra, t08 - phu thuoc thoi diem PS)" % (
        ncomp - len(mism), ncomp, "" if not mism else "  (khac: %s)" % ", ".join(mism)))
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
