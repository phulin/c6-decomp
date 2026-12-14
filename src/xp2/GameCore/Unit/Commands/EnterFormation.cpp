#include "xp2/GameCore/Unit/Commands/EnterFormation.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d833e0
EnterFormation::~EnterFormation() {
    /* XP2 assembly
    0x2d833e0: push   rbx
    0x2d833e1: mov    rbx,rdi
    0x2d833e4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d833e9: mov    rdi,rbx
    0x2d833ec: pop    rbx
    0x2d833ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d833e0);
}

} // namespace xp2::GameCore::Unit::Commands
