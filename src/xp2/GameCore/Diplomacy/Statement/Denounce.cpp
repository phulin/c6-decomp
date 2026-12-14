#include "xp2/GameCore/Diplomacy/Statement/Denounce.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x2919820
bool Denounce::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x2919820: mov    r8,rdx
    0x2919823: mov    rcx,rsi
    0x2919826: mov    rdx,QWORD PTR [rdi]
    0x2919829: mov    rax,QWORD PTR [rdx+0x68]
    0x291982d: lea    rsi,[rip+0x616c94]        # 2f304c8 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0x98>
    0x2919834: mov    rdx,rcx
    0x2919837: mov    rcx,r8
    0x291983a: jmp    rax
    */
    xp2::unimplemented(0x2919820);
}

// XP2 pending 0x29199c0
Denounce::~Denounce() {
    /* XP2 assembly
    0x29199c0: push   rbx
    0x29199c1: mov    rbx,rdi
    0x29199c4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x29199c9: mov    rdi,rbx
    0x29199cc: pop    rbx
    0x29199cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29199c0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
