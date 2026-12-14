#include "xp2/GameCore/Unit/Commands/PlunderTradeRoute.hpp"

namespace xp2::GameCore::Unit::Commands {

// XP2 pending 0x2d8e9f0
PlunderTradeRoute::~PlunderTradeRoute() {
    /* XP2 assembly
    0x2d8e9f0: push   rbx
    0x2d8e9f1: mov    rbx,rdi
    0x2d8e9f4: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d8e9f9: mov    rdi,rbx
    0x2d8e9fc: pop    rbx
    0x2d8e9fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d8e9f0);
}

} // namespace xp2::GameCore::Unit::Commands
