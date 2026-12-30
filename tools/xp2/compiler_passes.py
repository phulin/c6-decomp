"""Capture selected Clang 6 passes for an XP2 Linux target function."""
import argparse
import csv
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/reconstruction"))

from compiler_passes import STAGES, snapshots
import build_linux


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rva", type=lambda value: hex(int(value, 0)),
                        help="Linux XP2 RVA from data/ports.tsv")
    parser.add_argument("--source", "--trial", dest="source_override", type=Path,
                        help="compile this trial source instead of the mapped source")
    parser.add_argument("--stage", choices=STAGES, action="append",
                        help="repeat to print selected stages in pipeline order")
    args = parser.parse_args()

    ports = ROOT / "data/ports.tsv"
    with ports.open() as stream:
        row = next((entry for entry in csv.DictReader(stream, delimiter="\t")
                    if entry["rva"] == args.rva), None)
    if row is None:
        parser.error(f"{args.rva} is not registered in {ports}")

    source = args.source_override.resolve() if args.source_override else ROOT / row["output"]
    if not source.is_file():
        parser.error(f"source file does not exist: {source}")
    name = row["linkage"]
    stages = args.stage or ["ir", "isel", "greedy", "physical", "late"]
    command = [*build_linux.FLAGS,
               "-mllvm", "-filter-print-funcs=" + name,
               "-mllvm", "-print-before-all",
               "-S", str(source), "-o", "/dev/null"]

    print(f"XP2 RVA {args.rva}: {name}", file=sys.stderr)
    print(f"source: {source}", file=sys.stderr)
    with subprocess.Popen(command, stderr=subprocess.PIPE, text=True,
                          errors="replace") as proc:
        sections = dict(snapshots(proc.stderr, stages))
    if proc.returncode:
        raise SystemExit(f"Clang failed for {source} (exit {proc.returncode})")
    for stage in stages:
        marker = "@" + name + "(" if stage == "ir" else "Machine code for function " + name + ":"
        if marker not in sections.get(stage, ""):
            raise SystemExit(f"No {stage} dump for {name}; check the source and symbol mapping.")
    for stage in stages:
        print(f"=== {args.rva} {stage} | before {STAGES[stage]} ===")
        print(sections[stage].rstrip())


if __name__ == "__main__":
    main()
