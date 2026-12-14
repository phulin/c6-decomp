#include "xp2/GameCore/Diplomacy/Statement/MakePeace.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291b510
bool MakePeace::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291b510: mov    r8,rdx
    0x291b513: mov    rcx,rsi
    0x291b516: mov    rdx,QWORD PTR [rdi]
    0x291b519: mov    rax,QWORD PTR [rdx+0x68]
    0x291b51d: lea    rsi,[rip+0x4ecb78]        # 2e0809c <typeinfo name for GameCore::AI::StateVector+0x1ec>
    0x291b524: mov    rdx,rcx
    0x291b527: mov    rcx,r8
    0x291b52a: jmp    rax
    */
    xp2::unimplemented(0x291b510);
}

// XP2 pending 0x291b6a0
MakePeace::~MakePeace() {
    /* XP2 assembly
    0x291b6a0: push   rbx
    0x291b6a1: mov    rbx,rdi
    0x291b6a4: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x291b6a9: mov    rdi,rbx
    0x291b6ac: pop    rbx
    0x291b6ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291b6a0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
