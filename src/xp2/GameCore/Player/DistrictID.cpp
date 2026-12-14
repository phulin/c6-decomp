#include "xp2/GameCore/Player/DistrictID.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x242fcc0
DistrictID::DistrictID() {
    /* XP2 assembly
    0x242fcc0: push   rbx
    0x242fcc1: mov    rbx,rdi
    0x242fcc4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x242fcc9: mov    WORD PTR [rbx+0x2],0x3
    0x242fccf: pop    rbx
    0x242fcd0: ret
    */
    xp2::unimplemented(0x242fcc0);
}

} // namespace xp2::GameCore::Player
