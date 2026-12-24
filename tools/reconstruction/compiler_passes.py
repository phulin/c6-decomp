"""Show selected Clang 6 pass inputs for a registered XP2 function."""
import argparse
import csv
from pathlib import Path
import re
import subprocess
import sys

from match_build import DEFAULT_PROFILE, PROFILES, ROOT, TREE, compiler_options, source_contexts

# Clang 6 accepts -print-before-all with an exact function filter. Several
# machine passes are unavailable by individual name in this distribution.
STAGES = {
    "ir": "Safe Stack instrumentation pass",
    "isel": "Expand ISel Pseudo-instructions",
    "locals": "Merge disjoint stack slots",
    "cmov": "X86 cmov Conversion",
    "copies": "Simple Register Coalescing",
    "schedule": "Machine Instruction Scheduler",
    "greedy": "Greedy Register Allocator",
    "rewrite": "Virtual Register Rewriter",
    "physical": "Stack Slot Coloring",
    "frame": "Prologue/Epilogue Insertion & Frame Finalization",
    "fold": "Control Flow Optimizer",
    "layout": "Branch Probability Basic Block Placement",
    "late": "Implement the 'patchable-function' attribute",
}
HEADER = re.compile(r"^(?:# )?\*\*\* IR Dump Before (.+?) \*\*\*")


def snapshots(lines, stages):
    """Keep a single selected section in memory, even for large input files."""
    wanted = {STAGES[stage]: stage for stage in stages}
    current = None
    for line in lines:
        header = HEADER.match(line)
        if header:
            if current:
                yield current, "".join(body)
            current = wanted.get(header[1])
            body = []
        elif current:
            body.append(line)
        elif 'error:' in line or 'warning:' in line or 'LLVM ERROR' in line:
            print(line, end="", file=sys.stderr)
    if current:
        yield current, "".join(body)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rva", type=lambda v: hex(int(v, 0)))
    parser.add_argument("--tree", type=Path, default=TREE)
    parser.add_argument("--profile", choices=PROFILES, default=DEFAULT_PROFILE,
                        help=f"match the compiler options for this profile (default {DEFAULT_PROFILE})")
    parser.add_argument("--stage", choices=STAGES, action="append",
                        help="repeat to print multiple stages in pipeline order")
    args = parser.parse_args()
    with (ROOT / "native/ports.tsv").open() as f:
        row = next((r for r in csv.DictReader(f, delimiter="\t") if r["rva"] == args.rva), None)
    if not row:
        parser.error("expected an RVA registered in native/ports.tsv")
    name = row["linkage"]
    source = ROOT / "native" / row["output"]
    stages = args.stage or ["ir", "isel", "greedy", "physical", "late"]
    _, context = next(source_contexts([source], args.tree))
    command = [*compiler_options(args.tree), *PROFILES[args.profile], *context,
               "-mllvm", "-filter-print-funcs=" + name, "-mllvm", "-print-before-all",
               "-S", str(source), "-o", "/dev/null"]
    # Buffer selected stages until the compilation succeeds. No matcher object
    # or Ninja manifest is written by this diagnostic.
    with subprocess.Popen(command, stderr=subprocess.PIPE, text=True, errors="replace") as proc:
        sections = dict(snapshots(proc.stderr, stages))
    if proc.returncode:
        raise SystemExit(f"Clang failed for {source} (exit {proc.returncode})")
    for stage in stages:
        marker = "@" + name + "(" if stage == "ir" else "Machine code for function " + name + ":"
        if marker not in sections.get(stage, ""):
            raise SystemExit(f"No {stage} dump for {name}. Check emission and the selected tree.")
    for stage, body in sections.items():
        print(f"=== {args.rva} {stage} | before {STAGES[stage]} ===")
        print(body.rstrip())


if __name__ == "__main__":
    main()
