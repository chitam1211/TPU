"""Update the merged workbook from a completed fresh RTL/RVME verification run."""
from collections import Counter
from datetime import datetime, timedelta, timezone
from pathlib import Path
from shutil import copy2
import json
import re

from openpyxl import load_workbook
from openpyxl.comments import Comment
from openpyxl.styles import Alignment, PatternFill

root = Path(__file__).resolve().parents[1]          # Verify/matrix/sv
vroot = root.parents[1]                             # Verify
data = json.loads((root / "rvme/results.json").read_text(encoding="utf-8"))
rvme = {(x["instruction"], x["case"]): x for x in data["cases"]}
assert len(rvme) == 431
exceptions = json.loads((root / "tools/rvme_model_exceptions.json").read_text(encoding="utf-8"))
finished = datetime.fromisoformat(data["finished_utc"]).astimezone(timezone(timedelta(hours=7)))
stamp = finished.strftime("%Y-%m-%d %H:%M") + " (UTC+7)"
path = vroot / "docs" / "test_cases.xlsx"
book = load_workbook(path)
s = book["Danh sách case"]
assert s["I4"].value == "Kết quả"
rtl_logs = {}
rows = []
for r in range(5, s.max_row + 1):
    name, cid = s.cell(r, 3).value, str(s.cell(r, 4).value).zfill(2)
    if name not in rtl_logs:
        logpath = root / name / (name + ".log")
        text = logpath.read_text(encoding="utf-8", errors="replace")
        states = dict(re.findall(r"=> CASE (\d+) : (PASS|FAIL)", text))
        descriptions = dict(re.findall(r"\[CASE (\d+)\] (.*)", text))
        rtl_logs[name] = states, descriptions, text
    states, descriptions, text = rtl_logs[name]
    rtl_status = states[cid]
    description = descriptions[cid]
    kind, _, description = description.partition(": ")
    s.cell(r, 5, "Normal" if kind.lower() == "normal" else "Edge")
    s.cell(r, 8, description)
    observed = rvme.get((name, cid))
    detail = "\n".join(observed["details"]) if observed else ""
    exception = exceptions.get(f"{name}:{cid}")
    reason = ""
    source = "RVME"
    if observed is None or not observed["rvme_supported"]:
        source = "Testbench"
        reason = "RVME không hỗ trợ lệnh/biến thể này."
    elif exception:
        assert exception.get("reason") and exception.get("evidence")
        source = "Testbench"
        reason = "RVME khác proposal: " + exception["reason"] + ". Bằng chứng: " + exception["evidence"]
    elif any(x in detail.lower() for x in ("rvme khong chay xong", "rvme khong do duoc")):
        source = "Testbench"
        reason = "RVME lỗi khi chạy/đo CSR; không có kết quả hợp lệ để đối chiếu."
    elif observed["status"] == "SKIP":
        source = "Chưa có"
        reason = "RVME bỏ qua case; chưa đủ căn cứ dùng nguồn khác."
    status = rtl_status if source == "Testbench" else observed["status"] if source == "RVME" else "SKIP"
    if source == "RVME" and status == "FAIL":
        reason = "Sai khác RVME và RTL; chưa xác minh nguyên nhân."
    if detail.strip():
        reason += ("\n" if reason else "") + detail.strip()
    if source == "Testbench" and rtl_status == "FAIL":
        block = re.search(r"\[CASE " + re.escape(cid) + r"\].*?(?=\[CASE |\Z)", text, re.S).group(0)
        failures = [line.strip() for line in block.splitlines() if "[FAIL]" in line]
        reason += "\nTestbench: " + (failures[0] if failures else "FAIL, xem log RTL.")
    s.cell(r, 9, status).comment = Comment(
        f"Chạy lại: {stamp}\nTestbench: {rtl_status}\nRVME: " +
        (observed["status"] if observed else "Không hỗ trợ") +
        f"\nRTL: Verify/matrix/sv/{name}/{name}.log\nRVME: Verify/matrix/sv/rvme/{name}/rvme_compare.log", "Codex")
    s.cell(r, 11, source).comment = None
    s.cell(r, 12, reason or "Khớp kết quả.").comment = None
    if name.startswith("msettile") and s.cell(r, 6).value == "C08":
        s.cell(r, 7, "Cấu hình vượt kích thước tính toán")
        s.cell(r, 10, "Lệnh cấu hình giữ nguyên giá trị trong CSR; không clamp hoặc cắt bit. Lệnh sử dụng tile kiểm tra giới hạn riêng.")
    rows.append(dict(name=name, case=cid, result=status, source=source,
                     kind=s.cell(r, 5).value, category=s.cell(r, 6).value))

