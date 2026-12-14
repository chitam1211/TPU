#!/usr/bin/env python3
r"""Chay test C trong Verify/matrix/ctest/tests tren SoC rv32if_xif_soc (RV32IF + CV-X-IF + core ma tran).

  python Verify/matrix/ctest/tools/run_ctests.py                    # tat ca, cap nhat Excel
  python Verify/matrix/ctest/tools/run_ctests.py madd.w.mm fadd.s   # mot so test
  python Verify/matrix/ctest/tools/run_ctests.py --bram no_change   # cong BRAM NO_CHANGE (mac dinh WRITE_FIRST)
  python Verify/matrix/ctest/tools/run_ctests.py --build-only       # chi assemble + link (khong mo phong, khong ghi Excel)
  python Verify/matrix/ctest/tools/run_ctests.py --no-excel

RTL lay tu repo (mac dinh C:\D\EA+\github\kltn, phai o nhanh SoC; doi bang --repo), cung danh sach
file nhu kltn/tb/soc_xif/run.sh: rtl/core_if_xif (XIF = 1), rtl/matrix_if voi 2 file thay the trong
rtl/matrix_if_xif, matrix_xif_adapter, matrix_xif_coproc, core_matrix_xif, halt_detect, rv32if_xif_soc,
tb/soc_xif/bram_tdp_model.v.

Cac buoc cho moi test:
  1. riscv64-unknown-elf-gcc (-march=rv32if -mabi=ilp32) CHI ASSEMBLE + LINK runtime/start.S + runtime/ctest.s
     + tests/<t>/test.s (test.s = `gcc -S` cua test.c, sinh bang tools/gen_asm.py va duoc commit; khong dich C o buoc nay)
     (runtime/link.ld: code 0x0, TOHOST 0x3FF0, du lieu 0x4000-0xDFFF, stack 0x10000)
     -> build/<t>/prog.elf, image.hex (1 word / dong, dung duoc cho soc_host.py --image), prog.dis;
     nm -> dia chi ct_out. Neu gcc khong co trong PATH (Windows), goi qua WSL.
  2. Icarus Verilog: tb/tb_ctest_soc.sv + RTL SoC, chay vvp (trinh tu AXI nhu soc_host.py).
  3. So ct_out voi tests/<t>/expect.json (bit "care" = 0 la agnostic).
     Test PASS khi moi case dung, SoC bao halted, khong timeout, EXIT_CODE = 1.
Ket qua: tests/<t>/<t>.log (PASS/FAIL tung case, du lieu sai), summary.log, results.json;
sau do update_excel.py ghi them cot ket qua vao Documents/instruction_lists.xlsx.
"""
import argparse
import datetime
import json
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))          # Verify/matrix/ctest
KLTN = os.path.dirname(os.path.dirname(os.path.dirname(ROOT)))                            # C:\D\EA+\KLTN
RT = os.path.join(ROOT, "runtime")
BUILD = os.path.join(ROOT, "build")
MSYS_BIN = r"C:\msys64\ucrt64\bin"
TOOL = "riscv64-unknown-elf-"
CFLAGS = ["-march=rv32if", "-mabi=ilp32", "-O2", "-ffreestanding", "-nostdlib", "-nostartfiles",
          "-fno-builtin", "-Wall"]
# Repo kltn (RTL SoC, tb/soc_xif, sw/matrix): neu Verify nam trong repo (kltn/verify) thi dung chinh repo do,
# neu khong thi dung ban clone local.
_IN_REPO = os.path.dirname(os.path.dirname(os.path.dirname(ROOT)))                    # .../kltn neu o kltn/verify
REPO = (_IN_REPO if os.path.isdir(os.path.join(_IN_REPO, "rtl", "core_matrix_xif"))
        else r"C:\D\EA+\github\kltn")
DMEM_BYTES = 64 * 1024
MX_INC = os.path.join(REPO, "sw", "matrix", "asm")      # matrix_insn.inc (macro lenh ma tran; gcc -I cho .include cua test.s)


# ---------------------------------------------------------------- cong cu
def wsl_path(p):
    p = os.path.abspath(p)
    if re.match(r"^[A-Za-z]:\\", p):
        return "/mnt/%s/%s" % (p[0].lower(), p[3:].replace("\\", "/"))
    return p


