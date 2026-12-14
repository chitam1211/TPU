#!/usr/bin/env python3
r"""Chay test C tung lenh RV32I / RV32F (verify/rv32if/ctest/tests) tren SoC rv32if_xif_soc.

  python3 verify/rv32if/ctest/tools/run_rv32if_ctests.py                 # tat ca (64 test)
  python3 verify/rv32if/ctest/tools/run_rv32if_ctests.py add fadd.s      # mot so test
  python3 verify/rv32if/ctest/tools/run_rv32if_ctests.py --bram no_change
  python3 verify/rv32if/ctest/tools/run_rv32if_ctests.py --no-xif-checker

Dung lai ha tang cua verify/matrix/ctest (KHONG chep):
  runtime/start.S + runtime/link.ld   (sp, xoa .bss, goi main, ghi 1 vao TOHOST 0x3FF0)
  tb/tb_ctest_soc.sv                  (SoC + BRAM model, trinh tu AXI nhu soc_host.py)
  tools/run_ctests.py                 (Tools, soc_sources, simulate, compare)
RTL = cung bo file voi kltn/tb/soc_xif/run.sh (bitstream). Mac dinh them tb/xif/xif_checker.sv
(+define XIF_CHECKER, 7 luat CV-X-IF): test PASS chi khi checker bao 0 loi.
Ket qua: build/<t>/{prog.elf, prog.dis, image.hex, sim.log, <t>.log}, build/summary.log, build/results.json.
"""
import argparse
import datetime
import json
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))          # verify/rv32if/ctest
VERIFY = os.path.dirname(os.path.dirname(ROOT))                             # verify
KLTN = os.path.dirname(VERIFY)
CTEST = os.path.join(VERIFY, "matrix", "ctest")
RT = os.path.join(CTEST, "runtime")
BUILD = os.path.join(ROOT, "build")
sys.path.insert(0, os.path.join(CTEST, "tools"))
import run_ctests as R  # noqa: E402

DMEM_BYTES = 64 * 1024


def build_test(tools, name):
    src = os.path.join(ROOT, "tests", name)
    out = os.path.join(BUILD, name)
    os.makedirs(out, exist_ok=True)
    elf, binf, hexf = (os.path.join(out, f) for f in ("prog.elf", "prog.bin", "image.hex"))
    if not os.path.exists(os.path.join(src, "test.s")):
        return None, "thieu %s: chay verify/matrix/ctest/tools/gen_asm.py --rv32if (gcc -S) sau khi sinh test.c" % os.path.join(src, "test.s")
    args = R.CFLAGS + ["-T", os.path.join(RT, "link.ld"), os.path.join(RT, "start.S"),
                       os.path.join(src, "test.s"), "-o", elf]    # chi assemble + link: test.s = gcc -S cua test.c
    open(elf, "a").close()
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
    with open(hexf, "w") as f:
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


def build_tb(tools, repo, bram, checker):
    os.makedirs(BUILD, exist_ok=True)
    vvp = os.path.join(BUILD, "tb_ctest_soc_%s%s.vvp" % (bram, "_chk" if checker else ""))
    defs = ["-DBRAM_NO_CHANGE"] if bram == "no_change" else []
    srcs = R.soc_sources(repo)
    if checker:
        defs.append("-DXIF_CHECKER")
        srcs = srcs[:1] + [os.path.join(repo, "tb", "xif", "xif_checker.sv")] + srcs[1:]   # sau cvxif_pkg
    r = subprocess.run([tools.iverilog, "-g2012"] + defs + ["-o", vvp, "-s", "tb_ctest_soc"] + srcs,
                       capture_output=True, text=True, env=tools.env)
    with open(os.path.join(BUILD, "tb_compile.log"), "w", encoding="utf-8") as f:
        f.write(r.stdout + r.stderr)
    if r.returncode:
        sys.exit("Bien dich testbench loi (xem %s)" % os.path.join(BUILD, "tb_compile.log"))
    return vvp


