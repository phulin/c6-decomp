#include "xp2/GameCore/Unit/Operations/XP2/TourismBomb.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dca9a0
TourismBomb::~TourismBomb() {
    /* XP2 assembly
    0x2dca9a0: push   rbx
    0x2dca9a1: mov    rbx,rdi
    0x2dca9a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dca9a9: mov    rdi,rbx
    0x2dca9ac: pop    rbx
    0x2dca9ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dca9a0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
