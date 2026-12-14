#include "xp2/GameCore/Unit/Operations/XP1/SpyGreatWorkHeist.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbe5e0
SpyGreatWorkHeist::~SpyGreatWorkHeist() {
    /* XP2 assembly
    0x2dbe5e0: push   rbx
    0x2dbe5e1: mov    rbx,rdi
    0x2dbe5e4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbe5e9: mov    rdi,rbx
    0x2dbe5ec: pop    rbx
    0x2dbe5ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbe5e0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
