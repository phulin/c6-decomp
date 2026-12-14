#include "xp2/GameCore/Unit/Operations/Sleep.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2daccd0
Sleep::~Sleep() {
    /* XP2 assembly
    0x2daccd0: push   rbx
    0x2daccd1: mov    rbx,rdi
    0x2daccd4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2daccd9: mov    rdi,rbx
    0x2daccdc: pop    rbx
    0x2daccdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2daccd0);
}

} // namespace xp2::GameCore::Unit::Operations
