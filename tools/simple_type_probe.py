#!/usr/bin/env python3
"""Compile changed XP2 headers and source definitions without a full build."""

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
XP2_TAG_HELPER = re.compile(
    r'(?<![\w:])(?:::)?xp2::(?:Type|Name|Specialization|NativeCall)\b'
)
CPP_SUFFIXES = {
    ".h", ".hh", ".hpp", ".hxx", ".inc", ".inl", ".ipp", ".tcc",
    ".c", ".cc", ".cpp", ".cxx", ".c++",
}


def check_empty_records(text):
    # This header uses C++17 namespace blocks. Only the native one-byte
    # DynamicModifierDummy_t in GameEffects_Modifiers_DynamicModifier.h:57 is empty.
    text = re.sub(r"//[^\n]*|/\*.*?\*/", lambda m: "\n" * m[0].count("\n") + " ", text, flags=re.S)
    for match in re.finditer(r"\b(?:struct|class)\s+(\w+)\s*(?:final\s*)?\{\s*\}\s*;", text):
        scope = text[:match.start()]
        if match[1] == "DynamicModifierDummy_t" and re.search(
            r"\bnamespace\s+GameEffects::Modifiers\s*\{[^{}]*\Z", scope
        ):
            continue
        line = scope.count("\n") + 1
        raise RuntimeError(f"empty XP2 record {match[1]} in include/XP2/Types.hpp:{line}")


def changed_paths(base):
    text = subprocess.check_output(
        ["git", "diff", "--name-only", "--diff-filter=ACMRT", base],
        cwd=ROOT,
        text=True,
    )
    return [ROOT / path for path in text.splitlines() if path]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--base", default="HEAD", help="Git base for changed source/header paths")
    parser.add_argument("--compiler", default="clang++-18")
    parser.add_argument("--eastl-flags", type=Path)
    args = parser.parse_args()

    check_empty_records((ROOT / "include/XP2/Types.hpp").read_text())
    for root in (ROOT / "include", ROOT / "src", ROOT / "tests"):
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in CPP_SUFFIXES:
                continue
            for line_number, line in enumerate(path.read_text(errors="replace").splitlines(), 1):
                if XP2_TAG_HELPER.search(line):
                    raise RuntimeError(
                        f"artificial XP2 tag helper remains: {path.relative_to(ROOT)}:{line_number}"
                    )

    flags_path = args.eastl_flags
    if flags_path is None:
        build = Path(os.environ.get("C6_BUILD", "target/cpp"))
        flags_path = build / "eastl-probe-flags.txt"
    elif not flags_path.is_absolute():
        flags_path = ROOT / flags_path
    if not flags_path.is_file():
        parser.error(f"EASTL probe flags not found: {flags_path}")
    eastl_flags = flags_path.read_text().splitlines()

    paths = changed_paths(args.base)
    headers = sorted(p for p in paths if p.suffix in {".h", ".hpp"} and p.is_relative_to(ROOT / "include"))
    sources = sorted(p for p in paths if p.suffix in {".cc", ".cpp"} and p.is_relative_to(ROOT / "src"))
    if not headers and not sources:
        parser.error(f"no changed headers or sources relative to {args.base}")

    common = [
        args.compiler,
        "-std=c++20",
        "-fsyntax-only",
        *eastl_flags,
        "-I", str(ROOT / "include"),
        "-I", str(ROOT / "src"),
        "-I", str(ROOT),
    ]
    for source in sources:
        relative = source.relative_to(ROOT / "src").with_suffix(".hpp")
        paired = ROOT / "include" / relative
        if not paired.is_file():
            raise RuntimeError(f"{source.relative_to(ROOT)} has no paired header {relative.as_posix()}")
        include = f'"{relative.as_posix()}"'
        if include not in source.read_text(errors="replace"):
            raise RuntimeError(f"{source.relative_to(ROOT)} does not include paired declaration {include}")
        subprocess.run([*common, str(source)], cwd=ROOT, check=True)
        print(f"source ok: {source.relative_to(ROOT)}")

    for header in headers:
        relative = header.relative_to(ROOT / "include")
        tu = f'#include "{relative.as_posix()}"\n'
        subprocess.run(
            [*common, "-x", "c++", "-"], cwd=ROOT, input=tu, text=True, check=True
        )
        print(f"header ok: {header.relative_to(ROOT)}")

    print(f"verified no XP2 tag helpers or placeholder records, {len(sources)} paired sources, and {len(headers)} standalone headers")
    return 0


if __name__ == "__main__":
    sys.exit(main())
