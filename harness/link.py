"""Link the reconstruction with the harness host, without any original binary.

Template members that the archive does not define are instantiated from the
reconstruction. Every other missing function becomes a stub that stops the
program and prints its name. Missing data is an error, except with --partial.
"""
import argparse
import csv
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import shlex
import subprocess
import sys

import sqlite
import tbb

ROOT = Path(__file__).resolve().parents[1]
TREE = ROOT / "target/reconstruction/generated"
BUILD = ROOT / "target/cpp"
WORK = BUILD / "harness"
HOST = ROOT / "harness/host"
sys.path.insert(0, str(ROOT / "tools/reconstruction"))
from instantiate import spelling  # noqa: E402

# Source files that mention one of these are compiled again with both set. The
# library is built without them, so that its code matches the original.
# C6_NATIVE_SCRIPTS calls the C++ versions of game scripts. C6_HEADLESS skips
# work that only a screen, a log file or Civ6's own major-civ AI would use.
SWITCHES = ("C6_NATIVE_SCRIPTS", "C6_HEADLESS")


def switched():
    names = run(["grep", "-rlE", "|".join(SWITCHES), "--include=*.cpp", str(ROOT / "src")]).stdout.split()
    return sorted(map(Path, names))


MEMBERS = (
    "uint64 {}::GetOwnerID() const", "void {}::reset()", "void {}::clearDelta()",
    "void {}::load(Serialization::IStream&)", "void {}::loadDelta(Serialization::IStream&)",
    "void {}::dummyLoadDelta(Serialization::IStream&)", "void {}::save(Serialization::OStream&) const",
    "void {}::saveDelta(Serialization::OStream&) const",
    "const AutoVariableString& {}::name() const", "void {}::setStackTraceRemark()",
    "size_t {}::GetReleaseMemSize() const", "void {}::SetDeltaDesyncCallback(desyncCallbackFunction)",
    "uint32 {}::calculateDataHash() const", "uint32 {}::calculateDataHash(const void*, size_t) const",
    "bool {}::compare(Serialization::IStream&, const AutoVariableCallStack&) const",
    "AutoVariableString {}::debugDump(const AutoVariableCallStack&) const", "AutoVariableString {}::toString() const",
    "Serialization::OStream& operator<<(Serialization::OStream&, const {}&)",
    "Serialization::IStream& operator>>(Serialization::IStream&, {}&)",
)

KEPT = []


def run(command, **options):
    return subprocess.run(command, text=True, capture_output=True, **options)


def compiler():
    text = (BUILD / "reconstruction.ninja").read_text()
    return shlex.split(re.search(r"^compiler = (.*)$", text, re.M)[1])


def compile_all(sources, jobs, *flags):
    """Compile what changed. Depfiles name every header an object used."""
    command = compiler()

    def build(source):
        # Services in different folders can share a file name.
        base = next((b for b in (HOST, ROOT / "src/GameCore", ROOT / "src") if source.is_relative_to(b)), source.parent)
        folder = "".join(part + "_" for part in source.relative_to(base).parent.parts)
        output = WORK / (folder + source.stem + ".o")
        depends = output.with_suffix(".d")
        if output.exists() and depends.exists():
            inputs = depends.read_text().replace("\\\n", " ").split(":", 1)[1].split()
            stamp = output.stat().st_mtime
            if all(Path(p).exists() and Path(p).stat().st_mtime <= stamp for p in inputs):
                return output, ""
        done = run([command[0], "-I", str(HOST), "-isystem", str(tbb.INCLUDE), "-isystem", str(sqlite.INCLUDE), *command[1:], "-O1", "-g0", "-ffunction-sections", "-fdata-sections", "-fPIC", "-I", str(ROOT / "harness"), *flags,
                    "-MD", "-MF", str(depends), "-c", str(source), "-o", str(output)])
        if done.returncode:
            output.unlink(missing_ok=True)
        return output, done.stderr if done.returncode else ""

    with ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(build, sources))
    errors = [error for _, error in results if error]
    return [output for output, error in results if not error], errors


