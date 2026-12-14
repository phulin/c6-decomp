#include "xp2/GameCore/Unit/Operations/XP1/SpyTravelNewCity.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dc1bf0
SpyTravelNewCity::~SpyTravelNewCity() {
    /* XP2 assembly
    0x2dc1bf0: push   rbx
    0x2dc1bf1: mov    rbx,rdi
    0x2dc1bf4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc1bf9: mov    rdi,rbx
    0x2dc1bfc: pop    rbx
    0x2dc1bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc1bf0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
