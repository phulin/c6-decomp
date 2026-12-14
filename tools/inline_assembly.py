"""Populate or verify GNU objdump block comments in pending XP2 bodies."""
import argparse
import json
import re

from inventory import MODULE, ROOT, digest, require
from xp2 import evidence

BODY = re.compile(
    r'^(?P<head>(?:// XP2 pending 0x[0-9a-f]+\n)+[^\n]+ \{\n)'
    r'(?:    /\* XP2 assembly\n(?:(?!^    \*/).)*^    \*/\n)*'
    r'(?P<tail>    (?:::)?xp2::unimplemented\((?P<addr>0x[0-9a-f]+)\);\n\})', re.M | re.S)
MARKER = re.compile(r"^// XP2 pending (0x[0-9a-f]+)$", re.M)


class Listings:
    def __init__(self, folder):
        meta = json.loads((folder / "assembly.json").read_text())
        require(meta["sha256"] == MODULE and meta["listing"] == digest(folder / "assembly.txt"), "wrong XP2 assembly cache")
        self.index = meta["index"]
        self.data = (folder / "assembly.txt").read_bytes()

    def render(self, text, path):
        def block(a):
            start, size = self.index[a]
            body = self.data[start:start + size].decode()
            require(body.startswith(f"    {a}:") and body.endswith("\n"), f"invalid listing for {a}")
            body = body.replace("*/", "* /").replace("/*", "/ *")
            return "    /* XP2 assembly\n" + body + "    */\n"

        count = 0

        def insert(m):
            nonlocal count
            addresses = MARKER.findall(m["head"])
            require(m["addr"] == addresses[0], f"wrong pending address in {path}")
            count += len(addresses)
            return m["head"] + "".join(map(block, addresses)) + m["tail"]

        result = BODY.sub(insert, text)
        require(count == text.count("// XP2 pending ") == result.count("/* XP2 assembly\n"),
                f"unmatched pending body or extra listing in {path}")
        return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="insert missing listings or refresh stale ones")
    args = parser.parse_args()
    listings = Listings(evidence())
    # Deleted template copies are represented by operation digests, including
    # every address and every normalized instruction, not by pending blocks.
    import template_assembly
    groups = template_assembly.group(evidence(), template_assembly.universe(ROOT), listings)
    template_assembly.review(groups, write=False)
    print(f"{sum(map(len, groups.values())):,} template listings verified")
    import property_assembly
    property_assembly.review(evidence(), listings)
    import definition_builder_assembly
    definition_builder_assembly.review(evidence(), listings)
    import lua_template_assembly
    lua_groups = lua_template_assembly.review(evidence(), listings)
    print(f"{sum(map(len, lua_groups.values())):,} Lua template listings verified")
    import blackboard_assembly
    storage = blackboard_assembly.review(evidence(), listings)
    print(f"{sum(map(len, storage.values())):,} behavior tree storage listings verified")
    import type_assembly
    type_groups = type_assembly.review(evidence(), listings)
    print(f"{sum(map(len, type_groups.values())):,} type lookup listings verified")
    import signal_assembly
    signals = signal_assembly.review(evidence(), listings)
    print(f"{sum(map(len, signals.values())):,} signal listings verified")
    total = files = changed = 0
    for path in sorted((ROOT / "src").rglob("*.cpp")):
        before = path.read_text()
        after = listings.render(before, path)
        if after != before:
            require(args.write, f"missing or stale assembly in {path}")
            path.write_text(after)
            changed += 1
        files += int("// XP2 pending " in after)
        total += after.count("// XP2 pending ")
    print(f"{total:,} listings in {files:,} files, {changed:,} changed")


if __name__ == "__main__":
    main()
