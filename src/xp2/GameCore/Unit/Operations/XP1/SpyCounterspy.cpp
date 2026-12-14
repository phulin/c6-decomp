#include "xp2/GameCore/Unit/Operations/XP1/SpyCounterspy.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbaa30
SpyCounterspy::~SpyCounterspy() {
    /* XP2 assembly
    0x2dbaa30: push   rbx
    0x2dbaa31: mov    rbx,rdi
    0x2dbaa34: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbaa39: mov    rdi,rbx
    0x2dbaa3c: pop    rbx
    0x2dbaa3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbaa30);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
