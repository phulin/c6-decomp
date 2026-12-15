"""Verify implicit modifier-object destructors and their two distinct release paths."""
import json
import re

from class_assembly import read_tsv
from effect_lifetimes import RESTORE, SAVE, emitted
from handler_assembly import DELETE, SLOTS, check_plt, check_slots, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native

NS = "GameEffects::Objects::"
BASE = NS + "ModifierObject"
COMPLETE = "0x23358c0"


def check_base(native, layout):
    fields = [(m["name"], m["offset"]) for m in layout["members"] if "offset" in m]
    require(fields == [("m_InstanceId", 24), ("m_ModifiersOwnedByThis", 32), ("m_ModifiersAffectingThis", 56),
                       ("m_Requirements", 80), ("m_RequirementSets", 152), ("m_OnDestroyedEvent", 224)], BASE)
    ctor = native.body("0x23357f0")
    require(ctor[10:17] == ("mov DWORD PTR [rbx+0x18],0x0", "lea r14,[rbx+0x50]", "xorps xmm0,xmm0",
                            "movups XMMWORD PTR [rbx+0x40],xmm0", "movups XMMWORD PTR [rbx+0x30],xmm0",
                            "movups XMMWORD PTR [rbx+0x20],xmm0", "mov rdi,r14") and
            "weak_ptr<GameEffects::IRequirement>" in ctor[17] and
            ctor[18:20] == ("lea r12,[rbx+0x98]", "mov rdi,r12") and
            "weak_ptr<GameEffects::IRequirementSet>" in ctor[20] and
            ctor[21] == "lea rdi,[rbx+0xe0]" and "::Signal(" in ctor[24], BASE)
    code = native.body(COMPLETE)
    require(len(code) == 18 and "vtable for " + BASE + "+" in code[2] and
            code[-3:] == RESTORE + ("jmp 1e2e090 <GameEffects::IModifierObject::~IModifierObject()@plt>",), BASE)
    kinds = ("::~ProtoSignal()", "weak_ptr<GameEffects::IRequirementSet>", "weak_ptr<GameEffects::IRequirement>",
             "__vector_base<std::__1::tuple<", "__vector_base<int,")
    for i, ((name, offset), kind) in enumerate(zip(reversed(fields), kinds)):
        setup, call = code[5 + i * 2:7 + i * 2]
        require(setup == f"lea rdi,[rbx+{offset:#x}]" and call.startswith("call ") and kind in call and
                "::~" in call, name)


def verify(native, records):
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "wrong XP2 indexes")
    owners = {r["implementation"].split("::~")[0]: r["rva"] for r in records}
    require(len(owners) == len(records) == 16, "object inventory")
    layouts = {}
    with types.open() as stream:
        for line in stream:
            if NS in line and ((row := json.loads(line))["name"] in owners or row["name"] == BASE):
                layouts[row["name"]] = row
    check_base(native, layouts[BASE])
    primary = {owner: [] for owner in owners}
    controls = {f"std::__1::__shared_ptr_emplace<{o}, GameEffects::Memory::Allocator<{o}> >": o for o in owners}
    releases = {}
    for row in read_tsv(slots):
        owner = row["owner"]
        if owner in primary and row["subobject"] == "0":
            primary[owner].append(row)
        if owner in controls and row["slot"] == "0x10":
            a = row["target"]
            require(row["rtti"] == owner and row["subobject"] == "0" and
                    native.symbols[a] == [owner + "::__on_zero_shared()"], owner)
            releases[controls[owner]] = native.body(a)
    aliases = sorted((symbol(o, v), 78) for o in (*owners, BASE, NS + "District") for v in ("D1", "D2"))
    require(sorted(native.raw[COMPLETE]) == aliases, COMPLETE)
    with native.image.open("rb") as image:
        check_plt(native, image, {DELETE: "_ZdlPv", 0x1e7cec0: symbol(BASE, "D2")})
    for owner, address in owners.items():
        row = layouts[owner]
        method, = [m for m in row["members"] if m["name"].startswith("~")]
        name = row["short_name"]
        require(row["bases"][0]["decl"] == "public " + BASE and row["bases"][0]["offset"] == 0 and
                method["decl"] == f"virtual ~{name}();" and method["rvas"] == [int(address, 16)] and
                method["linkages"] == [symbol(owner, "D0")] and native.raw[address] == [(symbol(owner, "D0"), 18)],
                owner)
        check_slots(primary[owner], COMPLETE, address)
        target = f"1e7cec0 <{BASE}::~ModifierObject()@plt>"
        require(native.body(address) == SAVE + ("call " + target,) + RESTORE +
                ("jmp 1e79f60 <operator delete(void*)@plt>",), address)
        expected = ("add rdi,0x18", "jmp " + target)
        if name in ("Player", "Team"):
            expected = ("mov rax,QWORD PTR [rdi+0x18]", "add rdi,0x18", "jmp QWORD PTR [rax]")
        require(releases[owner] == expected, owner)


def check_host(records):
    headers = {r["header"] for r in records}
    source = ['extern "C" void drop(GameEffects::IModifierObject* p) { delete p; }',
              'extern "C" void end(GameEffects::IModifierObject* p) { p->~IModifierObject(); }']
    for row in records:
        name = row["implementation"].split("::~")[1]
        header = (ROOT / "include" / row["header"]).read_text()
        require(re.search(r"// Linux XP2 RVA " + row["rva"] + r"\n(?:class|struct) " + name + r" final :", header), name)
        source.extend([f'extern "C" void drop_{name}({NS}{name}* p) {{ delete p; }}',
                       f'extern "C" void end_{name}({NS}{name}* p) {{ p->~{name}(); }}'])
    code = emitted(headers, [], source)
    require(code["drop"] == ("test rdi,rdi", "je b <drop+0xb>", "mov rax,QWORD PTR [rdi]",
                             "jmp QWORD PTR [rax+0x8]", "ret") and
            code["end"] == ("mov rax,QWORD PTR [rdi]", "jmp QWORD PTR [rax]"), "interface dispatch")
    base = symbol(BASE, "D2")
    for row in records:
        name = row["implementation"].split("::~")[1]
        require(code["end_" + name] == ("jmp " + base,) and
                code["drop_" + name] == ("test rdi,rdi", f"je 17 <drop_{name}+0x17>", *SAVE,
                                        "call " + base, *RESTORE, "jmp _ZdlPv", "ret"), name)
    kinds = ("6Signal", "20SimpleRequirementSet", "12IRequirement", "6vectorISt4pair", "6vectorIi",
             symbol("GameEffects::IModifierObject", "D2"))
    calls = [op for op in code[base] if op.startswith(("call ", "jmp "))]
    require(len(calls) == len(kinds) and all(k in op and op.endswith("D2Ev") for k, op in zip(kinds, calls)), BASE)


if __name__ == "__main__":
    rows = list(read_tsv(ROOT / "docs/functions/object_lifetimes.tsv"))
    verify(Native(), rows)
    check_host(rows)
    print("Verified 16 XP2 object lifetimes, shared releases and Clang destructor callers")
