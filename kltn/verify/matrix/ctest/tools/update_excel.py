#!/usr/bin/env python3
"""Ghi ket qua test C (Verify/matrix/ctest/results.json) vao Documents/instruction_lists.xlsx.

  python Verify/matrix/ctest/tools/update_excel.py                 # doc results.json, ghi Excel
  python Verify/matrix/ctest/tools/update_excel.py --excel <file>

Them / cap nhat cac cot (khong xoa noi dung co san):
  Sheet "Lenh matrix" (dong tieu de 1, ten lenh o cot C):
      F "C test"  G "Case PASS / tong"  H "Diem kiem tra dung / tong"  I "Chu ky"  J "Ngay chay (RTL)"
Neu file dang mo (Excel khoa file) thi bao loi va dung, KHONG tao file khac.
"""
import argparse
import json
import os
import sys
from copy import copy

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
KLTN = os.path.dirname(os.path.dirname(os.path.dirname(ROOT)))   # Verify/matrix/ctest -> KLTN
HEADERS = ["C test", "Case PASS / tổng", "Điểm kiểm tra đúng / tổng", "Chu kỳ", "Ngày chạy (RTL)"]


def values(r):
    if not r.get("cases"):
        return [r["status"], "", "", "", ""]
    return [r["status"], "%d / %d" % (r["case_pass"], r["case_total"]),
            "%d / %d" % (r["checks"] - r["checks_bad"], r["checks"]), r["cycles"],
            "%s (%s)" % (r["date"], r["rtl"])]


def write_block(ws, header_row, first_col, rows_by_name, results, style_from):
    from openpyxl.styles import PatternFill
    for i, text in enumerate(HEADERS):
        cell = ws.cell(row=header_row, column=first_col + i, value=text)
        src = ws.cell(row=header_row, column=style_from)
        cell.font, cell.fill, cell.border, cell.alignment = copy(src.font), copy(src.fill), copy(src.border), copy(src.alignment)
        ws.column_dimensions[cell.column_letter].width = max(ws.column_dimensions[cell.column_letter].width or 0, 14)
    green = PatternFill("solid", fgColor="C6EFCE")
    red = PatternFill("solid", fgColor="FFC7CE")
    missing = []
    for r in results:
        row = rows_by_name.get(r["name"].lower())
        if row is None:
            missing.append(r["name"])
            continue
        for i, v in enumerate(values(r)):
            cell = ws.cell(row=row, column=first_col + i, value=v)
            src = ws.cell(row=row, column=style_from)
            cell.border, cell.alignment = copy(src.border), copy(src.alignment)
        ws.cell(row=row, column=first_col).fill = green if r["status"] == "PASS" else red
    return missing


def update(path, results):
    try:
        import openpyxl
    except ImportError:
        print("Can openpyxl (pip install openpyxl) de ghi Excel; ket qua van o Verify/matrix/ctest/results.json")
        return False
    if not os.path.exists(path):
        print("Khong tim thay %s" % path)
        return False
    try:
        with open(path, "r+b"):
            pass
    except PermissionError:
        print("KHONG GHI DUOC %s: file dang mo (Excel). Dong file roi chay lai:"
              " python Verify/matrix/ctest/tools/update_excel.py" % path)
        return False
    wb = openpyxl.load_workbook(path)
    mx = [r for r in results if r.get("kind") == "matrix"]
    missing = []
    # ---- sheet lenh ma tran ----
    ws = next((s for s in wb.worksheets if s.title.lower().startswith("l") and "matrix" in s.title.lower()), None)
    if ws is not None and mx:
        rows = {}
        for row in range(2, ws.max_row + 1):
            v = ws.cell(row=row, column=3).value
            if isinstance(v, str) and v.strip():
                rows[v.strip().lower()] = row
        missing += write_block(ws, 1, 6, rows, mx, 3)
    wb.save(path)
    print("Da ghi ket qua %d test vao %s" % (len(results) - len(missing), path))
    if missing:
        print("Khong tim thay dong trong Excel cho: %s" % ", ".join(missing))
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--excel", default=os.path.join(KLTN, "Documents", "instruction_lists.xlsx"))
    ap.add_argument("--results", default=os.path.join(ROOT, "results.json"))
    a = ap.parse_args()
    if not os.path.exists(a.results):
        sys.exit("Chua co %s: chay run_ctests.py truoc" % a.results)
    with open(a.results, encoding="utf-8") as f:
        results = json.load(f)
    sys.exit(0 if update(a.excel, results) else 1)


if __name__ == "__main__":
    main()
