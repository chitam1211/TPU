#!/usr/bin/env python3
r"""Benchmark GEMM: core ma tran (CV-X-IF) so voi chi RV32IF, tren SoC rv32if_xif_soc.

Cung kich ban voi 10 bai sw/matrix cua repo (kltn/scripts/run_matrix_sw.py: cung kich thuoc,
cung du lieu - random.Random(1) theo thu tu CASES). Moi bai build 2 chuong trinh:
  matrix : matmul_i8 / matmul_f32       (kltn/sw/matrix/matmul.c, dung lenh ma tran qua CV-X-IF)
  scalar : matmul_i8_scalar / _f32_scalar (kltn/sw/matrix/matmul_scalar.c, chi lenh RV32IF:
           int8 nhan bang __mulsi3 cua libgcc vi core khong co extension M; fp32 1 fmadd.s / tich)
Ca 2 chay tren cung SoC (tb/tb_ctest_soc.sv, BRAM WRITE_FIRST); chuong trinh scalar khong dung
core ma tran nen so chu ky bang mot SoC chi co RV32IF (cung core, cung bo nho).
CYCLES = thanh ghi CYCLES cua SoC (tu luc tha reset toi jal x0,0). Ket qua C duoc so tung bit:
  matrix: int8 tong chinh xac, fp32 theo thu tu DiP cua phan cung (ref_f32 cua run_matrix_sw.py)
  scalar: int8 tong chinh xac, fp32 1 FMA / tich theo k = 0..K-1 tu +0.0

Thoi gian = CYCLES / tan so. Tan so lay tu bao cao Vivado (--f-soc, --f-cpu, MHz):
  --f-soc  Fmax cua SoC co core ma tran (reports/vivado/runs/*soc_xif*/soc_summary.txt)
  --f-cpu  Fmax cua RV32IF mot minh (run_vivado_kv260.ps1 -core_if_xif)

  python Verify\system\bench\run_bench.py --f-soc 103.0 --f-cpu 150
Ket qua: Verify/system/bench/results.csv, bench.log; chuong trinh trong Verify/system/bench/build/.
"""
import argparse
import csv
import datetime
import os
import random
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
VERIFY = os.path.dirname(os.path.dirname(HERE))           # Verify (file nay o Verify/system/bench)
CTEST = os.path.join(VERIFY, "matrix", "ctest")
sys.path.insert(0, os.path.join(CTEST, "tools"))
import run_ctests as R  # noqa: E402

REPO = R.REPO
sys.path.insert(0, os.path.join(REPO, "scripts"))
from run_matrix_sw import CASES, make_case, fma32  # noqa: E402

SW = os.path.join(REPO, "sw", "matrix")
BUILD = os.path.join(HERE, "build")
# = kltn/scripts/run_matrix_bench.py (rv32if, ilp32f; libgcc cho __mulsi3)
CFLAGS = ["-march=rv32if", "-mabi=ilp32f", "-O2", "-ffreestanding", "-nostdlib", "-nostartfiles",
          "-mno-relax", "-Wall", "-Wextra", "-Werror"]


def ref_f32_scalar(A, B, M, N, K):
    C = [[0] * N for _ in range(M)]
    for i in range(M):
        for j in range(N):
            acc = 0
            for k in range(K):
                acc = fma32(A[i][k], B[k][j], acc)
            C[i][j] = acc
    return C


def make(name, rng):
    """make_case cua repo + lay lai A, B (cung chuoi so ngau nhien) de tinh ket qua scalar."""
    state = rng.getstate()
    src, expect_mx, (M, N, K) = make_case(name, rng)
    after = rng.getstate()
    rng2 = random.Random()
    rng2.setstate(state)
    kind = CASES[name][0]
    if kind == "i8":
        expect_sc = expect_mx                                   # tong so nguyen: khong phu thuoc thu tu
    else:
        from run_matrix_sw import f2b
        A = [[f2b(rng2.uniform(-4, 4)) for _ in range(K)] for _ in range(M)]
        B = [[f2b(rng2.uniform(-4, 4)) for _ in range(N)] for _ in range(K)]
        expect_sc = ref_f32_scalar(A, B, M, N, K)
    assert rng2.getstate() == after or kind == "i8"
    func = "matmul_i8" if kind == "i8" else "matmul_f32"
    src_sc = src.replace(func + "(", func + "_scalar(")
    return {"matrix": (src, expect_mx, "matmul.c"), "scalar": (src_sc, expect_sc, "matmul_scalar.c")}, (M, N, K)


