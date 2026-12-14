#include "xp2/GameCore/Diplomacy/Statement/Greeting.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291a5c0
bool Greeting::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291a5c0: xor    eax,eax
    0x291a5c2: ret
    */
    xp2::unimplemented(0x291a5c0);
}

// XP2 pending 0x291a6d0
Greeting::~Greeting() {
    /* XP2 assembly
    0x291a6d0: push   rbx
    0x291a6d1: mov    rbx,rdi
    0x291a6d4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291a6d9: mov    rdi,rbx
    0x291a6dc: pop    rbx
    0x291a6dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291a6d0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
