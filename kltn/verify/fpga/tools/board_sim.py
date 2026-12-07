#!/usr/bin/env python3
r"""board_sim: chay CHINH board/fpga_run.py tren RTL thay vi board, de thu script board truoc khi len Kria.

Bus cua board (soc_host.Soc qua /dev/mem) duoc thay bang SimSoc cua repo
(kltn/tb/soc_xif/host_sim.py + tb_soc_image.sv): moi lan PS ghi CTRL = 1 la 1 lan mo phong ca chuong
trinh voi noi dung IMEM / DMEM PS da ghi, cac thanh ghi / MREG / DMEM doc sau do lay tu anh chup.
SimSoc khong mo phong thao tac cua PS trong luc core dang chay, nen bo qua t08_host_mreg va t09_reset
(2 test nay da duoc kiem bang tb/tb_fpga_soc.sv trong build_fpga.py).

  python Verify\fpga\tools\board_sim.py                       # moi test tru t08 / t09
  python Verify\fpga\tools\board_sim.py --only madd.w.mm sys58 i8_8x8x8
Ket qua: build/board_sim/ (report.txt, results.json, log tung test) - phai giong sim_report.txt.
"""
import argparse
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
BOARD = os.path.join(ROOT, "board")
sys.path.insert(0, os.path.join(os.path.dirname(ROOT), "matrix", "ctest", "tools"))
import run_ctests as R  # noqa: E402

SKIP = {"t08_host_mreg", "t09_reset"}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--only", nargs="+")
    ap.add_argument("--scenario", nargs="+", default=["matrix_insn", "rv32if_insn", "xif", "system", "gemm_speedup"])
    a = ap.parse_args()
    tools = R.Tools()
    os.environ["PATH"] = tools.env["PATH"]                   # SimSoc goi "vvp" theo ten
    sys.path.insert(0, os.path.join(R.REPO, "tb", "soc_xif"))
    import host_sim                                         # noqa: E402  (import soc_host cua repo)
    sys.path.insert(0, BOARD)
    import fpga_run                                         # noqa: E402

    work = os.path.join(ROOT, "build", "board_sim")
    os.makedirs(work, exist_ok=True)
    vvp = os.path.join(work, "tb_soc_image.vvp")
    r = subprocess.run([tools.iverilog, "-g2012", "-s", "tb_soc_image", "-o", vvp] + host_sim.sources(),
                       capture_output=True, text=True, env=tools.env)
    if r.returncode:
        sys.exit("bien dich tb_soc_image loi:\n" + r.stdout + r.stderr)
    from pathlib import Path
    soc = host_sim.SimSoc(Path(vvp), Path(work) / "runs")
    man = json.load(open(os.path.join(BOARD, "manifest.json")))
    names = a.only or [n for k in a.scenario for n in man.get(k, []) if n not in SKIP]
    argv = ["--out", work, "--scenario"] + a.scenario + ["--only"] + names
    sys.exit(fpga_run.main(argv, soc=soc, where="SimSoc (RTL thay board)"))


if __name__ == "__main__":
    main()
