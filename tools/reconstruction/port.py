"""Stage existing leaf definitions with an independent XP2 instruction witness."""
import argparse
from collections import Counter, defaultdict
from functools import lru_cache
import json
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from definition_accessors import flags
from inventory import ROOT
from special_members import Native


IDENT = r"[A-Za-z_]\w*"
QUALIFIED = rf"{IDENT}(?:::{IDENT})*"
SCALARS = {"bool", "int", "int32", "uint", "unsigned int", "uint32", "float"}
CONSTANTS = {
    ("void", ("ret",)): "",
    ("bool", ("mov al,0x1", "ret")): "return true;",
    ("bool", ("xor eax,eax", "ret")): "return false;",
    ("int", ("xor eax,eax", "ret")): "return 0;",
}


class Skip(Exception):
    """Per-method refusal. Missing or malformed input files are fatal."""


def require(ok, reason):
    if not ok:
        raise Skip(reason)


def field_access(field, code, setter, literal=None):
    kind = field["type"]
    if "bit_size" in field:
        return (literal is None and kind == "bool" and "bit_offset" in field
                and flags(field, "; ".join(code), setter))
    if kind == "bool":
        width, dst, src = "BYTE", "al", "sil"
    elif kind == "float":
        width, dst, src = "DWORD", "xmm0", "xmm0"
    elif kind in SCALARS:
        width, dst, src = "DWORD", "eax", "esi"
    else:
        return False
    offset = field["offset"]
    mem = f"{width} PTR [rdi" + (f"+{offset:#x}" if offset else "") + "]"
    if literal is not None:
        src = {"true": "0x1", "false": "0x0"}[literal]
    op = "movss" if kind == "float" else "mov"
    args = f"{mem},{src}" if setter else f"{dst},{mem}"
    return code == (f"{op} {args}", "ret")


def witness(method, owner, code, body, source_names, names):
    """Return a checked statement and the field it needs in the native header."""
    result = method["type"]
    const = CONSTANTS.get((result, code))
    if const is not None:
        require(body == const, "literal-disagrees")
        return body, None
    setter = result == "void"
    require(not method["static"] and not (setter and method["const"]), "unsupported-body")
    literal = None
    if setter:
        match = re.fullmatch(rf"(?:this->)?({IDENT})\s*=\s*({IDENT});", body)
        require(match, "unsupported-store")
        if names:
            require(len(names) == 1 and match[2] == source_names[0]
                    and (match[1] != match[2] or body.startswith("this->")), "unsupported-store")
            kind = method["params"][0]["type"]
        else:
            require(match[2] in {"true", "false"}, "unsupported-store")
            literal = match[2]
            kind = "bool"
    else:
        match = re.fullmatch(rf"return (?:this->)?({IDENT});", body)
        require(match and not names, "unsupported-load")
        kind = result
    require(len(owner["ast"]) == 1, "nonunique-source-owner")
    matches = [f for f in owner["native"]["members"] if f["kind"] == "field" and not f["static"]
               and "offset" in f and f["type"] == kind and field_access(f, code, setter, literal)]
    require(len(matches) == 1, "no-unique-field-witness")
    field, = matches
    name = field["name"]
    require(re.fullmatch(IDENT, name), "unsupported-field")
    # The complete instruction sequence identifies the native member even
    # when the simulator has given it a different spelling or location.
    if setter:
        statement = f"this->{name} = {literal or names[0]};"
    else:
        statement = f"return {name};"
    canonical = {"int32": "int", "uint32": "unsigned int", "uint": "unsigned int"}.get(kind, kind)
    source = [f for f in owner["ast"][0]["fields"] if f["name"] == match[1]]
    require(len(source) == 1 and source[0]["canonical"] == canonical, "source-field-mismatch")
    if match[1] != name:
        require("bit_size" not in field and source[0].get("bit_size") is None
                and source[0]["offset_bits"] == 8 * field["offset"], "unproven-field-rename")
    return statement, field


@lru_cache(maxsize=16)
def read_bytes(path):
    return path.read_bytes()


def statement(root, ast, rva):
    path = (root / ast["file"]).resolve()
    require(path.is_relative_to(root) and path.relative_to(root).parts[0] in {"src", "include"},
            "non-production-source")
    data = read_bytes(path)
    start, end = ast["body_start_byte"], ast["body_end_byte"]
    require(start is not None and end is not None
            and 0 <= ast["start_byte"] < start < end == ast["end_byte"] <= len(data),
            "invalid-source-range")
    # libclang starts after attributes on out-of-line definitions.
    prefix = data[:ast["start_byte"]].rstrip().removesuffix(b"[[nodiscard]]")
    prefix = prefix.rstrip().rpartition(b"\n")[2].strip()
    require(prefix == f"// Linux XP2 RVA {rva}".encode(), "source-marker-mismatch")
    match = re.fullmatch(r"\{([^{}#]*)\}", data[start:end].decode())
    require(match, "unsupported-source")
    return " ".join(match[1].split())


