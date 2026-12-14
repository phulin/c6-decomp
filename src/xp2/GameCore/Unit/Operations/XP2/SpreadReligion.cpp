#include "xp2/GameCore/Unit/Operations/XP2/SpreadReligion.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc8cd0
SpreadReligion::~SpreadReligion() {
    /* XP2 assembly
    0x2dc8cd0: push   rbx
    0x2dc8cd1: mov    rbx,rdi
    0x2dc8cd4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc8cd9: mov    rdi,rbx
    0x2dc8cdc: pop    rbx
    0x2dc8cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc8cd0);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
