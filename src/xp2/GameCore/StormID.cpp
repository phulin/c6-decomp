#include "xp2/GameCore/StormID.hpp"

namespace xp2::GameCore {

// XP2 pending 0x2730490
StormID::StormID(unsigned int objectID) {
    /* XP2 assembly
    0x2730490: mov    eax,esi
    0x2730492: mov    esi,0xffffffff
    0x2730497: mov    ecx,0x52
    0x273049c: mov    edx,eax
    0x273049e: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x2730490);
}

// XP2 pending 0x273b510
GameCore::StormID & StormID::operator=(const GameCore::StormID &) {
    /* XP2 assembly
    0x273b510: push   rbx
    0x273b511: mov    rbx,rdi
    0x273b514: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x273b519: mov    rax,rbx
    0x273b51c: pop    rbx
    0x273b51d: ret
    */
    xp2::unimplemented(0x273b510);
}

// XP2 pending 0x273b610
StormID::StormID(const GameCore::StormID &) {
    /* XP2 assembly
    0x273b610: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x273b610);
}

// XP2 pending 0x273c1f0
StormID::StormID(GameCore::StormID &&) {
    /* XP2 assembly
    0x273c1f0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x273c1f0);
}

// XP2 pending 0x273c320
GameCore::StormID & StormID::operator=(GameCore::StormID &&) {
    /* XP2 assembly
    0x273c320: push   rbx
    0x273c321: mov    rbx,rdi
    0x273c324: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x273c329: mov    rax,rbx
    0x273c32c: pop    rbx
    0x273c32d: ret
    */
    xp2::unimplemented(0x273c320);
}

// XP2 pending 0x2973f20
StormID::StormID() {
    /* XP2 assembly
    0x2973f20: push   rbx
    0x2973f21: mov    rbx,rdi
    0x2973f24: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2973f29: mov    WORD PTR [rbx+0x2],0x52
    0x2973f2f: pop    rbx
    0x2973f30: ret
    */
    xp2::unimplemented(0x2973f20);
}

} // namespace xp2::GameCore
