#include "xp2/GameCore/Unit/Operations/XP2/MakeTradeRoute.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc6cb0
MakeTradeRoute::~MakeTradeRoute() {
    /* XP2 assembly
    0x2dc6cb0: push   rbx
    0x2dc6cb1: mov    rbx,rdi
    0x2dc6cb4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc6cb9: mov    rdi,rbx
    0x2dc6cbc: pop    rbx
    0x2dc6cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc6cb0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
