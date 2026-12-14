#include "xp2/GameCore/Unit/Operations/XP1/SpyStealTechBoost.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dc15c0
SpyStealTechBoost::~SpyStealTechBoost() {
    /* XP2 assembly
    0x2dc15c0: push   rbx
    0x2dc15c1: mov    rbx,rdi
    0x2dc15c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc15c9: mov    rdi,rbx
    0x2dc15cc: pop    rbx
    0x2dc15cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc15c0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
