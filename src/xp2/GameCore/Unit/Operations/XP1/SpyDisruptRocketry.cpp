#include "xp2/GameCore/Unit/Operations/XP1/SpyDisruptRocketry.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbae50
SpyDisruptRocketry::~SpyDisruptRocketry() {
    /* XP2 assembly
    0x2dbae50: push   rbx
    0x2dbae51: mov    rbx,rdi
    0x2dbae54: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbae59: mov    rdi,rbx
    0x2dbae5c: pop    rbx
    0x2dbae5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbae50);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
