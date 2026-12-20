"""Populate or verify GNU objdump block comments in pending XP2 bodies."""
import argparse
import json
import re

from inventory import MODULE, ROOT, digest, require
from class_assembly import read_tsv
from npc_ai_interface_lifetimes import proven_pending_abi_variants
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
ABI_PENDING = re.compile(
    r'^(?P<marker>// XP2 pending (?P<addr>0x[0-9a-f]+)\n)'
    r'(?P<listing>    /\* XP2 assembly\n(?:(?!^    \*/).)*^    \*/\n)'
    r'(?P<signature>[^\n]+::~[A-Za-z_]\w*\(\)) = default;\n', re.M | re.S)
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

    def render(self, text, path, partials=(), seen=None, abi_pending=None, abi_seen=None):
        if seen is None:
            seen = set()
        if abi_pending is None:
            abi_pending = {}
        if abi_seen is None:
            abi_seen = set()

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

        retained_abi = set()

        def retain_abi(m):
            address = m["addr"]
            owner, destructor = abi_pending.get(address, (None, None))
            require(owner is not None, f"{address}: unproven pending ABI destructor in {path}")
            require(path == ROOT / "src" / (owner.replace("::", "/") + ".cpp"),
                    f"{address}: ABI destructor provenance differs in {path}")
            name = owner.rsplit("::", 1)[1]
            require(m["signature"].strip() == f"{name}::~{name}()",
                    f"{address}: pending ABI marker is not on {owner}")
            previous = text[:m.start()].splitlines()
            require(previous and previous[-1] == f"// Linux XP2 RVA {destructor}",
                    f"{address}: missing implemented destructor RVA provenance")
            instructions = [line.strip() for line in m["listing"].splitlines()
                            if re.match(r"\s*0x[0-9a-f]+:", line)]
            require(instructions == [f"{address}: ud2"],
                    f"{address}: expected the original abstract D0 trap")
            source_module = owner.replace("::", "/")
            header = ROOT / "include" / f"{source_module}.hpp"
            test = ROOT / "tests" / f"{source_module}.cpp"
            require(f"// XP2 declaration {address}" in header.read_text()
                    and f"// XP2 test {address}" in test.read_text(),
                    f"{address}: missing source, declaration, or test provenance")
            require(address not in retained_abi and address not in abi_seen,
                    f"{address}: duplicate pending ABI listing")
            retained_abi.add(address)
            abi_seen.add(address)
            return m[0]

        result = ABI_PENDING.sub(retain_abi, result)
        ordinary_pending = text.count("// XP2 pending ") - len(retained_abi)
        require(count == ordinary_pending and
                count + len(retained) + len(retained_defaulted) + len(retained_abi) ==
                result.count("/* XP2 assembly\n"),
                f"unmatched pending body or extra listing in {path}")
        return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="insert missing listings or refresh stale ones")
    args = parser.parse_args()
    listings = Listings(evidence())
    abi_pending = proven_pending_abi_variants()
    abi_seen = set()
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
        after = listings.render(before, path, partials, seen, abi_pending, abi_seen)
        if after != before:
            require(args.write, f"missing or stale assembly in {path}")
            path.write_text(after)
            changed += 1
        files += int("// XP2 pending " in after)
        total += after.count("// XP2 pending ")
    require(seen == set(partials), f"missing partial listings {sorted(set(partials) - seen)}")
    require(abi_seen == set(abi_pending),
            f"missing pending abstract D0 listings {sorted(set(abi_pending) - abi_seen)}")
    print(f"{len(seen):,} partial listings verified")
    print(f"{len(abi_seen):,} abstract-base D0 listings retained")
    print(f"{total:,} listings in {files:,} files, {changed:,} changed")


if __name__ == "__main__":
    main()
