#include "xp2/GameCore/Diplomacy/Statement/DeclareFriend.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x2918ca0
bool DeclareFriend::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x2918ca0: mov    r8,rdx
    0x2918ca3: mov    rcx,rsi
    0x2918ca6: mov    rdx,QWORD PTR [rdi]
    0x2918ca9: mov    rax,QWORD PTR [rdx+0x68]
    0x2918cad: lea    rsi,[rip+0x61689b]        # 2f2f54f <typeinfo name for GameCore::Diplomacy::Action::SetEmbassy+0x7f>
    0x2918cb4: mov    rdx,rcx
    0x2918cb7: mov    rcx,r8
    0x2918cba: jmp    rax
    */
    xp2::unimplemented(0x2918ca0);
}

// XP2 pending 0x2918e60
DeclareFriend::~DeclareFriend() {
    /* XP2 assembly
    0x2918e60: push   rbx
    0x2918e61: mov    rbx,rdi
    0x2918e64: call   1f25320 <GameCore::Diplomacy::Statement::ProposeAction::~ProposeAction()@plt>
    0x2918e69: mov    rdi,rbx
    0x2918e6c: pop    rbx
    0x2918e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2918e60);
}

} // namespace xp2::GameCore::Diplomacy::Statement
