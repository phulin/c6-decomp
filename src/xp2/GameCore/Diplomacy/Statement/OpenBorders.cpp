#include "xp2/GameCore/Diplomacy/Statement/OpenBorders.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291b750
bool OpenBorders::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291b750: mov    r8,rdx
    0x291b753: mov    rcx,rsi
    0x291b756: mov    rdx,QWORD PTR [rdi]
    0x291b759: mov    rax,QWORD PTR [rdx+0x68]
    0x291b75d: lea    rsi,[rip+0x614d50]        # 2f304b4 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0x84>
    0x291b764: mov    rdx,rcx
    0x291b767: mov    rcx,r8
    0x291b76a: jmp    rax
    */
    xp2::unimplemented(0x291b750);
}

// XP2 pending 0x291b8e0
OpenBorders::~OpenBorders() {
    /* XP2 assembly
    0x291b8e0: push   rbx
    0x291b8e1: mov    rbx,rdi
    0x291b8e4: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x291b8e9: mov    rdi,rbx
    0x291b8ec: pop    rbx
    0x291b8ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291b8e0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
