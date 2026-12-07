#!/usr/bin/env python3
"""fpga_check: phan dung chung giua board (fpga_run.py tren Kria) va mo phong (tools/build_fpga.py,
tools/bd_sim.py).

  * steps(exp)              cac buoc PS cua 1 test: thao tac host (expect.json "steps") + doc ket qua
  * check(exp, ro)          so ket qua doc duoc (ro) voi gia tri mong doi -> dict ket qua
  * test_log(...)           log tung test (PASS/FAIL tung case, tung word sai)
  * report_<scenario>(...)  bang tong ket tung scenario (dung cho board_report.txt va sim_report.txt)
  * pattern(...)            mau bo nho cua scenario soc_infra (cung cong thuc trong tb_fpga_soc.sv / tb_fpga_bd.sv)
  * SCENARIOS               ten 7 scenario = ten thu muc trong board/ va results/, key trong manifest.json

ro (readout) = {"reg": {ten: gia tri}, "mreg": {(reg, hang, beat): gia tri}, "dmem": {dia chi: word},
                "host": {tag: gia tri}}
Moi diem kiem tra = [nguon, vi tri, gia tri, mat na, nhan]:
  dmem / mreg / reg / host   (gia tri doc ^ gia tri) & mat na == 0
  hostcmp  vi tri = [tagA, "==" | "<" | "<=", tagB]   so 2 gia tri PS doc duoc (vd. CYCLES 2 lan chay)
  hostrange vi tri = [tag, lo, hi]                      lo <= gia tri <= hi
Case co "optional": true -> SKIP (khong tinh FAIL) neu noi chay khong doc duoc gia tri (vd. chan irq
tren board khi Linux khong cho doc GIC, do clock chi co tren board).
Chi dung thu vien chuan cua Python 3 (chay duoc tren Kria Ubuntu khong can cai them).
"""
import json

M32 = 0xFFFFFFFF

# ---- 7 scenario, theo thu tu chay: ten = thu muc board/<ten>/, results/<ten>/, key manifest.json, --scenario ----
SCENARIOS = ("soc_infra", "matrix_insn", "rv32if_insn", "xif", "system", "gemm_speedup", "random")
SCEN_TITLE = {
    "soc_infra": "phan quanh SoC (thanh ghi AXI4-Lite, BRAM qua AXI BRAM Controller, 2 cong BRAM, IRQ, watchdog, clock)",
    "matrix_insn": "tung lenh ma tran (58 lenh, case giong testbench SV)",
    "rv32if_insn": "tung lenh RV32I / RV32F cua CPU (37 RV32I, 26 RV32F, CSR fcsr; ket qua + fflags)",
    "xif": "giao dien CV-X-IF CPU <-> core ma tran (issue / accept-reject, register, result, memory, flush)",
    "system": "he thong RV32IF + core ma tran qua CV-X-IF (chuong trinh cua tb_system / tb_top)",
    "gemm_speedup": "nhan ma tran GEMM: RV32IF co core ma tran vs khong co (thoi gian, so lan nhanh hon)",
    "random": "chuong trinh ngau nhien theo nhom trong tam (lenh RV32I / RV32F / ma tran + du lieu)",
}

