"""Check the declaration tree and optionally compile staged bodies with Clang 6."""
import argparse
from collections import Counter
import json
from pathlib import Path
import shlex
import subprocess

ROOT = Path(__file__).resolve().parents[2]


def quote(path):
    return str(path).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")


def update(path, text):
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def port_sources(ports):
    paths = set()
    expected = {}
    with (ports / "ports.jsonl").open() as stream:
        for row in map(json.loads, stream):
            if row["status"] == "staged":
                path = (ports / row["output"]).resolve()
                if not path.is_relative_to((ports / "src").resolve()) or path.suffix != ".cpp":
                    raise ValueError(f"invalid staged source path {path}")
                name = row["linkage"]
                if not name or name in expected:
                    raise ValueError(f"missing or duplicate expected linkage {name!r}")
                expected[name] = row["rva"]
                paths.add(path)
    if not paths:
        raise ValueError("no staged sources")
    return sorted(paths), expected


def verify_symbols(archive, expected):
    # One strong definition per XP2 symbol. The compiler can emit additional
    # definitions such as multiple destructor variants and weak inline bodies.
    output = subprocess.check_output(["nm", "-g", "--defined-only", archive], text=True)
    found = Counter(words[-1] for line in output.splitlines()
                    if len(words := line.split()) == 3 and words[-2] == "T")
    errors = [dict(rva=rva, linkage=name, count=found[name]) for name, rva in expected.items()
              if found[name] != 1]
    update(archive.with_suffix(".symbols.json"),
           json.dumps(dict(expected=len(expected), errors=errors), indent=2) + "\n")
    if errors:
        raise ValueError(f"{len(errors)} linkage failures, first {errors[0]}")
    print(f"Verified {len(expected)} unique XP2 symbols in {archive}")


def check(tree, build, ports=None, jobs=3):
    if not (build / "build.ninja").exists():
        raise SystemExit("Configure the existing target/cpp Debug build first (see AGENTS.md)")
    tree, build = tree.resolve(), build.resolve()
    wrapper = Path(__file__).with_name("clang6.sh").resolve()
    flags = (build / "eastl-probe-flags.txt").read_text().splitlines()
    options = shlex.join([str(wrapper), *flags, "-I" + str(tree / "include"), "-DEASTL_NAME_ENABLED=1",
                          "-ferror-limit=0", "-fno-color-diagnostics", "-x", "c++"])
    manifest = build / "reconstruction.ninja"
    src = tree / "include/XP2.hpp"
    work = build / "reconstruction"
    work.mkdir(exist_ok=True)
    # Keep both Ninja logs independent of the CMake library.
    ninja = f"""builddir = reconstruction
compiler = {options.replace('$', '$$')}
rule declarations
  command = $compiler -fsyntax-only -Wno-pragma-once-outside-header -MD -MF $out.d -MT $out $in && touch $out
  depfile = $out.d
  deps = gcc
  description = Checking native declarations with Clang 6 and libc++ in C++17 mode
rule object
  command = $compiler -fPIC -MD -MF $out.d -MT $out -c $in -o $out
  depfile = $out.d
  deps = gcc
  description = Compiling $in
rule archive
  command = ar rcs $out.$$$$.tmp $in && mv $out.$$$$.tmp $out
  description = Archiving $out
build reconstruction/XP2.stamp: declarations {quote(src)} | {quote(wrapper)}
"""
    targets = ["reconstruction/XP2.stamp"]
    if ports:
        objects = []
        paths, expected = port_sources(ports)
        for i in range(0, len(paths), 60):
            name = f"batch_{i // 60}"
            update(work / (name + ".cpp"), "".join(f'#include "{p}"\n' for p in paths[i:i + 60]))
            obj = f"reconstruction/{name}.o"
            objects.append(obj)
            ninja += f"build {obj}: object reconstruction/{name}.cpp | {quote(wrapper)}\n"
        targets.append("reconstruction/libxp2.a")
        ninja += f"build {targets[-1]}: archive {' '.join(objects)}\n"
    update(manifest, ninja)
    rc = subprocess.call(["ninja", "-C", build, "-f", manifest.name, "-j", str(jobs), "-k", "0", *targets])
    if not rc and ports:
        verify_symbols(work / "libxp2.a", expected)
    return rc


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tree", type=Path, default=ROOT / "target/reconstruction/generated")
    p.add_argument("--build", type=Path, default=ROOT / "target/cpp")
    p.add_argument("--ports", type=Path)
    p.add_argument("-j", type=int, default=3)
    args = p.parse_args()
    raise SystemExit(check(args.tree, args.build, args.ports, args.j))
