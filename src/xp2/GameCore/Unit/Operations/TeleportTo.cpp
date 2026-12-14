#include "xp2/GameCore/Unit/Operations/TeleportTo.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2db85f0
TeleportTo::~TeleportTo() {
    /* XP2 assembly
    0x2db85f0: push   rbx
    0x2db85f1: mov    rbx,rdi
    0x2db85f4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2db85f9: mov    rdi,rbx
    0x2db85fc: pop    rbx
    0x2db85fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2db85f0);
}

} // namespace xp2::GameCore::Unit::Operations
