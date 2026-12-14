#!/usr/bin/env python3
"""Compile changed XP2 headers and source definitions without a full build."""

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
TARGET_PLACEHOLDER = re.compile(
    r'xp2::Type<"(?:const int|const uint|const unsigned int|const unsigned short|'
    r'int\[6\]|bool\[6\]|short\[6\]|uint\[1\]|char\[512\]|wchar_t|lua_State|'
    r'GameCore::Player::(?:CityID|UnitID|ComponentID)(?:::(?:Type|IDType))?)">'
)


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

    for root in (ROOT / "include", ROOT / "src"):
        for path in root.rglob("*"):
            if not path.is_file() or path.suffix not in {".h", ".hpp", ".cc", ".cpp"}:
                continue
            for line_number, line in enumerate(path.read_text(errors="replace").splitlines(), 1):
                if TARGET_PLACEHOLDER.search(line):
                    raise RuntimeError(
                        f"unresolved assigned placeholder: {path.relative_to(ROOT)}:{line_number}"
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

    print(f"verified assigned placeholders, {len(sources)} paired sources, and {len(headers)} standalone headers")
    return 0


if __name__ == "__main__":
    sys.exit(main())
