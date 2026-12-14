
#if 0 // XP2 scaffold
// GameCore::Player::CityID
// XP2 pending 0x1ff21d0
GameCore::Player::CityID::CityID(GameCore::Player::CityID &&) {
    /* XP2 assembly
    0x1ff21d0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x1ff21d0";
}
// XP2 pending 0x1ff21e0
GameCore::Player::CityID::CityID(const GameCore::Player::CityID &) {
    /* XP2 assembly
    0x1ff21e0: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x1ff21e0";
}
// XP2 pending 0x2002e10
GameCore::Player::CityID & GameCore::Player::CityID::operator=(GameCore::Player::CityID &&) {
    /* XP2 assembly
    0x2002e10: push   rbx
    0x2002e11: mov    rbx,rdi
    0x2002e14: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2002e19: mov    rax,rbx
    0x2002e1c: pop    rbx
    0x2002e1d: ret
    */
    throw "TODO: reconstruct 0x2002e10";
}
// XP2 pending 0x20b3ce0
GameCore::Player::CityID & GameCore::Player::CityID::operator=(const GameCore::Player::CityID &) {
    /* XP2 assembly
    0x20b3ce0: push   rbx
    0x20b3ce1: mov    rbx,rdi
    0x20b3ce4: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x20b3ce9: mov    rax,rbx
    0x20b3cec: pop    rbx
    0x20b3ced: ret
    */
    throw "TODO: reconstruct 0x20b3ce0";
}
// XP2 pending 0x2002820
GameCore::Player::CityID::CityID() {
    /* XP2 assembly
    0x2002820: push   rbx
    0x2002821: mov    rbx,rdi
    0x2002824: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2002829: mov    WORD PTR [rbx+0x2],0x2
    0x200282f: pop    rbx
    0x2002830: ret
    */
    throw "TODO: reconstruct 0x2002820";
}
// XP2 pending 0x1fe6b20
GameCore::Player::CityID::CityID(GameCore::PlayerTypes playerID, uint objectID) {
    /* XP2 assembly
    0x1fe6b20: mov    ecx,0x2
    0x1fe6b25: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    throw "TODO: reconstruct 0x1fe6b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GovernorID
// XP2 pending 0x242fdb0
GameCore::Player::GovernorID::GovernorID() {
    /* XP2 assembly
    0x242fdb0: push   rbx
    0x242fdb1: mov    rbx,rdi
    0x242fdb4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x242fdb9: mov    WORD PTR [rbx+0x2],0x4d
    0x242fdbf: pop    rbx
    0x242fdc0: ret
    */
    throw "TODO: reconstruct 0x242fdb0";
}
// XP2 pending 0x243d320
GameCore::Player::GovernorID::GovernorID(GameCore::PlayerTypes playerID, uint objectID) {
    /* XP2 assembly
    0x243d320: mov    ecx,0x4d
    0x243d325: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    throw "TODO: reconstruct 0x243d320";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::NotificationID
// XP2 pending 0x2722e30
GameCore::Player::NotificationID::NotificationID(const GameCore::Player::NotificationID &) {
    /* XP2 assembly
    0x2722e30: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x2722e30";
}
// XP2 pending 0x2d2e8a0
GameCore::Player::NotificationID & GameCore::Player::NotificationID::operator=(const GameCore::Player::NotificationID &) {
    /* XP2 assembly
    0x2d2e8a0: push   rbx
    0x2d2e8a1: mov    rbx,rdi
    0x2d2e8a4: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x2d2e8a9: mov    rax,rbx
    0x2d2e8ac: pop    rbx
    0x2d2e8ad: ret
    */
    throw "TODO: reconstruct 0x2d2e8a0";
}
// XP2 pending 0x2ab70f0
GameCore::Player::NotificationID::NotificationID() {
    /* XP2 assembly
    0x2ab70f0: push   rbx
    0x2ab70f1: mov    rbx,rdi
    0x2ab70f4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x2ab70f9: mov    WORD PTR [rbx+0x2],0x26
    0x2ab70ff: pop    rbx
    0x2ab7100: ret
    */
    throw "TODO: reconstruct 0x2ab70f0";
}
// XP2 pending 0x2cd10c0
GameCore::Player::NotificationID::NotificationID(GameCore::PlayerTypes playerID, uint objectID) {
    /* XP2 assembly
    0x2cd10c0: mov    ecx,0x26
    0x2cd10c5: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    throw "TODO: reconstruct 0x2cd10c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::UnitID
// XP2 pending 0x21a3ba0
GameCore::Player::UnitID & GameCore::Player::UnitID::operator=(GameCore::Player::UnitID &&) {
    /* XP2 assembly
    0x21a3ba0: push   rbx
    0x21a3ba1: mov    rbx,rdi
    0x21a3ba4: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a3ba9: mov    rax,rbx
    0x21a3bac: pop    rbx
    0x21a3bad: ret
    */
    throw "TODO: reconstruct 0x21a3ba0";
}
// XP2 pending 0x21a7440
GameCore::Player::UnitID::UnitID(GameCore::Player::UnitID &&) {
    /* XP2 assembly
    0x21a7440: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x21a7440";
}
// XP2 pending 0x21a7630
GameCore::Player::UnitID::UnitID(const GameCore::Player::UnitID &) {
    /* XP2 assembly
    0x21a7630: jmp    1eac0e0 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const&)@plt>
    */
    throw "TODO: reconstruct 0x21a7630";
}
// XP2 pending 0x21a7700
GameCore::Player::UnitID & GameCore::Player::UnitID::operator=(const GameCore::Player::UnitID &) {
    /* XP2 assembly
    0x21a7700: push   rbx
    0x21a7701: mov    rbx,rdi
    0x21a7704: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x21a7709: mov    rax,rbx
    0x21a770c: pop    rbx
    0x21a770d: ret
    */
    throw "TODO: reconstruct 0x21a7700";
}
// XP2 pending 0x21a7450
GameCore::Player::UnitID::UnitID() {
    /* XP2 assembly
    0x21a7450: push   rbx
    0x21a7451: mov    rbx,rdi
    0x21a7454: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x21a7459: mov    WORD PTR [rbx+0x2],0x1
    0x21a745f: pop    rbx
    0x21a7460: ret
    */
    throw "TODO: reconstruct 0x21a7450";
}
// XP2 pending 0x20bcfc0
GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes playerID, uint objectID) {
    /* XP2 assembly
    0x20bcfc0: mov    ecx,0x1
    0x20bcfc5: jmp    1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    */
    throw "TODO: reconstruct 0x20bcfc0";
}
// XP2 pending 0x2d48240
void GameCore::Player::UnitID::Set(const GameCore::Player::ComponentID & kSource) {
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
    throw "TODO: reconstruct 0x2d48240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::DistrictID
// XP2 pending 0x242fcc0
GameCore::Player::DistrictID::DistrictID() {
    /* XP2 assembly
    0x242fcc0: push   rbx
    0x242fcc1: mov    rbx,rdi
    0x242fcc4: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x242fcc9: mov    WORD PTR [rbx+0x2],0x3
    0x242fccf: pop    rbx
    0x242fcd0: ret
    */
    throw "TODO: reconstruct 0x242fcc0";
}
#endif // XP2 scaffold
