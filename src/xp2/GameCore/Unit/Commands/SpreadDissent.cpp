#include "xp2/GameCore/Unit/Commands/SpreadDissent.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d914e0
SpreadDissent::~SpreadDissent() {
    /* XP2 assembly
    0x2d914e0: push   rbx
    0x2d914e1: mov    rbx,rdi
    0x2d914e4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d914e9: mov    rdi,rbx
    0x2d914ec: pop    rbx
    0x2d914ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d914e0);
}

} // namespace xp2::GameCore::Unit::Commands