assert len(rows) == 582 and len(rtl_logs) == 58
s["A2"] = f"Cập nhật từ lần chạy testbench và RVME hoàn tất {stamp}. Nguồn kết quả tại cột Đối chiếu; chi tiết tại cột Ghi chú."
s["K4"] = "Đối chiếu"
s["L4"] = "Ghi chú"
summary = book["Tổng hợp"]
summary["A2"] = f"Số liệu từ sheet Danh sách case; cập nhật {stamp}."
for r in range(5, summary.max_row + 1):
    name = summary.cell(r, 2).value
    selected = rows if name == "Tổng" else [x for x in rows if x["name"] == name]
    if not selected:
        continue
    count = Counter(x["result"] for x in selected)
    values = [len(selected), sum(x["kind"] == "Normal" for x in selected),
              sum(x["kind"] == "Edge" for x in selected), count["PASS"], count["FAIL"],
              sum(x["source"] == "RVME" for x in selected), sum(x["source"] == "Testbench" for x in selected),
              count["SKIP"], "FAIL" if count["FAIL"] else "SKIP" if count["SKIP"] else "PASS"]
    for c, value in enumerate(values, 3):
        summary.cell(r, c, value).comment = None
summary["A65"] = ""
cat = book["Hạng mục"]
for r in range(4, cat.max_row + 1):
    selected = rows if cat.cell(r, 2).value == "Tổng" else [x for x in rows if x["category"] == cat.cell(r, 1).value]
    values = [len(selected), sum(x["kind"] == "Normal" for x in selected), sum(x["kind"] == "Edge" for x in selected),
              sum(x["result"] == "FAIL" for x in selected), sum(x["source"] == "Testbench" for x in selected)]
    for c, value in enumerate(values, 5):
        cat.cell(r, c, value)
for sheet, col, start in [(s, 9, 5), (summary, 11, 5)]:
    for r in range(start, sheet.max_row + 1):
        cell = sheet.cell(r, col)
        if cell.value in ("PASS", "FAIL", "SKIP"):
            cell.fill = PatternFill("solid", fgColor={"PASS":"E2F0D9", "FAIL":"FCE4D6", "SKIP":"FFF2CC"}[cell.value])
for r in range(5, s.max_row + 1):
    s.cell(r, 12).alignment = Alignment(vertical="top", wrap_text=True)
    s.row_dimensions[r].height = max(s.row_dimensions[r].height or 30, 45)
backup = vroot / "archived" / "test_cases.before_fresh_run.xlsx"
if not backup.exists():
    copy2(path, backup)
pending = path.with_name("test_cases.refreshed.xlsx")
book.save(pending)
book.close()
check = load_workbook(pending)
assert not any("ưu tiên" in str(c.value).lower() for sheet in check for row in sheet for c in row)
counts = Counter(x["result"] for x in rows)
assert check["Tổng hợp"]["F63"].value == counts["PASS"]
assert check["Tổng hợp"]["G63"].value == counts["FAIL"]
assert check["Hạng mục"]["H25"].value == counts["FAIL"]
check.close()
pending.replace(path)
print("Updated", path, "results", dict(counts), "sources", dict(Counter(x["source"] for x in rows)))
