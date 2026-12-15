#!/usr/bin/env python3
"""gen_board: scenario soc_infra - phan quanh SoC tren board (khong phai lenh / chuong trinh cua CPU, core ma tran).

Kiem tra duong ma cac scenario khac (matrix_insn, system, gemm_speedup, random) di qua nhung khong kiem rieng: PS --M_AXI_HPM0_FPD--> SmartConnect
--> khoi thanh ghi rv32if_xif_soc / AXI BRAM Controller --> Block Memory Generator (2 cong), chan irq
--> pl_ps_irq0, watchdog, chay lai, clock pl_clk0.

  b01_regs          khoi thanh ghi AXI4-Lite: ID, CONFIG, gia tri khi reset, thanh ghi RW (doc lai, bit
                    khong dung), thanh ghi RO bo qua lenh ghi, offset ngoai 16 thanh ghi doc 0; RUN, IRQ_STATUS
                    (W1C tung bit), bit STATUS giu sau RUN = 0, chay lai khong nap lai -> cung CYCLES
  b02_mem           IMEM 16 KB + DMEM 64 KB qua AXI BRAM Controller: 5 mau toan bo bo nho (dia chi, dao,
                    ban co, LCG), IMEM / DMEM khong ghi de nhau, PS ghi byte / halfword (WSTRB)
  b03_dualport      BRAM 2 cong: PS ghi du lieu (cong A, ca byte / halfword) -> core doc (cong B) bang
                    lw / lb / lbu / lh / lhu; core ghi sb / sh / sw (ca cuoi DMEM 0xFFFx) -> PS doc;
                    PS doc DMEM trong luc core dang ghi
  b04_watchdog_irq  watchdog MAX_CYCLES, IRQ_STATUS timeout, IRQ_EN che / mo chan irq, W1C, MAX_CYCLES = 0
  b05_clock         (chi board) do tan so pl_clk0: CYCLES / thoi gian thuc

Gia tri mong doi viet theo mo ta thanh ghi o dau rtl/core_matrix_xif/rv32if_xif_soc.v (khong lay tu mo
phong); chuong trinh cua b03 co golden = ISS cua gen_system.py.
Chan irq: mo phong doc truc tiep (tb_fpga_soc: cong irq; tb_fpga_bd: pl_ps_irq0 cua PS VIP); board doc
co pending cua GIC (SPI 121) neu Linux cho phep, neu khong -> case IRQ_PIN SKIP.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "board"))
sys.path.insert(0, HERE)
import fpga_check as C   # noqa: E402
import gen_system as S   # noqa: E402

M32 = C.M32
R = C.REG_OFF
ID_VALUE = 0x4B4C544E
CONFIG_VALUE = (1 << 24) | (16 << 16) | (14 << 8) | 2        # CV-X-IF, DMEM_AW 16, IMEM_AW 14, version 2
SRC = "Verify/fpga/tools/gen_board.py (mo ta thanh ghi: kltn/rtl/core_matrix_xif/rv32if_xif_soc.v)"


def e_load(f3, rd, a, imm): return S.i_t(imm, a, f3, rd, 0x03)
def e_store(f3, src, a, imm): return S.s_t(imm, src, a, f3, 0x23)
def e_xor(rd, a, b): return S.r_t(0, b, a, 4, rd, 0x33)
def e_bne(a, b, off): return S.b_t(off, b, a, 1)


def hk(tag, v, care=M32, label=None):
    return ["host", tag, v, care, label or tag]


def hcmp(a, op, b, label):
    return ["hostcmp", [a, op, b], 0, M32, label]


def hrange(tag, lo, hi, label):
    return ["hostrange", [tag, lo, hi], 0, M32, label]


def case(cid, desc, checks, optional=False):
    c = {"id": cid, "kind": "board", "desc": desc, "checks": checks}
    if optional:
        c["optional"] = True
    return c


def base_exp(name, title, desc, files, steps, cases, end_check=False, read_dmem=(), max_cycles=1_000_000):
    return {"name": name, "scenario": "soc_infra", "title": title, "source": SRC, "desc": desc, "files": files,
            "max_cycles": max_cycles, "steps": steps, "read": {"dmem": [list(x) for x in read_dmem], "mreg": False},
            "end": {"check": end_check, "exit_code": 1}, "progress": None, "cases": cases}


def tiny():
    """Chuong trinh ngan, ket thuc dung (EXIT_CODE = 1): cho b01 / b02."""
    p = S.Prog("tiny", "", "", "")
    p.put(S.e_addi(5, 0, 0x55), "addi x5, x0, 0x55")
    _, imem, dmem = S.make(p)
    return imem, dmem


def loop_forever():
    """Vong lap khong ket thuc (khong phai jal x0, 0): cho watchdog / do clock."""
    return [S.e_addi(5, 5, 1), S.j_t(-4, 0)]


# =============================================================================
def b01_regs():
    st = [
        ["r", R["ID"], "id"], ["r", R["CONFIG"], "config"],
        ["r", R["CTRL"], "ctrl_reset"], ["r", R["STATUS"], "st_reset"],
        ["r", R["CYCLES"], "cyc_before_w"], ["w", R["CYCLES"], 0x12345678], ["r", R["CYCLES"], "cyc_after_w"],
        ["w", R["ID"], 0], ["r", R["ID"], "id_after_w"],
        ["w", R["CONFIG"], 0], ["r", R["CONFIG"], "config_after_w"],
        ["w", R["MTILEM"], 5], ["r", R["MTILEM"], "mtilem_after_w"],
        ["w", R["MAXC"], 0xA5A55A5A], ["r", R["MAXC"], "maxc_rb"],
        ["w", R["MAXC"], 0], ["r", R["MAXC"], "maxc_rb0"],
        ["w", R["IRQ_EN"], M32], ["r", R["IRQ_EN"], "irqen_rb"],
        ["w", R["IRQ_EN"], 0], ["r", R["IRQ_EN"], "irqen_rb0"],
        ["w", R["MSEL"], M32], ["r", R["MSEL"], "msel_rb"],
        ["w", R["MSEL"], 0], ["r", R["MSEL"], "msel_rb0"],
        ["w", R["CTRL"], 0xFFFFFFFE], ["r", R["CTRL"], "ctrl_even"], ["r", R["STATUS"], "st_even"],
        ["w", 0x040, 0x12345678], ["r", 0x040, "unmapped_040"], ["r", 0x044, "unmapped_044"],
        ["r", 0x7FC, "unmapped_7fc"], ["r", 0xFFC, "unmapped_ffc"], ["r", R["ID"], "id_after_unmapped_w"],
        # chay bang hoi vong (IRQ_EN = 0) nhu soc_host.py
        ["w", R["IRQ_EN"], 0], ["w", R["MAXC"], 100000], ["w", R["CTRL"], 1], ["r", R["CTRL"], "ctrl_run"],
        ["poll_irqst", "irqst_done"], ["irq", "pin_done_masked"],
        ["r", R["STATUS"], "st_done"], ["r", R["EXIT"], "exit_done"], ["r", R["CYCLES"], "cyc_done"],
        ["w", R["IRQ_EN"], 1], ["irq", "pin_done_en"],
        ["w", R["IRQST"], 2], ["r", R["IRQST"], "irqst_w1c_other"], ["irq", "pin_w1c_other"],
        ["w", R["IRQST"], 1], ["r", R["IRQST"], "irqst_w1c"], ["irq", "pin_w1c"],
        ["w", R["CTRL"], 0], ["r", R["STATUS"], "st_stop"], ["r", R["EXIT"], "exit_stop"], ["r", R["CYCLES"], "cyc_stop"],
        ["w", R["IRQ_EN"], 0], ["w", R["CTRL"], 1], ["poll_irqst", "irqst_done2"],
        ["r", R["CYCLES"], "cyc_done2"], ["r", R["STATUS"], "st_done2"], ["r", R["EXIT"], "exit_done2"],
    ]
    cases = [
        case("REG", "ID, CONFIG, gia tri khi core trong reset, doc lai thanh ghi RW, RO bo qua ghi, offset >= 0x40 doc 0", [
            hk("id", ID_VALUE, label="ID = 'KLTN'"),
            hk("config", CONFIG_VALUE, label="CONFIG: v2, IMEM_AW 14, DMEM_AW 16, CV-X-IF"),
            hk("ctrl_reset", 0, label="CTRL = 0 sau khi nap (RUN = 0)"),
            hk("st_reset", 0, 0x07, "STATUS running / halted / matrix_busy = 0 khi reset"),
            hcmp("cyc_before_w", "==", "cyc_after_w", "CYCLES (RO) khong doi khi PS ghi"),
            hk("id_after_w", ID_VALUE, label="ID (RO) khong doi khi PS ghi"),
            hk("config_after_w", CONFIG_VALUE, label="CONFIG (RO) khong doi khi PS ghi"),
            hk("mtilem_after_w", 0, label="MTILEM (RO) = 0 trong reset, ghi bi bo qua"),
            hk("maxc_rb", 0xA5A55A5A, label="MAX_CYCLES doc lai 0xA5A55A5A"),
            hk("maxc_rb0", 0, label="MAX_CYCLES doc lai 0"),
            hk("irqen_rb", 3, label="IRQ_EN ghi 0xFFFFFFFF -> chi bit [1:0]"),
            hk("irqen_rb0", 0, label="IRQ_EN doc lai 0"),
            hk("msel_rb", 0x00070707, label="MREG_SEL ghi 0xFFFFFFFF -> [18:16] [10:8] [2:0]"),
            hk("msel_rb0", 0, label="MREG_SEL doc lai 0"),
            hk("ctrl_even", 0, label="CTRL ghi 0xFFFFFFFE -> RUN = bit 0 = 0"),
            hk("st_even", 0, 0x01, "STATUS running = 0 (core van trong reset)"),
            hk("unmapped_040", 0, label="offset 0x040 (ngoai 16 thanh ghi) doc 0"),
            hk("unmapped_044", 0, label="offset 0x044 doc 0"),
            hk("unmapped_7fc", 0, label="offset 0x7FC doc 0"),
            hk("unmapped_ffc", 0, label="offset 0xFFC (cuoi cua so 4 KB) doc 0"),
            hk("id_after_unmapped_w", ID_VALUE, label="ghi offset 0x040 khong anh huong thanh ghi khac"),
        ]),
        case("RUN", "RUN 0 -> 1, IRQ_STATUS done (W1C tung bit), STATUS giu exit sau RUN = 0, chay lai khong nap lai", [
            hk("ctrl_run", 1, label="CTRL doc lai RUN = 1"),
            hk("irqst_done", 1, label="IRQ_STATUS = done (khong phu thuoc IRQ_EN)"),
            hk("st_done", 0x23, 0x33, "STATUS running, halted, exit; khong timeout"),
            hk("exit_done", 1, label="EXIT_CODE = 1"),
            hrange("cyc_done", 1, 100000, "CYCLES > 0 va < MAX_CYCLES"),
            hk("irqst_w1c_other", 1, label="ghi 1 vao bit timeout khong xoa bit done"),
            hk("irqst_w1c", 0, label="ghi 1 vao bit done -> IRQ_STATUS = 0"),
            hk("st_stop", 0x20, 0x23, "RUN = 0: running = halted = 0, exit (sticky) = 1"),
            hk("exit_stop", 1, label="EXIT_CODE giu sau RUN = 0"),
            hcmp("cyc_stop", "==", "cyc_done", "CYCLES dung lai, giu sau RUN = 0"),
            hk("irqst_done2", 1, label="chay lai (RUN 0 -> 1, khong nap lai): done"),
            hcmp("cyc_done2", "==", "cyc_done", "chay lai: cung so chu ky"),
            hk("st_done2", 0x23, 0x33, "chay lai: STATUS running, halted, exit"),
            hk("exit_done2", 1, label="chay lai: EXIT_CODE = 1"),
        ]),
        case("IRQ_PIN", "chan irq -> pl_ps_irq0: muc cao khi IRQ_STATUS & IRQ_EN != 0", [
            hk("pin_done_masked", 0, label="done, IRQ_EN = 0 -> irq = 0"),
            hk("pin_done_en", 1, label="IRQ_EN = 1 -> irq = 1"),
            hk("pin_w1c_other", 1, label="xoa bit timeout -> irq van 1"),
            hk("pin_w1c", 0, label="xoa bit done -> irq = 0"),
        ], optional=True),
    ]
    imem, dmem = tiny()
    exp = base_exp("b01_regs", "Khoi thanh ghi AXI4-Lite qua SmartConnect, RUN / IRQ_STATUS / chan irq",
                   "PS doc / ghi 16 thanh ghi va offset ngoai pham vi khi core trong reset, roi chay 1 chuong trinh "
                   "ngan bang hoi vong IRQ_STATUS, xoa tung bit (W1C), dung, chay lai khong nap lai",
                   {"image": "image.hex"}, st, cases)
    return exp, {"image": imem}


def b02_mem():
    st, chk, rd = [], [], []
    plan = [("i", "addr", 0, "d", "inv", 0), ("i", "lcg", 0x13579BDF, "d", "lcg", 0x2468ACE0),
            ("i", "chk", 0, "d", "chkn", 0), ("i", "chkn", 0, "d", "chk", 0)]
    for k, (s1, p1, z1, s2, p2, z2) in enumerate(plan):
        st += [["fill", s1, p1, z1], ["fill", s2, p2, z2]]          # IMEM roi DMEM: DMEM khong duoc ghi de IMEM
        for s, p, z in ((s1, p1, z1), (s2, p2, z2)):
            tag = "err_%s_%s" % (s, p)
            st.append(["verify", s, p, z, tag])
            chk.append(hk(tag, 0, label="%s mau %s: so word sai" % ("IMEM 16 KB" if s == "i" else "DMEM 64 KB", p)))
    # ghi byte / halfword len nen mau "addr"
    st += [["fill", "i", "addr", 0], ["fill", "d", "addr", 0]]
    mem = {"i": C.pattern("i", "addr"), "d": C.pattern("d", "addr")}
    subs = [("d", 0x100, 0x11, 1), ("d", 0x101, 0x22, 1), ("d", 0x102, 0x33, 1), ("d", 0x103, 0x44, 1),
            ("d", 0x106, 0xBEEF, 2), ("d", 0x108, 0x55, 1), ("d", 0x10F, 0x99, 1), ("d", 0x110, 0x7777, 2),
            ("d", 0xFFFC, 0xCAFEF00D, 4), ("i", 0x3FFE, 0x1234, 2), ("i", 0x0000, 0xAB, 1)]
    for s, a, v, n in subs:
        st.append(["wmem", s, a, v, n])
        mem[s][a >> 2] = C.merge_sub(mem[s][a >> 2], a, v, n)
    sub = []
    for s, a in [("d", 0x0FC), ("d", 0x100), ("d", 0x104), ("d", 0x108), ("d", 0x10C), ("d", 0x110), ("d", 0x114),
                 ("d", 0x0000), ("d", 0xFFF8), ("d", 0xFFFC), ("i", 0x0000), ("i", 0x0004), ("i", 0x3FFC)]:
        tag = "rd_%s_%04x" % (s, a)
        st.append(["rmem", s, a, tag])
        sub.append(hk(tag, mem[s][a >> 2], label="%sMEM[0x%04X] sau ghi byte / halfword" % (s.upper(), a)))
    cases = [case("PATTERN", "PS ghi / doc toan bo IMEM va DMEM qua AXI BRAM Controller, 4 lan x 2 mau, "
                             "IMEM ghi truoc DMEM (kiem 2 vung khong de nhau)", chk),
             case("STRB", "PS ghi byte / halfword / word (WSTRB) vao IMEM / DMEM, word lan can khong doi", sub)]
    imem, _ = tiny()
    exp = base_exp("b02_mem", "IMEM 16 KB + DMEM 64 KB qua AXI BRAM Controller: mau toan bo, ghi byte / halfword",
                   "fill / verify: PS ghi het vung roi doc lai dem word sai; wmem: PS ghi 1 / 2 / 4 byte; rmem: doc 1 word",
                   {"image": "image.hex"}, st, cases)
    return exp, {"image": imem}


def b03_dualport():
    # N du lon de vong cua core con chay khi PS (JTAG ~0.87 ms / lan truy cap) doc 2 lan: ~7 chu ky / vong
    # -> 5.6 ms o 125 MHz, 7 ms o 100 MHz
    N = 100000
    p = S.Prog("b03_dualport", "", "", "")
    data = []
    x = 0x0BADF00D
    for i in range(16):
        x = S.lcg_next(x)
        data.append(x)
    host, after = [], {}
    for i, v in enumerate(data):
        host.append(["dmem", 0x8000 + 4 * i, v])
        after[0x8000 + 4 * i] = v
    sub = [(0x8040, 0x81, 1), (0x8041, 0x7F, 1), (0x8042, 0xC3, 1), (0x8043, 0xF0, 1), (0x8044, 0x8001, 2), (0x8046, 0x7FFE, 2)]
    w40 = w44 = 0
    for a, v, n in sub:
        host.append(["wmem", "d", a, v, n])
        if a < 0x8044:
            w40 = C.merge_sub(w40, a, v, n)
        else:
            w44 = C.merge_sub(w44, a, v, n)
    after[0x8040], after[0x8044] = w40, w44
    p.li(1, 0x8000)
    p.put(S.e_addi(2, 0, 16), "addi x2, x0, 16")
    p.put(S.e_addi(3, 0, 0), "addi x3, x0, 0          # tong")
    p.put(S.e_addi(4, 0, 0), "addi x4, x0, 0          # xor")
    top = p.here()
    p.put(S.e_lw(5, 1, 0), "lw   x5, 0(x1)          # word PS ghi (cong A) -> core doc (cong B)")
    p.put(S.e_add(3, 3, 5), "add  x3, x3, x5")
    p.put(e_xor(4, 4, 5), "xor  x4, x4, x5")
    p.put(S.e_addi(1, 1, 4), "addi x1, x1, 4")
    p.put(S.e_addi(2, 2, -1), "addi x2, x2, -1")
    p.put(e_bne(2, 0, (top - p.here()) * 4), "bne  x2, x0, 0x%x" % (4 * top))
    p.put(S.e_sw(3, 0, 0x100), "sw   x3, 0x100(x0)")
    p.put(S.e_sw(4, 0, 0x104), "sw   x4, 0x104(x0)")
    loads = [(0, 6, 0, "lb "), (4, 7, 1, "lbu"), (0, 8, 3, "lb "), (1, 9, 4, "lh "), (5, 10, 6, "lhu"), (2, 11, 4, "lw ")]
    for f3, rd, off, nm in loads:          # x1 = 0x8040: byte / halfword PS ghi
        p.put(e_load(f3, rd, 1, off), "%s  x%d, %d(x1)          # byte / halfword PS ghi bang WSTRB" % (nm, rd, off))
    for k, (_, rd, _, _) in enumerate(loads):
        p.put(S.e_sw(rd, 0, 0x108 + 4 * k), "sw   x%d, 0x%03x(x0)" % (rd, 0x108 + 4 * k))
    p.li(12, 0x89ABCDEF)
    for f3, a, nm in [(0, 0x200, "sb"), (0, 0x203, "sb"), (1, 0x206, "sh"), (2, 0x208, "sw"), (1, 0x20C, "sh")]:
        p.put(e_store(f3, 12, 0, a), "%s   x12, 0x%03x(x0)     # core ghi -> PS doc" % (nm, a))
    p.li(13, 0xFFF0)
    for f3, off, nm in [(2, 0, "sw"), (1, 6, "sh"), (0, 9, "sb"), (2, 12, "sw")]:
        p.put(e_store(f3, 12, 13, off), "%s   x12, %d(x13)        # cuoi DMEM 0xFFF0..0xFFFF" % (nm, off))
    p.li(14, N)
    p.put(S.e_addi(15, 0, 0), "addi x15, x0, 0")
    top = p.here()
    p.put(S.e_addi(15, 15, 1), "addi x15, x15, 1        # PS doc DMEM[0x300] trong luc vong nay chay")
    p.put(S.e_sw(15, 0, 0x300), "sw   x15, 0x300(x0)")
    p.put(e_bne(15, 14, (top - p.here()) * 4), "bne  x15, x14, 0x%x" % (4 * top))
    p.host_dmem_after = after
    p.host = host + [["run"], ["waitcyc", 5000], ["rmem", "d", 0x300, "mid1"], ["waitcyc", 40000],
                     ["rmem", "d", 0x300, "mid2"], ["wait_done"]]
    exp, imem, dmem = S.make(p, max_cycles=4_000_000)
    iss = S.golden(p)
    top_chk = []
    for a in range(0xFFF0, 0x10000, 4):
        v, c = iss.st.rd_word(a)
        top_chk.append(["dmem", a, v, c, "DMEM[0x%04X] (core ghi sb / sh / sw)" % a])
    keep = [c for c in exp["cases"] if c["id"] in ("GPR", "DMEM")]
    for c in keep:
        c["kind"] = "board"
    keep[1]["desc"] = ("DMEM 0x000-0x3FF: tong / xor 16 word PS ghi (0x100, 0x104), lb / lbu / lh / lhu tren byte PS ghi "
                       "(0x108..), sb / sh / sw cua core (0x200..), dem cuoi vong (0x300)")
    cases = keep + [
        case("TOP", "core ghi o cuoi DMEM (0xFFF0..0xFFFF), PS doc qua AXI BRAM Controller", top_chk),
        case("CONC", "PS doc DMEM[0x300] 2 lan trong luc core dang ghi no (BRAM 2 cong dong thoi)", [
            hrange("mid1", 1, N - 1, "lan doc 1: vong dang chay (0 < gia tri < %d)" % N),
            hrange("mid2", 1, N - 1, "lan doc 2: vong dang chay"),
            hcmp("mid1", "<", "mid2", "gia tri tang giua 2 lan doc")])]
    exp.update({"scenario": "soc_infra", "title": "BRAM 2 cong: PS (cong A) <-> core (cong B), byte / halfword, cuoi DMEM, doc dong thoi",
                "source": SRC, "desc": "PS ghi 16 word + byte / halfword vao 0x8000.., core cong / xor / lb / lh roi ghi lai; "
                                       "core ghi sb / sh / sw vao 0x200.. va 0xFFF0..; PS doc 0x300 khi core dang ghi",
                "read": {"dmem": [[S.CHECK_LO, S.CHECK_WORDS], [S.GPR_DUMP, 64], [0xFFF0, 4]], "mreg": False},
                "cases": cases, "info": ["mid1", "mid2"]})
    exp["end"] = {"check": True, "exit_code": 1}
    return exp, {"imem": imem, "dmem": dmem, "imem_asm": p.asm}      # imem_asm: chi de xuat file .s / .lst cua goi board


def b04_watchdog_irq():
    st = [
        ["w", R["CTRL"], 0], ["w", R["IRQ_EN"], 3], ["w", R["MAXC"], 3000], ["w", R["CTRL"], 1],
        ["poll_irqst", "irqst_to"], ["irq", "pin_to"], ["r", R["STATUS"], "st_to"], ["r", R["CYCLES"], "cyc_to"],
        ["r", R["PC"], "pc_to"],
        ["w", R["IRQST"], 2], ["r", R["IRQST"], "irqst_to_w1c"], ["irq", "pin_to_w1c"],
        ["r", R["STATUS"], "st_to_w1c"],
        ["w", R["CTRL"], 0], ["r", R["STATUS"], "st_to_stop"],
        ["w", R["IRQ_EN"], 0], ["w", R["MAXC"], 3000], ["w", R["CTRL"], 1],
        ["poll_irqst", "irqst_masked"], ["irq", "pin_masked"],
        ["w", R["IRQ_EN"], 2], ["irq", "pin_unmasked"],
        ["w", R["IRQST"], 2], ["irq", "pin_cleared"], ["r", R["IRQST"], "irqst_cleared"],
        ["w", R["CTRL"], 0], ["w", R["MAXC"], 0], ["w", R["IRQ_EN"], 3], ["w", R["CTRL"], 1],
        ["waitcyc", 6000], ["r", R["IRQST"], "irqst_wd_off"], ["r", R["STATUS"], "st_wd_off"],
        ["irq", "pin_wd_off"], ["r", R["CYCLES"], "cyc_wd_off"],
    ]
    cases = [
        case("WDOG", "chuong trinh khong ket thuc: MAX_CYCLES = 3000 -> timeout, core van chay; MAX_CYCLES = 0 tat watchdog", [
            hk("irqst_to", 2, label="IRQ_STATUS = timeout"),
            hk("st_to", 0x11, 0x33, "STATUS running, timeout; khong halted / exit"),
            hrange("cyc_to", 3000, M32, "CYCLES >= MAX_CYCLES"),
            hrange("pc_to", 0, 0x10, "PC (dia chi fetch) trong vong lap: 0x0..0x4 + fetch truoc toi 3 word"),
            hk("irqst_to_w1c", 0, label="W1C bit timeout -> IRQ_STATUS = 0 (khong bat lai: chi canh len)"),
            hk("st_to_w1c", 0x10, 0x10, "STATUS timeout van = 1 sau W1C"),
            hk("st_to_stop", 0x10, 0x13, "RUN = 0: running = halted = 0, timeout (sticky) = 1"),
            hk("irqst_masked", 2, label="IRQ_EN = 0: IRQ_STATUS van ghi timeout"),
            hk("irqst_cleared", 0, label="W1C -> IRQ_STATUS = 0"),
            hk("irqst_wd_off", 0, label="MAX_CYCLES = 0: khong timeout sau 6000 chu ky"),
            hk("st_wd_off", 0x01, 0x13, "MAX_CYCLES = 0: STATUS running, khong timeout"),
            hrange("cyc_wd_off", 6000, M32, "CYCLES van dem (>= 6000)"),
        ]),
        case("IRQ_PIN", "chan irq theo IRQ_STATUS & IRQ_EN (timeout = bit 1)", [
            hk("pin_to", 1, label="timeout, IRQ_EN = 3 -> irq = 1"),
            hk("pin_to_w1c", 0, label="W1C -> irq = 0"),
            hk("pin_masked", 0, label="timeout, IRQ_EN = 0 -> irq = 0"),
            hk("pin_unmasked", 1, label="IRQ_EN = 2 -> irq = 1"),
            hk("pin_cleared", 0, label="W1C -> irq = 0"),
            hk("pin_wd_off", 0, label="MAX_CYCLES = 0, IRQ_EN = 3 -> irq = 0"),
        ], optional=True),
    ]
    exp = base_exp("b04_watchdog_irq", "Watchdog MAX_CYCLES, IRQ_STATUS timeout, IRQ_EN che / mo chan irq",
                   "chuong trinh = vong lap vo han (addi; jal -4): 3 lan chay voi IRQ_EN = 3, IRQ_EN = 0 roi 2, "
                   "MAX_CYCLES = 0", {"image": "image.hex"}, st, cases)
    return exp, {"image": loop_forever()}


def b05_clock(f_board=100.0):
    n = 200_000_000
    lo, hi = int(f_board * 1000 * 0.98), int(f_board * 1000 * 1.02)
    st = [["clock", n, "clk_khz"]]
    cases = [case("CLK", "tan so pl_clk0 = MAX_CYCLES / thoi gian tu RUN = 1 toi IRQ_STATUS timeout (chi do tren board)", [
        hrange("clk_khz", lo, hi, "pl_clk0 = %g MHz +- 2%% (kHz)" % f_board)], optional=True)]
    exp = base_exp("b05_clock", "Tan so pl_clk0 tren board (CYCLES / thoi gian thuc)",
                   "watchdog %d chu ky (~%.1f s o %g MHz) tren vong lap vo han, PS do thoi gian bang time.perf_counter" % (n, n / f_board / 1e6, f_board),
                   {"image": "image.hex"}, st, cases)
    return exp, {"image": loop_forever()}


def tests(f_board=100.0):
    return [b01_regs(), b02_mem(), b03_dualport(), b04_watchdog_irq(), b05_clock(f_board)]


if __name__ == "__main__":
    for exp, files in tests():
        print("%-18s %2d case %4d diem kiem tra  %s" % (exp["name"], len(exp["cases"]),
                                                       sum(len(c["checks"]) for c in exp["cases"]), exp["title"]))
