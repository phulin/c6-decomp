#include "xp2/GameCore/Diplomacy/Statement/Embassy.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x2919a70
bool Embassy::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x2919a70: mov    r8,rdx
    0x2919a73: mov    rcx,rsi
    0x2919a76: mov    rdx,QWORD PTR [rdi]
    0x2919a79: mov    rax,QWORD PTR [rdx+0x68]
    0x2919a7d: lea    rsi,[rip+0x625edb]        # 2f3f95f <typeinfo name for GameCore::Game::Gossip::Occurrence+0x2df>
    0x2919a84: mov    rdx,rcx
    0x2919a87: mov    rcx,r8
    0x2919a8a: jmp    rax
    */
    xp2::unimplemented(0x2919a70);
}

// XP2 pending 0x2919c00
Embassy::~Embassy() {
    /* XP2 assembly
    0x2919c00: push   rbx
    0x2919c01: mov    rbx,rdi
    0x2919c04: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x2919c09: mov    rdi,rbx
    0x2919c0c: pop    rbx
    0x2919c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2919c00);
}

} // namespace xp2::GameCore::Diplomacy::Statement
