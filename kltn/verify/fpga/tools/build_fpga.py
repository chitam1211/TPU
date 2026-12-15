#!/usr/bin/env python3
r"""build_fpga: build + mo phong + dong goi test FPGA (7 scenario) vao Verify/fpga/board/<scenario>/.

  python Verify\fpga\tools\build_fpga.py                  # ca 7 scenario
  python Verify\fpga\tools\build_fpga.py --scenario soc_infra matrix_insn gemm_speedup
  python Verify\fpga\tools\build_fpga.py --only madd.w.mm sys58 i8_8x8x8 hazard_03
  python Verify\fpga\tools\build_fpga.py --bram no_change  # cong BRAM NO_CHANGE (mac dinh WRITE_FIRST)
  python Verify\fpga\tools\build_fpga.py -j 6              # so mo phong chay song song (mac dinh 4)

soc_infra (phan quanh SoC): tools/gen_board.py (thanh ghi, BRAM qua AXI BRAM Controller, 2 cong BRAM,
  IRQ, watchdog, clock); gia tri mong doi theo mo ta thanh ghi cua rv32if_xif_soc.v.
matrix_insn (58 lenh ma tran): chuong trinh C cua Verify/matrix/ctest/tests/<lenh>/test.c, dich san bang gcc -S ra test.s (case giong
  testbench SV Verify/matrix/sv/<lenh>/), bien dich lai vao build/matrix_insn/<lenh>/.
rv32if_insn (64 test RV32I / RV32F / fcsr): chuong trinh C cua Verify/rv32if/ctest/tests/<lenh>/test.c, dich san ra test.s
  (sinh boi gen_rv32if_ctests.py, golden fp32_ref.py), cung runtime start.S / link.ld voi matrix_insn.
xif (giao dien CV-X-IF): tools/gen_xif.py (6 chuong trinh nham vao issue / register / result / memory /
  flush cua bus), golden ISS + quy tac accept / reject cua matrix_dispatch.sv.
system (he thong): tools/gen_system.py (tb_system + tb_top T05-T10 + t11), golden ISS Python.
gemm_speedup (GEMM co / khong co core ma tran): 10 bai cua Verify/system/bench/run_bench.py
  (MOT file C kltn/sw/matrix/matmul_gemm.c, macro GEMM_MATRIX chon ban; gcc -S ra asm/matmul_gemm_matrix.s
  (lenh ma tran bang mnemonic, qua CV-X-IF) va asm/matmul_gemm_scalar.s (chi RV32IF); khong dich lai C luc build).
random (ngau nhien theo nhom): tools/gen_random.py, --random-count chuong trinh (chia 7 nhom) x --random-len
  lenh ngau nhien, golden ISS.

Moi test duoc mo phong tren SoC rv32if_xif_soc cua repo (cung bo file voi bitstream:
kltn/tb/soc_xif/run.sh) bang tb/tb_fpga_soc.sv, chay DUNG cac buoc PS ma board/fpga_run.py se
chay, kiem bang board/fpga_check.py (cung code voi board). Trace +trace cho so chu ky tung lenh ma
tran (EX va core), ghi vao sim.json cung CYCLES mo phong de board doi chieu. Testbench luon gan
kltn/tb/xif/xif_checker.sv (+define+XIF_CHECKER) va dem bat tay tren bus CV-X-IF (case XIF_BUS cua xif).
Ket qua: board/ (chep len Kria), sim_report.txt + build/sim_logs/ (ket qua mo phong).
"""
import argparse
import concurrent.futures as cf
import datetime
import json
import os
import random
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)                               # Verify/fpga
VERIFY = os.path.dirname(ROOT)
CTEST = os.path.join(VERIFY, "matrix", "ctest")        # test C 58 lenh ma tran (matrix_insn)
RVTEST = os.path.join(VERIFY, "rv32if", "ctest")        # test C 64 lenh RV32I / RV32F (rv32if_insn)
BENCH = os.path.join(VERIFY, "system", "bench")         # 10 bai GEMM (gemm_speedup)
BOARD = os.path.join(ROOT, "board")
BUILD = os.path.join(ROOT, "build")
sys.path.insert(0, os.path.join(CTEST, "tools"))
sys.path.insert(0, BOARD)
sys.path.insert(0, HERE)
import run_ctests as R      # noqa: E402
import ctgen as MX          # noqa: E402  (bang mnemonic lenh ma tran: MX.MNEMONICS / MX.assemble)
import fpga_check as C      # noqa: E402
import gen_system as S2     # noqa: E402
import pkg_readable as PR   # noqa: E402  (file doc duoc cua goi board: asm / prog.dis / .lst)

REPO = R.REPO
F_BOARD = 125.0             # pl_clk0 cua bitstream dang test (125 MHz: bitstream/780af18-125MHz-perfexplore; ban 100 MHz thi dat 100.0)
# Fmax tu bao cao Vivado cua repo (reports/vivado/runs/):
F_SOC = 121.0               # 20261210_163200_soc_xif_impl_120MHz_eff: SoC co core ma tran, WNS +0.037 ns @ 8.3 ns hieu dung (100 MHz + uncertainty 1.7 ns)
F_CPU = 147.6               # 20261210_161639_soc_xif_impl_145MHz_eff_cpu_only: SoC chi RV32IF (cung wrapper/AXI/BRAM), WNS +0.123 ns @ 6.9 ns hieu dung
CTRL_OFF = C.REG_OFF


