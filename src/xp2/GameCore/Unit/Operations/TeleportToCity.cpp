#include "xp2/GameCore/Unit/Operations/TeleportToCity.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db8d70
TeleportToCity::~TeleportToCity() {
    /* XP2 assembly
    0x2db8d70: push   rbx
    0x2db8d71: mov    rbx,rdi
    0x2db8d74: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db8d79: mov    rdi,rbx
    0x2db8d7c: pop    rbx
    0x2db8d7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db8d70);
}

} // namespace xp2::GameCore::Unit::Operations