class Tools:
    def __init__(self):
        self.gcc_native = shutil.which(TOOL + "gcc") is not None
        self.use_wsl = not self.gcc_native and shutil.which("wsl") is not None
        if not self.gcc_native and not self.use_wsl:
            sys.exit("Khong tim thay %sgcc (PATH hoac WSL). Cai trong WSL: sudo apt install gcc-riscv64-unknown-elf" % TOOL)
        self.env = dict(os.environ)
        if os.name == "nt" and os.path.isdir(MSYS_BIN):
            self.env["PATH"] = MSYS_BIN + os.pathsep + self.env.get("PATH", "")
        self.iverilog = shutil.which("iverilog", path=self.env["PATH"])
        self.vvp = shutil.which("vvp", path=self.env["PATH"])

    def riscv(self, prog, args, cwd=None):
        """Chay 1 cong cu riscv64-unknown-elf-* (tham so la duong dan Windows)."""
        if self.gcc_native:
            cmd = [TOOL + prog] + args
        else:
            cmd = ["wsl", "-e", TOOL + prog] + [wsl_path(a) if os.path.exists(a) or a.startswith(ROOT) else a
                                               for a in args]
        r = subprocess.run(cmd, capture_output=True, text=True, cwd=cwd)
        return r.returncode, r.stdout + r.stderr


def build_test(tools, name):
    src = os.path.join(ROOT, "tests", name)
    out = os.path.join(BUILD, name)
    os.makedirs(out, exist_ok=True)
    elf = os.path.join(out, "prog.elf")
    binf = os.path.join(out, "prog.bin")
    hexf = os.path.join(out, "image.hex")
    # tham so -I / -T tach rieng de chuyen duong dan WSL dung
    for need in (os.path.join(RT, "ctest.s"), os.path.join(src, "test.s")):
        if not os.path.exists(need):
            return None, "thieu %s: chay tools/gen_asm.py (gcc -S) sau khi sinh test.c" % need
    args = CFLAGS + ["-I", RT, "-I", MX_INC, "-T", os.path.join(RT, "link.ld"), os.path.join(RT, "start.S"),
                     os.path.join(RT, "ctest.s"), os.path.join(src, "test.s"), "-o", elf]
    open(elf, "a").close()                       # de wsl_path nhan ra la duong dan
    rc, log = tools.riscv("gcc", args)
    if rc:
        return None, "BIEN DICH LOI:\n" + log
    open(binf, "a").close()
    rc, log2 = tools.riscv("objcopy", ["-O", "binary", elf, binf])
    if rc:
        return None, "objcopy loi:\n" + log2
    with open(binf, "rb") as f:
        data = f.read()
    if len(data) > DMEM_BYTES:
        return None, "anh chuong trinh %d byte, vuot DMEM %d byte" % (len(data), DMEM_BYTES)
    data += b"\0" * (-len(data) % 4)
    with open(hexf, "w") as f:                   # 1 word / dong tu dia chi 0
        for i in range(0, len(data), 4):
            f.write("%08x\n" % int.from_bytes(data[i:i + 4], "little"))
    rc, dis = tools.riscv("objdump", ["-d", elf])
    with open(os.path.join(out, "prog.dis"), "w", encoding="utf-8") as f:
        f.write(dis)
    rc, nm = tools.riscv("nm", [elf])
    m = re.search(r"^([0-9a-fA-F]+) [BbDd] ct_out$", nm, re.M)
    if not m:
        return None, "khong tim thay ky hieu ct_out:\n" + nm
    return (hexf, int(m.group(1), 16)), log


def soc_sources(repo):
    """Danh sach file RTL SoC, cung thu tu kltn/tb/soc_xif/run.sh."""
    rtl = os.path.join(repo, "rtl")
    top = os.path.join(rtl, "core_matrix_xif", "rv32if_xif_soc.v")
    if not os.path.exists(top):
        sys.exit("Khong co %s: repo %s phai o nhanh SoC (git -C %s checkout SoC)" % (top, repo, repo))
    cif = os.path.join(rtl, "core_if_xif")
    mif = os.path.join(rtl, "matrix_if")
    mxf = os.path.join(rtl, "matrix_if_xif")
    srcs = [os.path.join(cif, "cvxif_pkg.sv")]
    srcs += [os.path.join(cif, f) for f in sorted(os.listdir(cif)) if f.endswith(".v") and f != "Microprocessor.v"]
    srcs.append(os.path.join(mif, "fp32_fma_pkg.sv"))
    for f in sorted(os.listdir(mif)):
        if f.endswith(".sv") and f != "fp32_fma_pkg.sv":
            srcs.append(os.path.join(mxf, f) if os.path.exists(os.path.join(mxf, f)) else os.path.join(mif, f))
    srcs += [os.path.join(cif, "matrix_xif_adapter.sv"),
             os.path.join(rtl, "core_matrix_xif", "matrix_xif_coproc.sv"),
             os.path.join(rtl, "core_matrix_xif", "core_matrix_xif.sv"),
             os.path.join(rtl, "core_matrix_xif", "halt_detect.v"),
             top,
             os.path.join(repo, "tb", "soc_xif", "bram_tdp_model.v"),
             os.path.join(ROOT, "tb", "tb_ctest_soc.sv")]
    return srcs