def xif_check(simlog):
    """(so loi, dong tom tat) tu sim.log; None neu checker khong chay."""
    txt = open(simlog, encoding="utf-8", errors="replace").read()
    m = re.search(r"XIF_CHECK summary:.*errors (\d+)", txt)
    if not m:
        return None
    bad = int(m.group(1)) + len(re.findall(r"^XIF_CHECK_ERRORS", txt, re.M))
    return bad, m.group(0)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tests", nargs="*")
    ap.add_argument("--repo", default=KLTN)
    ap.add_argument("--bram", choices=["write_first", "no_change"], default="write_first")
    ap.add_argument("--no-xif-checker", action="store_true")
    ap.add_argument("--max-cycles", type=int, default=3000000)
    a = ap.parse_args()

    with open(os.path.join(ROOT, "tests", "test_list.txt"), encoding="utf-8") as f:
        names = [l.strip() for l in f if l.strip()]
    if a.tests:
        unknown = set(a.tests) - set(names)
        if unknown:
            sys.exit("Khong co test: %s" % ", ".join(sorted(unknown)))
        names = [n for n in names if n in a.tests]

    checker = not a.no_xif_checker
    tools = R.Tools()
    vvp = build_tb(tools, a.repo, a.bram, checker)
    rtl = "soc_xif %s%s" % (a.bram, " + xif_checker" if checker else "")
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    results = []
    for name in names:
        with open(os.path.join(ROOT, "tests", name, "expect.json"), encoding="utf-8") as f:
            exp = json.load(f)
        logp = os.path.join(BUILD, name, name + ".log")
        built, blog = build_test(tools, name)
        if built is None:
            print("%-10s BUILD ERROR" % name)
            with open(logp, "w", encoding="utf-8") as f:
                f.write(blog)
            results.append({"name": name, "kind": exp["kind"], "status": "BUILD ERROR"})
            continue
        hexf, ct_out = built
        res, dump = R.simulate(tools, vvp, hexf, ct_out, exp["out_words"], a.max_cycles)
        chk = xif_check(os.path.join(os.path.dirname(hexf), "sim.log")) if checker else None
        with open(logp, "w", encoding="utf-8") as logf:
            logf.write("=" * 78 + "\nTest C lenh : %s   (%s)\nCu phap     : %s\nNgu nghia   : %s\nRTL         : %s   chay luc %s\n"
                       % (name, exp["group"], exp["syntax"], exp.get("semantics", ""), rtl, stamp))
            logf.write("Chuong trinh: %s chu ky (CYCLES), EXIT_CODE=%s, halted=%s, timeout=%s, PC=%s\n" % (
                res.get("cycles", "?"), res.get("tohost", "?"), res.get("halted", "?"), res.get("timeout", "?"),
                res.get("pc", "?")))
            if checker:
                logf.write("XIF checker : %s\n" % (chk[1] if chk else "KHONG CO DONG TOM TAT"))
            logf.write("=" * 78 + "\n\n")
            cases = R.compare(exp, res, dump, logf)
            npass = sum(c["status"] == "PASS" for c in cases)
            ended = (res.get("timeout") == "0" and res.get("halted") == "1" and res.get("exit_seen") == "1"
                     and res.get("tohost") == "1")
            xif_ok = (not checker) or (chk is not None and chk[0] == 0)
            if not ended:
                logf.write("CHUONG TRINH KHONG KET THUC DUNG (can halted=1, timeout=0, EXIT_CODE=1)\n")
            if not xif_ok:
                logf.write("XIF CHECKER BAO LOI\n")
            status = "PASS" if npass == len(cases) and ended and xif_ok else "FAIL"
            logf.write("So case PASS / tong : %d / %d\nKET QUA             : %s\n" % (npass, len(cases), status))
        nchk = sum(c["checks"] for c in cases)
        nbad = sum(c["bad"] for c in cases)
        results.append({"name": name, "kind": exp["kind"], "status": status, "case_pass": npass,
                        "case_total": len(cases), "checks": nchk, "checks_bad": nbad,
                        "cycles": int(res.get("cycles", 0) or 0), "rtl": rtl, "date": stamp})
        print("%-10s %-5s case %2d/%-2d  diem %6d/%-6d  %8s chu ky%s" % (
            name, status, npass, len(cases), nchk - nbad, nchk, res.get("cycles", "?"),
            "" if xif_ok else "  XIF_CHECK LOI"))

    ok = sum(r["status"] == "PASS" for r in results)
    lines = ["=" * 78, " TEST TUNG LENH RV32I / RV32F (verify/rv32if/ctest)  -  %s  -  RTL %s" % (stamp, rtl), "=" * 78,
             "%-10s %-6s %-11s %10s %16s %10s" % ("Lenh", "Loai", "Ket qua", "Case", "Diem kiem tra", "Chu ky"), "-" * 78]
    for r in results:
        if "checks" in r:
            lines.append("%-10s %-6s %-11s %4d / %-4d %7d / %-7d %10d" % (
                r["name"], r["kind"], r["status"], r["case_pass"], r["case_total"],
                r["checks"] - r["checks_bad"], r["checks"], r["cycles"]))
        else:
            lines.append("%-10s %-6s %-11s" % (r["name"], r["kind"], r["status"]))
    tc = sum(r.get("case_total", 0) for r in results)
    tcp = sum(r.get("case_pass", 0) for r in results)
    tk = sum(r.get("checks", 0) for r in results)
    tkb = sum(r.get("checks_bad", 0) for r in results)
    lines += ["-" * 78, "So test PASS / tong : %d / %d   case %d / %d   diem kiem tra %d / %d"
              % (ok, len(results), tcp, tc, tk - tkb, tk), "=" * 78]
    with open(os.path.join(BUILD, "summary.log"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    with open(os.path.join(BUILD, "results.json"), "w", encoding="utf-8") as f:
        json.dump(results, f, indent=1)
    print("\n".join(lines[-3:]))
    print("RV32IF_CTEST_%s" % ("PASS" if ok == len(results) else "FAIL"))
    sys.exit(0 if ok == len(results) else 1)


if __name__ == "__main__":
    main()
