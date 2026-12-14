#include "xp2/GameCore/Unit/Commands/Upgrade.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d92040
Upgrade::~Upgrade() {
    /* XP2 assembly
    0x2d92040: push   rbx
    0x2d92041: mov    rbx,rdi
    0x2d92044: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d92049: mov    rdi,rbx
    0x2d9204c: pop    rbx
    0x2d9204d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d92040);
}

} // namespace xp2::GameCore::Unit::Commands
