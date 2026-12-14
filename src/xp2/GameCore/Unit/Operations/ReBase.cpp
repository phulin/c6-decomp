#include "xp2/GameCore/Unit/Operations/ReBase.hpp"

namespace xp2::GameCore::Unit::Operations {

// XP2 pending 0x2da8260
ReBase::~ReBase() {
    /* XP2 assembly
    0x2da8260: push   rbx
    0x2da8261: mov    rbx,rdi
    0x2da8264: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da8269: mov    rdi,rbx
    0x2da826c: pop    rbx
    0x2da826d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2da8260);
}

} // namespace xp2::GameCore::Unit::Operations
