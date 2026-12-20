"""Check each generated declaration header in isolation with Clang 6."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shlex
import subprocess

from eastl_flags import eastl_flags

ROOT = Path(__file__).resolve().parents[2]


def quote(path):
    return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def check(tree, build, jobs, functions_only=False, sources=False):
    if jobs < 1:
        raise SystemExit("Expected a positive job count")
    tree = tree.resolve()
    build = build.resolve()
    if not (build / "build.ninja").is_file():
        raise SystemExit("Configure target/cpp in Debug mode first (see AGENTS.md)")
    include = tree / "include"
    with (tree / "declarations.jsonl").open() as rows:
        headers = sorted({row["header"] for row in map(json.loads, rows)
                          if not functions_only or row["kind"] == "functions"})
    if sources:
        source = ROOT / "native/src"
        headers = sorted(str(p.relative_to(source)) for p in source.rglob("*.cpp"))
    if not headers:
        raise SystemExit("No declaration headers found")
    wrapper = Path(__file__).with_name("clang6.sh").resolve()
    flags = eastl_flags(build)
    if sources:
        flags.append("-I" + str(source))
    options = shlex.join([str(wrapper), *flags, "-I" + str(include),
                          "-ferror-limit=0",
                          "-fno-color-diagnostics", "-Wno-pragma-once-outside-header"])
    options = options.replace("$", "$$")
    compiler = os.environ.get("C6_CLANG6_ROOT") or ROOT / "target/clang6/root"
    # Keep isolated Ninja logs and stamps per tree/compiler. A separate -f file
    # sharing the main logs can discard unrelated dependency records on compaction.
    key = hashlib.sha256(os.fsencode(tree) + b"\0" + os.fsencode(compiler)).hexdigest()[:16]
    output = Path("standalone") / (key + ("-src" if sources else ""))
    (build / output).mkdir(parents=True, exist_ok=True)
    pch = output / "Libraries.pch"
    lines = [f"""builddir = {output}
rule libraries
  command = {options} -x c++-header -MD -MF $out.d -MT $out $in -o $out
  depfile = $out.d
  deps = gcc
  description = Precompiling Libraries.hpp
rule standalone
  command = {options} $prefix -x c++ -fsyntax-only $depflags -MF $out.d -MT $out $in && touch $out
  depfile = $out.d
  deps = gcc
  description = Checking $in
build {pch}: libraries {quote(include / 'Libraries.hpp')} | {quote(wrapper)}
"""]
    prefix = b'#pragma once\n\n#include "Libraries.hpp"\n'
    for header in headers:
        if Path(header).is_absolute() or ".." in Path(header).parts or "\n" in header:
            raise SystemExit(f"Invalid declaration header path {header!r}")
        src = (source if sources else include) / header
        # Force a PCH only if it exactly matches the header's first include.
        shadow = src.parent != include and (src.parent / "Libraries.hpp").exists()
        with src.open("rb") as stream:
            if sources:
                # The first included native declaration must itself start
                # with Libraries.hpp. Avoid making missing includes invisible.
                line = stream.readline().decode().strip()
                name = line.removeprefix('#include "').removesuffix('"')
                first = include / name
                precompile = False
                if line.startswith('#include "') and first.is_file() and not (src.parent / name).exists():
                    with first.open("rb") as f:
                        precompile = f.read(len(prefix)) == prefix
            else:
                precompile = not shadow and stream.read(len(prefix)) == prefix
        stamp = output / (hashlib.sha256(header.encode()).hexdigest() + ".stamp")
        edge = f"build {stamp}: standalone {quote(src)} | {quote(wrapper)}"
        if precompile:
            # Libraries.pch tracks the standard and EASTL headers with -MD.
            edge += f" {pch}\n  prefix = -include-pch {pch}\n  depflags = -MMD"
        else:
            edge += "\n  depflags = -MD"
        lines.append(edge)
    manifest = build / output / "headers.ninja"
    content = "\n".join(lines) + "\n"
    if not manifest.exists() or manifest.read_text() != content:
        manifest.write_text(content)
    print(f"Checking {len(headers)} " + ("sources" if sources else "declaration headers"), flush=True)
    return subprocess.call(["ninja", "-C", build, "-f", manifest, "-j", str(jobs), "-k", "0"])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--tree", type=Path, default=ROOT / "target/reconstruction/generated")
    parser.add_argument("--build", type=Path, default=ROOT / "target/cpp")
    parser.add_argument("-j", "--jobs", type=int, default=3)
    parser.add_argument("--functions-only", action="store_true", help="check namespace function headers only")
    parser.add_argument("--sources", action="store_true", help="check native .cpp files individually")
    args = parser.parse_args()
    raise SystemExit(check(args.tree, args.build, args.jobs, args.functions_only, args.sources))
