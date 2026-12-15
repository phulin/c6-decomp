"""Check the XP2 era score products, their factories and both player slots."""
import json
import re

from amount_effects import verify_amounts
from class_assembly import read_tsv
from handler_assembly import SLOTS, check_plt
from inventory import ROOT, digest, require
from row_lifetimes import TYPES
from special_members import Native

PREFIX = "GameEffects::Effects::AdjustPlayerEraScorePer"
GAME = "call 1f78450 <GameCore::Context::Globals::GetGame()@plt>"
EDIT = "call 1f724a0 <GameCore::Game::Eras::Edit()@plt>"
ID = "call 1fb0810 <GameCore::Player::Instance::GetID() const@plt>"


def dispatch(address, method, change):
    if method == "Apply":
        return ("push r15", "push r14", "push rbx", "mov rbx,rsi", "mov r14,rdi", GAME,
                "test rax,rax", f"je {address + 0x37:x}", EDIT, "mov r15,rax", "mov rdi,rbx",
                ID, "mov edx,DWORD PTR [r14+0x8]", "mov rdi,r15", "mov esi,eax", change,
                "mov al,0x1", f"jmp {address + 0x39:x}", "xor eax,eax", "pop rbx", "pop r14", "pop r15", "ret")
    return ("push r15", "push r14", "push r12", "push rbx", "push rax", "mov r15,rsi", "mov r14,rdi",
            GAME, "xor ebx,ebx", "test rax,rax", f"je {address + 0x3c:x}", EDIT, "mov r12,rax",
            "mov rdi,r15", ID, "sub ebx,DWORD PTR [r14+0x8]", "mov rdi,r12", "mov esi,eax", "mov edx,ebx",
            change, "mov bl,0x1", "mov eax,ebx", "add rsp,0x8", "pop rbx", "pop r12", "pop r14", "pop r15", "ret")


def check():
    native = Native()
    types = native.folder / "types.jsonl"
    slots = native.folder.parent / "graph/slots.tsv"
    require(digest(types) == TYPES and digest(slots) == SLOTS, "wrong XP2 indexes")
    with types.open() as stream:
        layouts = [t for line in stream if PREFIX in line and (t := json.loads(line))["name"].startswith(PREFIX)]
    require(len(layouts) == 21, "era score products")
    records = {r["implementation"]: r["rva"] for r in read_tsv(ROOT / "docs/functions/eras.tsv")}
    table = {(r["owner"], r["slot"]): r["target"] for r in read_tsv(slots) if r["owner"].startswith(PREFIX)}
    imports = {}
    for layout in layouts:
        owner = layout["name"]
        base, = layout["bases"]
        require(base["name"] == "GameEffects::Effects::PlayerEffect" and
                [m["name"] for m in layout["members"] if "offset" in m] == ["m_Amount"], owner)
        methods = {m["name"]: m for m in layout["members"] if "rva" in m}
        target = "GameCore::Game::Eras::ChangePlayerEraScorePer" + owner.removeprefix(PREFIX)
        linkage, = native.raw[records[target]]
        for method in (layout["short_name"], "Initialize", "Apply", "Remove"):
            addr = methods[method]["rva"]
            require(records[owner + "::" + method] == hex(addr), owner)
        for method, slot in (("Apply", "0x68"), ("Remove", "0x70")):
            addr = methods[method]["rva"]
            require(methods[method]["decl"] == f"virtual bool {method}(GameEffects::PlayerReference object);" and
                    table[owner, slot] == hex(addr), owner)
            body = native.body(hex(addr))
            change, = [op for op in body if target + "(GameCore::PlayerTypes, int)@plt>" in op]
            call = re.fullmatch(r"call ([0-9a-f]+) <.*>", change)
            require(call and body == dispatch(addr, method, change), hex(addr))
            imports[int(call[1], 16)] = linkage[0]
    with native.image.open("rb") as image:
        check_plt(native, image, imports)
    print("Verified 42 XP2 player slots, game guards, score changes and return paths")
    verify_amounts(native, layouts, ["GameEffects/Effects/Eras.hpp"])


if __name__ == "__main__":
    check()
