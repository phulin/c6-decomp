#!/usr/bin/env python3
"""Generate and check native XP2 headers, audit production and stage verified methods."""
import argparse
import filecmp
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
TOOLS = ROOT / "tools/reconstruction"
OUT = ROOT / "target/reconstruction"


def run(tool, *args):
    print(f"Running {tool}", flush=True)
    subprocess.run([sys.executable, "-B", TOOLS / tool, *args], cwd=ROOT, check=True)


def publish(stage, dest):
    """Reuse identical sources so Ninja only rebuilds changed batches.

    Publish the manifest last. The consumer reads only files named in it.
    """
    files = sorted((stage / "src").rglob("*.cpp")) + [stage / "ports.jsonl"]
    for path in files:
        target = dest / path.relative_to(stage)
        if not target.resolve().is_relative_to(dest.resolve()):
            raise ValueError(f"staging path escapes destination {target}")
        if target.exists() and filecmp.cmp(path, target, shallow=False):
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        path.replace(target)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("-j", type=int, default=3, help="parallel compilation and indexing jobs")
    p.add_argument("--reuse-dwarf", action="store_true", help="reuse the pinned expanded DWARF extraction")
    p.add_argument("--source-ast", type=Path, help="use a production AST index from this exact source revision")
    p.add_argument("--headers-only", action="store_true", help="stop before production audit and port staging")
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
    if args.headers_only:
        return
    ast = args.source_ast.resolve() if args.source_ast else OUT / "source-ast"
    if not args.source_ast:
        run("ast_index.py", "--out", ast, *jobs)
    run("audit.py", "--ast", ast, "--out", OUT / "audit")
    with TemporaryDirectory(dir=OUT) as work:
        stage = Path(work) / "ports"
        run("port.py", "--audit", OUT / "audit", "--include", include, "--out", stage)
        publish(stage, OUT / "ports")
    run("migrate.py", "--source-ast", ast, *jobs)


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        sys.exit(error.returncode)
