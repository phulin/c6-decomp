#include "xp2/GameCore/Diplomacy/Statement/Response.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

// XP2 pending 0x291c0a0
bool Response::GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const {
    /* XP2 assembly
    0x291c0a0: xor    eax,eax
    0x291c0a2: ret
    */
    xp2::unimplemented(0x291c0a0);
}

// XP2 pending 0x291c1e0
Response::~Response() {
    /* XP2 assembly
    0x291c1e0: push   rbx
    0x291c1e1: mov    rbx,rdi
    0x291c1e4: call   1facf10 <GameCore::Diplomacy::Statement::Instance::~Instance()@plt>
    0x291c1e9: mov    rdi,rbx
    0x291c1ec: pop    rbx
    0x291c1ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x291c1e0);
}

} // namespace xp2::GameCore::Diplomacy::Statement
