#include "xp2/GameCore/Unit/Commands/Paradrop.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d8de70
Paradrop::~Paradrop() {
    /* XP2 assembly
    0x2d8de70: push   rbx
    0x2d8de71: mov    rbx,rdi
    0x2d8de74: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8de79: mov    rdi,rbx
    0x2d8de7c: pop    rbx
    0x2d8de7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d8de70);
}

} // namespace xp2::GameCore::Unit::Commands
