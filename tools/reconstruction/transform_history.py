"""Recover historic moment signal subscriptions from their native member offsets."""
from functools import lru_cache
import re

from port import ROOT, rows
from transform_objects import block


@lru_cache(maxsize=1)
def dispatchers():
    signals, callbacks = {}, set()
    for record in rows(ROOT / "target/reconstruction/types.jsonl"):
        owner = record["name"]
        if owner == "GameCore::Game::Signals":
            signals = {m["offset"]: m for m in record["members"]
                       if m["kind"] == "field" and not m["static"] and "offset" in m}
        elif owner.startswith("GameCore::Game::History::"):
            # A virtual member pointer encodes a byte offset plus one.
            for member in record["members"]:
                if member.get("slot") == 4 and member["name"] == "OnSignal":
                    callbacks.add(owner)
    return signals, callbacks


def transform(row, body, code):
    owner = row["owner"]
    if not owner.startswith("GameCore::Game::History::") or row["method"] != "Initialize" \
            or len(code) != 34 or "Listen(" not in body or "game_attached" not in body:
        return
    signals, callbacks = dispatchers()
    field = re.fullmatch(r"lea r14,\[rax\+(0x[0-9a-f]+)\]", code[10])
    if not field or owner not in callbacks:
        return
    offset = int(field[1], 16)
    signal = signals.get(offset)
    if not signal:
        return

    # The short displacement for the first few fields saves three bytes.
    success = int(row["rva"], 16) + (0x4d if offset < 128 else 0x50)
    if code[:16] != (
            "push r15", "push r14", "push rbx", "sub rsp,0x30", "mov rbx,rdi",
            "call 1e3c9f0 <GameCore::Context::Globals::EditGame()@plt>", "test rax,rax",
            f"je {success:x}", "mov rdi,rax", "call 1e88b20 <GameCore::Game::Instance::GetSignals()@plt>",
            code[10], "mov r15,rsp", "mov edx,0x21", "xor ecx,ecx", "mov rdi,r15", "mov rsi,rbx"):
        return
    if code[17:20] != ("mov rdi,rbx", "mov rsi,r14", "mov rdx,r15") or code[21:] != (
            "mov rdi,rsp", code[22], "mov al,0x1", "add rsp,0x30", "pop rbx", "pop r14", "pop r15",
            "ret", "mov rbx,rax", "mov rdi,rsp", code[22], "mov rdi,rbx", "call 1f76d40 <_Unwind_Resume@plt>"):
        return
    slot = re.match(r"call [0-9a-f]+ <(std::__1::function<void \(.*?\)>) GameCore::Message::Slot<", code[16])
    if not slot or f"GameCore::Message::Slot<{owner}, void," not in code[16]:
        return
    if not re.match(r"call [0-9a-f]+ <void GameCore::Game::History::IHistoricMomentDispatcher::Listen<",
                    code[20]) or slot[1] not in code[20] or not code[22].endswith(f"<{slot[1]}::~function()@plt>"):
        return
    # DWARF spells pointee const before the type. GNU objdump puts it after.
    signal_type = re.sub(r"\bconst ([\w:]+)", r"\1 const", signal["type"])
    if signal_type.replace(" ", "") not in code[20].replace(" ", ""):
        return
    includes = ["GameCore/Context/Globals.hpp", "GameCore/Game/Instance.hpp",
                "GameCore/Game/Signals.hpp", "GameCore/Message/Functions.inl"]
    for name in ("GameCore::Player::CityID", "GameCore::PlotCoord"):
        if name in code[16]:
            includes.append(name.replace("::", "/") + ".hpp")
    cls = owner.split("::")[-1]
    return block("history-listener",
                 "if (auto* game = Context::Globals::EditGame()) {\n"
                 f"    Listen(game->GetSignals().{signal['name']},\n"
                 f"           Message::Slot(this, &{cls}::OnSignal));\n"
                 "}\nreturn true;", *includes)