def inlined_away(jobs):
    """An optimized build inlines small functions within a file and drops them, though other files
    call them. Compile the files that own them again without inlining, to supply those functions.
    The few that remain come from the normal build."""
    names = {error["linkage"] for error in json.loads((BUILD / "reconstruction/libxp2.symbols.json").read_text())["errors"]}
    if not names:
        return []
    with (ROOT / "data/ports.tsv").open() as table:
        owners = {str(ROOT / row["output"]) for row in csv.DictReader(table, delimiter="\t") if row["linkage"] in names}
    commands = json.loads(run(["ninja", "-C", str(BUILD), "-f", "reconstruction.ninja", "-t", "compdb", "object"]).stdout)
    folder = BUILD / "kept"
    folder.mkdir(exist_ok=True)

    def build(entry):
        source = Path(entry["file"])
        output = folder / ("_".join(source.relative_to(ROOT).with_suffix("").parts) + ".o")
        if not output.exists() or output.stat().st_mtime < (BUILD / entry["output"]).stat().st_mtime:
            command = entry["command"].replace(entry["output"], str(output)) + " -fno-inline"
            subprocess.run(command, shell=True, cwd=BUILD, check=True, stderr=subprocess.DEVNULL)
        return output

    with ThreadPoolExecutor(jobs) as pool:
        kept = list(pool.map(build, [entry for entry in commands if entry["file"] in owners]))
    library = folder / "libkept.a"
    library.unlink(missing_ok=True)
    subprocess.run(["ar", "rcs", str(library), *map(str, kept)], check=True)
    return [str(library), str(ROOT / "target/cpp/reconstruction/libxp2.a")]


def link(objects, output, *flags):
    library = next((ROOT / "target/clang6/root").rglob("libc++.a")).parent
    return run(["c++", "-nostdlib++", "-o", str(output), *map(str, objects), "-Wl,--gc-sections", "-Wl,--no-demangle", *flags,
                # The first definition wins, which is the harness's own.
                "-Wl,--allow-multiple-definition",
                # Trace.cpp records each random draw.
                "-Wl,--wrap=_ZN8GameCore6Random3GetEtPKc",
                "-Wl,--whole-archive", str(BUILD / "reconstruction/libxp2.a"), "-Wl,--no-whole-archive", *KEPT, str(tbb.LIBRARY),
                str(library / "libc++.a"), str(library / "libc++abi.a"),
                str(sqlite.LIBRARY), "-lpthread", "-lm", "-ldl"])


def undefined(objects):
    done = link(objects, WORK / "partial", "-Wl,--warn-unresolved-symbols", "-Wl,-S")
    if done.returncode:
        problems = [line for line in done.stderr.splitlines() if "warning:" not in line and "in function" not in line]
        raise SystemExit("\n".join(problems[-40:]))
    names = sorted(set(re.findall(r"undefined reference to `([^']+)'", done.stderr)))
    plain = run(["c++filt"], input="\n".join(names)).stdout.splitlines()
    return dict(zip(names, plain))


def constructors(missing, objects):
    """Pair constructors and destructors that differ only in name. No reconstructed class has virtual
    bases, so the whole-object one (C1, D1) is the same function as the base-object one (C2, D2)."""
    symbols = run(["nm", "--defined-only", str(BUILD / "reconstruction/libxp2.a"), *KEPT, *map(str, objects)]).stdout.split()
    defined = {name for name in symbols if name.startswith("_Z")}
    pairs = {name: re.sub("([CD])1E", r"\g<1>2E", name) for name in missing if re.search("[CD]1E", name)}
    return {name: twin for name, twin in pairs.items() if twin in defined}


def write(path, text):
    if not path.exists() or path.read_text() != text:
        path.write_text(text)
    return path


