#!/usr/bin/env python3
"""pkg_readable: file DOC DUOC cho goi board (build_fpga.py goi).

  annotate_dis(dis)        prog.dis cua objdump: them ten lenh ma tran vao cac dong `.word 0x....002b` (custom-1)
  export_asm(...)          chuong trinh do generator Python sinh thang ma may (soc_infra / xif / system / random):
                           ghi <test>.s (asm assemble duoc, co nhan cho nhay) + <test>.lst (dia chi, ma may hex, asm)
                           KIEM CHUNG: hop dich <test>.s bang riscv64-unknown-elf-gcc (WSL) va so TUNG word voi ma may
                           cua generator; dong nao khong ra dung word thi doi thanh `.word 0x...  # <asm>` va bao cao.
  dmem_lst(words)          du lieu DMEM ban dau (word khac 0): "0xDIA_CHI: word"
"""
import itertools
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(HERE)), "matrix", "ctest", "tools"))
import ctgen as MX  # noqa: E402

M_NAMES = MX.RNAME
RM_NAMES = {0: "rne", 1: "rtz", 2: "rdn", 3: "rup", 4: "rmm", 7: "dyn"}
MARCH = ["-march=rv32if", "-mabi=ilp32"]

# mnemonic RV32I / RV32F ma gas hieu (duoc phep lam ung vien; ket qua van duoc kiem lai tung word)
STD = set("""add addi and andi auipc beq bge bgeu blt bltu bne fadd.s fclass.s fcvt.s.w fcvt.s.wu fcvt.w.s fcvt.wu.s fdiv.s
feq.s fle.s flt.s flw fmadd.s fmax.s fmin.s fmsub.s fmul.s fmv.w.x fmv.x.w fnmadd.s fnmsub.s fsgnj.s fsgnjn.s fsgnjx.s
fsqrt.s fsub.s fsw jal jalr lb lbu lh lhu lui lw nop or ori sb sh sll slli slt slti sltiu sltu sra srai srl srli sub sw
xor xori csrrw csrrs csrrc csrrwi csrrsi csrrci frcsr fscsr frrm fsrm frflags fsflags fence ecall ebreak""".split())

_REV = None


def _reverse_table():
    """word -> 'mnemonic toan hanh' cho moi lenh ma tran (do tu bang MX.MNEMONICS, nguon ma hoa duy nhat)."""
    global _REV
    if _REV is not None:
        return _REV
    dom = {"M": range(8), "G": range(32), "I3": range(8), "I10": range(1024)}
    rev = {}
    for name, (kinds, fn) in MX.MNEMONICS.items():
        for ops in itertools.product(*[dom[k] for k in kinds]):
            try:
                w = fn(*ops) & 0xFFFFFFFF
            except Exception:
                continue
            if w in rev:
                continue
            txt = []
            for k, v in zip(kinds, ops):
                txt.append(M_NAMES[v] if k == "M" else "x%d" % v if k == "G" else str(v))
            if name in ("mlae8", "mlae32", "mlbe8", "mlbe32", "mlce32", "msae8", "msae32", "msbe8", "msbe32", "msce32"):
                txt[1] = "(%s)" % txt[1]
            rev[w] = (name + " " + ", ".join(txt)).strip()
    _REV = rev
    return rev


def decode_matrix(word):
    """word (opcode 0x2B) -> 'madd.w.mm acc0, acc1, acc2' hoac None neu khong phai lenh trong bang."""
    return _reverse_table().get(word & 0xFFFFFFFF)


DIS_RE = re.compile(r"^(\s*[0-9a-f]+:\s+)([0-9a-f]{8})(\s+)(.*)$")


def annotate_dis(dis):
    """Them '# <mnemonic>' vao dong .word 0x....002b (lenh ma tran) cua objdump -d. Dong khac giu nguyen."""
    out = []
    for line in dis.splitlines():
        m = DIS_RE.match(line)
        if m and (int(m.group(2), 16) & 0x7F) == 0x2B and ".word" in m.group(4):
            t = decode_matrix(int(m.group(2), 16))
            if t:
                line = "%s%s%s%s\t# %s" % (m.group(1), m.group(2), m.group(3), m.group(4), t)
        out.append(line)
    return "\n".join(out) + "\n"


# ---------------------------------------------------------------------------------------------
def _s12(v):
    return v - (1 << 12) if v & 0x800 else v


