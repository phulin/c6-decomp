#include "xp2/GameCore/Unit/Operations/XP1/SpyRecruitPartisans.hpp"

namespace xp2::GameCore::Unit::Operations::XP1 {

// XP2 pending 0x2dc08b0
SpyRecruitPartisans::~SpyRecruitPartisans() {
    /* XP2 assembly
    0x2dc08b0: push   rbx
    0x2dc08b1: mov    rbx,rdi
    0x2dc08b4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc08b9: mov    rdi,rbx
    0x2dc08bc: pop    rbx
    0x2dc08bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc08b0);
}

} // namespace xp2::GameCore::Unit::Operations::XP1
