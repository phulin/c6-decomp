#include "xp2/GameCore/Unit/Operations/XP1/TeleportToCity.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dc2000
TeleportToCity::~TeleportToCity() {
    /* XP2 assembly
    0x2dc2000: push   rbx
    0x2dc2001: mov    rbx,rdi
    0x2dc2004: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc2009: mov    rdi,rbx
    0x2dc200c: pop    rbx
    0x2dc200d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc2000);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
