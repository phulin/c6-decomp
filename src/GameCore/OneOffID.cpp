#include "GameCore/OneOffID.hpp"
#include "XP2/Types.hpp"

namespace GameCore {

// XP2 pending 0x2973d80
OneOffID::OneOffID(unsigned int objectID) {
    /* XP2 assembly
    0x2973d80: mov    eax,esi
    0x2973d82: mov    esi,0xffffffff
    0x2973d87: mov    ecx,0x58
    0x2973d8c: mov    edx,eax
    0x2973d8e: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x2973d80);
}

// XP2 pending 0x29740d0
OneOffID::OneOffID(const GameCore::OneOffID &) {
    /* XP2 assembly
    0x29740d0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x29740d0);
}

// XP2 pending 0x29756e0
OneOffID::OneOffID(GameCore::OneOffID &&) {
    /* XP2 assembly
    0x29756e0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x29756e0);
}

// XP2 pending 0x2975810
GameCore::OneOffID & OneOffID::operator=(GameCore::OneOffID &&) {
    /* XP2 assembly
    0x2975810: push   rbx
    0x2975811: mov    rbx,rdi
    0x2975814: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2975819: mov    rax,rbx
    0x297581c: pop    rbx
    0x297581d: ret
    */
    xp2::unimplemented(0x2975810);
}

} // namespace GameCore
