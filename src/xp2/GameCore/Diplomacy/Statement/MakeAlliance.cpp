#include "xp2/GameCore/Diplomacy/Statement/MakeAlliance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291a780
bool MakeAlliance::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291a780: mov    r8,rdx
    0x291a783: mov    rcx,rsi
    0x291a786: mov    rdx,QWORD PTR [rdi]
    0x291a789: mov    rax,QWORD PTR [rdx+0x68]
    0x291a78d: lea    rsi,[rip+0x615dd5]        # 2f30569 <typeinfo name for GameCore::Diplomacy::Statement::Greeting+0x29>
    0x291a794: mov    rdx,rcx
    0x291a797: mov    rcx,r8
    0x291a79a: jmp    rax
    */
    xp2::unimplemented(0x291a780);
}

// XP2 pending 0x291a910
MakeAlliance::~MakeAlliance() {
    /* XP2 assembly
    0x291a910: push   rbx
    0x291a911: mov    rbx,rdi
    0x291a914: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x291a919: mov    rdi,rbx
    0x291a91c: pop    rbx
    0x291a91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291a910);
}

} // namespace xp2::GameCore::Diplomacy::Statement
