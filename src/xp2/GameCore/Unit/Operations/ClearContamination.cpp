#include "xp2/GameCore/Unit/Operations/ClearContamination.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d99fd0
ClearContamination::~ClearContamination() {
    /* XP2 assembly
    0x2d99fd0: push   rbx
    0x2d99fd1: mov    rbx,rdi
    0x2d99fd4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d99fd9: mov    rdi,rbx
    0x2d99fdc: pop    rbx
    0x2d99fdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d99fd0);
}

} // namespace xp2::GameCore::Unit::Operations
