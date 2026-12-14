#include "xp2/GameCore/Unit/Operations/MoveTo.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da4df0
MoveTo::~MoveTo() {
    /* XP2 assembly
    0x2da4df0: push   rbx
    0x2da4df1: mov    rbx,rdi
    0x2da4df4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da4df9: mov    rdi,rbx
    0x2da4dfc: pop    rbx
    0x2da4dfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da4df0);
}

} // namespace xp2::GameCore::Unit::Operations