# =============================================================================
# Mo phong 1 job
# =============================================================================
def build_tb(tools, bram):
    os.makedirs(BUILD, exist_ok=True)
    vvp = os.path.join(BUILD, "tb_fpga_soc_%s.vvp" % bram)
    srcs = R.soc_sources(REPO)[:-1] + [os.path.join(ROOT, "tb", "tb_fpga_soc.sv")]
    srcs.insert(1, os.path.join(REPO, "tb", "xif", "xif_checker.sv"))     # ngay sau cvxif_pkg.sv
    defs = ["-DXIF_CHECKER"] + (["-DBRAM_NO_CHANGE"] if bram == "no_change" else [])
    r = subprocess.run([tools.iverilog, "-g2012"] + defs + ["-o", vvp, "-s", "tb_fpga_soc"] + srcs,
                       capture_output=True, text=True, env=tools.env)
    with open(os.path.join(BUILD, "tb_compile_%s.log" % bram), "w", encoding="utf-8") as f:
        f.write(r.stdout + r.stderr)
    if r.returncode:
        sys.exit("Bien dich testbench loi (xem build/tb_compile_%s.log)" % bram)
    return vvp


def step_line(st):
    """1 buoc PS -> 1 dong job (tb/tb_fpga_soc.sv, tb/tb_fpga_bd.sv doc cung dinh dang)."""
    op = st[0]
    if op in ("w", "dmem"):
        return "%s %x %x" % (op, st[1], st[2])
    if op == "r":
        return "r %x %s" % (st[1], st[2])
    if op == "waitpc":
        return "waitpc %x %x" % (st[1], st[2])
    if op == "waitcyc":
        return "waitcyc %d" % st[1]
    if op == "read_dmem":
        return "read_dmem %x %d" % (st[1], st[2])
    if op == "fill":                                    # fill <i|d> <mau> <seed hex>
        return "fill %s %s %x" % (st[1], st[2], st[3])
    if op == "verify":                                  # verify <i|d> <mau> <seed hex> <tag>
        return "verify %s %s %x %s" % (st[1], st[2], st[3], st[4])
    if op == "wmem":                                    # wmem <i|d> <dia chi byte hex> <gia tri hex> <1|2|4>
        return "wmem %s %x %x %d" % (st[1], st[2], st[3], st[4])
    if op == "rmem":                                    # rmem <i|d> <dia chi byte hex> <tag>
        return "rmem %s %x %s" % (st[1], st[2], st[3])
    if op in ("irq", "poll_irqst"):                     # <tag>
        return "%s %s" % (op, st[1])
    if op == "clock":                                   # chi board: mo phong bo qua
        return "clock %d %s" % (st[1], st[2])
    return op


def job_text(exp, files):
    L = []
    for kind, path in files:
        L.append("%s %s" % (kind, path.replace("\\", "/")))
    L.append("max_cycles %d" % exp.get("max_cycles", 3_000_000))
    L += [step_line(st) for st in C.steps(exp)]
    return "\n".join(L) + "\n"


TRACE_RE = re.compile(r"CT_INSN run=(\d+) pc=([0-9a-f]+) insn=([0-9a-f]+) acc=(\d) t=(\d+) ex=(\d+) core=(\d+)")


def simulate(tools, vvp, work, exp, files):
    os.makedirs(work, exist_ok=True)
    job = os.path.join(work, "job.txt")
    with open(job, "w", newline="\n") as f:
        f.write(job_text(exp, files))
    r = subprocess.run([tools.vvp, "-n", vvp, "+job=" + job, "+trace"], capture_output=True, text=True,
                       env=tools.env, cwd=work)
    out = r.stdout + r.stderr
    with open(os.path.join(work, "sim.log"), "w", encoding="utf-8") as f:
        f.write(out)
    ro, trace, errs = C.new_readout(), [], []
    for line in r.stdout.splitlines():
        t = line.split()
        if not t:
            continue
        if t[0] == "RO":
            if t[1] == "reg":
                ro["reg"][t[2]] = int(t[3], 16)
            elif t[1] == "mreg":
                ro["mreg"][(int(t[2]), int(t[3]), int(t[4]))] = int(t[5], 16)
            elif t[1] == "dmem":
                ro["dmem"][int(t[2], 16)] = int(t[3], 16)
            elif t[1] == "host":
                ro["host"][t[2]] = int(t[3], 16)
        elif t[0] == "CT_INSN":
            m = TRACE_RE.match(line)
            trace.append({"run": int(m.group(1)), "pc": int(m.group(2), 16), "insn": int(m.group(3), 16),
                          "acc": int(m.group(4)), "t": int(m.group(5)), "ex": int(m.group(6)), "core": int(m.group(7))})
        elif t[0] == "CT_ERROR":
            errs.append(line)
    if "CT_JOB_END" not in r.stdout:
        errs.append("mo phong khong chay het job (xem %s)" % os.path.join(work, "sim.log"))
    return ro, trace, errs


