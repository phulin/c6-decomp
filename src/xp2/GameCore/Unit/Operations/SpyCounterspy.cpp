#include "xp2/GameCore/Unit/Operations/SpyCounterspy.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dae5a0
SpyCounterspy::~SpyCounterspy() {
    /* XP2 assembly
    0x2dae5a0: push   rbx
    0x2dae5a1: mov    rbx,rdi
    0x2dae5a4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dae5a9: mov    rdi,rbx
    0x2dae5ac: pop    rbx
    0x2dae5ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dae5a0);
}

} // namespace xp2::GameCore::Unit::Operations
