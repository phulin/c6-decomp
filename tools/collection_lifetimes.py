"""Verify XP2 SimpleCollection lifetimes against DWARF and native handle usage."""
from collections import Counter, defaultdict
import json
import re

from class_assembly import read_tsv
from handler_assembly import DELETE, SLOTS, check_plt, symbol
from inventory import ROOT, digest, require
from row_lifetimes import TYPES, trace
from special_members import Native, objdump

BASE = "GameEffects::Collections::SimpleCollection"
HANDLE = "GameCore::Message::Handle"
COMPONENT = "GameCore::Player::ComponentID"
UNIT = "GameCore::Player::UnitID"
COMBAT = (88, "GameEffects::CombatProposals *", "m_CombatProposals")
PLOTS = (88, "GameEffects::PlotYields *", "m_PlotYields")
PLAYER = "GameCore::PlayerTypes"


def check_factory(native, owner, row, ctor, callers):
    allocate, = callers[ctor]
    factory, = callers[allocate]
    creation = native.body(factory)
    require(any("::allocate_shared<" in op and owner in op for op in creation) and
            "call QWORD PTR [rax]" in creation, factory)
    code = native.body(allocate)
    call, = [i for i, op in enumerate(code) if owner + "::" + row["short_name"] + "()@plt" in op]
    # Value initialization clears the object after the shared control block.
    size = row["size"]
    stores = ["xorps xmm0,xmm0"]
    stores.extend(f"movups XMMWORD PTR [rbx+{24 + i * 16:#x}],xmm0"
                  for i in reversed(range(size // 16)))
    if size % 16:
        require(size % 16 == 8, owner)
        stores.append(f"mov QWORD PTR [rbx+{24 + size - 8:#x}],0x0")
    stores.append("mov rdi,r15")
    require("add r15,0x18" in code[:call] and list(code[call-len(stores):call]) == stores, allocate)


def check_members(native, owner, row, addresses, module, got):
    ctor, complete, deleting = addresses
    name = row["short_name"]
    fields = [m for m in row["members"] if m["kind"] == "field"]
    handles = {m["offset"]: m["name"] for m in fields if m["type"] == HANDLE}
    other = [(m["offset"], m["type"], m["name"]) for m in fields if m["type"] != HANDLE]
    require(other == {
        "MajorOpposingPlayers": [(88, "GameCore::TeamTypes", "m_eTeam")],
        "PlayerBuiltCities": [(88, PLAYER, "m_OwningPlayer")],
        "EmergencyCombats": [COMBAT],
        "PlayerCombat": [COMBAT, (96, PLAYER, "m_PlayerId")],
        "UnitCombat": [COMBAT, (96, UNIT, "m_UnitId")],
        "CityPlotYields": [PLOTS, (96, COMPONENT, "m_CityId")],
        "PlayerPlotYields": [PLOTS, (96, PLAYER, "m_ePlayer")],
        "SinglePlotYields": [PLOTS, (96, "GameEffects::PlotIndex", "m_PlotIndex")],
    }.get(name, []), owner)
    header = (ROOT / f"include/{module}.hpp").read_text()
    body = header.split(f"struct {name} final : SimpleCollection {{", 1)[1].split("\n};", 1)[0]
    require(re.findall(r"GameCore::Message::Handle (\w+);", body) == list(handles.values()), name)
    for _, kind, field in other:
        default = {UNIT: "", COMPONENT: "{-1, 0, UINT32_MAX}"}.get(kind, " = nullptr" if kind.endswith("*") else "{}")
        require(kind.replace(" *", "*") + " " + field + default + ";" in body, name)

    create = [(0, BASE + "::SimpleCollection()"), (0, "vptr")]
    if name == "CityPlotYields":
        create.append((96, COMPONENT + "::ComponentID()"))
    if name == "UnitCombat":
        create.append((96, UNIT + "::UnitID()"))
    create.extend((offset, HANDLE + "::Handle()") for offset in handles)
    drop = [(offset, HANDLE + "::~Handle()") for offset in reversed(handles)]
    drop.append((0, BASE + "::~SimpleCollection()"))
    events, pads = trace(native, ctor, owner, got)
    require(events == create and len(pads) == len(handles), ctor)
    for i, pad in enumerate(pads, 1):
        require(tuple(drop[i:] + [("exception", "_Unwind_Resume")]) in pad, ctor)

    source = (ROOT / f"src/{module}.cpp").read_text()
    require(f"// Linux XP2 RVA {ctor}\n{name}::{name}(" in source and
            f"// Linux XP2 RVA {complete}\n// Linux XP2 RVA {deleting}\n{name}::~{name}()" in source, owner)
    cleanup = source.split(f"{name}::~{name}()", 1)[1].split("\n}", 1)[0]
    if len(handles) > 1:
        require(cleanup.startswith(f" {{ Disconnect(); }}\n\nvoid {name}::Disconnect() {{\n"), name)
    unsubscribe = re.findall(r"(\w+)\.Unsubscribe\(\);", cleanup)
    require(sorted(unsubscribe) == sorted(handles.values()), owner)
    offsets = {field: offset for offset, field in handles.items()}
    disconnect = [(offsets[field], HANDLE + "::Unsubscribe()") for field in unsubscribe]
    events, pads = trace(native, complete, owner, got)
    require(events == [(0, "vptr")] + disconnect + drop and len(pads) == 1 and
            tuple(drop + [("exception", "__clang_call_terminate")]) in pads[0], complete)
    require(trace(native, deleting, owner, got) ==
            ([(0, owner + "::~" + name + "()"), (0, "operator delete(void*)")], []), deleting)

    # The assignment order can differ from both declaration and cleanup order.
    init, = [m["rvas"][0] for m in row["members"] if m["name"] == "OnInitialize"]
    ops = native.body(hex(init))
    assigned = [int(m[1] or m[2], 16) for op in ops if (m := re.fullmatch(
        r"(?:lea rdi,\[rbx\+(0x\w+)\]|add rbx,(0x\w+))", op))]
    if "sub rbx,0xffffffffffffff80" in ops:
        assigned.append(128)
    if name.endswith("PlotYields"):
        source = (ROOT / "src/GameCore/City/Founding.cpp").read_text()
    initialize = source.split(f"bool {name}::OnInitialize() {{", 1)[1].split("\n}", 1)[0]
    if name in ("PlayerCombat", "UnitCombat"):
        method = "When" + name + "Proposed"
        require(sum("CombatProposals::" + method + "(" in op for op in ops) == 1, name)
        bound = re.findall(r"(\w+) = m_CombatProposals->" + method + r"\(", initialize)
    else:
        bound = re.findall(r"(\w+) = .*\.SubscribeHandle\(", initialize)
    if len(handles) == 1:
        (offset, field), = handles.items()
        reg = "r14" if name == "CityTrainedUnits" else "rbx"
        i, = [i for i, op in enumerate(ops) if "Handle::operator=(" in op]
        require(f"mov {reg},rdi" in ops[:i] and ops[i-3] == f"add {reg},{offset:#x}" and
                ops[i-1] == "mov rdi," + reg and "Handle::~Handle()" in ops[i+2] and
                ("::Subscribe(" in ops[i-4] or "::When" + name + "Proposed(" in ops[i-4]), name)
        assigned = [offset]
        require(initialize.lstrip().startswith(field + ".Unsubscribe();") and
                all(body.index(" " + key) < body.index("GameCore::Message::Handle " + field)
                    for _, _, key in other), name)
    require(sum("Handle::operator=(" in op for op in ops) == len(assigned) and
            bound == [handles[x] for x in assigned] and
            set(handles.values()) - set(bound) ==
            ({"m_CombatProposalRemoved"} if name == "EmergencyCombats" else set()), name)
    return len(handles)


def verify(native):
    rows = list(read_tsv(ROOT / "docs/functions/collection_lifetimes.tsv"))
    records = {r["rva"]: r["implementation"] for r in rows}
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(len(records) == len(rows) == 84 and digest(types) == TYPES and digest(slots) == SLOTS,
            "unexpected collection evidence")
    require(native.body("0x1fe21f0") == ("movabs rax,0xffffffff0000ffff", "mov QWORD PTR [rdi],rax", "ret")
            and native.body("0x21a7450") == ("push rbx", "mov rbx,rdi",
                "call 1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>",
                "mov WORD PTR [rbx+0x2],0x1", "pop rbx", "ret")
            and native.body("0x2d52050") == ("xorps xmm0,xmm0", "movups XMMWORD PTR [rdi],xmm0", "ret"),
            "unexpected ComponentID or Handle initial value")
    modules = {r["rva"]: r["module"] for r in read_tsv(ROOT / "docs/scaffold_inventory.tsv")}
    owners = defaultdict(dict)
    keyed = {"0x2341590": ("WhenPlayerCombatProposed", PLAYER),
             "0x2343600": ("WhenUnitCombatProposed", COMPONENT)}
    for m in read_tsv(native.folder / "methods.tsv"):
        a = m["rva"]
        if a in keyed:
            method, key = keyed.pop(a)
            calls = [op for op in native.body(a) if op.startswith("call ")]
            require(m["owner"] == "GameEffects::CombatProposals" and
                    m["declaration"].startswith(f"{HANDLE} {method}({key} ") and
                    f"map<{key}," in calls[0] and "::operator[](" in calls[0] and
                    "::Subscribe(" in calls[2] and "::GetSubscriptionCount()" in calls[4] and
                    "::erase(" in calls[5] and "Handle::~Handle()" in calls[-2], a)
        if a not in records:
            continue
        owner, method = m["owner"], m["method"]
        name = owner.split("::")[-1]
        variants = tuple(sorted(s[-4:-2] for s, _ in native.raw[a]))
        kind = {("C2",): "ctor", ("D1", "D2"): "complete", ("D0",): "deleting"}[variants]
        require(records[a] == owner + "::" + method and kind not in owners[owner] and
                m["declaration"] == (name + "();" if kind == "ctor" else "virtual ~" + name + "();") and
                sorted(s for s, _ in native.raw[a]) == [symbol(owner, v) for v in variants], a)
        owners[owner][kind] = a
    require(not keyed and len(owners) == 28, "missing collections")
    controls = {f"std::__1::__shared_ptr_emplace<{o}, GameEffects::Memory::Allocator<{o}> >": o for o in owners}
    releases = {}
    tables = defaultdict(dict)
    for r in read_tsv(slots):
        if r["owner"] in controls and r["slot"] == "0x10":
            target = r["target"]
            require(r["subobject"] == "0" and r["rtti"] == r["owner"] and
                    native.symbols[target] == [r["owner"] + "::__on_zero_shared()"], target)
            releases[controls[r["owner"]]] = native.body(target)
        if r["owner"] in owners:
            require(r["subobject"] == "0" and r["rtti"] == r["owner"], r["owner"])
            tables[r["owner"]][r["slot"]] = r["target"]
    callers = defaultdict(list)
    targets = {a["ctor"] for a in owners.values()}
    for _ in range(2):
        with (slots.parent / "direct.tsv").open() as stream:
            for line in stream:
                fields = line.split("\t")
                if fields[4] in targets:
                    callers[fields[4]].append(fields[0])
        targets = {source for target in targets for source in callers[target]}
    got = {int(addr, 16): name for addr, name in re.findall(
        r"^(\w+)\s+R_X86_64_GLOB_DAT\s+(\S+)$", objdump(native.image, "-R"), re.M)}
    imports = {DELETE: "_ZdlPv"}
    groups = Counter()
    for line in types.open():
        if BASE not in line or (row := json.loads(line))["name"] not in owners:
            continue
        owner = row["name"]
        entries = owners.pop(owner)
        addresses = tuple(entries[k] for k in ("ctor", "complete", "deleting"))
        ctor, complete, deleting = addresses
        method, = [m for m in row["members"] if m["name"] == row["short_name"]]
        require(method.get("artificial") and method["rvas"] == [int(ctor, 16)] and
                [(b["decl"], b["offset"]) for b in row["bases"]] == [("public " + BASE, 0)] and
                tables[owner]["0x50"] == complete and tables[owner]["0x58"] == deleting, owner)
        check_factory(native, owner, row, ctor, callers)
        # Shared storage is destroyed in place. Only D0 frees the incoming address.
        code = native.body(deleting)
        require(code[-1] == "jmp 1e79f60 <operator delete(void*)@plt>" and
                releases[owner] == ("add rdi,0x18", "jmp " + code[2].removeprefix("call ")), owner)
        imports[int(code[2].split()[1], 16)] = symbol(owner, "D2")
        count = check_members(native, owner, row, addresses, modules[complete], got)
        groups[count] += 1
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    require(not owners, "missing DWARF layouts")
    print(f"Verified 28 XP2 collection factories and 84 lifetime entries. Collections by handle count: {dict(groups)}")


if __name__ == "__main__":
    verify(Native())
