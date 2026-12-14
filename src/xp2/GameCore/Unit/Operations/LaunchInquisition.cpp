#include "xp2/GameCore/Unit/Operations/LaunchInquisition.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da0400
LaunchInquisition::~LaunchInquisition() {
    /* XP2 assembly
    0x2da0400: push   rbx
    0x2da0401: mov    rbx,rdi
    0x2da0404: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da0409: mov    rdi,rbx
    0x2da040c: pop    rbx
    0x2da040d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da0400);
}

} // namespace xp2::GameCore::Unit::Operations
