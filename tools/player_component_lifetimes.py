"""Verify player archive order and defaulted virtual teardown against XP2."""
import json
import re

from inline_assembly import Listings
from inventory import IMAGE, MODULE, ROOT, digest, require
from special_members import objdump
from xp2 import evidence


def verify():
    folder = evidence()
    image = IMAGE if IMAGE.is_file() else folder.parents[2] / IMAGE.parent.name / IMAGE.name
    require(digest(image) == MODULE, "wrong XP2 image")
    listings = Listings(folder)

    def body(address):
        start, size = listings.index[address]
        return listings.data[start:start + size].decode()

    def targets(text):
        return re.findall(r'(?:call|jmp) +[0-9a-f]+ <(.+)@plt>', text)

    pool = "RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>"
    blocks = f"eastl::vector<{pool}::BlockHeader*, eastl::allocator>"
    fresh = body("0x2b0d180")
    require(targets(fresh) == [blocks + "::vector()"] and "# 2dfbc10 " in fresh and
            "[rbx+0x20],xmm0" in fresh and "[rbx+0x30],0xffffffff" in fresh and
            "xorps  xmm0,xmm0" in fresh and "[rbx+0x38],xmm0" in fresh, "empty governor list")
    require("00000000 00000000 00000000 ffffffff" in objdump(
        image, "-s", "-j", ".rodata", "--start-address=0x2dfbc10", "--stop-address=0x2dfbc20"),
        "count, last index, generation and free head")
    require(targets(body("0x2b0d380")) == [pool + "::Destroy()", blocks + "::~vector()",
                                          blocks + "::~vector()"], "list teardown and unwind")
    verified = set()
    for line in (folder / "types.jsonl").open():
        if not re.search(r'"name":"GameCore::Player::(Governors|Congress)","namespace"', line):
            continue
        row = json.loads(line)
        owner, name = row["name"], row["short_name"]
        module = "GameCore/" + ("Player/Governors" if name == "Governors" else "Congress/Manager")
        source = (ROOT / f"src/{module}.cpp").read_text()
        header = (ROOT / f"include/{module}.hpp").read_text()
        require([base["name"] for base in row["bases"]] == ["GameCore::Player::Component::IInstance"], owner)
        addresses = {entry["linkage"][-4:-2]: hex(entry["rva"]) for member in row["members"]
                     if member["name"].lstrip("~") == name for entry in member["definitions"]}
        ctor, dtor, deleting = (addresses[key] for key in ("C2", "D2", "D0"))
        create = "0x2b09560" if name == "Governors" else "0x2a65ae0"
        require(f"{owner}::{name}()" in targets(body(create)), create)
        require(re.search(fr'<{owner}::Create\(\)\+.*?\n.{{0,1000}}?<{owner}::Register\('.encode(),
                          listings.data, re.S), f"{owner} gameplay factory")
        setup = body(ctor).split(" ret\n")[0]
        fields = [m for m in row["members"] if "offset" in m]
        variables = [m for m in fields if m["type"].startswith("FAutoVariable<")]
        names = [m["name"] for m in variables]
        require(re.findall(r'\b(m_\w+)\{"\1", m_syncArchive', header) == names, ctor)
        locations = re.findall(r'lea +rsi,\[rip[^\]]+\] +# ([0-9a-f]+)', setup)
        # Registration strings occupy consecutive bytes in .rodata.
        labels = ["Player::" + name, *names]
        data = b"".join(label.encode() + b"\0" for label in labels)
        address = int(locations[0], 16)
        dump = objdump(image, "-s", "-j", ".rodata", f"--start-address={address}",
                       f"--stop-address={address + len(data)}")
        raw = b"".join(bytes.fromhex(line[9:45]) for line in dump.splitlines()
                       if re.match(r"^ [0-9a-f]{7} ", line))
        require(raw == data and len(locations) == len(labels), ctor)
        for label, location in zip(labels, locations):
            require(int(location, 16) == address, label)
            address += len(label) + 1
        require(len([t for t in targets(setup) if ">::FAutoVariable(" in t]) == len(names), ctor)
        require(("call   QWORD PTR [rax+0x20]" in setup) == (name == "Congress"), ctor)
        require(f"// Linux XP2 RVA {dtor}\n// Linux XP2 RVA {deleting}\n{name}::~{name}() = default;" in source,
                f"{owner} default destructor")
        owned = [m for m in fields if m["name"] in ("m_pPlayer", "m_syncArchive", "m_aPlayerGovernors")
                 or m in variables]
        offsets = re.findall(r'lea +rdi,\[rbx\+(0x[0-9a-f]+)\]', body(dtor))
        require(offsets == [hex(m["offset"]) for m in reversed(owned)], dtor)
        calls = targets(body(dtor))
        expected = [m["type"].replace("1, 0", "1u, 0u") + "::~FAutoVariable()" for m in reversed(variables)]
        expected += ["FAutoArchive::~FAutoArchive()", "GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()"]
        if name == "Governors":
            expected.append("RecycledIDContainer<GameCore::Governor::Instance, 8u, 16u>::~RecycledIDContainer()")
        expected.append("GameCore::Player::Component::IInstance::~IInstance()")
        require(calls == expected, dtor)
        require(targets(body(deleting)) == [f"{owner}::~{name}()", "operator delete(void*)"], deleting)
        verified.add(name)
        print(f"{owner} factory, {len(names)} fields, reset dispatch and reverse teardown verified")

    require(verified == {"Congress", "Governors"}, "missing player owner")


if __name__ == "__main__":
    verify()
