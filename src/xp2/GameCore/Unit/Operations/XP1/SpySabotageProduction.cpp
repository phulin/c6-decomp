#include "xp2/GameCore/Unit/Operations/XP1/SpySabotageProduction.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dc0cc0
SpySabotageProduction::~SpySabotageProduction() {
    /* XP2 assembly
    0x2dc0cc0: push   rbx
    0x2dc0cc1: mov    rbx,rdi
    0x2dc0cc4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc0cc9: mov    rdi,rbx
    0x2dc0ccc: pop    rbx
    0x2dc0ccd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc0cc0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
