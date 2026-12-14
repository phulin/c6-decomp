#include "xp2/GameCore/NationalParkID.hpp"

namespace xp2::GameCore {

// XP2 pending 0x2764800
GameCore::NationalParkID & NationalParkID::operator=(GameCore::NationalParkID &&) {
    /* XP2 assembly
    0x2764800: push   rbx
    0x2764801: mov    rbx,rdi
    0x2764804: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2764809: mov    rax,rbx
    0x276480c: pop    rbx
    0x276480d: ret
    */
    xp2::unimplemented(0x2764800);
}

// XP2 pending 0x2764b20
GameCore::NationalParkID & NationalParkID::operator=(const GameCore::NationalParkID &) {
    /* XP2 assembly
    0x2764b20: push   rbx
    0x2764b21: mov    rbx,rdi
    0x2764b24: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2764b29: mov    rax,rbx
    0x2764b2c: pop    rbx
    0x2764b2d: ret
    */
    xp2::unimplemented(0x2764b20);
}

// XP2 pending 0x2764c90
NationalParkID::NationalParkID(const GameCore::NationalParkID &) {
    /* XP2 assembly
    0x2764c90: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x2764c90);
}

// XP2 pending 0x2765120
NationalParkID::NationalParkID(GameCore::NationalParkID &&) {
    /* XP2 assembly
    0x2765120: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x2765120);
}

// XP2 pending 0x2765280
NationalParkID::NationalParkID() {
    /* XP2 assembly
    0x2765280: push   rbx
    0x2765281: mov    rbx,rdi
    0x2765284: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2765289: mov    WORD PTR [rbx+0x2],0x48
    0x276528f: pop    rbx
    0x2765290: ret
    */
    xp2::unimplemented(0x2765280);
}

// XP2 pending 0x2a08fa0
NationalParkID::NationalParkID(GameCore::PlayerTypes playerID, unsigned int objectID) {
    /* XP2 assembly
    0x2a08fa0: mov    ecx,0x48
    0x2a08fa5: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x2a08fa0);
}

} // namespace xp2::GameCore
