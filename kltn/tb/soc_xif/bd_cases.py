#!/usr/bin/env python3
"""Test cases for the Vivado simulation of the real SoC block design (tb/soc_xif/tb_soc_xif_bd.sv,
fpga/soc_xif/tcl/sim_soc_xif.tcl), with the iverilog run of tb_soc_image.sv as the reference.

  prepare   run fpga/soc_xif/sw/soc_host.py on the RTL (as host_sim.py) and keep every run:
            <case>/imem.hex, dmem.hex (what the PS writes through the AXI BRAM Controllers),
            max_cycles, snap.txt (reference snapshot). Writes the case lists
              cases_behav.txt    every case (behavioral simulation of the block design, full
                                 memory load and read-back); above BEHAV_FULL_MAX cases only the
                                 fixed ones + the first 20 rnd and 10 rndmix cases
              cases_mass.txt     every case (stage mass: behavioral, +sparse load, e.g. 1000 cases)
              cases_netlist.txt  4 short cases (post-implementation netlist simulation, slow)
            one line per case: <name> <dir relative to the list> <max_cycles> <done|timeout> <irq 0|1>
            irq 1: the block design testbench waits on the irq pin (IRQ_EN set) instead of polling.
  compare <tag> [list]
            compare <case>/snap_<tag>.txt (written by the block design testbench) with snap.txt.
            CYCLES and PC are skipped for timeout cases (the core keeps running), IRQ_EN for irq
            cases, PC may differ by up to 12 bytes (continuous fetch past jal x0,0).
            Cases with expect.txt (sw/matrix programs) also check the matrix C words in DMEM
            against the Python golden model of scripts/run_matrix_sw.py, in prepare (iverilog
            SoC run) and in compare (block design run).
            Output: BD_COMPARE_PASS / BD_COMPARE_FAIL.
  pending <tag> [list]
            cases_<tag>_todo.txt = the cases of the list without a finished snap_<tag>.txt.
            prepare keeps the snapshots of cases whose imem/dmem/max_cycles did not change
            (--fresh drops them), so a stopped stage resumes with only the cases still to run.

  python3 tb/soc_xif/bd_cases.py prepare
  python3 tb/soc_xif/bd_cases.py compare behav
  python3 tb/soc_xif/bd_cases.py pending mass
Work folder: tb/soc_xif/build/bd_cases/ (or --work).
"""
import argparse
import re
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
KLTN = HERE.parents[1]
sys.path.insert(0, str(HERE))
import host_sim  # noqa: E402
from host_sim import H  # noqa: E402

JAL_BACK4 = 0xFFDFF06F            # jal x0, -4
NETLIST_CASES = ("demo_1", "watchdog", "i8_user4x4", "mix_f32_4x4x4")
BEHAV_FULL_MAX = 80               # more cases: cases_behav.txt keeps a subset, cases_mass.txt all


def read_expect(path):
    """expect.txt of scripts/run_matrix_sw.py -> {DMEM word index: value}: golden matrix C
    (tag C) and, for the mixed scalar FPU + matrix cases, the scalar FP results (tag S)."""
    res = {}
    for line in path.read_text().splitlines():
        t = line.split()
        if len(t) == 3 and t[0] in ("C", "S"):
            res[int(t[1], 16) >> 2] = int(t[2], 16)
    return res


def check_golden(dmem, exp):
    """(ok, message) for the C words of a snapshot's DMEM against the golden model."""
    bad = sorted(i for i in exp if dmem.get(i, 0) != exp[i])
    if not bad:
        return True, f"golden C {len(exp)}/{len(exp)} words equal"   # (C and S words)
    i = bad[0]
    return False, (f"golden C: {len(bad)}/{len(exp)} words wrong, first 0x{4 * i:05x}: "
                   f"0x{dmem.get(i, 0):08x}, expected 0x{exp[i]:08x}")


def matrix_dirs(choice):
    """Case folders of sw/matrix: the given tags, else run_matrix_sw.py's build (core_matrix_xif if
    built, else core_matrix) followed by run_matrix_ops.py's build of the same design, if built."""
    base = KLTN / "sim" / "build" / "matrix_sw"
    if choice:
        return [base / c for c in choice]
    dut = "core_matrix_xif" if (base / "core_matrix_xif").is_dir() else "core_matrix"
    return [base / dut] + ([base / f"ops_{dut}"] if (base / f"ops_{dut}").is_dir() else [])


CASE_FILES = ("imem.hex", "dmem.hex", "max_cycles")