def variable_instances(batch_size=10):
    """FAutoVariable members are defined for every type. Instantiate them for each recorded one."""
    with (TREE / "coverage.jsonl").open() as stream:
        homes = {r["name"]: r["header"] for r in map(json.loads, stream) if r["header"]}
    # Text operators that take a named class or enum, by the type's name.
    texts = {}
    with (TREE / "free-functions.jsonl").open() as stream:
        for r in map(json.loads, stream):
            if r["short_name"] == "operator<<" and r["type"] == "AutoVariableString &":
                argument = r["params"][1]["type"]
                texts[argument.removeprefix("const ").removesuffix(" &").removeprefix("::")] = argument
    with (TREE / "instances.jsonl").open() as stream:
        names = sorted({spelling(r["name"]) for r in map(json.loads, stream) if r["owner"] == "FAutoVariable"})
    for start in range(0, len(names), batch_size):
        headers = {"GameCore/Definition/DefinitionCollectionWithTypeIndex.inl", "GameCore/Definitions/Functions.hpp",
                   "FixedPointT.inl", "GameCore/IndexList.inl"}
        body, printed = [], set()
        for name in names[start:start + batch_size]:
            for token in re.findall(r"(?:\w+::)+\w+", name):
                header = homes.get(token, token.replace("::", "/") + ".hpp")
                if (TREE / "include" / header).is_file():
                    headers.add(header)
                if token in texts:
                    printed.add(texts[token])
            body += [f"template {signature.format(name)};" for signature in MEMBERS]
        lines = [f'#include "{path}"' for path in sorted(headers)]
        lines += [f'#include "{path}"' for path in (
            "GameCore/AI/Control/Functions.hpp", "GameCore/Map/Player/Visibility/Functions.hpp",
            "Serialization/GameContainers.inl", "Streams.hpp", "FAutoVariable.inl", "Serialization/AutoVariable.inl",
            "AutoVariable/ToString.inl", "FAutoVariableText.inl")]
        lines += [f"AutoVariableString& operator<<(AutoVariableString&, {argument});" for argument in sorted(printed)]
        yield write(WORK / f"FAutoVariable_{start // batch_size}.cpp", "\n".join(lines + [""] + body) + "\n")


# A pointer to a member function must be even: an odd one means a virtual call.
DISABLED = """    .globl {name}
    .type {name}, @function
    .p2align 1
{name}:
    xorl %eax, %eax
    ret
"""

# Returns an empty std::string, which is 24 zero bytes in libc++.
EMPTY = """    .globl {name}
    .type {name}, @function
    .p2align 1
{name}:
    movq %rdi, %rax
    movq $0, (%rdi)
    movq $0, 8(%rdi)
    movq $0, 16(%rdi)
    ret
"""

# Returns a FixedPoint of zero.
ZERO = """    .globl {name}
    .type {name}, @function
{name}:
    movq %rdi, %rax
    movl $0, (%rdi)
    ret
"""

# Returns a reference to an empty std::string.
EMPTY_REFERENCE = """    .globl {name}
    .type {name}, @function
    .p2align 1
{name}:
    leaq .Lempty(%rip), %rax
    ret
"""

STUB = """    .globl {name}
    .type {name}, @function
    .p2align 1
{name}:
    movq %rdi, %rsi
    leaq .Lname{index}(%rip), %rdi
    jmp {handler}@PLT
    .pushsection .rodata.str1.1,"aMS",@progbits,1
.Lname{index}: .asciz "{plain}"
    .popsection
"""


def disabled():
    """Patterns from disabled.txt, each with its kind: "report", "text", "textref", "zero" or ""."""
    for line in (ROOT / "harness/disabled.txt").read_text().splitlines():
        if line and not line.startswith("#"):
            kind, pattern = re.fullmatch(r"(?:(report|text|textref|zero) )?(.*)", line).groups()
            yield re.compile(r"(void )?" + pattern), kind or ""


