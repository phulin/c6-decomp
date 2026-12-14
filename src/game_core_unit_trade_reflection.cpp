
#if 0 // XP2 scaffold
// GameCore::UnitTrade::Reflection::Variants1
// XP2 pending 0x2809c90
GameCore::UnitTrade::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x2809c90: push   rbx
    0x2809c91: mov    rbx,rdi
    0x2809c94: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2809c99: add    rbx,0x8
    0x2809c9d: mov    rdi,rbx
    0x2809ca0: pop    rbx
    0x2809ca1: jmp    1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    */
    throw "TODO: reconstruct 0x2809c90";
}
// XP2 pending 0x2809cb0
GameCore::UnitTrade::Reflection::Variants1 & GameCore::UnitTrade::Reflection::Variants1::operator=(const GameCore::UnitTrade::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2809cb0: push   r14
    0x2809cb2: push   rbx
    0x2809cb3: push   rax
    0x2809cb4: mov    rbx,rsi
    0x2809cb7: mov    r14,rdi
    0x2809cba: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2809cbf: lea    rdi,[r14+0x8]
    0x2809cc3: add    rbx,0x8
    0x2809cc7: mov    rsi,rbx
    0x2809cca: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2809ccf: mov    rax,r14
    0x2809cd2: add    rsp,0x8
    0x2809cd6: pop    rbx
    0x2809cd7: pop    r14
    0x2809cd9: ret
    */
    throw "TODO: reconstruct 0x2809cb0";
}
#endif // XP2 scaffold
