"""Check the declaration tree and optionally compile staged bodies with Clang 6."""
import argparse
import csv
from collections import Counter
import json
import os
from pathlib import Path
import shlex
import subprocess

from eastl_flags import INCLUDE, eastl_flags

ROOT = Path(__file__).resolve().parents[2]
TESTS = ROOT / "tests"
SUPPORT = TESTS / "support"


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


def verify_symbols(archive, expected, inline=()):
    # Only explicitly recovered inline definitions can have multiple weak copies.
    output = subprocess.check_output(["nm", "-g", "--defined-only", archive], text=True)
    found = Counter()
    weak = Counter()
    for line in output.splitlines():
        fields = line.split()
        if len(fields) == 3 and fields[1] in ("T", "W"):
            (found if fields[1] == "T" else weak)[fields[2]] += 1
    errors = []
    for name, rva in expected.items():
        if name in inline:
            valid = not found[name] and weak[name] > 0
        else:
            valid = found[name] == 1
        if not valid:
            errors.append(dict(rva=rva, linkage=name, count=found[name], weak=weak[name]))
    update(archive.with_suffix(".symbols.json"),
           json.dumps(dict(expected=len(expected), errors=errors), indent=2) + "\n")
    if errors:
        raise ValueError(f"{len(errors)} linkage failures, first {errors[0]}")
    print(f"Verified {len(expected)} unique XP2 symbols in {archive}")


