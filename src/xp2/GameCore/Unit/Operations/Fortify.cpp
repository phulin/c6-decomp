#include "xp2/GameCore/Unit/Operations/Fortify.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9e0b0
Fortify::~Fortify() {
    /* XP2 assembly
    0x2d9e0b0: push   rbx
    0x2d9e0b1: mov    rbx,rdi
    0x2d9e0b4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9e0b9: mov    rdi,rbx
    0x2d9e0bc: pop    rbx
    0x2d9e0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9e0b0);
}

} // namespace xp2::GameCore::Unit::Operations
