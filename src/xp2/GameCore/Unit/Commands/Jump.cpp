#include "xp2/GameCore/Unit/Commands/Jump.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d8b3a0
Jump::~Jump() {
    /* XP2 assembly
    0x2d8b3a0: push   rbx
    0x2d8b3a1: mov    rbx,rdi
    0x2d8b3a4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8b3a9: mov    rdi,rbx
    0x2d8b3ac: pop    rbx
    0x2d8b3ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d8b3a0);
}

} // namespace xp2::GameCore::Unit::Commands
