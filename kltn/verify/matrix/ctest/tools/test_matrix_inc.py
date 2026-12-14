#!/usr/bin/env python3
"""test_matrix_inc: hop dich TUNG macro cua matrix_insn.inc roi so voi ham ma hoa Python (ctgen.MNEMONICS).

  python Verify/matrix/ctest/tools/test_matrix_inc.py

Kiem tra:
  1. file .inc hien co khop do bang MNEMONICS (gen_matrix_inc.py --check);
  2. moi lenh trong 58 lenh: thanh ghi ma tran lay het 0..7 (ten tr0..acc3, vai lenh viet bang so), GPR quet het
     x0..x31 voi 4 cach viet (ten ABI, xN, (ABI), (xN); fp = x8), imm3 het 0..7, uimm10 nhieu moc (0..1023);
     lenh 2 GPR duyet het 32 x 32; word do riscv64-unknown-elf-gcc hop dich ra phai bang word cua ham Python;
  3. toan hanh sai (ten GPR la, thanh ghi ma tran = 8, imm3 = 8, uimm10 = 1024) phai bi assembler tu choi;
  4. assemble() (Python) doc dung dong mnemonic ma ctgen / build_fpga dung.
Thoat 0 neu khop 100%, 1 neu co lech.
"""
import itertools
import os
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ctgen as C  # noqa: E402
import gen_matrix_inc as G  # noqa: E402
import run_ctests as R  # noqa: E402

INC_DIR = os.path.dirname(G.OUT)


def gpr_spell(n, style):
    abi = C.GPR_ABI[n]
    if n == 8 and style % 5 == 4:
        return "fp"
    return [abi, "x%d" % n, "(%s)" % abi, "(x%d)" % n, abi][style % 5]


def operand_domain(kind):
    if kind == "M":
        return list(range(8))
    if kind == "G":
        return list(range(32))
    if kind == "I3":
        return list(range(8))
    return G.SAMPLES["I10"]


def combos(kinds):
    """-> danh sach tuple gia tri (so) cua cac toan hanh: M / I3 duyet het, GPR duyet het tung vi tri, cap GPR duyet het."""
    dom = [operand_domain(k) for k in kinds]
    gi = [i for i, k in enumerate(kinds) if k == "G"]
    other = [i for i, k in enumerate(kinds) if k != "G"]
    out = []
    # phan khong phai GPR: duyet het; GPR: duong cheo lech nhau + 1 / 2 cap duyet het
    other_prod = list(itertools.product(*[dom[i] for i in other])) if other else [()]
    if len(gi) == 0:
        for o in other_prod:
            out.append(tuple(o))
    else:
        for n, o in enumerate(other_prod):
            for g in range(32):                         # tat ca GPR cung quet (lech nhau theo vi tri)
                gv = [(g + 5 * j) % 32 for j in range(len(gi))]
                row = [0] * len(kinds)
                for i, v in zip(other, o):
                    row[i] = v
                for i, v in zip(gi, gv):
                    row[i] = v
                out.append(tuple(row))
        if len(gi) >= 2:                                # cap GPR: 32 x 32 voi toan hanh con lai co dinh
            for combo in itertools.combinations(gi, 2):
                for a in range(32):
                    for b in range(32):
                        row = [dom[i][(a + b) % len(dom[i])] if kinds[i] != "G" else 0 for i in range(len(kinds))]
                        row[combo[0]], row[combo[1]] = a, b
                        for i in gi:
                            if i not in combo:
                                row[i] = (a * 3 + b) % 32
                        out.append(tuple(row))
    return out


def spell(kinds, vals, k):
    parts = []
    for j, (kd, v) in enumerate(zip(kinds, vals)):
        if kd == "M":
            parts.append(C.RNAME[v] if (k + j) % 7 else str(v))      # phan lon dung ten, 1/7 dung so
        elif kd == "G":
            parts.append(gpr_spell(v, k + j))
        else:
            parts.append(str(v))
    return ", ".join(parts)


