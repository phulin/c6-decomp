#include "xp2/GameCore/Unit/Operations/XP1/SpyGainSources.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dbe170
SpyGainSources::~SpyGainSources() {
    /* XP2 assembly
    0x2dbe170: push   rbx
    0x2dbe171: mov    rbx,rdi
    0x2dbe174: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dbe179: mov    rdi,rbx
    0x2dbe17c: pop    rbx
    0x2dbe17d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dbe170);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
