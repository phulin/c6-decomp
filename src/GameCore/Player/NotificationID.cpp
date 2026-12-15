#include "GameCore/Player/NotificationID.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

// XP2 pending 0x2722e30
NotificationID::NotificationID(const GameCore::Player::NotificationID &) {
    /* XP2 assembly
    0x2722e30: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x2722e30);
}

// XP2 pending 0x2ab70f0
NotificationID::NotificationID() {
    /* XP2 assembly
    0x2ab70f0: push   rbx
    0x2ab70f1: mov    rbx,rdi
    0x2ab70f4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ab70f9: mov    WORD PTR [rbx+0x2],0x26
    0x2ab70ff: pop    rbx
    0x2ab7100: ret
    */
    xp2::unimplemented(0x2ab70f0);
}

// XP2 pending 0x2cd10c0
NotificationID::NotificationID(GameCore::PlayerTypes playerID, unsigned int objectID) {
    /* XP2 assembly
    0x2cd10c0: mov    ecx,0x26
    0x2cd10c5: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x2cd10c0);
}

// XP2 pending 0x2d2e8a0
GameCore::Player::NotificationID & NotificationID::operator=(const GameCore::Player::NotificationID &) {
    /* XP2 assembly
    0x2d2e8a0: push   rbx
    0x2d2e8a1: mov    rbx,rdi
    0x2d2e8a4: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2d2e8a9: mov    rax,rbx
    0x2d2e8ac: pop    rbx
    0x2d2e8ad: ret
    */
    xp2::unimplemented(0x2d2e8a0);
}

} // namespace GameCore::Player
