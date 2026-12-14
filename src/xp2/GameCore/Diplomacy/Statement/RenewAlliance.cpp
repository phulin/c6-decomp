#include "xp2/GameCore/Diplomacy/Statement/RenewAlliance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291be90
bool RenewAlliance::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291be90: mov    r8,rdx
    0x291be93: mov    rcx,rsi
    0x291be96: mov    rdx,QWORD PTR [rdi]
    0x291be99: mov    rax,QWORD PTR [rdx+0x68]
    0x291be9d: lea    rsi,[rip+0x614634]        # 2f304d8 <typeinfo name for GameCore::Diplomacy::Statement::FirstMeeting+0xa8>
    0x291bea4: mov    rdx,rcx
    0x291bea7: mov    rcx,r8
    0x291beaa: jmp    rax
    */
    xp2::unimplemented(0x291be90);
}

// XP2 pending 0x291c020
RenewAlliance::~RenewAlliance() {
    /* XP2 assembly
    0x291c020: push   rbx
    0x291c021: mov    rbx,rdi
    0x291c024: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x291c029: mov    rdi,rbx
    0x291c02c: pop    rbx
    0x291c02d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291c020);
}

} // namespace xp2::GameCore::Diplomacy::Statement