def branch_target(pc, w):
    """beq / bne / ... (0x63) va jal (0x6f) -> dia chi dich; None neu khong phai."""
    op = w & 0x7F
    if op == 0x63:
        imm = (((w >> 31) & 1) << 12) | (((w >> 7) & 1) << 11) | (((w >> 25) & 0x3F) << 5) | (((w >> 8) & 0xF) << 1)
        if imm & 0x1000:
            imm -= 0x2000
        return pc + imm
    if op == 0x6F:
        imm = (((w >> 31) & 1) << 20) | (((w >> 12) & 0xFF) << 12) | (((w >> 20) & 1) << 11) | (((w >> 21) & 0x3FF) << 1)
        if imm & 0x100000:
            imm -= 0x200000
        return pc + imm
    return None


def _objdump_texts(tools, words, d):
    """Khong co chuoi asm tu generator: lay tu objdump cua chinh word."""
    binf = os.path.join(d, "_raw.bin")
    with open(binf, "wb") as f:
        for w in words:
            f.write(int(w & 0xFFFFFFFF).to_bytes(4, "little"))
    _, out = tools.riscv("objdump", ["-D", "-b", "binary", "-m", "riscv:rv32", "-M", "numeric,no-aliases", binf])
    txt = [None] * len(words)
    for line in out.splitlines():
        m = re.match(r"^\s*([0-9a-f]+):\s+[0-9a-f]{8}\s+(.*)$", line)
        if m and int(m.group(1), 16) // 4 < len(words):
            t = re.sub(r"\s+", " ", m.group(2).split("#", 1)[0]).strip()
            txt[int(m.group(1), 16) // 4] = t.replace("\t", " ")
    os.remove(binf)
    return txt


def _candidate(i, w, text, labels):
    """Dong asm ung vien cho word w voi chuoi asm cua generator (None -> dung .word)."""
    if not text:
        return None
    ins = text.split("#", 1)[0].strip()
    ins = re.sub(r"\s*<[^>]*>\s*$", "", ins)                 # '<L_loop: 0x40>': chu thich nhan cua generator
    ins = re.sub(r"\s+", " ", ins)
    m = re.match(r"^(\S+\.mv\.i) (\w+), (\w+), (\w+)\[(\d)\]$", ins)    # madd.w.mv.i md, ms2, ms1[i] -> md, ms2, ms1, i
    if m:
        ins = "%s %s, %s, %s, %s" % m.groups()
    if "%hi(" in ins and ins.startswith("lui"):                # nhan L_r chua giai: lay gia tri tu chinh word
        ins = "%s, 0x%x" % (ins.split(",")[0], w >> 12)
    elif "%lo(" in ins:
        ins = re.sub(r"%lo\([^)]*\)", str(_s12(w >> 20)), ins)
    if not ins:
        return None
    name = ins.split(" ")[0]
    if name not in STD and name not in MX.MNEMONICS:
        return None
    t = branch_target(4 * i, w)
    if t is not None:
        if t not in labels:
            return None
        if name == "jal":                                    # jal rd, +N / jal rd, L
            head = ins.rsplit(",", 1)[0]
            return "%s, %s" % (head, labels[t])
        head = ins.rsplit(",", 1)[0]                         # beq rs1, rs2, +N / L
        return "%s, %s" % (head, labels[t])
    m = re.search(r",\s*rm=(\d)", ins)
    if m:
        rm = int(m.group(1))
        if rm not in RM_NAMES:
            return None
        ins = ins.replace(m.group(0), ", %s" % RM_NAMES[rm])
    return ins


def _build_source(words, texts, force_word, labels, title, inc_name):
    L = ["# %s" % title,
         "# FILE SINH TU DONG boi verify/fpga/tools/build_fpga.py (pkg_readable.py): chuong trinh do generator Python sinh",
         "# thang ma may (khong co nguon C). Moi dong = 1 word; chu thich: dia chi, ma may, mo ta cua generator.",
         "# Hop dich: riscv64-unknown-elf-gcc -march=rv32if -mabi=ilp32 -c <file>.s -I kltn/sw/matrix/asm",
         "# (matrix_insn.inc dinh nghia mnemonic lenh ma tran). Dong `.word` = khong co dang asm hop dich ra dung word.",
         '\t.include "%s"' % inc_name, "\t.option norvc", "\t.option norelax", "\t.text", "\t.globl _start", "_start:"]
    lst = []
    for i, w in enumerate(words):
        pc = 4 * i
        if pc in labels:
            L.append("%s:" % labels[pc])
        text = texts[i] if texts else None
        cmt = ""
        if text and "#" in text:
            cmt = text.split("#", 1)[1].strip()
        cand = None if i in force_word else _candidate(i, w, text, labels)
        if cand is None:
            body = ".word 0x%08x" % w
            shown = (text or "").strip()
            cmt_full = "0x%04x: %s" % (pc, shown) if shown else "0x%04x" % pc
        else:
            body = cand
            cmt_full = "0x%04x: %08x" % (pc, w) + ("  %s" % cmt if cmt else "")
        L.append("\t%-44s # %s" % (body, cmt_full))
        lst.append("0x%04x: %08x  %s" % (pc, w, (text or "").strip() if cand is None else cand + ("   # " + cmt if cmt else "")))
    return "\n".join(L) + "\n", "\n".join(lst) + "\n"


def _assemble(tools, src_text, d, inc_dir):
    s = os.path.join(d, "_chk.s")
    o = os.path.join(d, "_chk.o")
    b = os.path.join(d, "_chk.bin")
    with open(s, "w", encoding="utf-8", newline="\n") as f:
        f.write(src_text)
    for p in (o, b):
        open(p, "a").close()
    rc, log = tools.riscv("gcc", MARCH + ["-c", "-I", inc_dir, s, "-o", o])
    if rc:
        return None, log
    rc, log2 = tools.riscv("objcopy", ["-O", "binary", "-j", ".text", o, b])
    if rc:
        return None, log2
    data = open(b, "rb").read()
    for p in (s, o, b):
        os.remove(p) if os.path.exists(p) else None
    return [int.from_bytes(data[k:k + 4], "little") for k in range(0, len(data), 4)], ""


def export_asm(tools, words, texts, title, workdir, inc_dir, inc_name="matrix_insn.inc"):
    """-> (s_text, lst_text, stats). words: [word], texts: [chuoi asm cua generator] hoac None (lay tu objdump).
    stats = {"lines", "asm" (dong hop dich dung), "word" (doi thanh .word), "bad" (sau cung van lech: phai = 0)}."""
    os.makedirs(workdir, exist_ok=True)
    words = [int(w) & 0xFFFFFFFF for w in words]
    if texts is None:
        texts = _objdump_texts(tools, words, workdir)
    labels = {}
    for i, w in enumerate(words):
        t = branch_target(4 * i, w)
        if t is not None and 0 <= t < 4 * len(words) and t % 4 == 0 and t not in labels:
            labels[t] = "L_%04x" % t
    force = set()
    for _ in range(6):
        src, lst = _build_source(words, texts, force, labels, title, inc_name)
        got, log = _assemble(tools, src, workdir, inc_dir)
        if got is None:                                       # loi hop dich: doi dong bao loi thanh .word
            lines = {int(m.group(1)) for m in re.finditer(r"_chk\.s:(\d+): \s*(?:Error|Info:\s*macro invoked)", log)}
            if not lines:
                raise RuntimeError("hop dich %s that bai:\n%s" % (title, log[:600]))
            idx = _lines_to_words(src, lines)
            if not idx - force:
                raise RuntimeError("khong sua duoc loi hop dich %s:\n%s" % (title, log[:600]))
            force |= idx
            continue
        bad = {i for i in range(len(words)) if i >= len(got) or got[i] != words[i]}
        if len(got) != len(words):
            bad = set(range(len(words))) - set(i for i in range(min(len(got), len(words))) if got[i] == words[i])
        if not bad - force:
            n_word = sum(1 for i in range(len(words)) if _candidate(i, words[i], texts[i], labels) is None or i in force)
            return src, lst, {"lines": len(words), "asm": len(words) - n_word, "word": n_word}
        force |= bad
    raise RuntimeError("%s: khong hoi tu sau 6 vong" % title)


def _lines_to_words(src, lines):
    """so dong trong file .s (1-based) -> chi so word (dong lenh, bo qua nhan / chu thich dau file)."""
    idx, wi = set(), 0
    for n, line in enumerate(src.splitlines(), 1):
        s = line.strip()
        if not s or s.startswith("#") or s.startswith(".") and not s.startswith(".word") or s.endswith(":"):
            continue
        if n in lines:
            idx.add(wi)
        wi += 1
    return idx


def dmem_lst(words):
    """DMEM ban dau: moi word khac 0 mot dong '0xDIA_CHI: word'."""
    return "\n".join("0x%04x: %08x" % (4 * i, w & 0xFFFFFFFF) for i, w in enumerate(words) if w & 0xFFFFFFFF) + "\n"
