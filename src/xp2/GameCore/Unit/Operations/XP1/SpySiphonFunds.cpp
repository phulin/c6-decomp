#include "xp2/GameCore/Unit/Operations/XP1/SpySiphonFunds.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dc10d0
SpySiphonFunds::~SpySiphonFunds() {
    /* XP2 assembly
    0x2dc10d0: push   rbx
    0x2dc10d1: mov    rbx,rdi
    0x2dc10d4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc10d9: mov    rdi,rbx
    0x2dc10dc: pop    rbx
    0x2dc10dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc10d0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
