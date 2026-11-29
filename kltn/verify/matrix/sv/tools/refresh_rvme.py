"""Run inside WSL; regenerate and rerun all existing RVME cases without deleting directories."""
from concurrent.futures import ThreadPoolExecutor, as_completed
from datetime import datetime, timezone
from pathlib import Path
import json
import os
import shutil
import subprocess
import sys

base = Path.home() / "rvme_tests"
sys.path.insert(0, str(base / "tools"))
import gen_rvme
import compare_rvme

verify = Path(gen_rvme.VERIFY)
report = verify / "rvme"
report.mkdir(exist_ok=True)
started = datetime.now(timezone.utc).isoformat()
jobs = []
for name in gen_rvme.SUPPORTED:
    gen_rvme.gen_instr(name)
    meta = json.loads((base / name / "cases.json").read_text())
    for case in meta["cases"]:
        if case["rvme_supported"]:
            jobs.append((name, case["id"]))
print(f"Regenerated {len(gen_rvme.SUPPORTED)} instructions; running {len(jobs)} cases with 4 workers", flush=True)

def run(job):
    name, cid = job
    proc = subprocess.run(["bash", str(base / "tools/run_case.sh"), name, cid],
                          cwd=base, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          text=True, env={**os.environ, "TIMEOUT": "300"})
    return name, cid, proc.returncode, proc.stdout

with ThreadPoolExecutor(max_workers=4) as pool:
    futures = [pool.submit(run, job) for job in jobs]
    for done, future in enumerate(as_completed(futures), 1):
        name, cid, code, output = future.result()
        if code or output:
            with (report / "runner_messages.log").open("a") as f:
                f.write(f"{name}:{cid} runner_exit={code}\n{output}\n")
        if done % 10 == 0 or done == len(jobs):
            print(f"Completed {done}/{len(jobs)}; latest {name}:{cid}", flush=True)

records = []
totals = {"PASS": 0, "FAIL": 0, "SKIP": 0}
for name in gen_rvme.SUPPORTED:
    directory = base / name
    meta = json.loads((directory / "cases.json").read_text())
    rtl = gen_rvme.parse_trace(meta["rtl_trace"])
    compare_rvme.compare_instr(name)
    dest = report / name
    dest.mkdir(exist_ok=True)
    for filename in ("cases.json", "rvme_compare.log"):
        shutil.copy2(directory / filename, dest / filename)
    for case in meta["cases"]:
        path = directory / "results" / f"case_{case['id']}.out"
        status, detail = compare_rvme.compare_case(case, rtl[case["id"]], str(path))
        records.append(dict(instruction=name, case=case["id"], status=status,
                            details=detail, rvme_supported=case["rvme_supported"]))
        totals[status] += 1
shutil.copy2(base / "README.md", report / "rvme_README.md")
(report / "results.json").write_text(json.dumps(dict(started_utc=started,
    finished_utc=datetime.now(timezone.utc).isoformat(), totals=totals, cases=records),
    ensure_ascii=False, indent=2), encoding="utf-8")
print("RVME refresh complete:", totals, flush=True)
