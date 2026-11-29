#!/usr/bin/env python3
"""fpga_check: phan dung chung giua board (fpga_run.py tren Kria) va mo phong (tools/build_fpga.py).

  * steps(exp)              cac buoc PS cua 1 test: thao tac host (expect.json "steps") + doc ket qua
  * check(exp, ro)          so ket qua doc duoc (ro) voi gia tri mong doi -> dict ket qua
  * test_log(...)           log tung test (PASS/FAIL tung case, tung word sai)
  * report_s1/s2/s3(...)    bang tong ket 3 scenario (dung cho ca board_report.txt va sim_report.txt)

ro (readout) = {"reg": {ten: gia tri}, "mreg": {(reg, hang, beat): gia tri}, "dmem": {dia chi: word},
                "host": {tag: gia tri}}
Chi dung thu vien chuan cua Python 3 (chay duoc tren Kria Ubuntu khong can cai them).
"""
import json

M32 = 0xFFFFFFFF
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


def check(exp, ro):
    """-> {"status", "cases": [...], "end_ok", "end_msg", "cycles", "mdone", "checks", "bad"}"""
    reg = ro["reg"]
    prog = exp.get("progress")
    done = None
    if prog:
        done = ro["dmem"].get(prog["addr"], 0)
    cases = []
    for n, c in enumerate(exp["cases"], 1):
        bad = []
        for src, loc, v, care, label in c["checks"]:
            got = _got(ro, src, loc)
            if got is None or (got ^ v) & care:
                bad.append((label, v, care, got))
        ran = done is None or done >= n
        cases.append({"id": c["id"], "kind": c["kind"], "desc": c["desc"], "ran": ran,
                      "status": "PASS" if ran and not bad else "FAIL", "checks": len(c["checks"]), "bad": bad})
    irq = ro["host"].get("irq_status", 0)
    st = reg.get("STATUS", 0)
    msgs = []
    if not irq & 1:
        msgs.append("khong co IRQ done (IRQ_STATUS = 0x%x%s)" % (irq, ", watchdog" if irq & 2 else ""))
    if not st & ST_HALTED:
        msgs.append("STATUS khong bao halted (0x%02x)" % st)
    if st & ST_TIMEOUT:
        msgs.append("STATUS bao timeout")
    want = exp.get("end", {}).get("exit_code", 1)
    if reg.get("EXIT") != want:
        msgs.append("EXIT_CODE = %s, can %d" % (reg.get("EXIT"), want))
    end_ok = not msgs
    nck = sum(c["checks"] for c in cases)
    nbad = sum(len(c["bad"]) for c in cases)
    status = "PASS" if end_ok and all(c["status"] == "PASS" for c in cases) else "FAIL"
    return {"name": exp["name"], "scenario": exp.get("scenario"), "status": status, "cases": cases,
            "end_ok": end_ok, "end_msg": "; ".join(msgs), "cycles": reg.get("CYCLES"), "mdone": reg.get("MDONE"),
            "checks": nck, "bad": nbad, "case_pass": sum(c["status"] == "PASS" for c in cases),
            "case_total": len(cases), "done": done}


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
        for label, v, care, got in c["bad"][:40]:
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
    L.append("So case PASS / tong : %d / %d" % (res["case_pass"], res["case_total"]))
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


