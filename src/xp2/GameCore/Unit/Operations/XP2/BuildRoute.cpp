#include "xp2/GameCore/Unit/Operations/XP2/BuildRoute.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc5da0
BuildRoute::~BuildRoute() {
    /* XP2 assembly
    0x2dc5da0: push   rbx
    0x2dc5da1: mov    rbx,rdi
    0x2dc5da4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc5da9: mov    rdi,rbx
    0x2dc5dac: pop    rbx
    0x2dc5dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc5da0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
