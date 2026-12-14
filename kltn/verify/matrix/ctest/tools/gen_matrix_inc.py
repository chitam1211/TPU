#!/usr/bin/env python3
"""gen_matrix_inc: sinh kltn/sw/matrix/asm/matrix_insn.inc - macro GNU as cho 58 lenh ma tran.

  python Verify/matrix/ctest/tools/gen_matrix_inc.py            # ghi sw/matrix/asm/matrix_insn.inc
  python Verify/matrix/ctest/tools/gen_matrix_inc.py --check    # chi kiem file hien co con khop bang mnemonic

Tang mnemonic (muc 4): asm / inline asm viet lenh ma tran bang ten lenh, vd
    madd.w.mm acc0, acc1, acc2        mlae32 tr0, (t0), t1        msettilemi 4        mmovw.x.m a0, acc1, t0
thay cho `.word 0x07db1a2b` hoac `.insn r CUSTOM_1, ...`. Ma hoa lenh chi co MOT nguon: cac ham enc_* va bang
MNEMONICS trong ctgen.py; file .inc khong tu y chua bit nao: moi macro duoc DO tu bang do (nem tung toan hanh
vao ham ma hoa, doc ra vi tri bit va kiem tra tuyen tinh), va tools/test_matrix_inc.py hop dich tung macro roi
so voi ham ma hoa Python.

Dung trong file .S / .s:   .include "matrix_insn.inc"      (gcc -I <thu muc chua file>)
Dung trong C (inline asm): __asm__(".include \\"matrix_insn.inc\\""); o dau file (ctgen sinh san).
File .inc khong dung chu thich `#` (co the di qua cpp cua file .S); thanh ghi ma tran tr0..tr3 = 0..3, acc0..acc3 = 4..7.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ctgen as C  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))                 # .../verify/matrix/ctest
_IN_REPO = os.path.dirname(os.path.dirname(os.path.dirname(ROOT)))                 # .../kltn neu o kltn/verify
REPO = _IN_REPO if os.path.isdir(os.path.join(_IN_REPO, "sw", "matrix")) else r"C:\D\EA+\github\kltn"
OUT = os.path.join(REPO, "sw", "matrix", "asm", "matrix_insn.inc")

SAMPLES = {"M": range(8), "G": range(32), "I3": range(8), "I10": [0, 1, 2, 3, 5, 7, 8, 15, 16, 31, 32, 63, 64, 127,
                                                                 128, 255, 256, 511, 512, 1000, 1023]}


def layout(name):
    """-> (base, [(shift, bits)]): word = base | sum(toan_hanh_i << shift_i). Do tu ham ma hoa va kiem tra tuyen tinh."""
    kinds, fn = C.MNEMONICS[name]
    n = len(kinds)
    base = fn(*([0] * n))
    fields = []
    for i, k in enumerate(kinds):
        bits = C.OPERAND_BITS[k]
        top = (1 << bits) - 1
        args = [0] * n
        args[i] = top
        diff = fn(*args) ^ base
        shift = (diff & -diff).bit_length() - 1
        if diff != top << shift:
            raise SystemExit("%s: toan hanh %d (%s) khong phai truong bit lien tuc (diff=%#x)" % (name, i, k, diff))
        for v in SAMPLES[k]:
            args[i] = v
            if fn(*args) != base | (v << shift):
                raise SystemExit("%s: toan hanh %d = %d khong tuyen tinh" % (name, i, v))
        fields.append((shift, bits))
    # cac truong khong chong lan nhau va khong chong len base
    used = 0
    for shift, bits in fields:
        m = ((1 << bits) - 1) << shift
        if used & m or base & m:
            raise SystemExit("%s: truong chong lan" % name)
        used |= m
    return base, fields


HEAD = r"""/* matrix_insn.inc - macro GNU as cho cac lenh ma tran (opcode custom-1 = 0x2B, RV32IF + CV-X-IF + core ma tran).
 * FILE SINH TU DONG boi verify/matrix/ctest/tools/gen_matrix_inc.py tu bang MNEMONICS trong ctgen.py - sua o do.
 *
 * Dung:  .include "matrix_insn.inc"   (gcc -I <thu muc chua file>), roi viet lenh bang ten:
 *          mzero acc0
 *          msettilem t3                      msettilemi 4
 *          mlae8 tr0, (t4), a6               msce32 acc0, (t4), t3
 *          mmacc.w.b acc0, tr1, tr0          madd.w.mm acc0, acc1, acc2
 * Moi macro sinh dung 1 `.word` (khong doi tu vung / thanh ghi); thu tu toan hanh nhu de xuat ma tran: md truoc.
 * Toan hanh: "M" thanh ghi ma tran tr0..tr3 / acc0..acc3 (hoac so 0..7), "G" GPR (ten ABI hoac xN, co the viet
 * (t0)), "I3" / "I10" so nguyen khong dau 3 / 10 bit. Sai ten GPR hoac ngoai khoang -> loi khi hop dich.
 * Khong dung chu thich kieu `#` de file di qua duoc cpp cua file .S.
 */
	.ifndef MATRIX_INSN_INC
	.set MATRIX_INSN_INC, 1

	.set tr0, 0
	.set tr1, 1
	.set tr2, 2
	.set tr3, 3
	.set acc0, 4
	.set acc1, 5
	.set acc2, 6
	.set acc3, 7

