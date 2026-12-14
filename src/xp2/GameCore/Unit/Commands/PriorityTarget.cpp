#include "xp2/GameCore/Unit/Commands/PriorityTarget.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d8f3e0
PriorityTarget::~PriorityTarget() {
    /* XP2 assembly
    0x2d8f3e0: push   rbx
    0x2d8f3e1: mov    rbx,rdi
    0x2d8f3e4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8f3e9: mov    rdi,rbx
    0x2d8f3ec: pop    rbx
    0x2d8f3ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d8f3e0);
}

} // namespace xp2::GameCore::Unit::Commands
