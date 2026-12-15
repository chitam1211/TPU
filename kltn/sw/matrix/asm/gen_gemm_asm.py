#!/usr/bin/env python3
"""gen_gemm_asm: sinh lai asm cua GEMM tu MOT file C (../matmul_gemm.c) bang riscv64-unknown-elf-gcc -S (WSL).

  python kltn/sw/matrix/asm/gen_gemm_asm.py

  matmul_gemm_scalar.s  = gcc -S matmul_gemm.c                (ban chi RV32IF)
  matmul_gemm_matrix.s  = gcc -S matmul_gemm.c -DGEMM_MATRIX  (ban co core ma tran, lenh ma tran bang mnemonic)

Hai file .s duoc commit lam nguon build (verify/system/bench/run_bench.py, verify/fpga/tools/build_fpga.py chi hop dich
chung, khong bien dich lai C), nen so chu ky khong doi theo phien ban gcc luc build. Sua matmul_gemm.c / matrix_mn.h thi chay
lai file nay roi build lai bo test.
"""
import os, re, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
SW = os.path.dirname(HERE)                                    # kltn/sw/matrix
TOOL = "riscv64-unknown-elf-"
FLAGS = ["-march=rv32if", "-mabi=ilp32f", "-O2", "-ffreestanding", "-nostdlib", "-mno-relax", "-I", "."]


def wsl_path(p):
    p = os.path.abspath(p)
    return "/mnt/%s/%s" % (p[0].lower(), p[3:].replace("\\", "/")) if re.match(r"^[A-Za-z]:\\", p) else p


def gcc(args, out):
    if shutil.which(TOOL + "gcc"):
        cmd = [TOOL + "gcc"] + args
    else:
        cmd = ["wsl", "--cd", wsl_path(SW), "-e", TOOL + "gcc"] + args
    r = subprocess.run(cmd, capture_output=True, text=True, cwd=SW)
    if r.returncode:
        sys.exit("gcc loi:\n" + r.stdout + r.stderr)
    return r.stdout


def version():
    cmd = [TOOL + "gcc", "--version"] if shutil.which(TOOL + "gcc") else ["wsl", "-e", TOOL + "gcc", "--version"]
    return subprocess.run(cmd, capture_output=True, text=True).stdout.splitlines()[0]


JOBS = [
    ("matmul_gemm_scalar.s", [],
     "Ban chi RV32IF (lenh RV32IF: int8 nhan bang __mulsi3 - asm/mulsi3.S; fp32 1 fmadd.s / tich)."),
    ("matmul_gemm_matrix.s", ["-DGEMM_MATRIX"],
     "Ban co core ma tran: lenh ma tran viet bang mnemonic (matrix_mn.h -> asm/matrix_insn.inc); can -I <sw/matrix> luc hop dich."),
]

if __name__ == "__main__":
    ver = version()
    for name, extra, what in JOBS:
        cmdline = "riscv64-unknown-elf-gcc %s %s -S matmul_gemm.c -o asm/%s" % (" ".join(FLAGS), " ".join(extra), name)
        gcc(FLAGS + extra + ["-S", "matmul_gemm.c", "-o", "asm/" + name], name)
        p = os.path.join(HERE, name)
        body = open(p, encoding="utf-8").read()
        head = ("# %s: SINH TU DONG tu ../matmul_gemm.c (mot file C cho ca hai ban), KHONG sua tay:\n"
                "#   cd kltn/sw/matrix && %s\n"
                "# %s\n"
                "# %s. Khi build chi hop dich file nay (khong bien dich lai C). Sinh lai: python asm/gen_gemm_asm.py\n"
                % (name, " ".join(cmdline.split()), ver, what))
        open(p, "w", encoding="utf-8", newline="\n").write(head + body)
        print("ok", name, len(body.splitlines()), "dong")
