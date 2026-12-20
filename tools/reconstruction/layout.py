"""Measure XP2 object layouts with Clang 6, independently of libclang AST facts."""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
import shlex
import subprocess

from eastl_flags import eastl_flags

ROOT = Path(__file__).resolve().parents[2]


def native_types(path):
    with path.open() as stream:
        for row in map(json.loads, stream):
            qualified = "::".join(filter(None, [row["namespace"], row["short_name"]]))
            if row["name"] == qualified and "<" not in qualified and not row.get("incomplete"):
                yield row


def addressable(name):
    return re.fullmatch(r"[a-zA-Z_]\w*(?:::[a-zA-Z_]\w*)*", name)


def update(path, text):
    if not path.exists() or path.read_text() != text:
        path.write_text(text)


def dump(build, wrapper, include, names):
    if not (build / "build.ninja").is_file():
        raise SystemExit("Configure the persistent target/cpp Debug build first")
    work = build / "xp2-layout"
    work.mkdir(exist_ok=True)
    update(work / "measure.cpp", '#include "XP2.hpp"\n' + "".join(
        f"static_assert(sizeof(::{name}) > 0);\n" for name in sorted(names) if addressable(name)))
    options = shlex.join([str(wrapper), *eastl_flags(build),
                          "-I" + str(include), "-fsyntax-only", "-ferror-limit=0",
                          "-Xclang", "-fdump-record-layouts"])
    manifest = build / "xp2-layout.ninja"
    dependency = str(wrapper).replace("$", "$$").replace(" ", "$ ").replace(":", "$:")
    update(manifest, f"""builddir = xp2-layout
rule measure
  command = {options.replace('$', '$$')} -MD -MF $out.d -MT $out $in > $out.tmp && mv $out.tmp $out
  depfile = $out.d
  deps = gcc
  description = Measuring XP2 class layouts with Clang 6
build xp2-layout/dump.txt: measure xp2-layout/measure.cpp | {dependency} eastl-probe-flags.txt
""")
    subprocess.run(["ninja", "-C", build, "-f", manifest.name], check=True)
    return work / "dump.txt"


def layouts(stream, names):
    """Clang indents each level by two spaces. Skip nested subobjects."""
    result = {}
    current = None
    for line in stream:
        if line.startswith("*** Dumping"):
            current = None
        if " | " not in line:
            continue
        offset, text = line.rstrip().split(" | ", 1)
        if text.startswith(("class ", "struct ", "union ")):
            name = text.split(" ", 1)[1].removesuffix(" (empty)")
            if name in names:
                current = dict(fields=[], bases=[], vptr=[])
                if name in result:
                    raise ValueError(f"duplicate Clang layout: {name}")
                result[name] = current
        elif current is not None:
            if text.startswith("[sizeof="):
                current["size"] = int(text[8:].split(",")[0])
                current = None
            elif text.startswith("  ") and not text.startswith("   "):
                desc = text[2:].removesuffix(" (empty)")
                value = re.fullmatch(r"\s*(\d+)(?::(\d+)-(\d+))?", offset)
                if not value:
                    raise ValueError(f"unexpected layout line: {line}")
                bits = int(value[1]) * 8 + int(value[2] or 0)
                base = re.fullmatch(r"(.*) \((?:primary )?(virtual )?base\)", desc)
                if desc.endswith(" vtable pointer)"):
                    current["vptr"].append(bits)
                elif base:
                    current["bases"].append(dict(name=base[1], virtual=bool(base[2]), bits=bits))
                else:
                    field = re.search(r"\b(\w+)$", desc)
                    width = int(value[3]) - int(value[2]) + 1 if value[3] else None
                    current["fields"].append(dict(name=field[1] if field else "", bits=bits, width=width))
    return result


def position(field):
    if "data_bit_offset" in field:
        return field["data_bit_offset"]
    if "offset" not in field:
        return None
    bits = field["offset"] * 8
    if "bit_size" not in field:
        return bits
    # DW_AT_bit_offset counts from the high end of the storage unit. The
    # pinned x86-64 target uses 8-bit bool and 32-bit unsigned int.
    width = {"bool": 8, "unsigned int": 32}.get(field["type"])
    if width is None or "bit_offset" not in field:
        return None
    return bits + width - field["bit_size"] - field["bit_offset"]


def normalized(name):
    name = re.sub(r"\b(class|struct|union|enum)\s+", "", name)
    return re.sub(r"\s+", "", name)