def build_tb(tools, repo, bram):
    os.makedirs(BUILD, exist_ok=True)
    vvp = os.path.join(BUILD, "tb_ctest_soc_%s.vvp" % bram)
    if not tools.iverilog:
        sys.exit("Khong tim thay iverilog (PATH hoac %s)" % MSYS_BIN)
    defs = ["-DBRAM_NO_CHANGE"] if bram == "no_change" else []
    r = subprocess.run([tools.iverilog, "-g2012"] + defs + ["-o", vvp, "-s", "tb_ctest_soc"] + soc_sources(repo),
                       capture_output=True, text=True, env=tools.env)
    log = os.path.join(BUILD, "tb_compile_%s.log" % bram)
    with open(log, "w", encoding="utf-8") as f:
        f.write(r.stdout + r.stderr)
    if r.returncode:
        sys.exit("Bien dich testbench loi (xem %s)" % log)
    return vvp


def simulate(tools, vvp, hexf, ct_out, nwords, max_cycles):
    r = subprocess.run([tools.vvp, "-n", vvp, "+image=" + hexf, "+dump_lo=%x" % ct_out,
                        "+dump_words=%d" % nwords, "+max_cycles=%d" % max_cycles],
                       capture_output=True, text=True, env=tools.env, cwd=os.path.dirname(hexf))
    with open(os.path.join(os.path.dirname(hexf), "sim.log"), "w", encoding="utf-8") as f:
        f.write(r.stdout + r.stderr)
    res, dump = {}, {}
    for line in r.stdout.splitlines():
        if line.startswith("CT_RESULT"):
            res = dict(kv.split("=") for kv in line.split()[1:])
        elif line.startswith("CT_DUMP"):
            _, i, v = line.split()
            dump[int(i)] = int(v, 16)
    return res, dump