# ---- soc_infra: mau bo nho (PS ghi / doc toan bo IMEM, DMEM qua AXI BRAM Controller) ----
MEM_BASE = {"i": 0xA0010000, "d": 0xA0020000}        # dia chi PS cua IMEM / DMEM
MEM_WORDS = {"i": 16 * 1024 // 4, "d": 64 * 1024 // 4}
PATTERNS = ("addr", "inv", "chk", "chkn", "lcg")


def pattern(space, pat, seed=0):
    """Cac word cua mau `pat` cho IMEM ("i") / DMEM ("d"), word i o byte 4*i:
      addr  = dia chi PS cua word (0xA001xxxx / 0xA002xxxx: phat hien IMEM / DMEM ghi de nhau)
      inv   = ~addr
      chk   = 0x55555555 / 0xAAAAAAAA xen ke, chkn = dao cua chk
      lcg   = x(i) = x(i-1) * 1664525 + 1013904223 (mod 2^32), x(-1) = seed
    """
    n, base = MEM_WORDS[space], MEM_BASE[space]
    if pat == "addr":
        return [(base + 4 * i) & M32 for i in range(n)]
    if pat == "inv":
        return [~(base + 4 * i) & M32 for i in range(n)]
    if pat in ("chk", "chkn"):
        a, b = (0x55555555, 0xAAAAAAAA) if pat == "chk" else (0xAAAAAAAA, 0x55555555)
        return [b if i & 1 else a for i in range(n)]
    if pat == "lcg":
        out, x = [], seed & M32
        for _ in range(n):
            x = (x * 1664525 + 1013904223) & M32
            out.append(x)
        return out
    raise ValueError("mau khong biet: %s" % pat)


def merge_sub(word, addr, val, size):
    """Word sau khi PS ghi `size` byte (1 / 2 / 4) gia tri `val` vao dia chi byte `addr` (little endian)."""
    sh = 8 * (addr & 3)
    mask = ((1 << (8 * size)) - 1) << sh
    return (word & ~mask | (val << sh) & mask) & M32
REG_OFF = {"CTRL": 0x00, "STATUS": 0x04, "CYCLES": 0x08, "PC": 0x0C, "MTILEM": 0x10, "MTILEN": 0x14,
           "MTILEK": 0x18, "MDONE": 0x1C, "MSEL": 0x20, "MDATA": 0x24, "ID": 0x28, "IRQ_EN": 0x2C,
           "IRQST": 0x30, "EXIT": 0x34, "MAXC": 0x38, "CONFIG": 0x3C}
READ_REGS = ["STATUS", "CYCLES", "PC", "MTILEM", "MTILEN", "MTILEK", "MDONE", "EXIT", "IRQST", "CTRL"]
ST_RUNNING, ST_HALTED, ST_MBUSY, ST_MDONE, ST_TIMEOUT, ST_EXIT = (1 << i for i in range(6))


def load_json(path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)


def steps(exp):
    """Thao tac PS (mac dinh: run + wait_done) roi doc: thanh ghi, MREG (neu can), cac vung DMEM, RUN = 0."""
    s = [list(x) for x in (exp.get("steps") or [["run"], ["wait_done"]])]
    s.append(["read_regs"])
    if exp.get("read", {}).get("mreg"):
        s.append(["read_mreg"])
    for lo, n in exp.get("read", {}).get("dmem", []):
        s.append(["read_dmem", lo, n])
    s.append(["stop"])
    return s


def new_readout():
    return {"reg": {}, "mreg": {}, "dmem": {}, "host": {}}


def _got(ro, src, loc):
    if src == "dmem":
        return ro["dmem"].get(loc)
    if src == "mreg":
        return ro["mreg"].get(tuple(loc))
    if src == "reg":
        return ro["reg"].get(loc)
    return ro["host"].get(loc)


CMP = {"==": lambda a, b: a == b, "<": lambda a, b: a < b, "<=": lambda a, b: a <= b}


def eval_check(ro, src, loc, v, care):
    """-> (True / False / None = khong doc duoc, gia tri doc duoc)"""
    h = ro["host"]
    if src == "hostcmp":
        a, b = h.get(loc[0]), h.get(loc[2])
        if a is None or b is None:
            return None, (a, b)
        return CMP[loc[1]](a, b), (a, b)
    if src == "hostrange":
        g = h.get(loc[0])
        if g is None:
            return None, None
        return loc[1] <= g <= loc[2], g
    got = _got(ro, src, loc)
    if got is None:
        return None, None
    return not (got ^ v) & care, got


def check(exp, ro):
    """-> {"status", "cases": [...], "end_ok", "end_msg", "cycles", "mdone", "checks", "bad"}"""
    reg = ro["reg"]
    prog = exp.get("progress")
    done = None
    if prog:
        done = ro["dmem"].get(prog["addr"], 0)
    cases = []
    for n, c in enumerate(exp["cases"], 1):
        bad, missing = [], 0
        for src, loc, v, care, label in c["checks"]:
            ok, got = eval_check(ro, src, loc, v, care)
            if ok is None:
                missing += 1
            if not ok:
                bad.append((label, v, care, got, src, loc))
        ran = done is None or c.get("after_end") or done >= n     # after_end: kiem sau khi chuong trinh xong
        skip = bool(c.get("optional")) and missing > 0
        cases.append({"id": c["id"], "kind": c["kind"], "desc": c["desc"], "ran": ran,
                      "status": "SKIP" if skip else "PASS" if ran and not bad else "FAIL",
                      "checks": len(c["checks"]), "bad": [] if skip else bad})
    irq = ro["host"].get("irq_status", 0)
    st = reg.get("STATUS", 0)
    msgs = []
    end = exp.get("end", {})
    if end.get("check", True):                     # soc_infra: thanh ghi duoc kiem bang tung buoc
        if not irq & 1:
            msgs.append("khong co IRQ done (IRQ_STATUS = 0x%x%s)" % (irq, ", watchdog" if irq & 2 else ""))
        if not st & ST_HALTED:
            msgs.append("STATUS khong bao halted (0x%02x)" % st)
        if st & ST_TIMEOUT:
            msgs.append("STATUS bao timeout")
        want = end.get("exit_code", 1)
        if reg.get("EXIT") != want:
            msgs.append("EXIT_CODE = %s, can %d" % (reg.get("EXIT"), want))
    end_ok = not msgs
    run = [c for c in cases if c["status"] != "SKIP"]
    nck = sum(c["checks"] for c in run)
    nbad = sum(len(c["bad"]) for c in run)
    status = "PASS" if end_ok and all(c["status"] == "PASS" for c in run) else "FAIL"
    return {"name": exp["name"], "scenario": exp.get("scenario"), "status": status, "cases": cases,
            "end_ok": end_ok, "end_msg": "; ".join(msgs), "cycles": reg.get("CYCLES"), "mdone": reg.get("MDONE"),
            "checks": nck, "bad": nbad, "case_pass": sum(c["status"] == "PASS" for c in cases),
            "case_skip": sum(c["status"] == "SKIP" for c in cases),
            "case_total": len(cases), "done": done}


def cycles_comparable(exp):
    """CYCLES co so duoc voi mo phong khong: khong voi soc_infra (CYCLES con lai tu lan chay truoc / do PS
    dieu khien) va test ma chuong trinh cho PS (t08: cho co PS ghi -> phu thuoc toc do PS)."""
    return exp.get("scenario") != "soc_infra" and exp.get("cycles_check", True)


def summary_json(res):
    """Ban rut gon de ghi JSON (bo danh sach word sai, chi giu so luong)."""
    r = dict(res)
    r["cases"] = [{k: (len(v) if k == "bad" else v) for k, v in c.items()} for c in res["cases"]]
    return r


# =============================================================================
# Log tung test
# =============================================================================
def hx(v):
    return "----------" if v is None else "0x%08x" % v


def test_log(exp, res, ro, where, sim=None, stamp=""):
    L = ["=" * 90,
         "Test       : %s   (scenario %s)%s" % (exp["name"], exp.get("scenario"),
                                                ("   " + exp["title"]) if exp.get("title") else ""),
         "Chay tren  : %s   %s" % (where, stamp)]
    if exp.get("syntax"):
        L.append("Cu phap    : %s" % exp["syntax"])
    if exp.get("source"):
        L.append("Tuong ung  : %s" % exp["source"])
    if exp.get("desc"):
        L.append("Noi dung   : %s" % exp["desc"])
    reg = ro["reg"]
    L.append("Ket thuc   : CYCLES %s, EXIT_CODE %s, MDONE_CNT %s, STATUS 0x%02x, PC 0x%08x, IRQ_STATUS 0x%x"
             % (reg.get("CYCLES"), reg.get("EXIT"), reg.get("MDONE"), reg.get("STATUS", 0), reg.get("PC", 0),
                ro["host"].get("irq_status", 0)))
    if sim is not None and where != "mo phong":
        if not cycles_comparable(exp):
            L.append("Mo phong   : CYCLES %s (khong so: phu thuoc thoi diem PS thao tac)" % sim.get("cycles"))
        else:
            same = sim.get("cycles") == reg.get("CYCLES")
            L.append("Mo phong   : CYCLES %s -> %s" % (sim.get("cycles"), "KHOP" if same else "KHAC (xem README muc 'CYCLES khac')"))
    for tag in exp.get("info", []):
        if tag in ro["host"]:
            L.append("Thong tin  : %s = 0x%08x" % (tag, ro["host"][tag]))
    L.append("=" * 90)
    for c in res["cases"]:
        L.append("[CASE %s] %-6s %s" % (c["id"], c["kind"], c["desc"]))
        if not c["ran"]:
            L.append("    chuong trinh khong chay toi het case nay (ct_out[0] = %s)" % res["done"])
        if c["status"] == "SKIP":
            L.append("    SKIP: %s khong doc duoc gia tri cua case nay (khong tinh la loi)" % where)
        for label, v, care, got, src, loc in c["bad"][:40]:
            if src == "hostcmp":
                a, b = got
                L.append("    [FAIL] %-34s can %s %s %s: %s / %s" % (label, loc[0], loc[1], loc[2], hx(a), hx(b)))
            elif src == "hostrange":
                L.append("    [FAIL] %-34s can 0x%x <= %s <= 0x%x, doc = %s" % (label, loc[1], loc[0], loc[2], hx(got)))
            else:
                L.append("    [FAIL] %-34s expected=0x%08x actual=%s%s" % (
                    label, v, hx(got), "" if care == M32 else " (mask 0x%08x)" % care))
        if len(c["bad"]) > 40:
            L.append("    ... them %d loi" % (len(c["bad"]) - 40))
        if sim:
            for i in sim.get("insns", []):
                if i.get("case") == c["id"] and i.get("role") in ("test", "prog"):
                    L.append("    chu ky  %-44s EX %4d   core %4d%s" % (i["asm"][:44], i["ex"], i["core"],
                                                                     "" if i["acc"] else "   (coprocessor tu choi)"))
        L.append("  => CASE %s : %s (%d/%d diem dung)" % (c["id"], c["status"], c["checks"] - len(c["bad"]), c["checks"]))
        L.append("")
    if not res["end_ok"]:
        L.append("CHUONG TRINH KHONG KET THUC DUNG: " + res["end_msg"])
    L.append("So case PASS / tong : %d / %d%s" % (res["case_pass"], res["case_total"],
                                                 "  (SKIP %d)" % res["case_skip"] if res.get("case_skip") else ""))
    L.append("KET QUA             : %s" % res["status"])
    return "\n".join(L) + "\n"


# =============================================================================
# Bang tong ket
# =============================================================================
def _rng(vals):
    vals = [v for v in vals if v is not None]
    if not vals:
        return "-"
    lo, hi = min(vals), max(vals)
    return "%d" % lo if lo == hi else "%d-%d" % (lo, hi)


def _cyc_col(res, sim, where):
    b = res.get("cycles")
    if where == "mo phong" or sim is None:
        return "%9s" % b, ""
    s = sim.get("cycles")
    return "%9s %9s %-4s" % (b, s, "khop" if b == s else "KHAC"), s


def report_soc_infra(items, where):
    """items: [(exp, res, sim)] soc_infra (phan quanh SoC: thanh ghi, BRAM qua AXI, IRQ, watchdog, clock)."""
    L = ["", "=" * 118,
         " SCENARIO soc_infra - PHAN QUANH SoC: thanh ghi AXI4-Lite, BRAM qua AXI BRAM Controller, 2 cong BRAM, IRQ, "
         "watchdog  -  %s" % where, "=" * 118,
         "%-17s %-5s %13s %15s  %s" % ("Test", "KQ", "Case PASS", "Diem dung", "Noi dung"), "-" * 118]
    ok = 0
    for exp, res, sim in items:
        ok += res["status"] == "PASS"
        L.append("%-17s %-5s %5d / %-2d%s %6d / %-6d  %s" % (
            exp["name"], res["status"], res["case_pass"], res["case_total"],
            " +%d SKIP" % res["case_skip"] if res.get("case_skip") else "        ",
            res["checks"] - res["bad"], res["checks"], exp.get("title", "")[:62]))
    L += ["-" * 118, " soc_infra: %d / %d test PASS" % (ok, len(items)), ""]
    for exp, res, sim in items:
        L.append("  %s" % exp["name"])
        for c in res["cases"]:
            L.append("    %-8s %-4s %-95s" % (c["id"], c["status"], c["desc"][:95]))
    return L, ok


def report_matrix_insn(items, where):
    """items: [(exp, res, sim)] matrix_insn (tung lenh ma tran)."""
    board = where != "mo phong"
    L = ["", "=" * 118,
         " SCENARIO matrix_insn - TUNG LENH MA TRAN (58 lenh, case giong testbench SV Verify/matrix/sv/<lenh>/)  -  %s"
         % where,
         "=" * 118,
         " Chu ky cua lenh (lay tu mo phong RTL cung ban build voi bitstream, doi chieu bang CYCLES):",
         "   EX   = so chu ky lenh giu tang EX cua CPU qua CV-X-IF (CPU cho ket qua) = chi phi lenh voi chuong trinh",
         "   core = matrix_valid -> matrix_done trong core ma tran (cung dinh nghia 'cycles=' cua testbench SV)",
         "   case 01 = case normal dau tien; min-max = tren moi case cua lenh (ca edge: tile nho, illegal, ...)",
         "-" * 118,
         "%-15s %-5s %9s %13s %s %12s %10s %12s %10s" % (
             "Lenh", "KQ", "Case", "Diem dung", ("CYCLES   mo phong khop" if board else "   CYCLES"),
             "EX case01", "EX min-max", "core case01", "core min-max"),
         "-" * 118]
    ok = 0
    for exp, res, sim in items:
        ok += res["status"] == "PASS"
        tst = [i for i in (sim or {}).get("insns", []) if i.get("role") == "test"]
        c01 = [i for i in tst if i.get("case") == exp["cases"][0]["id"]]
        cyc, _ = _cyc_col(res, sim, where)
        L.append("%-15s %-5s %4d / %-3d %6d / %-6d %s %12s %10s %12s %10s" % (
            exp["name"], res["status"], res["case_pass"], res["case_total"], res["checks"] - res["bad"], res["checks"],
            cyc, _rng([i["ex"] for i in c01]), _rng([i["ex"] for i in tst]),
            _rng([i["core"] for i in c01]), _rng([i["core"] for i in tst])))
    L += ["-" * 118, " matrix_insn: %d / %d lenh PASS" % (ok, len(items)), ""]
    # chi tiet tung case
    L.append(" Chi tiet chu ky tung case (lenh duoc kiem tra):")
    for exp, res, sim in items:
        L.append("  %s" % exp["name"])
        for c in exp["cases"]:
            ins = [i for i in (sim or {}).get("insns", []) if i.get("case") == c["id"] and i.get("role") == "test"]
            st = next((x["status"] for x in res["cases"] if x["id"] == c["id"]), "?")
            cyc = ", ".join("EX %d / core %d%s" % (i["ex"], i["core"], "" if i["acc"] else " (tu choi)") for i in ins)
            L.append("    %s %-6s %-4s %-62s %s" % (c["id"], c["kind"], st, c["desc"][:62], cyc or "-"))
    return L, ok


def report_rv32if_insn(items, where):
    """items: [(exp, res, sim)] rv32if_insn (tung lenh RV32I / RV32F, test cua Verify/rv32if/ctest)."""
    L = ["", "=" * 118,
         " SCENARIO rv32if_insn - TUNG LENH RV32I / RV32F CUA CPU (Verify/rv32if/ctest: ket qua + fflags, 5 rm tinh + dyn)"
         "  -  %s" % where,
         "=" * 118,
         " Chuong trinh chi co lenh RV32IF (MDONE_CNT phai = 0); CYCLES = ca chuong trinh (moi case nhieu lan chay lenh).",
         "-" * 118,
         "%-11s %-6s %-5s %9s %17s %s  %s" % ("Lenh", "Loai", "KQ", "Case", "Diem dung",
                                             ("CYCLES   mo phong khop" if where != "mo phong" else "   CYCLES"),
                                             "Nhom"),
         "-" * 118]
    ok = 0
    kinds = {}
    for exp, res, sim in items:
        ok += res["status"] == "PASS"
        k = exp.get("kind", "?")
        n = kinds.setdefault(k, [0, 0, 0, 0])
        n[0] += 1
        n[1] += res["status"] == "PASS"
        n[2] += res["checks"] - res["bad"]
        n[3] += res["checks"]
        cyc, _ = _cyc_col(res, sim, where)
        L.append("%-11s %-6s %-5s %4d / %-3d %7d / %-7d %s  %s" % (
            exp["name"], k, res["status"], res["case_pass"], res["case_total"], res["checks"] - res["bad"],
            res["checks"], cyc, exp.get("title", "")[:46]))
    L += ["-" * 118]
    for k, (n, p, cg, ct) in kinds.items():
        L.append(" %-6s %2d / %-2d test PASS, diem kiem tra %d / %d" % (k, p, n, cg, ct))
    L += [" rv32if_insn: %d / %d lenh PASS" % (ok, len(items)), "", " Chi tiet tung case:"]
    for exp, res, sim in items:
        L.append("  %s  (%s)" % (exp["name"], exp.get("syntax", "")))
        for c in res["cases"]:
            L.append("    %-6s %-4s %-100s" % (c["id"], c["status"], c["desc"][:100]))
    return L, ok


def report_xif(items, where):
    """items: [(exp, res, sim)] xif (giao dien CV-X-IF giua CPU RV32IF va core ma tran)."""
    board = where != "mo phong"
    W = 118
    L = ["", "=" * W,
         " SCENARIO xif - GIAO DIEN CV-X-IF (CPU RV32IF <-> core ma tran): issue / accept-reject, register, result, "
         "memory, flush  -  %s" % where, "=" * W,
         " issue / accept / tu choi / ghi GPR = so lenh 0x2B theo golden (accept = MDONE_CNT, lenh bi tu choi la NOP).",
         " XIF_BUS = dem bat tay tren bus + kltn/tb/xif/xif_checker.sv: chi co trong mo phong (board: SKIP).",
         "-" * W,
         "%-18s %-5s %13s %s %5s %6s %7s %7s %6s  %-7s %s" % (
             "Chuong trinh", "KQ", "Diem dung", ("CYCLES   mo phong khop" if board else "   CYCLES"), "issue", "accept",
             "tu choi", "ghi GPR", "MDONE", "XIF_BUS", "Trong tam"),
         "-" * W]
    ok = 0
    for exp, res, sim in items:
        ok += res["status"] == "PASS"
        x = exp.get("xif", {})
        cyc, _ = _cyc_col(res, sim, where)
        bus = next((c["status"] for c in res["cases"] if c["id"] == "XIF_BUS"), "-")
        L.append("%-18s %-5s %6d / %-6d %s %5s %6s %7s %7s %6s  %-7s %s" % (
            exp["name"], res["status"], res["checks"] - res["bad"], res["checks"], cyc, x.get("issue"), x.get("accept"),
            x.get("reject"), x.get("writeback"), res.get("mdone"), bus, exp.get("focus", "")[:34]))
    L += ["-" * W, " xif: %d / %d chuong trinh PASS" % (ok, len(items)), ""]
    L.append(" Chi tiet (bus = dem trong mo phong; EX = so chu ky lenh 0x2B giu tang EX, tu chuong trinh mo phong):")
    for exp, res, sim in items:
        b = (sim or {}).get("xif_bus", {})
        ins = (sim or {}).get("insns", [])
        acc = [i["ex"] for i in ins if i["acc"]]
        rej = [i["ex"] for i in ins if not i["acc"]]
        L.append("  %s  -  %s" % (exp["name"], exp.get("title", "")))
        if b:
            L.append("    bus: issue %s, accept %s, result %s (ghi GPR %s), mem_req %s (ghi %s), mem_result %s, "
                     "vi pham giao thuc %s" % (b.get("issue"), b.get("accept"), b.get("result"), b.get("result_we"),
                                               b.get("mem_req"), b.get("mem_req_we"), b.get("mem_result"),
                                               b.get("check_errors")))
        L.append("    EX: lenh duoc nhan %s chu ky (%d lenh), lenh bi tu choi %s chu ky (%d lenh)" % (
            _rng(acc), len(acc), _rng(rej), len(rej)))
        for c in res["cases"]:
            L.append("    %-8s %-4s %4d diem  %-90s" % (c["id"], c["status"], c["checks"], c["desc"][:90]))
    return L, ok


def report_system(items, where):
    """items: [(exp, res, sim)] system (RV32IF + core ma tran qua CV-X-IF)."""
    board = where != "mo phong"
    L = ["", "=" * 118,
         " SCENARIO system - HE THONG RV32IF + CORE MA TRAN QUA CV-X-IF (chuong trinh cua tb_system / tb_top)  -  %s"
         % where,
         "=" * 118,
         "%-15s %-5s %13s %s %8s  %s" % ("Chuong trinh", "KQ", "Diem dung",
                                       ("CYCLES   mo phong khop" if board else "   CYCLES"), "MDONE", "Noi dung"),
         "-" * 118]
    ok = 0
    for exp, res, sim in items:
        ok += res["status"] == "PASS"
        cyc, _ = _cyc_col(res, sim, where)
        L.append("%-15s %-5s %6d / %-6d %s %8s  %s" % (exp["name"], res["status"], res["checks"] - res["bad"],
                                                    res["checks"], cyc, res.get("mdone"), exp.get("title", "")[:60]))
    L += ["-" * 118, " system: %d / %d chuong trinh PASS" % (ok, len(items)), ""]
    L.append(" Chu ky tung lenh ma tran trong chuong trinh (mo phong RTL; t = chu ky luc lenh vao EX, tinh tu luc chay):")
    for exp, res, sim in items:
        ins = (sim or {}).get("insns", [])
        L.append("  %s  (%d lenh ma tran da chay, tong EX %d chu ky / CYCLES %s)" % (
            exp["name"], len(ins), sum(i["ex"] for i in ins), (sim or {}).get("cycles")))
        L.append("    %-4s %-7s %-56s %6s %5s %5s" % ("lan", "PC", "lenh", "t", "EX", "core"))
        for i in ins:
            L.append("    %-4s 0x%04x  %-56s %6d %5d %5d%s" % (
                i.get("run", 1), i["pc"], i["asm"][:56], i["t"], i["ex"], i["core"], "" if i["acc"] else "  tu choi"))
    return L, ok


def report_random(items, where):
    """items: [(exp, res, sim)] random (chuong trinh ngau nhien theo nhom trong tam: lenh + du lieu)."""
    board = where != "mo phong"
    L = ["", "=" * 118,
         " SCENARIO random - CHUONG TRINH NGAU NHIEN THEO NHOM (lenh RV32I / RV32F / ma tran + du lieu ngau nhien)  -  %s"
         % where, "=" * 118,
         " Ten = <nhom>_<so thu tu>; moi chuong trinh tu 1 seed (tai tao bang tools/gen_random.py); golden = ISS;",
         " so GPR, FPR, DMEM 0x000-0x3FF, 8 thanh ghi ma tran, CSR tile, MDONE_CNT.",
         "-" * 118]
    groups = []                                        # thu tu nhom nhu thu tu chay
    for exp, res, sim in items:
        g = exp.get("group", "-")
        if g not in [x[0] for x in groups]:
            groups.append((g, exp.get("group_desc", "")))
    L.append("%-10s %5s %6s %12s  %s" % ("Nhom", "So CT", "PASS", "Lenh ma tran", "Trong tam"))
    for g, desc in groups:
        mine = [(e, r) for e, r, _ in items if e.get("group", "-") == g]
        L.append("%-10s %5d %6d %12d  %s" % (g, len(mine), sum(r["status"] == "PASS" for _, r in mine),
                                             sum(r.get("mdone") or 0 for _, r in mine), desc[:80]))
    L += ["-" * 118,
          "%-12s %-11s %-5s %15s %s %7s  %s" % ("Ten", "Seed", "KQ", "Diem dung",
                                               ("CYCLES   mo phong khop" if board else "   CYCLES"), "MDONE", "Case sai"),
          "-" * 118]
    ok = 0
    for exp, res, sim in items:
        ok += res["status"] == "PASS"
        cyc, _ = _cyc_col(res, sim, where)
        bad = ", ".join("%s(%d)" % (c["id"], len(c["bad"])) for c in res["cases"] if c["status"] == "FAIL")
        if not res["end_ok"]:
            bad = (bad + "; " if bad else "") + res["end_msg"]
        L.append("%-12s 0x%08x  %-5s %6d / %-6d %s %7s  %s" % (exp["name"], exp.get("seed", 0), res["status"],
                                                            res["checks"] - res["bad"], res["checks"], cyc,
                                                            res.get("mdone"), bad[:44]))
    L += ["-" * 118, " random: %d / %d chuong trinh PASS" % (ok, len(items)), ""]
    return L, ok


def perf_rows(pairs, f_board, f_soc, f_cpu):
    """Thoi gian = chu ky / Fmax cua tung he (co core ma tran: SoC f_soc; khong co: RV32IF mot minh f_cpu).
    f_board (pl_clk0 khi do CYCLES) khong dung de so sanh: 2 he co Fmax khac nhau."""
    rows = []
    for meta, rm, rs in pairs:
        cm, cs = rm.get("cycles") or 0, rs.get("cycles") or 0
        tm, ts = cm / f_soc, cs / f_cpu
        rows.append({"case": meta["case"], "M": meta["M"], "N": meta["N"], "K": meta["K"],
                     "status": "PASS" if rm["status"] == "PASS" and rs["status"] == "PASS" else "FAIL",
                     "cycles_matrix": cm, "cycles_rv32if": cs, "f_matrix_mhz": f_soc, "f_rv32if_mhz": f_cpu,
                     "us_matrix": tm, "us_rv32if": ts,
                     "speedup": ts / tm if cm else 0.0, "improve_pct": (1 - tm / ts) * 100 if cs else 0.0})
    return rows


def report_gemm_speedup(pairs, where, f_board, f_soc, f_cpu):
    """pairs: [(meta, res_matrix, res_rv32if)] gemm_speedup (GEMM co / khong co core ma tran)."""
    rows = perf_rows(pairs, f_board, f_soc, f_cpu)
    W = 120
    L = ["", "=" * W,
         " SCENARIO gemm_speedup - NHAN MA TRAN: RV32IF CO CORE MA TRAN (lenh ma tran qua CV-X-IF) vs KHONG CO (chi RV32IF)"
         "  -  %s" % where, "=" * W,
         " Moi he chay o Fmax cua minh (bao cao timing Vivado): co core ma tran = SoC %.1f MHz, khong co = RV32IF mot minh"
         " %.1f MHz." % (f_soc, f_cpu),
         " Thoi gian t = chu ky / Fmax (chu ky = thanh ghi CYCLES, do tu luc tha reset toi jal x0,0; ket qua C so tung bit).",
         " x = t_khong / t_co (so lan nhanh hon), cai thien % = (1 - t_co / t_khong) x 100 (phan thoi gian giam duoc).",
         "-" * W,
         "%-13s %-9s %-4s %11s %11s | %13s %13s %8s %9s" % ("Bai", "MxNxK", "KQ", "chu ky co", "chu ky khong",
                                                         "t co (us)", "t khong (us)", "x", "cai %"),
         "-" * W]
    for r in rows:
        L.append("%-13s %-9s %-4s %11d %11d | %13.2f %13.2f %8.1f %8.2f%%" % (
            r["case"], "%dx%dx%d" % (r["M"], r["N"], r["K"]), r["status"], r["cycles_matrix"], r["cycles_rv32if"],
            r["us_matrix"], r["us_rv32if"], r["speedup"], r["improve_pct"]))
    L.append("-" * W)
    tm = sum(r["cycles_matrix"] for r in rows)
    ts = sum(r["cycles_rv32if"] for r in rows)
    if rows and tm and ts:
        a, b = tm / f_soc, ts / f_cpu
        L.append("%-13s %-9s %-4s %11d %11d | %13.2f %13.2f %8.1f %8.2f%%" % (
            "TONG", "", "PASS" if all(r["status"] == "PASS" for r in rows) else "FAIL", tm, ts, a, b, b / a, (1 - a / b) * 100))
        slow = [r["case"] for r in rows if r["speedup"] <= 1.0]
        worst = min(rows, key=lambda r: r["speedup"])
        L.append(" Core ma tran %s; it loi nhat: %s (x%.1f, giam %.1f%% thoi gian)." % (
            "nhanh hon o moi bai" if not slow else "CHAM HON o: " + ", ".join(slow),
            worst["case"], worst["speedup"], worst["improve_pct"]))
    return L, rows
