#include "GameCore/Player/GovernorID.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

// XP2 pending 0x242fdb0
GovernorID::GovernorID() {
    /* XP2 assembly
    0x242fdb0: push   rbx
    0x242fdb1: mov    rbx,rdi
    0x242fdb4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x242fdb9: mov    WORD PTR [rbx+0x2],0x4d
    0x242fdbf: pop    rbx
    0x242fdc0: ret
    */
    xp2::unimplemented(0x242fdb0);
}

// XP2 pending 0x243d320
GovernorID::GovernorID(GameCore::PlayerTypes playerID, unsigned int objectID) {
    /* XP2 assembly
    0x243d320: mov    ecx,0x4d
    0x243d325: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x243d320);
}

} // namespace GameCore::Player