/* _mxg reg, dst: dst = so thanh ghi (0..31) cua ten GPR reg (zero, ra, ..., t6, fp, x0..x31, co the trong ngoac) */
	.macro _mxg reg, dst
	.set \dst, -1
	.set _mxn, 0
	.irp r, zero,ra,sp,gp,tp,t0,t1,t2,s0,s1,a0,a1,a2,a3,a4,a5,a6,a7,s2,s3,s4,s5,s6,s7,s8,s9,s10,s11,t3,t4,t5,t6
	.ifc \reg,\r
	.set \dst, _mxn
	.endif
	.ifc \reg,(\r)
	.set \dst, _mxn
	.endif
	.set _mxn, _mxn+1
	.endr
	.irp n,0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
	.ifc \reg,x\n
	.set \dst, \n
	.endif
	.ifc \reg,(x\n)
	.set \dst, \n
	.endif
	.endr
	.ifc \reg,fp
	.set \dst, 8
	.endif
	.ifc \reg,(fp)
	.set \dst, 8
	.endif
	.if \dst < 0
	.error "matrix_insn.inc: ten thanh ghi GPR khong hop le"
	.endif
	.endm
"""


def macro(name):
    kinds, _ = C.MNEMONICS[name]
    base, fields = layout(name)
    params = ["p%d" % i for i in range(len(kinds))]
    L = ["\t.macro %s %s" % (name, ", ".join(params)) if params else "\t.macro %s" % name]
    terms = []
    for i, (k, (shift, bits)) in enumerate(zip(kinds, fields)):
        if k == "G":
            L.append("\t_mxg \\p%d, _mxv%d" % (i, i))
            val = "_mxv%d" % i
        else:
            mx = (1 << bits) - 1
            L.append("\t.if ((\\p%d) < 0) | ((\\p%d) > %d)" % (i, i, mx))
            L.append('\t.error "%s: toan hanh %d ngoai khoang 0..%d"' % (name, i + 1, mx))
            L.append("\t.endif")
            val = "(\\p%d)" % i
        terms.append("(%s << %d)" % (val, shift) if shift else val)
    L.append("\t.word 0x%08x%s" % (base, "".join(" | " + t for t in terms)))
    L.append("\t.endm")
    return L


def syntax(name):
    kinds, _ = C.MNEMONICS[name]
    nm = {"M": "m", "G": "r", "I3": "imm3", "I10": "uimm10"}
    return "%s %s" % (name, ", ".join(nm[k] for k in kinds)) if kinds else name


def render():
    L = [HEAD.rstrip("\n"), ""]
    L.append("/* Danh sach %d lenh (m = thanh ghi ma tran, r = GPR):" % len(C.MNEMONICS))
    for name in C.MNEMONICS:
        L.append(" *   %s" % syntax(name))
    L.append(" */")
    for name in C.MNEMONICS:
        L += macro(name)
    L += ["", "\t.endif", ""]
    return "\n".join(L)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="chi kiem file hien co khop bang mnemonic")
    a = ap.parse_args()
    text = render()
    if a.check:
        cur = open(OUT, encoding="utf-8", newline="").read().replace("\r\n", "\n") if os.path.exists(OUT) else None
        if cur != text:
            sys.exit("%s khong khop bang MNEMONICS: chay gen_matrix_inc.py" % OUT)
        print("OK: %s khop (%d lenh)" % (OUT, len(C.MNEMONICS)))
        return
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("Da ghi %s (%d lenh)" % (OUT, len(C.MNEMONICS)))


if __name__ == "__main__":
    main()