def report_s1(items, where):
    """items: [(exp, res, sim)] scenario 1."""
    board = where != "mo phong"
    L = ["", "=" * 118,
         " SCENARIO 1 - TUNG LENH MA TRAN (58 lenh, case giong testbench SV Verify/<lenh>/)  -  %s" % where,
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
    L += ["-" * 118, " Scenario 1: %d / %d lenh PASS" % (ok, len(items)), ""]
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


def report_s2(items, where):
    board = where != "mo phong"
    L = ["", "=" * 118,
         " SCENARIO 2 - HE THONG RV32IF + CORE MA TRAN QUA CV-X-IF (chuong trinh cua tb_system / tb_top)  -  %s" % where,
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
    L += ["-" * 118, " Scenario 2: %d / %d chuong trinh PASS" % (ok, len(items)), ""]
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


def perf_rows(pairs, f_board, f_soc, f_cpu):
    rows = []
    for meta, rm, rs in pairs:
        cm, cs = rm.get("cycles") or 0, rs.get("cycles") or 0
        row = {"case": meta["case"], "M": meta["M"], "N": meta["N"], "K": meta["K"],
               "status": "PASS" if rm["status"] == "PASS" and rs["status"] == "PASS" else "FAIL",
               "cycles_matrix": cm, "cycles_rv32if": cs,
               "us_matrix_board": cm / f_board, "us_rv32if_board": cs / f_board}
        row["speedup_board"] = cs / cm if cm else 0.0
        row["improve_pct_board"] = (1 - cm / cs) * 100 if cs else 0.0
        if f_soc and f_cpu:
            row["us_matrix_fmax"] = cm / f_soc
            row["us_rv32if_fmax"] = cs / f_cpu
            row["speedup_fmax"] = row["us_rv32if_fmax"] / row["us_matrix_fmax"] if cm else 0.0
            row["improve_pct_fmax"] = (1 - row["us_matrix_fmax"] / row["us_rv32if_fmax"]) * 100 if cs else 0.0
        rows.append(row)
    return rows


def report_s3(pairs, where, f_board, f_soc, f_cpu):
    """pairs: [(meta, res_matrix, res_rv32if)]"""
    rows = perf_rows(pairs, f_board, f_soc, f_cpu)
    L = ["", "=" * 140,
         " SCENARIO 3 - NHAN MA TRAN: RV32IF CO CORE MA TRAN (lenh ma tran qua CV-X-IF) vs RV32IF KHONG CO (chi lenh RV32IF)  -  %s"
         % where, "=" * 140,
         " Chu ky = thanh ghi CYCLES cua SoC (tu luc tha reset toi jal x0,0). Ket qua C cua ca 2 ban duoc so tung bit.",
         " Cai thien % = (1 - t_co / t_khong) x 100 = phan thoi gian giam duoc; x = t_khong / t_co (so lan nhanh hon).",
         " [a] cung clock board %.1f MHz (pl_clk0, do tren board)." % f_board]
    if f_soc and f_cpu:
        L.append(" [b] moi he chay o Fmax cua minh (Vivado): co core ma tran = SoC %.1f MHz, khong co = RV32IF mot minh %.1f MHz."
                 % (f_soc, f_cpu))
    L.append("-" * 140)
    h = "%-13s %-9s %-4s %10s %10s | %11s %11s %7s %8s" % ("Bai", "MxNxK", "KQ", "chu ky co", "chu ky ko",
                                                          "[a] t co us", "t khong us", "x", "cai %")
    if f_soc and f_cpu:
        h += " | %11s %11s %7s %8s" % ("[b] t co us", "t khong us", "x", "cai %")
    L += [h, "-" * 140]
    for r in rows:
        s = "%-13s %-9s %-4s %10d %10d | %11.2f %11.2f %7.1f %7.2f%%" % (
            r["case"], "%dx%dx%d" % (r["M"], r["N"], r["K"]), r["status"], r["cycles_matrix"], r["cycles_rv32if"],
            r["us_matrix_board"], r["us_rv32if_board"], r["speedup_board"], r["improve_pct_board"])
        if "us_matrix_fmax" in r:
            s += " | %11.2f %11.2f %7.1f %7.2f%%" % (r["us_matrix_fmax"], r["us_rv32if_fmax"], r["speedup_fmax"],
                                                     r["improve_pct_fmax"])
        L.append(s)
    tm = sum(r["cycles_matrix"] for r in rows)
    ts = sum(r["cycles_rv32if"] for r in rows)
    L.append("-" * 140)
    if rows and tm and ts:
        s = "%-13s %-9s %-4s %10d %10d | %11.2f %11.2f %7.1f %7.2f%%" % (
            "TONG", "", "PASS" if all(r["status"] == "PASS" for r in rows) else "FAIL", tm, ts,
            tm / f_board, ts / f_board, ts / tm, (1 - tm / ts) * 100)
        if f_soc and f_cpu:
            a, b = tm / f_soc, ts / f_cpu
            s += " | %11.2f %11.2f %7.1f %7.2f%%" % (a, b, b / a, (1 - a / b) * 100)
        L.append(s)
        if f_soc and f_cpu:
            slow = [r["case"] for r in rows if r["speedup_fmax"] <= 1.0]
            L.append(" Theo [b]: " + ("core ma tran nhanh hon o moi bai" if not slow else "CHAM HON o: " + ", ".join(slow)))
    return L, rows
