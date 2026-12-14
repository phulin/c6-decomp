#include "xp2/GameCore/Unit/Operations/DesignatePark.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9c9d0
DesignatePark::~DesignatePark() {
    /* XP2 assembly
    0x2d9c9d0: push   rbx
    0x2d9c9d1: mov    rbx,rdi
    0x2d9c9d4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9c9d9: mov    rdi,rbx
    0x2d9c9dc: pop    rbx
    0x2d9c9dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9c9d0);
}

} // namespace xp2::GameCore::Unit::Operations