def generate(row, cls, native, root, include, headers):
    owner, name, rva = row["owner"], row["method"], row["rva"]
    require(row["signature"] in {"exact", "mechanical"}, "signature-" + row["signature"])
    require(cls is not None, "missing-native-owner")
    require(len(row["ast"]) == 1, "nonunique-definition")
    ast, = row["ast"]
    require(not ast["simulation"] and not ast["body_simulation"], "simulation-dependency")
    require(len(row["records"]) == 1 and row["records"][0]["status"] == "implemented",
            "no-unique-implemented-record")
    require(row["records"][0]["implementation"] == owner + "::" + name, "record-name-mismatch")
    method = row["native"]
    require(re.fullmatch(QUALIFIED, owner) and "Simulation" not in owner.split("::")
            and re.fullmatch(IDENT, name) and method["name"] == name
            and not method.get("artificial") and not method["volatile"]
            and not ast["ref"] and not ast["variadic"], "unsupported-method")
    require(ast["rva"] == int(rva, 16) and ast["const"] == method["const"]
            and ast["static"] == method["static"] and len(ast["params"]) == len(method["params"]),
            "ast-mismatch")
    require(len(native.raw[rva]) == 1 and native.raw[rva][0][0] == method["linkage"]
            and int(rva, 16) in method["rvas"], "elf-linkage-mismatch")
    result = method["type"]
    require(result in SCALARS | {"void"} and all(p["type"] in SCALARS for p in method["params"]),
            "unsupported-types")
    source_names = [p["name"] for p in ast["params"]]
    names = [p["name"] or source_names[i] or f"arg{i}" for i, p in enumerate(method["params"])]
    require(len(set(names)) == len(names) and all(re.fullmatch(IDENT, n) for n in names),
            "invalid-parameters")
    body = statement(root, ast, rva)
    checked, field = witness(method, cls, native.body(rva), body, source_names, names)
    header = owner.replace("::", "/") + ".hpp"
    path = include / header
    require(path.is_file() and header in headers, "missing-owner-header")
    lines = [line.strip() for line in read_bytes(path).decode().splitlines()]
    marker = "// XP2 declaration " + rva
    require(lines.count(marker) == 1 and lines[lines.index(marker) + 1:][:1] == [method["decl"]],
            "missing-header-method")
    require(not field or field["decl"] in lines, "missing-header-field")
    params = ", ".join(p["type"] + " " + n for p, n in zip(method["params"], names))
    suffix = " const" if method["const"] else ""
    signature = f"{result} {owner}::{name}({params}){suffix}"
    text = f"// Linux XP2 RVA {rva}\n{signature} {{\n"
    if checked:
        text += f"    {checked}\n"
    return header, text + "}\n", field


def rows(path):
    with path.open() as stream:
        yield from map(json.loads, stream)


def stage(audit, include, out, native, root=ROOT):
    if any(out.resolve().is_relative_to(root / d) for d in ("game", "include", "src", "tests", "tools")):
        raise ValueError("choose a staging directory outside the source tree")
    if not (include / "XP2.hpp").is_file():
        raise ValueError(f"missing {include / 'XP2.hpp'}")
    headers = set(re.findall(r'^#include "([^"]+)"$', (include / "XP2.hpp").read_text(), re.M))
    read_bytes.cache_clear()
    summary = json.loads((audit / "summary.json").read_text())
    if summary["declarations_only"] or summary["ast_errors"] != 0:
        raise ValueError("expected a source audit with zero AST errors")
    classes = {row["owner"]: row for row in rows(audit / "classes.jsonl") if row.get("native")}
    methods = audit / "methods.jsonl"
    addresses, declarations = Counter(), Counter()
    for row in rows(methods):
        if row["rva"]:
            addresses[row["rva"]] += 1
            declarations[row["owner"], row["native"]["decl"]] += 1
    definitions = defaultdict(list)
    counts = Counter()
    out.mkdir(parents=True, exist_ok=False)
    with (out / "ports.jsonl").open("x") as log:
        for row in rows(methods):
            owner, rva = row["owner"], row["rva"]
            record = {k: row[k] for k in ("rva", "owner", "method", "classification", "reasons")}
            try:
                require(rva, "no-rva")
                require(addresses[rva] == 1, "duplicate-rva")
                require(declarations[owner, row["native"]["decl"]] == 1, "duplicate-declaration")
                header, text, field = generate(row, classes.get(owner), native, root, include, headers)
                definitions[header].append(text)
                record.update(status="staged", linkage=row["native"]["linkage"], source=row["ast"][0]["file"],
                              output="src/" + header[:-4] + ".cpp",
                              field=field["name"] if field else None)
            except Skip as exc:
                record.update(status="skipped", reason=str(exc))
            counts[record.get("reason", "staged")] += 1
            print(json.dumps(record, sort_keys=True), file=log)
        for row in rows(audit / "implementations.jsonl"):
            if row["rva"] not in addresses:
                record = {k: row[k] for k in ("rva", "classification", "reasons", "record")}
                record.update(status="skipped", reason="no-native-method")
                counts["no-native-method"] += 1
                print(json.dumps(record, sort_keys=True), file=log)
    for header, texts in definitions.items():
        dest = (out / "src" / header).with_suffix(".cpp")
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(f'#include "{header}"\n\n' + "\n".join(texts))
    return counts


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    for option in ("audit", "include", "out"):
        parser.add_argument("--" + option, type=Path, required=True)
    args = parser.parse_args()
    print(json.dumps(stage(args.audit, args.include, args.out, Native()), sort_keys=True))
