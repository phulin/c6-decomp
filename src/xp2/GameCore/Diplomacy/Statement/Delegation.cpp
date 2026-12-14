#include "xp2/GameCore/Diplomacy/Statement/Delegation.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x2919570
bool Delegation::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x2919570: mov    r8,rdx
    0x2919573: mov    rcx,rsi
    0x2919576: mov    rdx,QWORD PTR [rdi]
    0x2919579: mov    rax,QWORD PTR [rdx+0x68]
    0x291957d: lea    rsi,[rip+0x616c33]        # 2f301b7 <typeinfo name for GameCore::Diplomacy::Statement::Defeat+0x27>
    0x2919584: mov    rdx,rcx
    0x2919587: mov    rcx,r8
    0x291958a: jmp    rax
    */
    xp2::unimplemented(0x2919570);
}

// XP2 pending 0x2919700
Delegation::~Delegation() {
    /* XP2 assembly
    0x2919700: push   rbx
    0x2919701: mov    rbx,rdi
    0x2919704: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x2919709: mov    rdi,rbx
    0x291970c: pop    rbx
    0x291970d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2919700);
}

} // namespace xp2::GameCore::Diplomacy::Statement
