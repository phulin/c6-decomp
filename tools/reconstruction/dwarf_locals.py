"""Show XP2 source locals and lexical scopes at a function address."""
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from inventory import IMAGE, ROOT


def default_image():
    if IMAGE.is_file():
        return IMAGE
    common = subprocess.check_output(
        ["git", "rev-parse", "--path-format=absolute", "--git-common-dir"],
        cwd=ROOT, text=True).strip()
    return Path(common).parent.parent / IMAGE.parent.name / IMAGE.name


def dump(image, option, *flags):
    return subprocess.check_output(
        ["llvm-dwarfdump-18", option, *flags, image], text=True, errors="replace")


def variables(text):
    """Keep source variables, omitting nested inline expansions."""
    blocks = re.split(r"^0x[0-9a-f]+:", text, flags=re.M)
    skip = None
    for block in blocks[1:]:
        tag = re.match(r"( +)DW_TAG_(\w+)", block)
        if not tag:
            continue
        indent = len(tag[1])
        if skip is not None and indent > skip:
            continue
        skip = None
        if tag[2] == "inlined_subroutine":
            skip = indent
            continue
        if tag[2] != "variable":
            continue
        name = re.search(r'DW_AT_name\s+\("([^"]+)"\)', block)
        type_name = re.search(r'DW_AT_type\s+\(0x\w+ "(.+)"\)', block)
        line = re.search(r"DW_AT_decl_line\s+\((\d+)\)", block)
        if name and type_name:
            yield (line[1] if line else "-", max(0, (indent - 3) // 2), name[1], type_name[1])


def locals_at(image, address):
    lookup = dump(image, f"--lookup={address:#x}")
    entry = re.search(r"^(0x[0-9a-f]+): +DW_TAG_subprogram\b", lookup, re.M)
    if not entry:
        return []
    return list(variables(dump(image, "--debug-info=" + entry[1], "--show-children")))


def frame_rows(image, addresses):
    """Query LLVM once for variable sizes and frame-relative DWARF locations."""
    queries = "".join(f"FRAME {address:#x}\n" for address in addresses)
    output = subprocess.check_output(
        ["llvm-symbolizer-18", "--obj=" + str(image), "--output-style=JSON"],
        input=queries, text=True, errors="replace")
    for line in output.splitlines():
        result = json.loads(line)
        yield result["Address"]
        for entry in result.get("Frame", ()):
            size = entry.get("Size")
            offset = entry.get("FrameOffset")
            where = f"frame{offset:+#x}" if isinstance(offset, int) else "-"
            count = str(int(size, 0)) if size else "?"
            yield f'{entry.get("DeclLine", "-"):>5}  {count:>4} B  {where:>12}  {entry["Name"]}'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("addresses", nargs="+", type=lambda value: int(value, 16))
    parser.add_argument("--image", type=Path)
    parser.add_argument("--frame", action="store_true",
                        help="show byte sizes and offsets from the DWARF frame base instead of types")
    args = parser.parse_args()
    image = args.image or default_image()
    if args.frame:
        for row in frame_rows(image, args.addresses):
            print(row)
        return
    for address in args.addresses:
        print(hex(address))
        rows = locals_at(image, address)
        for line, depth, name, type_name in rows:
            print(f"{line:>5}  {'  ' * depth}{type_name} {name}")
        if not rows:
            print("  No named local variables found.")


if __name__ == "__main__":
    main()