# =============================================================================
# Bien dich C
# =============================================================================
def compile_c(tools, out, srcs, cflags, ld, incs, libs=()):
    os.makedirs(out, exist_ok=True)
    elf, binf, hexf = (os.path.join(out, n) for n in ("prog.elf", "prog.bin", "image.hex"))
    for p in (elf, binf):
        open(p, "a").close()                      # de wsl_path nhan ra la duong dan
    args = list(cflags)
    for i in incs:
        args += ["-I", i]
    args += ["-T", ld] + list(srcs) + list(libs) + ["-o", elf]
    rc, log = tools.riscv("gcc", args)
    if rc:
        raise RuntimeError("bien dich loi %s:\n%s" % (out, log))
    rc, log = tools.riscv("objcopy", ["-O", "binary", elf, binf])
    if rc:
        raise RuntimeError("objcopy loi %s:\n%s" % (out, log))
    data = open(binf, "rb").read()
    if len(data) > R.DMEM_BYTES:
        raise RuntimeError("anh chuong trinh %d byte, vuot DMEM" % len(data))
    data += b"\0" * (-len(data) % 4)
    with open(hexf, "w", newline="\n") as f:
        for i in range(0, len(data), 4):
            f.write("%08x\n" % int.from_bytes(data[i:i + 4], "little"))
    _, dis = tools.riscv("objdump", ["-d", elf])
    with open(os.path.join(out, "prog.dis"), "w", encoding="utf-8", newline="\n") as f:
        f.write(dis)
    _, nm = tools.riscv("nm", [elf])
    syms = {}
    for line in nm.splitlines():
        p = line.split()
        if len(p) == 3:
            syms[p[2]] = int(p[0], 16)
    return hexf, dis, syms


# =============================================================================
# matrix_insn: tung lenh ma tran
# =============================================================================
CASE_RE = re.compile(r"# ---- CASE (\S+) ")
WORD_RE = re.compile(r"\.word 0x([0-9a-fA-F]{8})")
CMT_RE = re.compile(r"\.word 0x[0-9a-fA-F]{8}\s*#\s*(.*?)\s*$")


def parse_test_c(path):
    """-> [(case, word, asm)] cac lenh ma tran trong main cua test.s (gcc -S cua test.c) theo thu tu (moi c.exec cua
    generator): dong mnemonic (`madd.w.mm acc0, acc1, acc2`, word tinh bang MX.assemble) hoac `.word 0x...` cho
    encoding khong co ten lenh. Nhan lenh = chu thich sau dau '#' neu co, khong thi chinh mnemonic; dau moc case
    la dong '# ---- CASE <id> [kind]'."""
    out, case = [], None
    with open(path, encoding="utf-8") as f:
        lines = f.read().split("\nmain:", 1)[1].splitlines()
    for line in lines:
        m = CASE_RE.search(line)
        if m:
            case = m.group(1)
            continue
        w = WORD_RE.search(line)
        if w:
            c = CMT_RE.search(line)
            out.append((case, int(w.group(1), 16), c.group(1) if c else None))
            continue
        ins, _, cmt = line.strip().partition("#")
        ins = ins.strip()
        if ins.split(" ")[0] in MX.MNEMONICS:
            out.append((case, MX.assemble(ins), cmt.strip() or ins))
    return out


