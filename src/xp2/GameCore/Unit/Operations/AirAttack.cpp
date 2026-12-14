#include "xp2/GameCore/Unit/Operations/AirAttack.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d95630
AirAttack::~AirAttack() {
    /* XP2 assembly
    0x2d95630: push   rbx
    0x2d95631: mov    rbx,rdi
    0x2d95634: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d95639: mov    rdi,rbx
    0x2d9563c: pop    rbx
    0x2d9563d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d95630);
}

} // namespace xp2::GameCore::Unit::Operations
