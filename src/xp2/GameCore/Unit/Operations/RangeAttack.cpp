#include "xp2/GameCore/Unit/Operations/RangeAttack.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da77e0
RangeAttack::~RangeAttack() {
    /* XP2 assembly
    0x2da77e0: push   rbx
    0x2da77e1: mov    rbx,rdi
    0x2da77e4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da77e9: mov    rdi,rbx
    0x2da77ec: pop    rbx
    0x2da77ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da77e0);
}

} // namespace xp2::GameCore::Unit::Operations