def stubs(missing, kinds):
    text = ["    .local .Lempty\n    .comm .Lempty, 24, 8\n    .text\n"]
    for index, (name, plain) in enumerate(missing.items()):
        kind = kinds.get(name)
        if kind == "":
            text.append(DISABLED.format(name=name))
        elif kind == "text":
            text.append(EMPTY.format(name=name))
        elif kind == "zero":
            text.append(ZERO.format(name=name))
        elif kind == "textref":
            text.append(EMPTY_REFERENCE.format(name=name))
        else:
            handler = "harness_report" if kind == "report" else "harness_missing"
            text.append(STUB.format(name=name, index=index, handler=handler, plain=plain.replace("\\", "\\\\").replace('"', '\\"')))
    text.append('    .section .note.GNU-stack,"",@progbits\n')
    return "".join(text)


def is_data(name, plain):
    # Function names carry a parameter list. Everything else is data.
    return "(" not in re.sub(r"\([^()]*\)\d+|\(anonymous namespace\)", "", plain) and name.startswith("_Z")


def main():
    global BUILD, WORK, KEPT
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("-j", "--jobs", type=int, default=8)
    parser.add_argument("--partial", action="store_true", help="stub missing data too, to list what remains")
    parser.add_argument("--build", type=Path, default=BUILD, help="the CMake build to link, such as an optimized one")
    args = parser.parse_args()
    BUILD = args.build.resolve()
    WORK = BUILD / "harness"
    WORK.mkdir(parents=True, exist_ok=True)
    tbb.build(compiler()[0], args.jobs)
    KEPT = inlined_away(args.jobs)
    sqlite.build()
    sources = sorted((ROOT / "harness").rglob("*.cpp"))
    sources.append(ROOT / "src/CivTech/Libs/String/Common/String_Tokenizer.cpp")
    objects, errors = compile_all(sources, args.jobs)
    variables, failed = compile_all(variable_instances(), args.jobs)
    scripted, broken = compile_all(switched(), args.jobs, *(f"-D{name}" for name in SWITCHES))
    objects += variables + scripted
    failed += broken
    (WORK / "errors.txt").write_text("\n".join(errors + failed))
    if errors + failed:
        print(f"{len(errors + failed)} files do not compile, see {WORK / 'errors.txt'}")
        if not args.partial:
            raise SystemExit(1)
    if KEPT:
        # The library now holds its own copy of the shared empty string, known by its address. Let the harness's replace it.
        empty = "ZN6String7Details28GetUniversalEmptyBasicStringEvE5empty"
        subprocess.run(["objcopy", f"--globalize-symbol=_Z{empty}", f"--globalize-symbol=_ZGV{empty}", str(WORK / "String_BasicT.o")], check=True)
    missing = undefined(objects)
    for name in ("harness_missing", "harness_report"):
        missing.pop(name, None)
    pairs = constructors(missing, objects)
    for name in pairs:
        del missing[name]
    data = [plain for name, plain in missing.items() if is_data(name, plain)]
    patterns = list(disabled())
    kinds = {}
    for name, plain in missing.items():
        if not is_data(name, plain):
            kinds.update({name: kind for pattern, kind in patterns if pattern.match(plain)})
    (WORK / "missing.txt").write_text("".join(f"{plain}\n" for name, plain in missing.items() if name not in kinds))
    (WORK / "off.txt").write_text("".join(f"{missing[name]}\n" for name in kinds))
    print(f"{len(missing) - len(kinds)} missing, {len(data)} of them data. {len(kinds)} turned off")
    if data and not args.partial:
        raise SystemExit("\n".join(data))
    stub = write(WORK / "stubs.s", stubs(missing, kinds))
    subprocess.run(["cc", "-c", str(stub), "-o", str(WORK / "stubs.o")], check=True)
    done = link([*objects, WORK / "stubs.o"], WORK / "c6",
                *(f"-Wl,--defsym={name}={twin}" for name, twin in pairs.items()))
    if done.returncode:
        problems = [line for line in done.stderr.splitlines() if "warning:" not in line and "in function" not in line]
        raise SystemExit("\n".join(problems[-40:]))
    print(WORK / "c6")


if __name__ == "__main__":
    main()
