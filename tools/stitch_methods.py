"""Stitch compact, disabled-block templates for missing indexed methods."""

import csv
import re
from pathlib import Path


_RVA = re.compile(r"^// Linux XP2 RVA (0x[0-9a-fA-F]+)\s*$", re.MULTILINE)
_DEFINITION = re.compile(r"^([^\n]+\([^\n]*\))\s*\{", re.MULTILINE)
_IDENTIFIER = re.compile(r"(?:\$_[0-9]+|[(<{]lambda(?: at |\(|\b)|<lambda_)")


def _safe_comment(text: str) -> str:
    """Keep arbitrary TSV declarations inert within a C++ // comment."""
    return text.replace("\\", "/").replace("\r", " ").replace("\n", " ")


def _class_scaffold(root: Path, header: str, suffix: str) -> Path:
    relative = Path(header)
    if relative.parts and relative.parts[0] == "reference":
        relative = Path(*relative.parts[1:])
    return root / "target/classes/scaffolds" / relative.with_suffix(suffix)


def _marked_chunk(contents: str, address: str) -> str:
    marks = list(_RVA.finditer(contents))
    for i, match in enumerate(marks):
        if int(match.group(1), 16) == int(address, 16):
            end = marks[i + 1].start() if i + 1 < len(marks) else len(contents)
            return contents[match.end():end]
    return ""


def _source_template(row: dict[str, str], address: str, contents: str) -> str:
    chunk = _marked_chunk(contents, address)
    definition = _DEFINITION.search(chunk)
    marker = f"// XP2 pending {address.lower()}"
    if definition:
        signature = definition.group(1).strip()
        if _IDENTIFIER.search(signature):
            return f"{marker}\n// Signature review required: lambda scaffold omitted.\n"
        return (f"{marker}\n{signature} {{\n"
                f'    throw "TODO: reconstruct {address.lower()}";\n}}\n')
    declaration = _safe_comment(row["declaration"].strip())
    return f"{marker}\n// Signature review required: {declaration}\n"


def _test_template(row: dict[str, str], address: str) -> str:
    return (f"// XP2 test {address.lower()}\n"
            f"void test_{address.lower()}() {{\n"
            "    // Arrange a direct call and check return, state, effects and RNG.\n"
            f'    throw "TODO: verify {address.lower()}";\n}}\n')


def templates(root: Path):
    """Yield (owner, normalized RVA, source, test) for absent review methods.

    The caller places each returned source and test string inside its own #if 0
    block. Rows are deduplicated by numeric RVA, including aliases in the TSV.
    """
    root = Path(root)
    index = root / "target/classes/methods.tsv"
    with index.open(newline="", encoding="utf-8") as stream:
        rows = csv.DictReader(stream, delimiter="\t")
        seen: set[int] = set()
        active_header = None
        active_contents = ""
        for row in rows:
            if row.get("status") != "absent" or row.get("scaffold") != "review":
                continue
            raw = row.get("rva", "")
            try:
                numeric = int(raw, 16)
            except ValueError:
                continue
            if numeric in seen:
                continue
            seen.add(numeric)
            address = f"0x{numeric:x}"
            header = row["header"]
            if header != active_header:
                path = _class_scaffold(root, header, ".cpp.in")
                active_contents = path.read_text(encoding="utf-8") if path.is_file() else ""
                active_header = header
            yield (row["owner"], address,
                   _source_template(row, address, active_contents),
                   _test_template(row, address))
