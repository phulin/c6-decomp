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
from instantiate import instances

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


def check(tree, build, ports=None, jobs=3, tests=(), headers_only=False):
    if not (build / "build.ninja").exists():
        raise SystemExit("Configure the existing target/cpp Debug build first (see AGENTS.md)")
    tree, build = tree.resolve(), build.resolve()
    wrapper = Path(__file__).with_name("clang6.sh").resolve()
    flags = eastl_flags(build)
    source_dir = ROOT / "src"
    runtime = Path(os.environ.get("C6_CLANG6_ROOT", ROOT / "target/clang6/root")).resolve()
    libs = [runtime / "usr/lib/x86_64-linux-gnu" / name for name in ("libc++.a", "libc++abi.a")]
    flags.append("-I" + str(source_dir))
    options = shlex.join([str(wrapper), *flags, "-I" + str(tree / "include"),
                          "-ferror-limit=0", "-fno-color-diagnostics", "-x", "c++"])
    # Extra flags for a separate build, such as "-O2" to measure speed.
    object_flags = os.environ.get("C6_OBJECT_FLAGS", "").replace("$", "$$")
    manifest = build / "reconstruction.ninja"
    src = tree / "include/XP2.hpp"
    work = build / "reconstruction"
    work.mkdir(exist_ok=True)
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
    paths = set()
    # Each of these files owns a namespace-local CurrentVersion which
    # conflicts with another source in its batch. Preserve the original
    # linkage and leave subsequent batch indices unchanged.
    standalone = {
        # CityKnowledge's sequence operators would instantiate the wrong
        # stream overloads for GrandStrategic's archived region evaluators.
        source_dir / "GameCore/AI/CityKnowledge.cpp",
        # It instantiates the FixedPoint copy that Governors declares extern.
        source_dir / "GameCore/AI/EspionageAnalyzer.cpp",
        # The file-local variant manager requires host startup support.
        source_dir / "GameCore/AI/Operation/OperationEvaluator.cpp",
        source_dir / "GameCore/Map/Instance.cpp",
        source_dir / "GameCore/Map/Territory/Instance.cpp",
        source_dir / "GameCore/Reporting/Notification/Instance.cpp",
    }
    # Command, operation and deal serializers use the same name for their file-local
    # version. Keep these translation units independent as more are recovered.
    for directory in ("City/Commands", "Unit/Commands", "Unit/Operations", "Diplomacy/Deal/Item"):
        for path in (source_dir / "GameCore" / directory).glob("*.cpp"):
            if "const int CurrentVersion" in path.read_text():
                standalone.add(path)
    expected = {}
    inline = set()
    table = ROOT / "data/ports.tsv"
    if not headers_only:
        # The last batched getters in these files moved into .inl files
        # and now emit in callers. Keep the remaining code in its original
        # batches to avoid rebuilding all later translation units.
        for name in ("GameCore/AI/TradeItem.cpp",
                     "GameCore/Emergency/Instance.cpp",
                     "GameCore/ImprovementInitializationParameters.cpp",
                     "GameCore/Lua/Args/Handle.cpp", "GameCore/Reporting/Value.cpp"):
            owner = source_dir / name
            if owner.is_file():
                paths.add(owner)
        with table.open() as stream:
            for row in csv.DictReader(stream, delimiter="\t"):
                path = (ROOT / row["output"]).resolve()
                if not path.is_relative_to(source_dir) or path.suffix != ".cpp":
                    raise ValueError(f"invalid native source {path}")
                # Adding an independently checked symbol must not reshuffle
                # batches or combine previously separate translation units.
                if row["evidence"] in {"inline", "source-inline", "defaulted", "included"}:
                    inline.add(row["linkage"])
                if row["evidence"] not in {"native", "inline", "defaulted", "accessor", "stream", "transform", "included"}:
                    paths.add(path)
                if row["linkage"] in expected:
                    raise ValueError(f"duplicate linkage {row['linkage']}")
                expected[row["linkage"]] = row["rva"]
    # MergeRegion::CreateDualGraph uses the file-local CircumCircleFunc
    # selected by MapAnalysis. Keep the two together without shifting batches.
    map_analysis = source_dir / "GameCore/Map/MapAnalysis.cpp"
    merge_region = source_dir / "GameCore/Map/MergeRegion.cpp"
    for path in ([] if headers_only else sorted(source_dir.rglob("*.cpp"))):
        if path == merge_region or (path in paths and path not in standalone):
            continue
        obj = "reconstruction/src/" + str(path.relative_to(source_dir).with_suffix(".o"))
        objects.append(quote(obj))
        ninja += f"build {quote(obj)}: object {quote(path)} | {quote(wrapper)}\n"
    if not headers_only:
        # Use the pinned sources as well as the headers. Fixed containers
        # and hash maps rely on non-inline functions and shared storage.
        eastl = INCLUDE.parent / "source"
        if not (eastl / "fixed_pool.cpp").is_file():
            raise ValueError(f"missing EASTL sources in {eastl}")
        for path in sorted(eastl.glob("*.cpp")):
            obj = "reconstruction/eastl/" + path.stem + ".o"
            objects.append(obj)
            ninja += f"build {obj}: object {quote(path)} | {quote(wrapper)}\n"
        for name, source in instances(tree):
            update(work / (name + ".cpp"), source)
            obj = f"reconstruction/{name}.o"
            objects.append(obj)
            ninja += f"build {obj}: object reconstruction/{name}.cpp | {quote(wrapper)}\n"
    staged = []
    if ports:
        staged, extra = port_sources(ports)
        if expected.keys() & extra.keys():
            raise ValueError("staged definitions overlap installed native symbols")
        expected.update(extra)
        # Distinct XP2 serialization units define their own CurrentVersion.
        # Keep their staged objects independent just like the installed ones.
        for path in staged:
            if any(token in path.read_text() for token in ("static const int CurrentVersion =",
                                                            "static const unsigned int CurrentVersion =")):
                standalone.add(path)
                obj = "reconstruction/candidate/" + str(path.relative_to(ports.resolve() / "src").with_suffix(".o"))
                objects.append(quote(obj))
                ninja += f"build {quote(obj)}: object {quote(path)} | {quote(wrapper)}\n"
    for prefix, batch in (("batch", sorted(paths)), ("candidate", staged)):
        for i in range(0, len(batch), 60):
            name = f"{prefix}_{i // 60}"
            sources = [p for p in batch[i:i + 60] if p not in standalone and p != merge_region]
            if map_analysis in sources:
                sources.insert(sources.index(map_analysis) + 1, merge_region)
            update(work / (name + ".cpp"), "".join(f'#include "{p}"\n' for p in sources))
            obj = f"reconstruction/{name}.o"
            objects.append(obj)
            ninja += f"build {obj}: object reconstruction/{name}.cpp | {quote(wrapper)}\n"
    if objects:
        archive = "reconstruction/candidates.a" if ports else "reconstruction/libxp2.a"
        targets.append(archive)
        ninja += f"build {targets[-1]}: archive {' '.join(objects)}\n"
    # GNU ld extracts archive members for references even in sections it
    # later discards. Keep host-dependent global initialization in libxp2,
    # but leave it out of the standalone test link. A test that actually
    # calls into that unit requires host support and fails to link without it.
    if objects and tests:
        startup = {
            # The event buffer constructs a host Data::TypedVariantMap at startup.
            "reconstruction/src/GameCore/City/BuildingVisualState.o",
            "reconstruction/src/GameCore/Map/Plot/Properties.o",
            # The keys hash their names with the host key creator.
            "reconstruction/src/GameCore/Configuration/Keys.o",
            "reconstruction/src/GameCore/AI/Operation/OperationEvaluator.o",
            # The shared empty value belongs to the host variant manager.
            "reconstruction/src/GameCore/WorldBuilder/ChangedObjects.o",
        }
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
        targets.append(binary)
        binaries.append(build / binary)
    update(manifest, ninja)
    rc = subprocess.call(["ninja", "-C", build, "-f", manifest.name, "-j", str(jobs), "-k", "0", *targets])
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
        args.test.extend(path for path in TESTS.rglob("*.cpp") if not path.is_relative_to(SUPPORT))
    raise SystemExit(check(args.tree, args.build, args.ports, args.j, args.test, args.headers_only))