def check(tree, build, ports=None, jobs=3, tests=(), headers_only=False, all_tests=False):
    if not (build / "build.ninja").exists():
        raise SystemExit("Configure the existing target/cpp Debug build first (see AGENTS.md)")
    tree, build = tree.resolve(), build.resolve()
    wrapper = Path(__file__).with_name("clang6.sh").resolve()
    flags = eastl_flags(build)
    source_dir = ROOT / "src"
    runtime = Path(os.environ.get("C6_CLANG6_ROOT", ROOT / "target/clang6/root")).resolve()
    libs = [runtime / "usr/lib/x86_64-linux-gnu" / name for name in ("libc++.a", "libc++abi.a")]
    flags += ["-I" + str(source_dir), "-DC6_LINUX", "-include",
              str(ROOT / "tools/xp2/compiler.h")]
    options = shlex.join([str(wrapper), *flags, "-I" + str(tree / "include"),
                          "-ferror-limit=0", "-fno-color-diagnostics", "-x", "c++"])
    # Extra flags for a separate build, such as "-O2" to measure speed.
    object_flags = os.environ.get("C6_OBJECT_FLAGS", "").replace("$", "$$")
    manifest = build / "reconstruction.ninja"
    work = build / "reconstruction"
    work.mkdir(exist_ok=True)
    # This test translation unit never participates in a game build.
    src = work / "declarations.cpp"
    headers = sorted(path.relative_to(source_dir) for folder in ("Civ6", "CivTech", "WIP")
                     for path in (source_dir / folder).rglob("*.h"))
    update(src, "".join(f'#include "{name}"\n' for name in headers))
    # Keep the Clang 6 Ninja log separate from the top-level build.
    ninja = f"""builddir = reconstruction
compiler = {options.replace('$', '$$')}
rule declarations
  command = $compiler -fsyntax-only -Wno-pragma-once-outside-header -MD -MF $out.d -MT $out $in && touch $out
  depfile = $out.d
  deps = gcc
  description = Checking native declarations with Clang 6 and libc++ in C++17 mode
rule object
  command = $compiler {object_flags + " " if object_flags else ""}-ffunction-sections -fdata-sections -fPIC -MD -MF $out.d -MT $out -c $in -o $out
  depfile = $out.d
  deps = gcc
  description = Compiling $in
rule link
  command = cc -Wl,--gc-sections -Wl,-z,muldefs -o $out $in -pthread -lm -ldl -lgcc_s
  description = Linking $out
rule test_archive
  command = ar rcsT $out.$$$$.tmp $in && mv $out.$$$$.tmp $out
  description = Indexing standalone test objects in $out
rule archive
  command = ar rcs $out.$$$$.tmp $in && mv $out.$$$$.tmp $out
  description = Archiving $out
build reconstruction/XP2.stamp: declarations {quote(src)} | {quote(wrapper)}
"""
    targets = ["reconstruction/XP2.stamp"]
    objects = []
    expected = {}
    inline = set()
    startup = set()
    if not headers_only:
        # Use the same units as the optimized Linux build. This preserves
        # the visibility of file-local declarations after the DWARF move.
        units = json.loads((ROOT / "data/xp2/linux-units.json").read_text())
        source_paths = set()
        for name, members in units.items():
            path = (source_dir / members[0] if len(members) == 1 else
                    source_dir / "Aspyr/Public/Mac/GameCore/AutoGen" / name)
            obj = "reconstruction/units/" + name.replace("/", "_")[:-4] + ".o"
            objects.append(quote(obj))
            ninja += f"build {quote(obj)}: object {quote(path)} | {quote(wrapper)}\n"
            source_paths.update("src/" + f for f in members)
            if name in {"City_Buildings.cpp", "Plot_Instance.cpp", "Configuration_Game.cpp",
                        "Configuration_Map.cpp", "Configuration_Player.cpp",
                        "OperationEvaluator.cpp", "WorldBuilder_Value_Manager.cpp"}:
                startup.add(obj)
        # The harness links the C++ translations of the gameplay scripts from
        # the native archive. They have no entries in either game binary.
        scripts = source_dir / "Host/Scripting"
        script_objects = []
        for path in sorted(scripts.rglob("*.cpp")):
            obj = "reconstruction/scripts/" + str(path.relative_to(scripts).with_suffix(".o"))
            script_objects.append(quote(obj))
            ninja += f"build {quote(obj)}: object {quote(path)} | {quote(wrapper)}\n"
        objects.extend(script_objects)
        script_archive = "reconstruction/scripts.a"
        ninja += f"build {script_archive}: test_archive {' '.join(script_objects)}\n"
        with (ROOT / "data/ports.tsv").open() as stream:
            for row in csv.DictReader(stream, delimiter="\t"):
                if row["output"] not in source_paths:
                    raise ValueError(f"unbuilt native source {row['output']}")
                if row["evidence"] in {"inline", "source-inline", "defaulted", "included"}:
                    inline.add(row["linkage"])
                if row["linkage"] in expected:
                    raise ValueError(f"duplicate linkage {row['linkage']}")
                expected[row["linkage"]] = row["rva"]
        # Use the pinned sources as well as the headers. Fixed containers
        # and hash maps rely on non-inline functions and shared storage.
        eastl = INCLUDE.parent / "source"
        if not (eastl / "fixed_pool.cpp").is_file():
            raise ValueError(f"missing EASTL sources in {eastl}")
        for path in sorted(eastl.glob("*.cpp")):
            obj = "reconstruction/eastl/" + path.stem + ".o"
            objects.append(obj)
            ninja += f"build {obj}: object {quote(path)} | {quote(wrapper)}\n"
    if ports:
        staged, extra = port_sources(ports)
        if expected.keys() & extra.keys():
            raise ValueError("staged definitions overlap installed native symbols")
        expected.update(extra)
        for path in staged:
            obj = "reconstruction/candidate/" + str(path.relative_to(ports.resolve() / "src").with_suffix(".o"))
            objects.append(quote(obj))
            ninja += f"build {quote(obj)}: object {quote(path)} | {quote(wrapper)}\n"
    if objects:
        archive = "reconstruction/candidates.a" if ports else "reconstruction/libxp2.a"
        targets.append(archive)
        ninja += f"build {targets[-1]}: archive {' '.join(objects)}\n"
    # GNU ld extracts archive members for references even in sections it
    # later discards. Keep host-dependent global initialization in libxp2,
    # but leave it out of the standalone test link. A test that actually
    # calls into that unit requires host support and fails to link without it.
    if objects and tests:
        test_archive = "reconstruction/test-" + Path(archive).name
        members = [obj for obj in objects if obj not in startup]
        ninja += f"build {test_archive}: test_archive {' '.join(members)}\n"
    # Host imports needed by native tests stay outside the XP2 archive.
    support = []
    for path in sorted(SUPPORT.rglob("*.cpp")):
        obj = "reconstruction/test_support/" + str(path.relative_to(SUPPORT).with_suffix(".o"))
        support.append(quote(obj))
        ninja += f"build {quote(obj)}: object {quote(path)} | {quote(wrapper)}\n"
    binaries = []
    standalone = []
    for test in sorted(set(tests)):
        file = test.resolve()
        if not file.is_file() or file.suffix != ".cpp" or not file.is_relative_to(TESTS) or file.is_relative_to(SUPPORT):
            raise ValueError(f"expected a C++ test under tests: {file}")
        # A test file and a directory can share a stem, e.g. Requirements.cpp
        # and Requirements/Victory.cpp. Give every executable a suffix.
        stem = "reconstruction/tests/bin/" + str(file.relative_to(TESTS).with_suffix(""))
        binary = stem + ".test"
        obj = quote(stem + ".o")
        inputs = [obj] + support + ([test_archive] if objects else []) + [quote(lib) for lib in libs]
        ninja += f"build {obj}: object {quote(file)} | {quote(wrapper)}\n"
        ninja += f"build {quote(binary)}: link {' '.join(inputs)}\n"
        if not ports:
            # The translation tests supply their own game state. Linking the
            # scripts alone avoids pulling the whole game into these tests.
            fast = stem + ".standalone"
            inputs = [obj]
            if file.is_relative_to(TESTS / "Host/Scripting"):
                inputs.append(script_archive)
            inputs.extend(map(quote, libs))
            ninja += f"build {quote(fast)}: link {' '.join(inputs)}\n"
            standalone.append(build / fast)
        targets.append(binary)
        binaries.append(build / binary)
    update(manifest, ninja)
    ninja_args = ["ninja", "-C", build, "-f", manifest.name, "-j", str(jobs), "-k", "0"]
    if standalone and not all_tests:
        probe = subprocess.run([*ninja_args, targets[0], *(p.relative_to(build) for p in standalone)],
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        if not probe.returncode:
            for binary in standalone:
                subprocess.run([binary], cwd=ROOT, check=True)
                print(f"Passed {binary.relative_to(build)}")
            return 0
        if "undefined reference" not in probe.stdout:
            print(probe.stdout)
            return probe.returncode
    rc = subprocess.call([*ninja_args, *targets])
    if not rc and expected:
        verify_symbols(build / archive, expected, inline)
    if not rc:
        for binary in binaries:
            subprocess.run([binary], cwd=ROOT, check=True)
            print(f"Passed {binary.relative_to(build)}")
    return rc


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tree", type=Path, default=ROOT / "target/reconstruction/generated")
    p.add_argument("--build", type=Path, default=ROOT / "target/cpp")
    p.add_argument("--ports", type=Path)
    p.add_argument("-j", type=int, default=3)
    p.add_argument("--test", type=Path, action="append", default=[], help="test file under tests")
    p.add_argument("--tests", action="store_true", help="build and run every native test")
    p.add_argument("--headers-only", action="store_true")
    args = p.parse_args()
    if args.headers_only and (args.test or args.tests or args.ports):
        p.error("headers-only cannot include tests or staged definitions")
    if args.tests:
        args.test.extend(path for path in TESTS.rglob("*.cpp") if not path.is_relative_to(SUPPORT)
                         and not path.is_relative_to(TESTS / "xp2"))
    raise SystemExit(check(args.tree, args.build, args.ports, args.j, args.test, args.headers_only, args.tests))
