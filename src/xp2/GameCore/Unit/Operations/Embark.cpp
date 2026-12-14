#include "xp2/GameCore/Unit/Operations/Embark.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9ccb0
Embark::~Embark() {
    /* XP2 assembly
    0x2d9ccb0: push   rbx
    0x2d9ccb1: mov    rbx,rdi
    0x2d9ccb4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9ccb9: mov    rdi,rbx
    0x2d9ccbc: pop    rbx
    0x2d9ccbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9ccb0);
}

} // namespace xp2::GameCore::Unit::Operations
