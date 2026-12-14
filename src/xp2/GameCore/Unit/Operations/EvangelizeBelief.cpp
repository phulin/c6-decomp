#include "xp2/GameCore/Unit/Operations/EvangelizeBelief.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9d0a0
EvangelizeBelief::~EvangelizeBelief() {
    /* XP2 assembly
    0x2d9d0a0: push   rbx
    0x2d9d0a1: mov    rbx,rdi
    0x2d9d0a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9d0a9: mov    rdi,rbx
    0x2d9d0ac: pop    rbx
    0x2d9d0ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9d0a0);
}

} // namespace xp2::GameCore::Unit::Operations
