#include "xp2/GameCore/Unit/Operations/ConvertBarbarians.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2d9b910
ConvertBarbarians::~ConvertBarbarians() {
    /* XP2 assembly
    0x2d9b910: push   rbx
    0x2d9b911: mov    rbx,rdi
    0x2d9b914: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9b919: mov    rdi,rbx
    0x2d9b91c: pop    rbx
    0x2d9b91d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d9b910);
}

} // namespace xp2::GameCore::Unit::Operations
