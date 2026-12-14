#include "xp2/GameCore/Unit/Operations/MoveToUnit.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da51a0
MoveToUnit::~MoveToUnit() {
    /* XP2 assembly
    0x2da51a0: push   rbx
    0x2da51a1: mov    rbx,rdi
    0x2da51a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da51a9: mov    rdi,rbx
    0x2da51ac: pop    rbx
    0x2da51ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da51a0);
}

} // namespace xp2::GameCore::Unit::Operations
