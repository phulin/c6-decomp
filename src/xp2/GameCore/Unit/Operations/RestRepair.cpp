#include "xp2/GameCore/Unit/Operations/RestRepair.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dab1d0
RestRepair::~RestRepair() {
    /* XP2 assembly
    0x2dab1d0: push   rbx
    0x2dab1d1: mov    rbx,rdi
    0x2dab1d4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dab1d9: mov    rdi,rbx
    0x2dab1dc: pop    rbx
    0x2dab1dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dab1d0);
}

} // namespace xp2::GameCore::Unit::Operations
