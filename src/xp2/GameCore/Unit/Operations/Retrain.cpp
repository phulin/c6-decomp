#include "xp2/GameCore/Unit/Operations/Retrain.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2dab340
Retrain::~Retrain() {
    /* XP2 assembly
    0x2dab340: push   rbx
    0x2dab341: mov    rbx,rdi
    0x2dab344: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dab349: mov    rdi,rbx
    0x2dab34c: pop    rbx
    0x2dab34d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dab340);
}

} // namespace xp2::GameCore::Unit::Operations