# ---------------------------------------------------------------- so sanh
def compare(exp, res, dump, logf):
    done = dump.get(0, 0)
    cases = []
    for n, c in enumerate(exp["cases"], 1):
        bad = []
        for idx, v, care, label in c["checks"]:
            got = dump.get(idx)
            if got is None or (got ^ v) & care:
                bad.append((label, v, care, got))
        ran = done >= n
        status = "PASS" if ran and not bad else "FAIL"
        cases.append({"id": c["id"], "kind": c["kind"], "status": status, "checks": len(c["checks"]),
                      "bad": len(bad), "ran": ran})
        logf.write("[CASE %s] %-6s %s\n" % (c["id"], c["kind"], c["desc"]))
        if not ran:
            logf.write("    chuong trinh khong chay toi het case nay (ct_out[0] = %d)\n" % done)
        for label, v, care, got in bad[:40]:
            logf.write("    [FAIL] %-40s expected=0x%08x actual=%s%s\n" % (
                label, v, "----------" if got is None else "0x%08x" % got,
                "" if care == 0xFFFFFFFF else " (so cac bit mask 0x%08x)" % care))
        if len(bad) > 40:
            logf.write("    ... them %d loi\n" % (len(bad) - 40))
        logf.write("  => CASE %s : %s (%d/%d diem dung)\n\n" % (c["id"], status, len(c["checks"]) - len(bad), len(c["checks"])))
    return cases


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tests", nargs="*")
    ap.add_argument("--repo", default=REPO, help="thu muc kltn cua repo (nhanh SoC)")
    ap.add_argument("--bram", choices=["write_first", "no_change"], default="write_first",
                    help="che do cong BRAM (Block Memory Generator mac dinh WRITE_FIRST)")
    ap.add_argument("--build-only", action="store_true", help="chi assemble + link, khong mo phong")
    ap.add_argument("--no-excel", action="store_true")
    ap.add_argument("--excel", default=os.path.join(KLTN, "Documents", "instruction_lists.xlsx"))
    ap.add_argument("--max-cycles", type=int, default=3000000)
    a = ap.parse_args()

    with open(os.path.join(ROOT, "tests", "test_list.txt"), encoding="utf-8") as f:
        names = [l.strip() for l in f if l.strip()]
    if a.tests:
        unknown = set(a.tests) - set(names)
        if unknown:
            sys.exit("Khong co test: %s" % ", ".join(sorted(unknown)))
        names = [n for n in names if n in a.tests]

    tools = Tools()
    vvp = None if a.build_only else build_tb(tools, a.repo, a.bram)
    rtl = "soc_xif" if a.bram == "write_first" else "soc_xif, BRAM no_change"
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    results = []
    for name in names:
        with open(os.path.join(ROOT, "tests", name, "expect.json"), encoding="utf-8") as f:
            exp = json.load(f)
        built, blog = build_test(tools, name)
        if built is None:
            print("%-14s BUILD ERROR" % name)
            results.append({"name": name, "kind": exp["kind"], "status": "BUILD ERROR", "cases": [], "error": blog})
            with open(os.path.join(ROOT, "tests", name, name + ".log"), "w", encoding="utf-8") as f:
                f.write(blog)
            continue
        if a.build_only:
            print("%-14s build OK (ct_out @ 0x%04x)" % (name, built[1]))
            continue
        hexf, ct_out = built
        res, dump = simulate(tools, vvp, hexf, ct_out, exp["out_words"], a.max_cycles)
        with open(os.path.join(ROOT, "tests", name, name + ".log"), "w", encoding="utf-8") as logf:
            logf.write("=" * 78 + "\nTest C lenh : %s   (%s)\nCu phap     : %s\nRTL         : %s   chay luc %s\n"
                       % (name, exp["group"], exp["syntax"], rtl, stamp))
            logf.write("Chuong trinh: %s chu ky (CYCLES), EXIT_CODE=%s (ghi TOHOST: %s), halted=%s, timeout=%s,"
                       " lenh ma tran xong=%s, PC=%s\n" % (
                           res.get("cycles", "?"), res.get("tohost", "?"), res.get("exit_seen", "?"),
                           res.get("halted", "?"), res.get("timeout", "?"), res.get("matrix_done", "?"),
                           res.get("pc", "?")))
            logf.write("=" * 78 + "\n\n")
            cases = compare(exp, res, dump, logf)
            npass = sum(c["status"] == "PASS" for c in cases)
            ended = (res.get("timeout") == "0" and res.get("halted") == "1" and res.get("exit_seen") == "1"
                     and res.get("tohost") == "1")
            if not ended:
                logf.write("CHUONG TRINH KHONG KET THUC DUNG (can halted=1, timeout=0, EXIT_CODE=1)\n")
            status = "PASS" if npass == len(cases) and ended else "FAIL"
            logf.write("So case PASS / tong : %d / %d\nKET QUA             : %s\n" % (npass, len(cases), status))
        nchk = sum(c["checks"] for c in cases)
        nbad = sum(c["bad"] for c in cases)
        results.append({"name": name, "kind": exp["kind"], "status": status, "cases": cases,
                        "case_pass": npass, "case_total": len(cases), "checks": nchk, "checks_bad": nbad,
                        "cycles": int(res.get("cycles", 0) or 0), "rtl": rtl, "date": stamp})
        print("%-14s %-5s case %2d/%-2d  diem %6d/%-6d  %s chu ky" % (
            name, status, npass, len(cases), nchk - nbad, nchk, res.get("cycles", "?")))

    if a.build_only:
        return
    # ---- tong hop ----
    ok = sum(r["status"] == "PASS" for r in results)
    lines = ["=" * 78, " TEST C (Verify/matrix/ctest)  -  %s  -  RTL %s" % (stamp, rtl), "=" * 78,
             "%-14s %-11s %10s %14s %10s" % ("Lenh", "Ket qua", "Case", "Diem kiem tra", "Chu ky"), "-" * 78]
    for r in results:
        if r["cases"]:
            lines.append("%-14s %-11s %4d / %-4d %6d / %-6d %10d" % (r["name"], r["status"], r["case_pass"],
                                                                    r["case_total"], r["checks"] - r["checks_bad"],
                                                                    r["checks"], r["cycles"]))
        else:
            lines.append("%-14s %-11s" % (r["name"], r["status"]))
    lines += ["-" * 78, "So test PASS / tong : %d / %d" % (ok, len(results)), "=" * 78]
    with open(os.path.join(ROOT, "summary.log"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(lines[-3:]))
    rpath = os.path.join(ROOT, "results.json")
    old = {}
    if os.path.exists(rpath):
        with open(rpath, encoding="utf-8") as f:
            old = {r["name"]: r for r in json.load(f)}
    for r in results:
        old[r["name"]] = r
    with open(rpath, "w", encoding="utf-8") as f:
        json.dump(list(old.values()), f, indent=1)

    if not a.no_excel:
        try:
            import update_excel
        except ImportError as e:
            print("Khong ghi Excel (%s). Chay: python Verify/matrix/ctest/tools/update_excel.py" % e)
            return
        update_excel.update(a.excel, results)


if __name__ == "__main__":
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    main()
