#include "xp2/GameCore/Player/UnitID.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x20bcfc0
UnitID::UnitID(GameCore::PlayerTypes playerID, unsigned int objectID) {
    /* XP2 assembly
    0x20bcfc0: mov    ecx,0x1
    0x20bcfc5: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    xp2::unimplemented(0x20bcfc0);
}

// XP2 pending 0x21a3ba0
GameCore::Player::UnitID & UnitID::operator=(GameCore::Player::UnitID &&) {
    /* XP2 assembly
    0x21a3ba0: push   rbx
    0x21a3ba1: mov    rbx,rdi
    0x21a3ba4: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a3ba9: mov    rax,rbx
    0x21a3bac: pop    rbx
    0x21a3bad: ret
    */
    xp2::unimplemented(0x21a3ba0);
}

// XP2 pending 0x21a7440
UnitID::UnitID(GameCore::Player::UnitID &&) {
    /* XP2 assembly
    0x21a7440: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x21a7440);
}

// XP2 pending 0x21a7450
UnitID::UnitID() {
    /* XP2 assembly
    0x21a7450: push   rbx
    0x21a7451: mov    rbx,rdi
    0x21a7454: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a7459: mov    WORD PTR [rbx+0x2],0x1
    0x21a745f: pop    rbx
    0x21a7460: ret
    */
    xp2::unimplemented(0x21a7450);
}

// XP2 pending 0x21a7630
UnitID::UnitID(const GameCore::Player::UnitID &) {
    /* XP2 assembly
    0x21a7630: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    xp2::unimplemented(0x21a7630);
}

// XP2 pending 0x21a7700
GameCore::Player::UnitID & UnitID::operator=(const GameCore::Player::UnitID &) {
    /* XP2 assembly
    0x21a7700: push   rbx
    0x21a7701: mov    rbx,rdi
    0x21a7704: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a7709: mov    rax,rbx
    0x21a770c: pop    rbx
    0x21a770d: ret
    */
    xp2::unimplemented(0x21a7700);
}

// XP2 pending 0x2d48240
void UnitID::Set(const GameCore::Player::ComponentID & kSource) {
    /* XP2 assembly
    0x2d48240: push   r14
    0x2d48242: push   rbx
    0x2d48243: push   rax
    0x2d48244: mov    rbx,rsi
    0x2d48247: mov    r14,rdi
    0x2d4824a: mov    rdi,rbx
    0x2d4824d: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d48252: mov    WORD PTR [r14],ax
    0x2d48256: mov    rdi,rbx
    0x2d48259: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d4825e: mov    DWORD PTR [r14+0x4],eax
    0x2d48262: add    rsp,0x8
    0x2d48266: pop    rbx
    0x2d48267: pop    r14
    0x2d48269: ret
    */
    xp2::unimplemented(0x2d48240);
}

} // namespace xp2::GameCore::Player