def assemble_src(tools, src, expect_ok=True):
    d = tempfile.mkdtemp(prefix="mxinc_")
    s, o, b = (os.path.join(d, n) for n in ("t.s", "t.o", "t.bin"))
    with open(s, "w", newline="\n") as f:
        f.write(src)
    open(o, "a").close()
    rc, log = tools.riscv("gcc", ["-march=rv32if", "-mabi=ilp32", "-I", INC_DIR, "-c", s, "-o", o])
    if not expect_ok:
        return rc, log, None
    if rc:
        raise SystemExit("hop dich loi:\n" + log[:3000])
    open(b, "a").close()
    rc, log = tools.riscv("objcopy", ["-O", "binary", "-j", ".text", o, b])
    if rc:
        raise SystemExit("objcopy loi:\n" + log)
    data = open(b, "rb").read()
    return rc, log, struct.unpack("<%dI" % (len(data) // 4), data)


def main():
    G_text = G.render()
    cur = open(G.OUT, encoding="utf-8", newline="").read().replace("\r\n", "\n") if os.path.exists(G.OUT) else None
    if cur != G_text:
        sys.exit("FAIL: %s khong khop bang MNEMONICS (chay gen_matrix_inc.py)" % G.OUT)
    print("1. matrix_insn.inc khop bang MNEMONICS (%d lenh)" % len(C.MNEMONICS))
    tools = R.Tools()
    total = bad = 0
    # ---- 2. hop dich tung macro ----
    for name, (kinds, fn) in C.MNEMONICS.items():
        rows = combos(kinds)
        lines = ['\t.include "matrix_insn.inc"', "\t.text"]
        exp = []
        for k, vals in enumerate(rows):
            lines.append("\t%s %s" % (name, spell(kinds, vals, k)))
            exp.append(fn(*vals))
        # an toan: dong dau / cuoi de chac chan khong lech dong
        _, _, words = assemble_src(tools, "\n".join(lines) + "\n")
        if len(words) != len(exp):
            print("FAIL %-14s so word %d != %d" % (name, len(words), len(exp)))
            bad += 1
            continue
        diff = [(i, w, e) for i, (w, e) in enumerate(zip(words, exp)) if w != e]
        total += len(exp)
        if diff:
            bad += 1
            i, w, e = diff[0]
            print("FAIL %-14s %d / %d lech, vd dong '%s %s': macro 0x%08x, Python 0x%08x"
                  % (name, len(diff), len(exp), name, spell(kinds, rows[i], i), w, e))
        else:
            print("ok   %-14s %6d to hop khop" % (name, len(exp)))
        # assemble() Python phai doc ra cung word
        for k in range(0, len(rows), max(1, len(rows) // 50)):
            t = "%s %s" % (name, spell(kinds, rows[k], k))
            if C.assemble(t) != exp[k]:
                print("FAIL assemble(%r) = 0x%08x != 0x%08x" % (t, C.assemble(t), exp[k]))
                bad += 1
    # ---- 3. toan hanh sai phai bi tu choi ----
    neg = ["mzero acc4", "mzero 8", "mzero -1", "madd.w.mm acc0, acc1, 9", "madd.w.mv.i acc0, acc1, acc2, 8",
           "msettilemi 1024", "msettilem t9", "mlae32 tr0, (q0), t1", "mlae32 tr0, (x32), t1",
           "mmovw.x.m a8, acc0, t0", "mrslidedown acc0, acc1, 8"]
    for t in neg:
        rc, log, _ = assemble_src(tools, '\t.include "matrix_insn.inc"\n\t.text\n\t%s\n' % t, expect_ok=False)
        if rc == 0:
            print("FAIL toan hanh sai '%s' ma assembler van chap nhan" % t)
            bad += 1
    print("3. %d dong toan hanh sai deu bi tu choi" % len(neg) if not bad else "3. (xem loi o tren)")
    print("TONG: %d to hop hop dich, %d lenh lech" % (total, bad))
    print("PASS" if not bad else "FAIL")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
