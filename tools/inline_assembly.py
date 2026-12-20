"""Populate or verify GNU objdump block comments in pending XP2 bodies."""
import argparse
import json
import re

from inventory import MODULE, ROOT, digest, require
from class_assembly import read_tsv
from abstract_lifetimes import verify as verify_abstract_lifetimes
from xp2 import evidence

BODY = re.compile(
    r'^(?P<head>(?:// XP2 pending 0x[0-9a-f]+\n)+[^\n]+ \{\n)'
    r'(?:    /\* XP2 assembly\n(?:(?!^    \*/).)*^    \*/\n)*'
    r'(?P<tail>    (?:::)?xp2::unimplemented\((?P<addr>0x[0-9a-f]+)\);\n\})', re.M | re.S)
MARKER = re.compile(r"^// XP2 pending (0x[0-9a-f]+)$", re.M)


# A partial reconstruction still has an executable body and an RVA tag.
# Retain the original listing before its C++ statements without changing
# the stricter marker and abort checks on pending stubs.
PARTIAL = re.compile(
    r'^(?P<head>// Linux XP2 RVA (?P<addr>0x[0-9a-f]+)\n[^\n]+ \{\n)'
    r'(?:    /\* XP2 assembly\n(?:(?!^    \*/).)*^    \*/\n)?', re.M | re.S)
DEFAULTED_PARTIAL = re.compile(
    r'^(?P<markers>(?:// Linux XP2 RVA (?P<addr>0x[0-9a-f]+)\n)+)'
    r'(?P<signature>(?:(?:[A-Za-z_]\w*)::)*(?P<class>[A-Za-z_]\w*)::~(?P=class)\(\) = default;\n)'
    r'(?P<listings>(?:    /\* XP2 assembly\n(?:(?!^    \*/).)*^    \*/\n)*)', re.M | re.S)


def inline_partials():
    addresses = {}
    for path in (ROOT / "docs/functions").glob("*.tsv"):
        for row in read_tsv(path):
            if row.get("assembly") == "inline":
                require(row["status"] == "partial", f"non-partial listing in {path}")
                require(row["rva"] not in addresses, f"duplicate inline partial {row['rva']}")
                addresses[row["rva"]] = row["implementation"]
    return addresses


class Listings:
    def __init__(self, folder):
        meta = json.loads((folder / "assembly.json").read_text())
        require(meta["sha256"] == MODULE and meta["listing"] == digest(folder / "assembly.txt"), "wrong XP2 assembly cache")
        self.index = meta["index"]
        self.data = (folder / "assembly.txt").read_bytes()

    def render(self, text, path, partials=(), seen=None):
        if seen is None:
            seen = set()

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

        retained = set()

        def retain(m):
            addr = m["addr"]
            if addr not in partials:
                return m[0]
            require(addr not in retained and addr not in seen, f"duplicate partial listing {addr} in {path}")
            retained.add(addr)
            return m["head"] + block(addr)

        result = BODY.sub(insert, text)
        if partials:
            result = PARTIAL.sub(retain, result)
            seen.update(retained)

        retained_defaulted = set()

        def retain_defaulted(m):
            addresses = re.findall(r"^// Linux XP2 RVA (0x[0-9a-f]+)$", m["markers"], re.M)
            inline = [address for address in addresses if address in partials]
            if not inline:
                return m[0]
            expected = partials if isinstance(partials, dict) else {}
            for address in inline:
                implementation = expected.get(address)
                if implementation is not None:
                    owner, destructor = implementation.rsplit("::", 1)
                    source_owner = m["signature"].split("::~", 1)[0].strip()
                    require(destructor == f"~{m['class']}" and
                            (owner == source_owner or owner.endswith("::" + source_owner)),
                            f"{address}: inline listing is not for {implementation} in {path}")
                require(address not in retained_defaulted and address not in seen,
                        f"duplicate defaulted destructor listing {address} in {path}")
                retained_defaulted.add(address)
            return m["markers"] + m["signature"] + "".join(block(address) for address in inline)

        result = DEFAULTED_PARTIAL.sub(retain_defaulted, result)
        seen.update(retained_defaulted)

        require(count == text.count("// XP2 pending ") and
                count + len(retained) + len(retained_defaulted) == result.count("/* XP2 assembly\n"),
                f"unmatched pending body or extra listing in {path}")
        return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="insert missing listings or refresh stale ones")
    args = parser.parse_args()
    listings = Listings(evidence())
    verify_abstract_lifetimes()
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
    import execute_game_core
    execute_game_core.review(evidence(), listings)
    import lua_template_assembly
    lua_groups = lua_template_assembly.review(evidence(), listings)
    print(f"{sum(map(len, lua_groups.values())):,} Lua template listings verified")
    import blackboard_assembly
    storage = blackboard_assembly.review(evidence(), listings)
    print(f"{sum(map(len, storage.values())):,} behavior tree storage listings verified")
    import type_assembly
    type_groups = type_assembly.review(evidence(), listings)
    print(f"{sum(map(len, type_groups.values())):,} type lookup listings verified")
    import hash_assembly
    hashes = hash_assembly.review(evidence(), listings)
    print(f"{sum(map(len, hashes.values())):,} serialization hash listings verified")
    import export_assembly
    export_assembly.review(evidence(), listings)
    import signal_assembly
    signals = signal_assembly.review(evidence(), listings)
    print(f"{sum(map(len, signals.values())):,} signal listings verified")
    import array_assembly
    array_assembly.review(evidence(), listings)
    partials, seen = inline_partials(), set()
    total = files = changed = 0
    for path in sorted((ROOT / "src").rglob("*.cpp")):
        before = path.read_text()
        after = listings.render(before, path, partials, seen)
        if after != before:
            require(args.write, f"missing or stale assembly in {path}")
            path.write_text(after)
            changed += 1
        files += int("// XP2 pending " in after)
        total += after.count("// XP2 pending ")
    require(seen == set(partials), f"missing partial listings {sorted(set(partials) - seen)}")
    print(f"{len(seen):,} partial listings verified")
    print(f"{total:,} listings in {files:,} files, {changed:,} changed")


if __name__ == "__main__":
    main()