def build(tools, d, src, lib):
    os.makedirs(d, exist_ok=True)
    c = os.path.join(d, "case.c")
    with open(c, "w", newline="\n") as f:
        f.write(src)
    elf, binf, hexf = (os.path.join(d, n) for n in ("prog.elf", "prog.bin", "image.hex"))
    for p in (elf, binf):
        open(p, "a").close()
    rc, log = tools.riscv("gcc", CFLAGS + ["-I", SW, "-T", os.path.join(SW, "link_bench.ld"),
                                           os.path.join(SW, "start.S"), os.path.join(SW, lib), c, "-lgcc", "-o", elf])
    if rc:
        sys.exit("bien dich loi %s:\n%s" % (d, log))
    rc, log = tools.riscv("objcopy", ["-O", "binary", elf, binf])
    if rc:
        sys.exit("objcopy loi %s:\n%s" % (d, log))
    data = open(binf, "rb").read()
    data += b"\0" * (-len(data) % 4)
    with open(hexf, "w") as f:
        for i in range(0, len(data), 4):
            f.write("%08x\n" % int.from_bytes(data[i:i + 4], "little"))
    _, dis = tools.riscv("objdump", ["-d", elf])
    with open(os.path.join(d, "prog.dis"), "w", encoding="utf-8") as f:
        f.write(dis)
    _, nm = tools.riscv("nm", [elf])
    c_addr = next(int(l.split()[0], 16) for l in nm.splitlines() if l.endswith(" C"))
    return hexf, c_addr


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cases", nargs="*")
    ap.add_argument("--f-soc", type=float, default=None, help="MHz cua SoC co core ma tran")
    ap.add_argument("--f-cpu", type=float, default=None, help="MHz cua RV32IF mot minh")
    ap.add_argument("--max-cycles", type=int, default=20_000_000)
    a = ap.parse_args()

    tools = R.Tools()
    vvp = R.build_tb(tools, REPO, "write_first")
    rng = random.Random(1)
    names = list(CASES)
    rows, lines, fails = [], [], 0
    stamp = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    for name in names:
        progs, (M, N, K) = make(name, rng)
        if a.cases and name not in a.cases:
            continue
        res = {}
        for ver in ("matrix", "scalar"):
            src, expect, lib = progs[ver]
            hexf, c_addr = build(tools, os.path.join(BUILD, name, ver), src, lib)
            r, dump = R.simulate(tools, vvp, hexf, c_addr, M * N, a.max_cycles)
            ok_end = (r.get("timeout") == "0" and r.get("halted") == "1" and r.get("exit_seen") == "1")
            bad = sum(1 for i in range(M) for j in range(N) if dump.get(i * N + j) != expect[i][j])
            res[ver] = (int(r.get("cycles", 0) or 0), bad, ok_end, int(r.get("matrix_done", 0) or 0))
        cm, bm, em, nm_ = res["matrix"]
        cs, bs, es, ns_ = res["scalar"]
        ok = bm == 0 and bs == 0 and em and es and ns_ == 0
        fails += not ok
        row = {"case": name, "M": M, "N": N, "K": K, "status": "PASS" if ok else "FAIL",
               "cycles_matrix": cm, "cycles_scalar": cs, "speedup_cycles": cs / cm if cm else 0,
               "matrix_insns": nm_, "C_wrong_matrix": bm, "C_wrong_scalar": bs}
        if a.f_soc and a.f_cpu:
            row["us_matrix"] = cm / a.f_soc
            row["us_scalar"] = cs / a.f_cpu
            row["speedup_time"] = row["us_scalar"] / row["us_matrix"]
        rows.append(row)
        line = "%-13s %-4s  matrix %7d chu ky  scalar %8d chu ky  x%5.1f (chu ky)" % (
            name, row["status"], cm, cs, row["speedup_cycles"])
        if "us_matrix" in row:
            line += "   %8.2f us vs %9.2f us  x%5.1f (thoi gian)" % (row["us_matrix"], row["us_scalar"], row["speedup_time"])
        if not ok:
            line += "   [C sai: matrix %d, scalar %d; ket thuc: %s/%s; lenh ma tran trong scalar: %d]" % (bm, bs, em, es, ns_)
        print(line)
        lines.append(line)

    tm = sum(r["cycles_matrix"] for r in rows)
    ts = sum(r["cycles_scalar"] for r in rows)
    tail = ["TONG %d bai: matrix %d chu ky, scalar %d chu ky, x%.1f (chu ky)" % (len(rows), tm, ts, ts / tm)]
    if a.f_soc and a.f_cpu:
        tail.append("Thoi gian: matrix %.2f us @ %.1f MHz, scalar %.2f us @ %.1f MHz, x%.1f" % (
            tm / a.f_soc, a.f_soc, ts / a.f_cpu, a.f_cpu, (ts / a.f_cpu) / (tm / a.f_soc)))
        slow = [r["case"] for r in rows if r["speedup_time"] <= 1.0]
        tail.append("Core ma tran nhanh hon o moi bai" if not slow else "CHAM HON scalar o: " + ", ".join(slow))
    tail.append("BENCH_PASS" if not fails else "BENCH_FAIL (%d bai)" % fails)
    for t in tail:
        print(t)
    with open(os.path.join(HERE, "bench.log"), "w", encoding="utf-8") as f:
        f.write("Benchmark GEMM matrix (CV-X-IF) vs RV32IF  -  %s  -  SoC rv32if_xif_soc (%s)\n" % (stamp, REPO))
        f.write("\n".join(lines + tail) + "\n")
    with open(os.path.join(HERE, "results.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
        w.writeheader()
        w.writerows(rows)
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
