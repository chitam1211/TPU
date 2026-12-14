#!/usr/bin/env python3
r"""gen_asm: dich test C ra assembly bang `riscv64-unknown-elf-gcc -S`.

  python Verify/matrix/ctest/tools/gen_asm.py                  # tat ca: runtime/ctest.s + 58 test ma tran + 64 test RV32IF
  python Verify/matrix/ctest/tools/gen_asm.py --matrix         # chi runtime + 58 test ma tran
  python Verify/matrix/ctest/tools/gen_asm.py --rv32if         # chi 64 test RV32I / RV32F
  python Verify/matrix/ctest/tools/gen_asm.py madd.w.mm fadd.s # mot so test

Quy trinh 2 buoc (cach lam cua Verify/matrix/ctest va Verify/rv32if/ctest):
  1. gen_ctests.py / gen_rv32if_ctests.py sinh  tests/<lenh>/test.c  (+ runtime/ctest.c) va expect.json;
     test.c la NGUON GOC (lenh ma tran la mnemonic trong inline asm, macro cua sw/matrix/asm/matrix_insn.inc;
     encoding khong co ten lenh van la `.word`, kem chu thich sau dau `#` trong chuoi asm).
  2. gen_asm.py dich bang  gcc -S  ra  tests/<lenh>/test.s  (+ runtime/ctest.s) canh file C, dong dau file ghi lenh
     da dung. File .s duoc commit va la nguon BUILD: run_ctests.py, run_rv32if_ctests.py va
     verify/fpga/tools/build_fpga.py chi assemble + link (start.S + ctest.s + test.s), khong bien dich C.
     Vi vay so chu ky khong phu thuoc phien ban gcc cua may build, chi phu thuoc phien ban dung de chay file nay.
Moi lan sua generator / test.c phai chay lai gen_asm.py de test.s khop.
Cung co co dich nhu truoc: -march=rv32if -mabi=ilp32 -O2 -ffreestanding -nostdlib -nostartfiles -fno-builtin -Wall
(run_ctests.CFLAGS). Neu gcc khong co trong PATH (Windows) thi goi qua WSL.
"""
import argparse
import os
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import run_ctests as R  # noqa: E402

RV_ROOT = os.path.join(os.path.dirname(os.path.dirname(R.ROOT)), "rv32if", "ctest")


def gcc_version(tools):
    rc, out = tools.riscv("gcc", ["--version"])
    return out.splitlines()[0].strip() if rc == 0 and out else "riscv64-unknown-elf-gcc"


def to_asm(tools, c_path, s_path, ver):
    """gcc -S c_path -> s_path (chay trong thu muc cua file C de duong dan trong .file khong dinh vao may build)."""
    d = os.path.dirname(c_path)
    c_name, s_name = os.path.basename(c_path), os.path.basename(s_path)
    open(s_path, "a").close()
    cmd_args = R.CFLAGS + ["-I", R.RT, "-S", c_name, "-o", s_name]
    rc, log = tools.riscv("gcc", cmd_args, cwd=d)
    if rc:
        return "BIEN DICH LOI %s:\n%s" % (c_path, log)
    with open(s_path, encoding="utf-8", newline="") as f:
        body = f.read().replace("\r\n", "\n")
    head = ("# Sinh boi gen_asm.py: riscv64-unknown-elf-gcc %s -I runtime -S %s -o %s   [%s]\n"
            "# FILE SINH TU DONG tu %s (sua file C roi chay lai gen_asm.py). Build chi assemble + link file nay.\n"
            % (" ".join(R.CFLAGS), c_name, s_name, ver, c_name))
    with open(s_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(head + body)
    return None


def jobs_for(names, want_matrix, want_rv):
    jobs = []
    if want_matrix and not names:
        jobs.append((os.path.join(R.RT, "ctest.c"), os.path.join(R.RT, "ctest.s")))
    for root, on in ((R.ROOT, want_matrix), (RV_ROOT, want_rv)):
        if not on:
            continue
        with open(os.path.join(root, "tests", "test_list.txt"), encoding="utf-8") as f:
            for n in (l.strip() for l in f if l.strip()):
                if names and n not in names:
                    continue
                d = os.path.join(root, "tests", n)
                jobs.append((os.path.join(d, "test.c"), os.path.join(d, "test.s")))
    return jobs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tests", nargs="*")
    ap.add_argument("--matrix", action="store_true")
    ap.add_argument("--rv32if", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=4)
    a = ap.parse_args()
    both = not a.matrix and not a.rv32if
    tools = R.Tools()
    ver = gcc_version(tools)
    jobs = jobs_for(set(a.tests), a.matrix or both, a.rv32if or both)
    if not jobs:
        sys.exit("Khong co test nao khop")
    with ThreadPoolExecutor(a.jobs) as ex:
        errs = [e for e in ex.map(lambda j: to_asm(tools, j[0], j[1], ver), jobs) if e]
    for e in errs:
        print(e)
    print("gcc -S: %d file (%s), %d loi" % (len(jobs), ver, len(errs)))
    sys.exit(1 if errs else 0)


if __name__ == "__main__":
    main()