def main_words(dis):
    """-> [(pc, word)] cac word opcode 0x2B trong ham main cua prog.dis."""
    out, inmain = [], False
    for line in dis.splitlines():
        if re.match(r"^[0-9a-f]+ <main>:", line):
            inmain = True
            continue
        if inmain and re.match(r"^[0-9a-f]+ <.*>:", line):
            break
        m = re.match(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s", line)
        if inmain and m and int(m.group(2), 16) & 0x7F == 0x2B:
            out.append((int(m.group(1), 16), int(m.group(2), 16)))
    return out


def label_matrix_insn(name, test_c, dis, trace):
    ops = parse_test_c(test_c)
    mw = main_words(dis)
    warn = None
    if len(ops) != len(mw) or any(o[1] != w for o, (_, w) in zip(ops, mw)):
        warn = "khong khop duoc .word trong test.s (%d) voi main trong prog.dis (%d)" % (len(ops), len(mw))
        pcmap = {}
    else:
        roles = ["test" if (o[2] or "").split(" ")[0] == name else "setup" for o in ops]
        # msettile{m,n,k}i lien tiep la c.tile() (thiet lap), tru khi case chi co cac lenh do
        for i in range(len(ops) - 2):
            a = [(ops[i + k][2] or "").split(" ")[0] for k in range(3)]
            if a == ["msettilemi", "msettileni", "msettileki"] and ops[i][0] == ops[i + 2][0]:
                for k in range(3):
                    roles[i + k] = "setup"
        for case in {o[0] for o in ops}:
            idx = [i for i, o in enumerate(ops) if o[0] == case]
            if not any(roles[i] == "test" for i in idx):
                for i in idx:
                    if (ops[i][2] or "").split(" ")[0] == name:
                        roles[i] = "test"
        pcmap = {pc: (ops[i][0], ops[i][2] or "", roles[i]) for i, (pc, _) in enumerate(mw)}
    insns = []
    for t in trace:
        case, asm, role = pcmap.get(t["pc"], (None, "(runtime: ct_set / ct_dump)", "aux"))
        insns.append(dict(t, case=case, asm=asm, role=role))
    return insns, warn


def write_annot_dis(out, dis):
    """prog.dis co chu thich ten lenh ma tran (pkg_readable.annotate_dis) -> out/prog_annot.dis (chep vao goi thanh prog.dis)."""
    p = os.path.join(out, "prog_annot.dis")
    with open(p, "w", encoding="utf-8", newline="\n") as f:
        f.write(PR.annotate_dis(dis))
    return p


def build_matrix_insn(tools, names):
    jobs = []
    for name in names:
        exp0 = C.load_json(os.path.join(CTEST, "tests", name, "expect.json"))
        out = os.path.join(BUILD, "matrix_insn", name)
        rt = os.path.join(CTEST, "runtime")
        hexf, dis, syms = compile_c(tools, out, [os.path.join(rt, "start.S"), os.path.join(rt, "ctest.s"),
                                                 os.path.join(CTEST, "tests", name, "test.s")],
                                    R.CFLAGS, os.path.join(rt, "link.ld"), [rt, R.MX_INC])
        ct = syms["ct_out"]
        annot = write_annot_dis(out, dis)
        exp = {"name": name, "scenario": "matrix_insn", "title": exp0["group"], "syntax": exp0["syntax"],
               "source": "Verify/matrix/sv/%s/ (testbench SV) - Verify/matrix/ctest/tests/%s/test.c (test.s = gcc -S)" % (name, name),
               "files": {"image": "image.hex"}, "max_cycles": 3_000_000, "steps": None,
               "read": {"dmem": [[ct, exp0["out_words"]]], "mreg": False},
               "end": {"exit_code": 1}, "progress": {"addr": ct, "cases": len(exp0["cases"])},
               "cases": [{"id": c["id"], "kind": c["kind"], "desc": c["desc"],
                          "checks": [["dmem", ct + 4 * i, v, m, lab] for i, v, m, lab in c["checks"]]}
                         for c in exp0["cases"]]}
        jobs.append({"scenario": "matrix_insn", "name": name, "exp": exp, "files": [("image", hexf)],
                     "copy": {"image.hex": hexf, "test.c": os.path.join(CTEST, "tests", name, "test.c"),
                              "test.s": os.path.join(CTEST, "tests", name, "test.s"), "prog.dis": annot},
                     "dest": os.path.join(BOARD, "matrix_insn", name),
                     "label": lambda tr, n=name, o=out: label_matrix_insn(
                         n, os.path.join(CTEST, "tests", n, "test.s"),
                         open(os.path.join(o, "prog.dis"), encoding="utf-8").read(), tr)})
    return jobs


# =============================================================================
# rv32if_insn: tung lenh RV32I / RV32F
# =============================================================================
def build_rv32if_insn(tools, names):
    jobs = []
    rt = os.path.join(CTEST, "runtime")
    for name in names:
        exp0 = C.load_json(os.path.join(RVTEST, "tests", name, "expect.json"))
        out = os.path.join(BUILD, "rv32if_insn", name)
        hexf, dis, syms = compile_c(tools, out, [os.path.join(rt, "start.S"), os.path.join(RVTEST, "tests", name, "test.s")],
                                    R.CFLAGS, os.path.join(rt, "link.ld"), [rt])
        ct = syms["ct_out"]
        annot = write_annot_dis(out, dis)
        cases = [{"id": c["id"], "kind": c["kind"], "desc": c["desc"],
                  "checks": [["dmem", ct + 4 * i, v, m, lab] for i, v, m, lab in c["checks"]]} for c in exp0["cases"]]
        cases.append({"id": "MDONE", "kind": "normal", "after_end": True,
                      "desc": "chuong trinh chi co lenh RV32IF: khong lenh ma tran nao",
                      "checks": [["reg", "MDONE", 0, C.M32, "MDONE_CNT"]]})
        exp = {"name": name, "scenario": "rv32if_insn", "kind": exp0["kind"], "title": exp0["group"],
               "syntax": exp0["syntax"], "desc": exp0.get("semantics", ""),
               "source": "Verify/rv32if/ctest/tests/%s/test.c (gen_rv32if_ctests.py; test.s = gcc -S)" % name,
               "files": {"image": "image.hex"}, "max_cycles": 3_000_000, "steps": None,
               "read": {"dmem": [[ct, exp0["out_words"]]], "mreg": False},
               "end": {"exit_code": 1}, "progress": {"addr": ct, "cases": len(exp0["cases"])}, "cases": cases}
        jobs.append({"scenario": "rv32if_insn", "name": name, "exp": exp, "files": [("image", hexf)],
                     "copy": {"image.hex": hexf, "test.c": os.path.join(RVTEST, "tests", name, "test.c"),
                              "test.s": os.path.join(RVTEST, "tests", name, "test.s"), "prog.dis": annot},
                     "dest": os.path.join(BOARD, "rv32if_insn", name),
                     "label": lambda tr: ([dict(t, case=None, asm="", role="aux") for t in tr], None)})
    return jobs


# =============================================================================
# soc_infra: phan quanh SoC
# =============================================================================
def build_soc_infra(names):
    import gen_board as B0
    jobs = []
    for exp, words in B0.tests(F_BOARD):
        if names is not None and exp["name"] not in names:
            continue
        out = os.path.join(BUILD, "soc_infra", exp["name"])
        os.makedirs(out, exist_ok=True)
        files, copy = [], {}
        for kind, fname, jkind in (("image", "image.hex", "image"), ("imem", "imem.hex", "imem"),
                                   ("dmem", "dmem.hex", "dmem_file")):
            if kind in words:
                path = os.path.join(out, fname)
                S2.write_hex(path, words[kind])
                files.append((jkind, path))
                copy[fname] = path
                exp["files"][kind] = fname
        jobs.append({"scenario": "soc_infra", "name": exp["name"], "exp": exp, "files": files, "copy": copy,
                     "prog": {"words": words.get("imem", words.get("image")), "texts": words.get("imem_asm"),
                              "dmem": words.get("dmem"), "out": out},
                     "dest": os.path.join(BOARD, "soc_infra", exp["name"]),
                     "label": lambda tr: ([dict(t, case=None, asm="", role="aux") for t in tr], None)})
    return jobs


# =============================================================================
# random: chuong trinh ngau nhien theo nhom
# =============================================================================
def build_random(names, count, length, seed):
    import gen_random as R4
    jobs = []
    for name, group, idx in R4.plan(count):
        if names is not None and name not in names:
            continue
        p = R4.make_program(name, group, idx, seed, length)
        exp, imem, dmem = S2.make(p)
        exp.update({"scenario": "random", "seed": p.seed, "group": group, "group_desc": R4.PROFILE[group][2]})
        out = os.path.join(BUILD, "random", p.name)
        os.makedirs(out, exist_ok=True)
        fi, fd = os.path.join(out, "imem.hex"), os.path.join(out, "dmem.hex")
        S2.write_hex(fi, imem)
        S2.write_hex(fd, dmem)
        lstf = os.path.join(out, "prog.lst")
        with open(lstf, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(p.listing()) + "\n")
        jobs.append({"scenario": "random", "name": p.name, "exp": exp, "files": [("imem", fi), ("dmem_file", fd)],
                     "copy": {"imem.hex": fi, "dmem.hex": fd, "prog.lst": lstf},
                     "prog": {"words": p.words, "texts": p.asm, "dmem": dmem, "out": out},
                     "dest": os.path.join(BOARD, "random", p.name), "label": lambda tr, e=exp: label_prog(e, tr)})
    return jobs


# =============================================================================
# xif: giao dien CV-X-IF
# =============================================================================
def build_xif(names):
    import gen_xif as X
    jobs = []
    for p in X.programs():
        if names is not None and p.name not in names:
            continue
        exp, imem, dmem = X.make(p)
        out = os.path.join(BUILD, "xif", p.name)
        os.makedirs(out, exist_ok=True)
        fi, fd = os.path.join(out, "imem.hex"), os.path.join(out, "dmem.hex")
        S2.write_hex(fi, imem)
        S2.write_hex(fd, dmem)
        lstf = os.path.join(out, "prog.lst")
        with open(lstf, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(p.listing()) + "\n")
        jobs.append({"scenario": "xif", "name": p.name, "exp": exp, "files": [("imem", fi), ("dmem_file", fd)],
                     "copy": {"imem.hex": fi, "dmem.hex": fd, "prog.lst": lstf},
                     "prog": {"words": p.words, "texts": p.asm, "dmem": dmem, "out": out},
                     "dest": os.path.join(BOARD, "xif", p.name), "label": lambda tr, e=exp: label_xif(e, tr)})
    return jobs


def label_xif(exp, trace):
    """Nhu label_prog, them canh bao neu coprocessor nhan / tu choi khac golden (gen_xif.supported)."""
    import gen_xif as X
    insns, _ = label_prog(exp, trace)
    bad = ["0x%x %08x" % (t["pc"], t["insn"]) for t in trace if bool(t["acc"]) != X.supported(t["insn"])]
    return insns, ("accept khac golden: " + ", ".join(bad[:4])) if bad else None


# =============================================================================
# system: RV32IF + core ma tran qua CV-X-IF
# =============================================================================
def label_prog(exp, trace):
    lst = exp["listing"]
    return [dict(t, case=None, asm=lst.get("%x" % t["pc"], "?"), role="prog") for t in trace], None


def build_system(tools, vvp, names):
    jobs = []
    for p in S2.programs():
        if names is not None and p.name not in names:
            continue
        exp, imem, dmem = S2.make(p)
        out = os.path.join(BUILD, "system", p.name)
        os.makedirs(out, exist_ok=True)
        fi, fd = os.path.join(out, "imem.hex"), os.path.join(out, "dmem.hex")
        S2.write_hex(fi, imem)
        S2.write_hex(fd, dmem)
        lstf = os.path.join(out, "prog.lst")
        with open(lstf, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(p.listing()) + "\n")
        files = [("imem", fi), ("dmem_file", fd)]
        if any(s[0] == "waitcyc" and s[1] is None for s in exp["steps"]):
            # T09: dung core khi mmacc dang chay -> lay chu ky tu 1 lan chay thu (khong reset)
            pre = dict(exp, steps=None)
            _, tr, errs = simulate(tools, vvp, os.path.join(out, "presim"), pre, files)
            mm = [t for t in tr if t["insn"] == S2.m_mmacc(S2.ACC0, S2.TR1, S2.TR0)]
            if errs or not mm:
                raise RuntimeError("%s: khong tim duoc chu ky mmacc trong lan chay thu" % p.name)
            n = mm[0]["t"] + 3
            for s in exp["steps"]:
                if s[0] == "waitcyc":
                    s[1] = n
            exp["desc"] += " (PS doc CYCLES toi khi >= %d: mmacc vao EX o chu ky %d)" % (n, mm[0]["t"])
        jobs.append({"scenario": "system", "name": p.name, "exp": exp, "files": files,
                     "copy": {"imem.hex": fi, "dmem.hex": fd, "prog.lst": lstf},
                     "prog": {"words": p.words, "texts": p.asm, "dmem": dmem, "out": out},
                     "dest": os.path.join(BOARD, "system", p.name), "label": lambda tr, e=exp: label_prog(e, tr)})
    return jobs


# =============================================================================
# gemm_speedup: GEMM co / khong co core ma tran
# =============================================================================
def build_gemm_speedup(tools, names):
    sys.path.insert(0, BENCH)
    import run_bench as B
    jobs, metas = [], []
    rng = random.Random(1)
    for case in list(B.CASES):
        progs, (M, N, K) = B.make(case, rng)            # luon goi theo thu tu (cung chuoi ngau nhien)
        if names is not None and case not in names:
            continue
        kind = B.CASES[case][0]
        metas.append({"case": case, "M": M, "N": N, "K": K, "kind": kind})
        for ver, tag in (("matrix", "matrix"), ("scalar", "rv32if")):
            src, expect, lib = progs[ver]
            out = os.path.join(BUILD, "gemm_speedup", case, tag)
            hexf, c_addr = B.build(tools, out, src, lib)
            annot = write_annot_dis(out, open(os.path.join(out, "prog.dis"), encoding="utf-8").read())
            gcopy = {"image.hex": hexf, "case.c": os.path.join(out, "case.c"), os.path.basename(lib): os.path.join(B.SW, lib),
                     "matmul_gemm.c": os.path.join(B.SW, "matmul_gemm.c"), "prog.dis": annot}
            if tag == "matrix":
                gcopy["matrix_mn.h"] = os.path.join(B.SW, "matrix_mn.h")
            else:
                gcopy["mulsi3.S"] = os.path.join(B.SW, "asm", "mulsi3.S")
            chk = [["dmem", c_addr + 4 * (i * N + j), expect[i][j], C.M32, "C[%d][%d]" % (i, j)]
                   for i in range(M) for j in range(N)]
            cases = [{"id": "C", "kind": "normal", "desc": "ma tran ket qua C %dx%d (%s, so tung bit)" % (M, N, kind),
                      "checks": chk}]
            if tag == "rv32if":
                cases.append({"id": "MDONE", "kind": "normal", "desc": "khong dung lenh ma tran",
                              "checks": [["reg", "MDONE", 0, C.M32, "MDONE_CNT"]]})
            title = ("GEMM %s %dx%dx%d, %s" % (kind, M, N, K,
                                               "co core ma tran (matmul_gemm.c -DGEMM_MATRIX -> gcc -S -> matmul_gemm_matrix.s, lenh ma tran bang mnemonic qua CV-X-IF)" if tag == "matrix"
                                               else "khong co core ma tran (matmul_gemm.c -> gcc -S -> matmul_gemm_scalar.s, chi lenh RV32IF)"))
            exp = {"name": "%s_%s" % (case, tag), "scenario": "gemm_speedup", "title": title,
                   "source": "kltn/sw/matrix/%s + Verify/system/bench/run_bench.py" % lib,
                   "files": {"image": "image.hex"}, "max_cycles": 20_000_000, "steps": None,
                   "read": {"dmem": [[c_addr, M * N]], "mreg": False}, "end": {"exit_code": 1}, "progress": None,
                   "cases": cases}
            jobs.append({"scenario": "gemm_speedup", "name": exp["name"], "case": case, "tag": tag, "exp": exp,
                         "files": [("image", hexf)], "copy": gcopy,
                         "dest": os.path.join(BOARD, "gemm_speedup", case, tag),
                         "label": lambda tr: ([dict(t, case=None, asm="", role="aux") for t in tr], None)})
    for m in metas:
        d = os.path.join(BOARD, "gemm_speedup", m["case"])
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, "bench.json"), "w", newline="\n") as f:
            json.dump(m, f, indent=1)
    return jobs, metas


