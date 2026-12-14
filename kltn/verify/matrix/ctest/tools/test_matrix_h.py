#!/usr/bin/env python3
"""test_matrix_h: macro C cua sw/matrix/matrix.h + matrix_ops.h (`.insn r CUSTOM_1`) phai ra cung word voi mnemonic.

  python Verify/matrix/ctest/tools/test_matrix_h.py

matrix.h / matrix_ops.h van la cach viet lenh cua C (matmul.c, mixed.c, run_matrix_sw.py, run_matrix_bench.py), nen chua doi sang
macro mnemonic; test nay giu cho hai ma hoa khong lech nhau: moi macro duoc goi voi tham so co dinh, word do
gcc hop dich ra (objdump) so voi C.assemble(<mnemonic tuong ung>) tu bang MNEMONICS (nguon duy nhat).
"""
import os
import re
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ctgen as C  # noqa: E402
import run_ctests as R  # noqa: E402

SW = os.path.join(R.REPO, "sw", "matrix")

# (cau lenh C trong ham, mnemonic mong doi). t0 / t1 / a0 duoc gan bang register asm trong ham.
CASES = []


def add(stmt, mn):
    CASES.append((stmt, mn))


for md in (0, 3, 4, 7):
    add("MZERO(%d);" % md, "mzero %s" % C.RNAME[md])
for md, a, b in ((4, 0, 1), (5, 3, 2), (7, 2, 3)):                  # macro nhan (md, ms1, ms2); mnemonic: md, ms2, ms1
    for nm, mac in (("mmaccu.w.b", "MMACCU_W_B"), ("mmaccus.w.b", "MMACCUS_W_B"), ("mmaccsu.w.b", "MMACCSU_W_B"),
                    ("mmacc.w.b", "MMACC_W_B")):
        add("%s(%d, %d, %d);" % (mac, md, a, b), "%s %s, %s, %s" % (nm, C.RNAME[md], C.RNAME[b], C.RNAME[a]))
    add("MFMACC_S(%d, %d, %d);" % (md, a, b), "mfmacc.s %s, %s, %s" % (C.RNAME[md], C.RNAME[b], C.RNAME[a]))
for n, nm in (("MSETTILEKI", "msettileki"), ("MSETTILEMI", "msettilemi"), ("MSETTILENI", "msettileni")):
    for v in (0, 1, 4, 31, 32, 100, 1023):
        add("%s(%d);" % (n, v), "%s %d" % (nm, v))
for n in ("MSETTILEK", "MSETTILEM", "MSETTILEN"):
    add("%s(t0v);" % n, "%s t0" % n.lower())
for ld, nm in (("MLAE8", "mlae8"), ("MLBE8", "mlbe8"), ("MLAE32", "mlae32"), ("MLBE32", "mlbe32"), ("MLCE32", "mlce32")):
    for md in ((4, 5) if ld == "MLCE32" else (0, 3)):
        add("%s(%d, t0v, t1v);" % (ld, md), "%s %s, (t0), t1" % (nm, C.RNAME[md]))
add("MSCE32(6, t0v, t1v);", "msce32 acc2, (t0), t1")
for nm, f4 in C.EW_INT_F4:
    add("MEW_W_MM(%d, 4, 5, 6);" % f4, "%s.w.mm acc0, acc1, acc2" % nm)
    add("MEW_W_MV(%d, 7, 6, 5, 2);" % f4, "%s.w.mv.i acc3, acc2, acc1, 2" % nm)
for nm, f4 in C.FP_EW_F4:
    add("MFEW_S_MM(%d, 5, 6, 7);" % f4, "%s.s.mm acc1, acc2, acc3" % nm)
add("MMOV_MM(7, 4);", "mmov.mm acc3, acc0")
add("MMOVW_M_X(5, t1v, t0v);", "mmovw.m.x acc1, t1, t0")
add("MMOVW_X_M(a0v, 6, t0v);", "mmovw.x.m a0, acc2, t0")
add("MDUPW_M_X(6, t1v);", "mdupw.m.x acc2, t1")
for nm, f4 in C.SLIDE_F4:
    for imm in (0, 3, 5):
        add("MSLIDE(%d, 6, 4, %d);" % (f4, imm), "%s acc2, acc0, %d" % (nm, imm))


def main():
    body = "\n    ".join(s for s, _ in CASES)
    src = ('#include <stdint.h>\n#include "matrix_ops.h"\n\n'
           'void f(void)\n{\n'
           '    register uint32_t t0v __asm__("t0") = 0;\n    register uint32_t t1v __asm__("t1") = 0;\n'
           '    register uint32_t a0v __asm__("a0");\n    %s\n}\n' % body)
    d = tempfile.mkdtemp(prefix="mxh_")
    c, o = os.path.join(d, "t.c"), os.path.join(d, "t.o")
    with open(c, "w", newline="\n") as f:
        f.write(src)
    open(o, "a").close()
    tools = R.Tools()
    rc, log = tools.riscv("gcc", R.CFLAGS + ["-I", SW, "-c", c, "-o", o])
    if rc:
        sys.exit("bien dich loi:\n" + log[:3000])
    rc, dis = tools.riscv("objdump", ["-d", o])
    got = [int(m.group(1), 16) for m in re.finditer(r"^\s*[0-9a-f]+:\s+([0-9a-f]{8})\s", dis, re.M)
           if int(m.group(1), 16) & 0x7F == 0x2B]
    exp = [C.assemble(mn) for _, mn in CASES]
    bad = 0
    if len(got) != len(exp):
        sys.exit("FAIL: %d word custom-1 duoc sinh, mong doi %d" % (len(got), len(exp)))
    for (stmt, mn), g, e in zip(CASES, got, exp):
        if g != e:
            bad += 1
            print("FAIL %-32s -> 0x%08x, nhung '%s' = 0x%08x" % (stmt, g, mn, e))
    print("%d macro matrix.h / matrix_ops.h so voi mnemonic: %d lech" % (len(CASES), bad))
    print("PASS" if not bad else "FAIL")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
