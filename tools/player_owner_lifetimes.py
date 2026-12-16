"""Verify nondeleting player child destructors and their deleting callers in Linux XP2."""
import json
import re

from class_assembly import read_tsv
from handler_assembly import check_plt, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES, trace
from special_members import Native, objdump

PLAYER = "GameCore::Player::Instance"
PARENT = f"GameCore::ParentPtr<{PLAYER}>"


def verify(native):
    records = list(read_tsv(ROOT / "docs/functions/player_owner_lifetimes.tsv"))
    owners = {row["implementation"].split("::~")[0] for row in records}
    types = native.folder / "types.jsonl"
    require(digest(types) == TYPES, "unexpected XP2 DWARF catalog")
    classes = {}
    for line in types.open():
        name = re.search(r'"name":"(GameCore::Player::\w+)","namespace"', line)
        if name and name[1] in owners | {PLAYER}:
            classes[name[1]] = json.loads(line)

    def fields(owner):
        return [m for m in classes[owner]["members"] if "offset" in m]

    caller = "0x2b2e9f0"
    require(native.symbols[caller] == [PLAYER + "::~Instance()"] * 2, caller)
    start, length = native.index[caller]
    sites = [line.split(":")[0].strip() for line in native.data[start:start + length].decode().splitlines()]
    body = native.body(caller)
    relocations = {0x1e79f60: "_ZdlPv"}
    for record in records:
        address = record["rva"]
        owner, name = record["implementation"].split("::~")
        require(not classes[owner]["bases"] and name == classes[owner]["short_name"], owner)
        [destructor] = [m for m in classes[owner]["members"] if m["name"] == "~" + name]
        require(not destructor["virtual"] and destructor["rvas"] == [int(address, 16)], address)
        variants = ["D2"] if name in ("CulturalIdentity", "NameManager", "Quests") else ["D1", "D2"]
        require(sorted(s for s, _ in native.raw[address]) == [symbol(owner, v) for v in variants], address)
        [child] = [field for field in fields(PLAYER) if field["type"] == owner + " *"]
        [i] = [n for n, insn in enumerate(body) if f"<{owner}::~{name}()@plt>" in insn]
        require(body[i-4:i] == (f'mov rbx,QWORD PTR [r15+{hex(child["offset"])}]', "test rbx,rbx",
                                "je " + sites[i+3][2:], "mov rdi,rbx") and
                body[i+1:i+3] == ("mov rdi,rbx", "call 1e79f60 <operator delete(void*)@plt>") and
                sites[i] in record["limits"], f"{owner} nullable child and separate delete")
        relocations[int(body[i].split()[1], 16)] = symbol(owner, variants[0])
        module = record["test"].split(":")[0][len("tests/"):-4]
        header = (ROOT / f"include/{module}.hpp").read_text()
        source = (ROOT / f"src/{module}.cpp").read_text()
        require(f"~{name}();" in header and
                f"// Linux XP2 RVA {address}\n{name}::~{name}() = default;" in source, address)
        if name in ("Scoring", "TurnManager"):
            native.ordinary_pair(address, owner, "~" + name)
        else:
            expected = []
            cursor = header.index(f"struct {name} {{")
            labels = [{"Goody_Hut": "PlayerGoodyHut", "NameManager": "PlayerNameManager"}.get(name, "Player::" + name)]
            for field in fields(owner):
                kind, key = field["type"], field["name"]
                cursor = header.index(" " + key, cursor)
                if kind == f"FAutoArchiveClassContainer<{owner}>":
                    target = "FAutoArchive::~FAutoArchive()"
                elif kind == PARENT:
                    target = PARENT + "::~ParentPtr()"
                elif kind.startswith("FAutoVariable<"):
                    target = kind.replace("1, 0", "1u, 0u").replace("<8>", "<8u>") + "::~FAutoVariable()"
                    labels.append(key)
                    require(header.startswith(f' {key}{{"{key}", m_syncArchive}};', cursor), key)
                else:
                    require(kind in ("bool", PLAYER + " *"), kind)
                    continue
                expected.append((field["offset"], target))
            calls, cleanup = trace(native, address, owner, {})
            require(not cleanup and calls == expected[::-1], f"{owner} reverse cleanup")
            [ctor] = [m for m in classes[owner]["members"] if m["name"] == name and m.get("rvas")]
            setup = "\n".join(native.body(hex(ctor["rvas"][0]))).split("\nret")[0]
            locations = re.findall(r'lea rsi,\[rip[^\]]+\] # (\w+)', setup)
            data = b"".join(label.encode() + b"\0" for label in labels)
            addr = int(locations[0], 16)
            dump = objdump(native.image, "-s", "-j", ".rodata", f"--start-address={addr}",
                           f"--stop-address={addr + len(data)}")
            raw = b"".join(bytes.fromhex(line[9:45]) for line in dump.splitlines()
                           if re.match(r"^ [0-9a-f]{7} ", line))
            require(raw == data and len(locations) == len(labels) and
                    f'm_syncArchive(*this, "{labels[0]}", sync)' in source, owner)
            for label, location in zip(labels, locations):
                require(int(location, 16) == addr, label)
                addr += len(label) + 1
        print(f'{sites[i]} {child["name"]} -> {address} {name} {"/".join(variants)}')
    with native.image.open("rb") as image:
        check_plt(native, image, relocations)


if __name__ == "__main__":
    verify(Native())