# =============================================================================
def attach_readable(tools, jobs, workers):
    """Cho job do generator Python sinh (khong co nguon C): xuat <ten>.s (asm hop dich duoc, kiem tung word) + <ten>.lst
    (dia chi, ma may, asm) + dmem.lst. Bao cao so dong .word (khong co dang asm hop dich ra dung word)."""
    todo = [j for j in jobs if "prog" in j]
    inc_dir = R.MX_INC

    def one(j):
        pr = j["prog"]
        d = os.path.join(pr["out"], "_asmchk")
        s, lst, st = PR.export_asm(tools, pr["words"], pr["texts"], "%s/%s" % (j["scenario"], j["name"]), d, inc_dir)
        shutil.rmtree(d, ignore_errors=True)
        s_p, l_p = (os.path.join(pr["out"], j["name"] + ext) for ext in (".s", ".lst"))
        for p, t in ((s_p, s), (l_p, lst)):
            with open(p, "w", encoding="utf-8", newline="\n") as f:
                f.write(t)
        j["copy"][j["name"] + ".s"] = s_p
        j["copy"][j["name"] + ".lst"] = l_p
        if pr.get("dmem") and any(pr["dmem"]):
            dp = os.path.join(pr["out"], "dmem.lst")
            with open(dp, "w", encoding="utf-8", newline="\n") as f:
                f.write(PR.dmem_lst(pr["dmem"]))
            j["copy"]["dmem.lst"] = dp
        return j, st

    tot = {}
    with cf.ThreadPoolExecutor(max_workers=workers) as ex:
        for j, st in ex.map(one, todo):
            t = tot.setdefault(j["scenario"], [0, 0, 0, 0])
            t[0] += 1
            t[1] += st["lines"]
            t[2] += st["asm"]
            t[3] += st["word"]
    for sc, (n, lines, a_, w_) in sorted(tot.items()):
        print("  asm doc duoc %-10s %3d chuong trinh, %6d dong: %6d hop dich dung tung word, %5d dong giu dang .word" % (
            sc, n, lines, a_, w_))