def check(native, measured):
    mismatches, unknown = [], []
    result = dict(owner=native["name"], size=native.get("size"), actual=measured,
                  bases=[], fields=[], mismatches=mismatches, unknown=unknown)
    if measured is None:
        unknown.append("no measured definition")
    else:
        if native.get("size") is None or "size" not in measured:
            unknown.append("size")
        elif native["size"] != measured["size"]:
            mismatches.append("size")
        # Primary bases may be reordered by the ABI. Never pair by position.
        remaining = measured["bases"].copy()
        for b in native["bases"]:
            label = "base " + b["name"]
            candidates = [v for v in remaining if normalized(v["name"]) == normalized(b["name"])]
            match = candidates[0] if len(candidates) == 1 else None
            expected = position(b)
            pairing = "name" if match else "unresolved"
            # Clang expands typedefs and default arguments. A sole direct,
            # nonvirtual base has an unambiguous position even if its type
            # spelling differs. This checks offsets only, not type identity.
            if not match and len(native["bases"]) == 1 and " virtual " not in b["decl"]:
                direct = [v for v in remaining if not v["virtual"]]
                if len(direct) == 1:
                    match, pairing = direct[0], "sole_nonvirtual"
            result["bases"].append(dict(name=b["name"], bits=expected, measured=match, pairing=pairing))
            if not match:
                unknown.append(label + " identity")
                continue
            remaining.remove(match)
            if match["virtual"] != (" virtual " in b["decl"]):
                mismatches.append(label + " virtual")
            if expected is None:
                unknown.append(label + " offset")
            elif expected != match["bits"]:
                mismatches.append(label + " offset")
        # Clang also lists indirect virtual bases of the complete object.
        if len([b for b in measured["bases"] if not b["virtual"]]) != sum(
                " virtual " not in b["decl"] for b in native["bases"]):
            mismatches.append("nonvirtual base count")

        result["vptr"] = [position(f) for f in native["members"] if f["kind"] == "field"
                          and f.get("artificial") and f["name"].startswith("_vptr")]
        if result["vptr"] != measured["vptr"]:
            mismatches.append("vptr")
        fields = [f for f in native["members"] if f["kind"] == "field"
                  and not f.get("static") and not f.get("artificial")]
        if len(fields) != len(measured["fields"]):
            mismatches.append("field count")
        for i, field in enumerate(fields):
            expected = position(field)
            width = field.get("bit_size")
            result["fields"].append(dict(name=field["name"], bits=expected, width=width))
            if i >= len(measured["fields"]):
                continue
            actual = measured["fields"][i]
            label = f"field[{i}] " + field["name"]
            if field["name"] != actual["name"]:
                mismatches.append(label + " name")
            if expected is None:
                unknown.append(label + " offset")
            elif expected != actual["bits"]:
                mismatches.append(label + " offset")
            if width != actual["width"]:
                mismatches.append(label + " width")
    result["status"] = "mismatch" if mismatches else "unverified" if unknown else "exact"
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--tree", type=Path, default=ROOT / "target/reconstruction/generated")
    p.add_argument("--types", type=Path, default=ROOT / "target/reconstruction/types.jsonl")
    p.add_argument("--build", type=Path, default=ROOT / "target/cpp")
    p.add_argument("--wrapper", type=Path, default=Path(__file__).with_name("clang6.sh"))
    p.add_argument("--out", type=Path, default=ROOT / "target/reconstruction/layout")
    p.add_argument("--report-only", action="store_true", help="report differences without failing on them")
    args = p.parse_args()
    with (args.tree / "declarations.jsonl").open() as stream:
        generated = {d["name"] for d in map(json.loads, stream)
                     if d["kind"] in ("class", "struct", "union") and not d["instances"]
                     and not d.get("internal") and not d.get("incomplete")}
    if not generated:
        raise ValueError("no generated records")
    path = dump(args.build.resolve(), args.wrapper.resolve(), (args.tree / "include").resolve(), generated)
    with path.open() as stream:
        measured = layouts(stream, generated)
    counts, multi, offsets = Counter(), Counter(), Counter()
    sizes, fields = Counter(), Counter()
    args.out.mkdir(parents=True, exist_ok=True)
    seen = set()
    with (args.out / "layouts.jsonl").open("w") as stream:
        for t in native_types(args.types):
            name = t["name"]
            seen.add(name)
            row = check(t, measured.get(name))
            if name not in generated:
                row["status"] = "not_generated"
            counts[row["status"]] += 1
            if row["actual"] is not None:
                actual_size = row["actual"].get("size")
                if actual_size is None or row["size"] is None:
                    sizes["unverified"] += 1
                else:
                    sizes["exact" if actual_size == row["size"] else "mismatch"] += 1
                for i, field in enumerate(row["fields"]):
                    observed = row["actual"]["fields"]
                    if i >= len(observed) or field["bits"] is None or field["name"] != observed[i]["name"]:
                        fields["unverified"] += 1
                    else:
                        fields["exact" if field["bits"] == observed[i]["bits"] else "mismatch"] += 1
            for base in row["bases"]:
                actual = base["measured"]
                if actual is None or base["bits"] is None:
                    offsets["unverified"] += 1
                elif actual["bits"] != base["bits"]:
                    offsets["mismatch"] += 1
                else:
                    offsets["exact"] += 1
            if len(t["bases"]) > 1:
                multi[row["status"]] += 1
            print(json.dumps(row), file=stream)
    summary = dict(classes=counts, multiple_inheritance=multi, base_offsets=offsets, generated=len(generated),
                   sizes=sizes, field_offsets=fields, missing_dump=sorted(generated - measured.keys()),
                   missing_native=sorted(generated - seen))
    text = json.dumps(summary, indent=2, sort_keys=True)
    (args.out / "summary.json").write_text(text + "\n")
    print(text)
    return int(bool((counts["mismatch"] and not args.report_only) or summary["missing_dump"] or summary["missing_native"]))


if __name__ == "__main__":
    raise SystemExit(main())
