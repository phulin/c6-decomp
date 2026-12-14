#include "xp2/GameCore/Unit/Commands/FormArmy.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d81a70
FormArmy::~FormArmy() {
    /* XP2 assembly
    0x2d81a70: push   rbx
    0x2d81a71: mov    rbx,rdi
    0x2d81a74: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d81a79: mov    rdi,rbx
    0x2d81a7c: pop    rbx
    0x2d81a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d81a70);
}

} // namespace xp2::GameCore::Unit::Commands