def run_job(tools, vvp, j):
    work = os.path.join(BUILD, "sim", j["scenario"], j["name"])
    ro, trace, errs = simulate(tools, vvp, work, j["exp"], j["files"])
    res = C.check(j["exp"], ro)
    insns, warn = j["label"](trace)
    if j["scenario"] in ("soc_infra", "rv32if_insn", "gemm_speedup"):
        insns = []                                     # chi can tong chu ky
    sim = {"cycles": ro["reg"].get("CYCLES"), "mdone": ro["reg"].get("MDONE"), "status": res["status"],
           "insns": [{k: i[k] for k in ("run", "case", "pc", "insn", "asm", "role", "acc", "t", "ex", "core")}
                     for i in insns]}
    if j["scenario"] == "xif":
        sim["xif_bus"] = {k[4:]: v for k, v in ro["host"].items() if k.startswith("xif_")}
    return j, ro, res, sim, errs, warn


def write_pkg(j, sim):
    d = j["dest"]
    os.makedirs(d, exist_ok=True)
    for dst, src in j["copy"].items():
        shutil.copyfile(src, os.path.join(d, dst))
    with open(os.path.join(d, "expect.json"), "w", encoding="utf-8", newline="\n") as f:
        json.dump(j["exp"], f, indent=0)
    with open(os.path.join(d, "sim.json"), "w", encoding="utf-8", newline="\n") as f:
        json.dump(sim, f, indent=0)


