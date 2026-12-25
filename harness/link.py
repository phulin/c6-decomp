"""Link the reconstruction with the harness host, without any original binary.

Template members that the archive does not define are instantiated from the
reconstruction. Every other missing function becomes a stub that stops the
program and prints its name. Missing data is an error, except with --partial.
"""
import argparse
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


def run(command, **options):
    return subprocess.run(command, text=True, capture_output=True, **options)


def compiler():
    text = (BUILD / "reconstruction.ninja").read_text()
    return shlex.split(re.search(r"^compiler = (.*)$", text, re.M)[1])


def compile_all(sources, jobs):
    """Compile what changed. Depfiles name every header an object used."""
    command = compiler()

    def build(source):
        # Services in different folders can share a file name.
        folder = source.relative_to(HOST).parent.as_posix().replace("/", "_") + "_" if source.is_relative_to(HOST) else ""
        output = WORK / (folder + source.stem + ".o")
        depends = output.with_suffix(".d")
        if output.exists() and depends.exists():
            inputs = depends.read_text().replace("\\\n", " ").split(":", 1)[1].split()
            stamp = output.stat().st_mtime
            if all(Path(p).exists() and Path(p).stat().st_mtime <= stamp for p in inputs):
                return output, ""
        done = run([command[0], "-I", str(HOST), "-isystem", str(tbb.INCLUDE), "-isystem", str(sqlite.INCLUDE), *command[1:], "-O1", "-g0", "-ffunction-sections", "-fdata-sections", "-fPIC", "-I", str(ROOT / "harness"),
                    "-MD", "-MF", str(depends), "-c", str(source), "-o", str(output)])
        if done.returncode:
            output.unlink(missing_ok=True)
        return output, done.stderr if done.returncode else ""

    with ThreadPoolExecutor(jobs) as pool:
        results = list(pool.map(build, sources))
    errors = [error for _, error in results if error]
    return [output for output, error in results if not error], errors


def link(objects, output, *flags):
    library = next((ROOT / "target/clang6/root").rglob("libc++.a")).parent
    return run(["c++", "-nostdlib++", "-o", str(output), *map(str, objects), "-Wl,--gc-sections", "-Wl,--no-demangle", *flags,
                "-Wl,--whole-archive", str(BUILD / "reconstruction/libxp2.a"), "-Wl,--no-whole-archive", str(tbb.LIBRARY),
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


DISABLED = """    .globl {name}
    .type {name}, @function
{name}:
    xorl %eax, %eax
    ret
"""

STUB = """    .globl {name}
    .type {name}, @function
{name}:
    leaq .Lname{index}(%rip), %rdi
    jmp {handler}@PLT
    .pushsection .rodata.str1.1,"aMS",@progbits,1
.Lname{index}: .asciz "{plain}"
    .popsection
"""


def disabled():
    """Patterns from disabled.txt, each with whether to report the call."""
    for line in (ROOT / "harness/disabled.txt").read_text().splitlines():
        if line and not line.startswith("#"):
            yield re.compile(r"(void )?" + line.removeprefix("report ")), line.startswith("report ")


def stubs(missing):
    text = ["    .text\n"]
    patterns = list(disabled())
    for index, (name, plain) in enumerate(missing.items()):
        report = next((report for pattern, report in patterns if pattern.match(plain)), None)
        if report is False and not is_data(name, plain):
            text.append(DISABLED.format(name=name))
            continue
        handler = "harness_report" if report else "harness_missing"
        text.append(STUB.format(name=name, index=index, handler=handler, plain=plain.replace("\\", "\\\\").replace('"', '\\"')))
    text.append('    .section .note.GNU-stack,"",@progbits\n')
    return "".join(text)


def is_data(name, plain):
    # Function names carry a parameter list. Everything else is data.
    return "(" not in re.sub(r"\([^()]*\)\d+|\(anonymous namespace\)", "", plain) and name.startswith("_Z")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("-j", "--jobs", type=int, default=8)
    parser.add_argument("--partial", action="store_true", help="stub missing data too, to list what remains")
    args = parser.parse_args()
    WORK.mkdir(parents=True, exist_ok=True)
    tbb.build(compiler()[0], args.jobs)
    sqlite.build()
    sources = sorted((ROOT / "harness").rglob("*.cpp"))
    objects, errors = compile_all(sources, args.jobs)
    variables, failed = compile_all(variable_instances(), args.jobs)
    objects += variables
    (WORK / "errors.txt").write_text("\n".join(errors + failed))
    if errors + failed:
        print(f"{len(errors + failed)} files do not compile, see {WORK / 'errors.txt'}")
        if not args.partial:
            raise SystemExit(1)
    missing = undefined(objects)
    for name in ("harness_missing", "harness_report"):
        missing.pop(name, None)
    data = [plain for name, plain in missing.items() if is_data(name, plain)]
    (WORK / "missing.txt").write_text("".join(f"{plain}\n" for plain in missing.values()))
    print(f"{len(missing)} missing, {len(data)} of them data")
    if data and not args.partial:
        raise SystemExit("\n".join(data))
    stub = write(WORK / "stubs.s", stubs(missing))
    subprocess.run(["cc", "-c", str(stub), "-o", str(WORK / "stubs.o")], check=True)
    done = link([*objects, WORK / "stubs.o"], WORK / "c6")
    if done.returncode:
        problems = [line for line in done.stderr.splitlines() if "warning:" not in line and "in function" not in line]
        raise SystemExit("\n".join(problems[-40:]))
    print(WORK / "c6")


if __name__ == "__main__":
    main()