def keep_snapshots(work):
    """{case: (inputs, {snap_<tag>.txt: bytes})} of the block design runs in an existing work folder,
    so that prepare can give them back to the cases whose inputs did not change (resume)."""
    keep = {}
    if work.is_dir():
        for d in work.iterdir():
            snaps = {p.name: p.read_bytes() for p in d.glob("snap_*.txt")} if d.is_dir() else {}
            if snaps and all((d / f).is_file() for f in CASE_FILES):
                keep[d.name] = (b"".join((d / f).read_bytes() for f in CASE_FILES), snaps)
    return keep


def snap_done(path):
    """True when a block design snapshot exists and was written to the end (resume: no rerun)."""
    return path.is_file() and read_snap(path)["end"] is not None


def prepare(work, max_cycles, mdirs, mass_max=0, fresh=False):
    keep = {} if fresh else keep_snapshots(work)
    if work.exists():
        shutil.rmtree(work)
    runs = work / "runs"
    soc = host_sim.SimSoc(host_sim.build(work), runs)
    cases = []                          # (name, run number, kind, irq)

    def take(name, kind, irq):
        cases.append((name, soc.nrun, kind, irq))

    # 1. soc_host.py demo: int8 GEMM, 3 data sets (the first one also with the irq pin)
    for k in range(3):
        if not H.demo(soc, 1, 1 + k, max_cycles):
            sys.exit(f"demo data set {k + 1} fails on the RTL")
        take(f"demo_{k + 1}", "done", 1 if k == 0 else 0)
    # 2. watchdog: endless loop, MAX_CYCLES = 10000 -> timeout (IRQ_STATUS bit 1); irq pin
    soc.load({0: H.e_addi(1, 1, 1), 1: JAL_BACK4})
    res = soc.run(10_000)
    soc.stop()
    if not res["timeout"] or res["done"]:
        sys.exit(f"watchdog case: IRQ_STATUS {res['irq_status']}, expected timeout")
    take("watchdog", "timeout", 1)
    # 3. C programs of sw/matrix (scripts/run_matrix_sw.py [--xif] [--random N] [--random-mix N],
    #    scripts/run_matrix_ops.py --xif --random N), when built
    golden, extra = {}, []              # extra: cases of the second and later folders
    for k, mdir in enumerate(mdirs):
        print(f"sw/matrix cases from {mdir}")
        for d in sorted(p for p in mdir.glob("*") if (p / "mem.hex").is_file() and (p / "sim.log").is_file()):
            if any(c[0] == d.name for c in cases):
                sys.exit(f"case name {d.name} of {mdir} is already taken")
            if not H.run_image(soc, d / "mem.hex", d / "sim.log", None, max_cycles, d.name):
                sys.exit(f"matrix_sw case {d.name} fails on the RTL")
            take(d.name, "done", 0)
            if k:
                extra.append(d.name)
            if (d / "expect.txt").is_file():
                golden[d.name] = d / "expect.txt"
    if not any(c[0] == "i8_user4x4" for c in cases):
        print(f"NOTE: no sw/matrix cases in {mdirs[0]} (python3 scripts/run_matrix_sw.py --xif builds them)")

    for name, n, kind, irq in cases:
        src = runs / f"run{n:03d}"
        dst = work / name
        dst.mkdir()
        for f in ("imem.hex", "dmem.hex", "max_cycles", "snap.txt"):
            shutil.copy(src / f, dst / f)
        if name in golden:
            shutil.copy(golden[name], dst / "expect.txt")
            ok, m = check_golden(read_snap(dst / "snap.txt")["dmem"], read_expect(dst / "expect.txt"))
            print(f"  {name}: iverilog SoC run, {m}")
            if not ok:
                sys.exit(f"matrix_sw case {name}: the RTL SoC run does not match the golden model")
    shutil.rmtree(runs)
    ng = len(golden)
    print(f"golden C (Python model) checked on the iverilog SoC run: {ng} case(s)"
          + ("" if ng else " - none: build them with python3 scripts/run_matrix_sw.py --xif"))

    # block design snapshots of an earlier prepare, for cases whose inputs are unchanged (resume)
    kept, dropped = {}, 0
    for name, _, _, _ in cases:
        if name in keep:
            inputs, snaps = keep[name]
            if b"".join((work / name / f).read_bytes() for f in CASE_FILES) != inputs:
                dropped += 1
                continue
            for fname, data in snaps.items():
                (work / name / fname).write_bytes(data)
            kept[name] = set(snaps)
    if keep:
        tags = sorted({f for s in kept.values() for f in s})
        print(f"kept the block design snapshots of {len(kept)} unchanged case(s) ({', '.join(tags) or '-'}); "
              f"{dropped} case(s) changed, {len(keep) - len(kept) - dropped} no longer built "
              "(--fresh discards them all)")
    mass_done = {n for n in kept if snap_done(work / n / "snap_mass.txt")}

    def write_list(fname, names):
        lines = [f"{name} {name} {(work / name / 'max_cycles').read_text().split()[0]} {kind} {irq}"
                 for name, _, kind, irq in cases if name in names]
        (work / fname).write_text("\n".join(lines) + "\n")
        return len(lines)

    every = [c[0] for c in cases]
    if len(every) > BEHAV_FULL_MAX:
        # many cases: full-load behav run on the fixed cases + the first random ones + the first
        # 2 cases of each kernel of the other folders (ew, mac, misc of run_matrix_ops.py); all in mass
        fixed = [n for n in every if not n.startswith("rnd") and n not in extra]
        rnd = [n for n in every if n.startswith("rnd") and not n.startswith("rndmix")][:20]
        rmix = [n for n in every if n.startswith("rndmix")][:10]
        per_kernel = {}
        for n in extra:
            per_kernel.setdefault(re.match(r"[a-z]*", n).group(), []).append(n)
        ops = [n for v in per_kernel.values() for n in v[:2]]
        behav = [n for n in every if n in set(fixed + rnd + rmix + ops)]
    else:
        behav = every
    nb = write_list("cases_behav.txt", behav)
    if mass_max and len(every) > mass_max:
        # the behav subset and the cases already run in an earlier mass stage (resume), then random
        # cases spread over the rest of the list
        pick = set(behav[:mass_max]) | set(sorted(mass_done)[:max(0, mass_max - len(behav))])
        rest = [n for n in every if n not in pick]
        k = max(0, mass_max - len(pick))
        pick |= {rest[i * len(rest) // k] for i in range(k)} if k else set()
        mass = [n for n in every if n in pick]
    else:
        mass = every
    nm = write_list("cases_mass.txt", mass)
    nn = write_list("cases_netlist.txt", NETLIST_CASES)
    print(f"\n{nb} cases in {work / 'cases_behav.txt'}, {nm} in {work / 'cases_mass.txt'}, "
          f"{nn} in {work / 'cases_netlist.txt'}")
    print("BD_CASES_READY")


def read_snap(path):
    s = {"irq": None, "pre": {}, "post": {}, "mreg": {}, "dmem": {}, "end": None}
    for line in path.read_text().splitlines():
        t = line.split()
        if not t:
            continue
        if t[0] == "IRQ":
            s["irq"] = int(t[1])
        elif t[0] == "REG":
            s[t[1]][int(t[2])] = int(t[3])
        elif t[0] == "MREG":
            s["mreg"][tuple(map(int, t[1:4]))] = int(t[4])
        elif t[0] == "DMEM":
            s["dmem"][int(t[1])] = int(t[2])
        elif t[0] == "END":
            s["end"] = t[1]
    return s


REG_NAMES = {0x00: "CTRL", 0x04: "STATUS", 0x08: "CYCLES", 0x0C: "PC", 0x10: "MTILEM", 0x14: "MTILEN",
             0x18: "MTILEK", 0x1C: "MDONE_CNT", 0x20: "MREG_SEL", 0x24: "MREG_DATA", 0x28: "ID",
             0x2C: "IRQ_EN", 0x30: "IRQ_STATUS", 0x34: "EXIT_CODE", 0x38: "MAX_CYCLES", 0x3C: "CONFIG"}


def compare_case(d, tag, max_cycles, kind, irq):
    """Returns (ok, list of messages)."""
    got_f = d / f"snap_{tag}.txt"
    if not got_f.is_file():
        return False, [f"no {got_f.name} (block design simulation did not reach this case)"]
    ref, got = read_snap(d / "snap.txt"), read_snap(got_f)
    msg = []
    if got["end"] != "ok":
        return False, [f"block design run ended '{got['end']}'"]
    if ref["irq"] != got["irq"]:
        msg.append(f"IRQ_STATUS before W1C: {got['irq']}, reference {ref['irq']}")
    skip = set()
    if kind == "timeout":
        skip |= {0x08, 0x0C}
        for ph in ("pre", "post"):
            if got[ph].get(0x08, 0) < max_cycles:
                msg.append(f"REG {ph} CYCLES {got[ph].get(0x08)} < MAX_CYCLES {max_cycles}")
    if irq:
        skip.add(0x2C)
    for ph in ("pre", "post"):
        for off in range(0, 64, 4):
            if off in skip:
                continue
            a, b = got[ph].get(off), ref[ph].get(off)
            if off == 0x0C and a is not None and b is not None and abs(a - b) <= 12:
                continue
            if a != b:
                msg.append(f"REG {ph} {REG_NAMES[off]}: 0x{a if a is not None else 0:08x}, "
                           f"reference 0x{b if b is not None else 0:08x}")
    bad_m = [k for k in ref["mreg"] if ref["mreg"][k] != got["mreg"].get(k)]
    if bad_m:
        k = bad_m[0]
        msg.append(f"MREG: {len(bad_m)}/128 beats differ, first id {k[0]} row {k[1]} beat {k[2]}: "
                   f"0x{got['mreg'].get(k, 0):08x}, reference 0x{ref['mreg'][k]:08x}")
    keys = set(ref["dmem"]) | set(got["dmem"])
    bad_d = sorted(i for i in keys if ref["dmem"].get(i, 0) != got["dmem"].get(i, 0))
    if bad_d:
        i = bad_d[0]
        msg.append(f"DMEM: {len(bad_d)} words differ, first 0x{4 * i:05x}: 0x{got['dmem'].get(i, 0):08x}, "
                   f"reference 0x{ref['dmem'].get(i, 0):08x}")
    info = (f"CYCLES {got['pre'].get(0x08)}, MDONE {got['pre'].get(0x1C)}, EXIT {got['pre'].get(0x34)}, "
            f"{len(got['dmem'])} non-zero DMEM words")
    if (d / "expect.txt").is_file():
        ok_g, mg = check_golden(got["dmem"], read_expect(d / "expect.txt"))
        if ok_g:
            info += f"; {mg}"
        else:
            msg.append(mg)
    return not msg, msg or [info]


def compare(work, tag, list_name):
    lst = work / (list_name or f"cases_{tag if tag in ('netlist', 'mass') else 'behav'}.txt")
    ok_all, n = True, 0
    for line in lst.read_text().splitlines():
        t = line.split()
        if len(t) < 5:
            continue
        name, rel, max_cycles, kind, irq = t[0], t[1], int(t[2]), t[3], int(t[4])
        ok, msgs = compare_case(work / rel, tag, max_cycles, kind, irq)
        n += 1
        ok_all &= ok
        print(f"{name:16s} {'PASS' if ok else 'FAIL'}  {msgs[0]}")
        for m in msgs[1:]:
            print(f"{'':16s}       {m}")
    if n == 0:
        print(f"no cases in {lst}")
        ok_all = False
    print(f"BD_COMPARE_{'PASS' if ok_all else 'FAIL'} ({tag}, {n} cases)")
    return ok_all


def pending(work, tag, list_name):
    """cases_<tag>_todo.txt: the cases of the list without a finished snap_<tag>.txt (resume after
    a stopped run; prepare keeps the snapshots of unchanged cases). Prints PENDING <n> <total>."""
    lst = work / (list_name or f"cases_{tag if tag in ('netlist', 'mass') else 'behav'}.txt")
    lines = [ln for ln in lst.read_text().splitlines() if len(ln.split()) >= 5]
    todo = [ln for ln in lines if not snap_done(work / ln.split()[1] / f"snap_{tag}.txt")]
    out = work / f"cases_{tag}_todo.txt"
    out.write_text("".join(ln + "\n" for ln in todo))
    print(f"{len(lines) - len(todo)} of {len(lines)} cases of {lst.name} already have snap_{tag}.txt; "
          f"{len(todo)} to run in {out}")
    print(f"PENDING {len(todo)} {len(lines)}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=("prepare", "compare", "pending"))
    ap.add_argument("tag", nargs="?", default="behav")
    ap.add_argument("list", nargs="?", help="case list file name in the work folder (compare, pending)")
    ap.add_argument("--work", type=Path, default=HERE / "build" / "bd_cases")
    ap.add_argument("--max-cycles", type=int, default=1_000_000)
    ap.add_argument("--mass-max", type=int, default=0, metavar="N",
                    help="prepare: at most N cases in cases_mass.txt (default 0: every case)")
    ap.add_argument("--matrix", nargs="+", default=None, metavar="TAG",
                    help="tags of the sw/matrix builds in sim/build/matrix_sw/ (default core_matrix_xif if built, "
                         "else core_matrix, then ops_<that> of run_matrix_ops.py if built)")
    ap.add_argument("--fresh", action="store_true",
                    help="prepare: drop the block design snapshots of earlier runs (default: unchanged cases "
                         "keep them, so a stopped mass stage resumes where it stopped)")
    a = ap.parse_args()
    if a.cmd == "prepare":
        prepare(a.work.resolve(), a.max_cycles, matrix_dirs(a.matrix), a.mass_max, a.fresh)
    elif a.cmd == "pending":
        pending(a.work.resolve(), a.tag, a.list)
    else:
        sys.exit(0 if compare(a.work.resolve(), a.tag, a.list) else 1)


if __name__ == "__main__":
    main()
