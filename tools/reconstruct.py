#!/usr/bin/env python3
"""Generate XP2 headers, check layouts and verify the reconstructed library."""
import argparse
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools/reconstruction"
OUT = ROOT / "target/reconstruction"


def run(tool, *args):
    print(f"Running {tool}", flush=True)
    subprocess.run([sys.executable, "-B", TOOLS / tool, *args], cwd=ROOT, check=True)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("-j", type=int, default=3, help="parallel compilation jobs")
    p.add_argument("--reuse-dwarf", action="store_true", help="reuse the pinned expanded DWARF extraction")
    p.add_argument("--headers-only", action="store_true", help="check declarations and layouts without building the archive")
    p.add_argument("--standalone", action="store_true", help="also check every header separately")
    p.add_argument("--strict-layout", action="store_true", help="fail on measured layout differences")
    args = p.parse_args()
    if args.j <= 0:
        p.error("expected a positive job count")
    jobs = ["-j", str(args.j)]
    if not args.reuse_dwarf:
        run("../classes.py", "--reconstruction")
    run("generate.py")
    run("check.py", *(["--headers-only"] if args.headers_only else []), *jobs)
    if args.standalone:
        run("standalone.py", *jobs)
    run("layout.py", *([] if args.strict_layout else ["--report-only"]))
    include = OUT / "generated/include"
    run("ast_index.py", "--umbrella", include / "XP2.hpp", "--out", OUT / "native-ast")
    run("audit.py", "--ast", OUT / "native-ast", "--declarations-only", "--out", OUT / "native-audit")
    if not args.headers_only:
        run("progress.py")


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        sys.exit(error.returncode)
