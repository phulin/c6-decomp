#include "xp2/GameCore/Player/CityID.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x1fe6b20
CityID::CityID(GameCore::PlayerTypes playerID, unsigned int objectID) {
    /* XP2 assembly
    0x1fe6b20: mov    ecx,0x2
    0x1fe6b25: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x1fe6b20);
}

// XP2 pending 0x1ff21d0
CityID::CityID(GameCore::Player::CityID &&) {
    /* XP2 assembly
    0x1ff21d0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x1ff21d0);
}

// XP2 pending 0x1ff21e0
CityID::CityID(const GameCore::Player::CityID &) {
    /* XP2 assembly
    0x1ff21e0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x1ff21e0);
}

// XP2 pending 0x2002820
CityID::CityID() {
    /* XP2 assembly
    0x2002820: push   rbx
    0x2002821: mov    rbx,rdi
    0x2002824: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2002829: mov    WORD PTR [rbx+0x2],0x2
    0x200282f: pop    rbx
    0x2002830: ret
    */
    xp2::unimplemented(0x2002820);
}

// XP2 pending 0x2002e10
GameCore::Player::CityID & CityID::operator=(GameCore::Player::CityID &&) {
    /* XP2 assembly
    0x2002e10: push   rbx
    0x2002e11: mov    rbx,rdi
    0x2002e14: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2002e19: mov    rax,rbx
    0x2002e1c: pop    rbx
    0x2002e1d: ret
    */
    xp2::unimplemented(0x2002e10);
}

// XP2 pending 0x20b3ce0
GameCore::Player::CityID & CityID::operator=(const GameCore::Player::CityID &) {
    /* XP2 assembly
    0x20b3ce0: push   rbx
    0x20b3ce1: mov    rbx,rdi
    0x20b3ce4: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x20b3ce9: mov    rax,rbx
    0x20b3cec: pop    rbx
    0x20b3ced: ret
    */
    xp2::unimplemented(0x20b3ce0);
}

} // namespace xp2::GameCore::Player
