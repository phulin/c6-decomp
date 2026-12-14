#include "xp2/GameCore/Unit/Operations/Disembark.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9cb40
Disembark::~Disembark() {
    /* XP2 assembly
    0x2d9cb40: push   rbx
    0x2d9cb41: mov    rbx,rdi
    0x2d9cb44: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9cb49: mov    rdi,rbx
    0x2d9cb4c: pop    rbx
    0x2d9cb4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9cb40);
}

} // namespace xp2::GameCore::Unit::Operations
