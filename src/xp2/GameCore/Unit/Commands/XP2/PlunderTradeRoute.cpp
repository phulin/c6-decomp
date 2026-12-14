#include "xp2/GameCore/Unit/Commands/XP2/PlunderTradeRoute.hpp"

namespace xp2::GameCore::Unit::Commands::XP2 {

// XP2 pending 0x2d94100
PlunderTradeRoute::~PlunderTradeRoute() {
    /* XP2 assembly
    0x2d94100: push   rbx
    0x2d94101: mov    rbx,rdi
    0x2d94104: call   1f0bb30 <GameCore::Unit::Commands::BaseHandler::~BaseHandler()@plt>
    0x2d94109: mov    rdi,rbx
    0x2d9410c: pop    rbx
    0x2d9410d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d94100);
}

} // namespace xp2::GameCore::Unit::Commands::XP2
