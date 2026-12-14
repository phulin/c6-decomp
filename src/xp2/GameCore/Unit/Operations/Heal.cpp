#include "xp2/GameCore/Unit/Operations/Heal.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9ff80
Heal::~Heal() {
    /* XP2 assembly
    0x2d9ff80: push   rbx
    0x2d9ff81: mov    rbx,rdi
    0x2d9ff84: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9ff89: mov    rdi,rbx
    0x2d9ff8c: pop    rbx
    0x2d9ff8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9ff80);
}

} // namespace xp2::GameCore::Unit::Operations