def git_info():
    try:
        g = lambda *a: subprocess.run(["git", "-C", REPO] + list(a), capture_output=True, text=True).stdout.strip()  # noqa: E731
        return "%s @ %s (%s)" % (g("rev-parse", "--abbrev-ref", "HEAD"), g("log", "-1", "--format=%h %s"),
                                 "co thay doi chua commit trong rtl/" if g("status", "--short", "rtl") else "rtl sach")
    except OSError:
        return "?"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--scenario", nargs="+", choices=C.SCENARIOS, default=list(C.SCENARIOS))
    ap.add_argument("--random-count", type=int, default=100, help="so chuong trinh ngau nhien (chia theo 7 nhom)")
    ap.add_argument("--random-len", type=int, default=200, help="so lenh ngau nhien moi chuong trinh")
    ap.add_argument("--random-seed", type=lambda v: int(v, 0), default=0x5EED4, help="seed goc scenario random")
    ap.add_argument("--only", nargs="+")
    ap.add_argument("--bram", choices=["write_first", "no_change"], default="write_first")
    ap.add_argument("-j", "--jobs", type=int, default=4)
    ap.add_argument("--f-soc", type=float, default=F_SOC)
    ap.add_argument("--f-cpu", type=float, default=F_CPU)
    a = ap.parse_args()
    want = set(a.only) if a.only else None

    tools = R.Tools()
    vvp = build_tb(tools, a.bram)
    jobs, metas = [], []
    insn_names, rv_names = [], []
    if "soc_infra" in a.scenario:
        print("soc_infra: phan quanh SoC (thanh ghi, BRAM qua AXI, IRQ, watchdog) ...")
        jobs += build_soc_infra(want)
    if "matrix_insn" in a.scenario:
        with open(os.path.join(CTEST, "tests", "test_list.txt"), encoding="utf-8") as f:
            allnames = [l.strip() for l in f if l.strip()]
        insn_names = [n for n in allnames if C.load_json(os.path.join(CTEST, "tests", n, "expect.json"))["kind"] == "matrix"
                      and (want is None or n in want)]
        print("matrix_insn: bien dich %d chuong trinh tu test.s (assemble + link, khong bien dich C) ..." % len(insn_names))
        jobs += build_matrix_insn(tools, insn_names)
    if "rv32if_insn" in a.scenario:
        with open(os.path.join(RVTEST, "tests", "test_list.txt"), encoding="utf-8") as f:
            rv_names = [l.strip() for l in f if l.strip() and (want is None or l.strip() in want)]
        print("rv32if_insn: bien dich %d chuong trinh tu test.s (assemble + link, khong bien dich C) ..." % len(rv_names))
        jobs += build_rv32if_insn(tools, rv_names)
    if "xif" in a.scenario:
        print("xif: sinh chuong trinh kiem giao dien CV-X-IF ...")
        jobs += build_xif(want)
    if "system" in a.scenario:
        print("system: sinh chuong trinh he thong ...")
        jobs += build_system(tools, vvp, want)
    if "gemm_speedup" in a.scenario:
        print("gemm_speedup: bien dich GEMM matrix / rv32if ...")
        jg, metas = build_gemm_speedup(tools, want)
        jobs += jg
    if "random" in a.scenario:
        print("random: sinh %d chuong trinh ngau nhien theo nhom (%d lenh, seed goc 0x%x) ..." % (
            a.random_count, a.random_len, a.random_seed))
        jobs += build_random(want, a.random_count, a.random_len, a.random_seed)
    print("Xuat asm doc duoc (kiem tung word bang gcc) cho %d chuong trinh do generator sinh ..." % sum("prog" in j for j in jobs))
    attach_readable(tools, jobs, max(a.jobs, 4))
    print("Mo phong %d job tren SoC (BRAM %s, %d song song) ..." % (len(jobs), a.bram, a.jobs))
    done = {}
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for j, ro, res, sim, errs, warn in ex.map(lambda j: run_job(tools, vvp, j), jobs):
            done[(j["scenario"], j["name"])] = (j, ro, res, sim)
            write_pkg(j, sim)
            logd = os.path.join(BUILD, "sim_logs", j["scenario"])
            os.makedirs(logd, exist_ok=True)
            with open(os.path.join(logd, j["name"] + ".log"), "w", encoding="utf-8") as f:
                f.write(C.test_log(j["exp"], res, ro, "mo phong", sim, datetime.datetime.now().strftime("%Y-%m-%d %H:%M")))
            note = "".join("  [%s]" % e for e in errs) + ("  [canh bao: %s]" % warn if warn else "")
            print("  %-12s %-22s %-5s case %3d/%-3d diem %6d/%-6d CYCLES %s%s" % (
                j["scenario"], j["name"], res["status"], res["case_pass"], res["case_total"],
                res["checks"] - res["bad"], res["checks"], res["cycles"], note))

    # ---- goi cho board ----
    shutil.copyfile(os.path.join(REPO, "fpga", "soc_xif", "sw", "soc_host.py"), os.path.join(BOARD, "soc_host.py"))
    man_p = os.path.join(BOARD, "manifest.json")
    man = C.load_json(man_p) if os.path.exists(man_p) else {}
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    man.update({"built": stamp, "rtl": git_info(), "bram": a.bram, "f_board": F_BOARD, "f_soc": a.f_soc, "f_cpu": a.f_cpu,
                "f_note": "f_soc = %.1f MHz (SoC co core ma tran) va f_cpu = %.1f MHz (SoC chi RV32IF): Fmax = 1/(chu ky hieu dung - WNS) "
                          "tu reports/vivado/runs/*_soc_xif_impl_*_eff*/soc_summary.txt, xem F_SOC / F_CPU trong build_fpga.py" % (a.f_soc, a.f_cpu)})
    for old in ("s0", "s1", "s2", "s3", "s4", "s4_gen"):    # key cua ban dat ten s0..s4 truoc day
        man.pop(old, None)
    if want is None:
        for sc in a.scenario:
            man[sc] = (insn_names if sc == "matrix_insn" else rv_names if sc == "rv32if_insn" else
                       [m["case"] for m in metas] if sc == "gemm_speedup" else
                       [j["name"] for j in jobs if j["scenario"] == sc])
        if "random" in a.scenario:
            man["random_gen"] = {"count": a.random_count, "len": a.random_len, "seed": a.random_seed}
    with open(man_p, "w", newline="\n") as f:
        json.dump(man, f, indent=1)

    # ---- bao cao mo phong (cung dinh dang board_report.txt), thu tu nhu thu tu job ----
    rep = ["#" * 118, " KET QUA MO PHONG (gia tri board phai ra)  -  %s  -  RTL %s, BRAM %s" % (stamp, man["rtl"], a.bram),
           "#" * 118]
    summ = []

    def items(sc):
        return [(j["exp"], done[(sc, j["name"])][2], done[(sc, j["name"])][3]) for j in jobs if j["scenario"] == sc]

    for sc, fn, unit in (("soc_infra", C.report_soc_infra, "test"), ("matrix_insn", C.report_matrix_insn, "lenh"),
                         ("rv32if_insn", C.report_rv32if_insn, "lenh"), ("xif", C.report_xif, "chuong trinh"),
                         ("system", C.report_system, "chuong trinh")):
        it = items(sc)
        if it:
            L, ok = fn(it, "mo phong")
            rep += L
            summ.append("%s: %d / %d %s PASS" % (sc, ok, len(it), unit))
    if metas:
        pairs = [(m, done[("gemm_speedup", m["case"] + "_matrix")][2], done[("gemm_speedup", m["case"] + "_rv32if")][2])
                 for m in metas]
        L, rows = C.report_gemm_speedup(pairs, "mo phong", F_BOARD, a.f_soc, a.f_cpu)
        rep += L
        summ.append("gemm_speedup: %d / %d bai PASS" % (sum(r["status"] == "PASS" for r in rows), len(rows)))
    it = items("random")
    if it:
        L, ok = C.report_random(it, "mo phong")
        rep += L
        summ.append("random: %d / %d chuong trinh ngau nhien PASS" % (ok, len(it)))
    fails = [n for (_, n), (_, _, res, _) in done.items() if res["status"] != "PASS"]
    rep += ["", "#" * 118] + [" " + s for s in summ] + [" KET QUA MO PHONG: %s" % ("PASS" if not fails else "FAIL (%s)" % ", ".join(sorted(fails))),
                                                        "#" * 118]
    if want is None:
        with open(os.path.join(ROOT, "sim_report.txt"), "w", encoding="utf-8") as f:
            f.write("\n".join(rep) + "\n")
    print("\n".join(rep[-(len(summ) + 3):]))
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
