#include "xp2/GameCore/Unit/Commands/XP2/Upgrade.hpp"

namespace xp2::GameCore::Unit::Commands::XP2 {

// XP2 pending 0x2d94a70
Upgrade::~Upgrade() {
    /* XP2 assembly
    0x2d94a70: push   rbx
    0x2d94a71: mov    rbx,rdi
    0x2d94a74: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d94a79: mov    rdi,rbx
    0x2d94a7c: pop    rbx
    0x2d94a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d94a70);
}

} // namespace xp2::GameCore::Unit::Commands::XP2
