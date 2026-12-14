#include "xp2/GameCore/Unit/Operations/RouteTo.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dab6c0
RouteTo::~RouteTo() {
    /* XP2 assembly
    0x2dab6c0: push   rbx
    0x2dab6c1: mov    rbx,rdi
    0x2dab6c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dab6c9: mov    rdi,rbx
    0x2dab6cc: pop    rbx
    0x2dab6cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dab6c0);
}

} // namespace xp2::GameCore::Unit::Operations
