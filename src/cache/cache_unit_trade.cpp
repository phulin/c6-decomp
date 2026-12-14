
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Trade
// XP2 pending 0x2809b80
GameCore::Cache::Unit::Trade::Trade(GameCore::Cache::Unit::Instance * pkParent) {
    /* XP2 assembly
    0x2809b80: mov    QWORD PTR [rdi],rsi
    0x2809b83: add    rdi,0x8
    0x2809b87: jmp    1fb3390 <GameCore::UnitTrade::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2809b80";
}
// XP2 pending 0x2809b90
void GameCore::Cache::Unit::Trade::Initialize(const GameCore::Unit::Trade * pkUnitTrade, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2809b90: xor    edx,edx
    0x2809b92: xor    ecx,ecx
    0x2809b94: jmp    1f98a80 <GameCore::Cache::Unit::Trade::Update(GameCore::Unit::Trade const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2809b90";
}
// XP2 pending 0x2809ba0
void GameCore::Cache::Unit::Trade::Update(const GameCore::Unit::Trade * pkUnitTrade, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2809ba0: push   r15
    0x2809ba2: push   r14
    0x2809ba4: push   rbx
    0x2809ba5: sub    rsp,0x10
    0x2809ba9: mov    r14,rsi
    0x2809bac: mov    rbx,rdi
    0x2809baf: test   ecx,ecx
    0x2809bb1: je     2809bc9
    0x2809bb3: mov    r15,rsp
    0x2809bb6: mov    rdi,r15
    0x2809bb9: call   1fb3390 <GameCore::UnitTrade::Reflection::Variants1::Variants1()@plt>
    0x2809bbe: mov    rdi,r14
    0x2809bc1: mov    rsi,r15
    0x2809bc4: call   1f48c70 <GameCore::Cache::Unit::Trade::Fill(GameCore::Unit::Trade const*, GameCore::UnitTrade::Reflection::Variants1*)@plt>
    0x2809bc9: add    rbx,0x8
    0x2809bcd: mov    rdi,r14
    0x2809bd0: mov    rsi,rbx
    0x2809bd3: call   1f48c70 <GameCore::Cache::Unit::Trade::Fill(GameCore::Unit::Trade const*, GameCore::UnitTrade::Reflection::Variants1*)@plt>
    0x2809bd8: add    rsp,0x10
    0x2809bdc: pop    rbx
    0x2809bdd: pop    r14
    0x2809bdf: pop    r15
    0x2809be1: ret
    */
    throw "TODO: reconstruct 0x2809ba0";
}
// XP2 pending 0x2809c40
void GameCore::Cache::Unit::Trade::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2809c40: add    rsi,0x8
    0x2809c44: add    rdi,0x8
    0x2809c48: jmp    1f748f0 <GameCore::UnitTrade::Reflection::Variants1::operator=(GameCore::UnitTrade::Reflection::Variants1 const&)@plt>
    */
    throw "TODO: reconstruct 0x2809c40";
}
// XP2 pending 0x2809c50
GameCore::Player::CityID GameCore::Cache::Unit::Trade::GetLastOriginTradeCityComponentID() const {
    /* XP2 assembly
    0x2809c50: push   rbx
    0x2809c51: mov    rbx,rdi
    0x2809c54: add    rsi,0x8
    0x2809c58: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2809c5d: mov    rax,rbx
    0x2809c60: pop    rbx
    0x2809c61: ret
    */
    throw "TODO: reconstruct 0x2809c50";
}
// XP2 pending 0x2809c70
GameCore::Player::CityID GameCore::Cache::Unit::Trade::GetLastDestinationTradeCityComponentID() const {
    /* XP2 assembly
    0x2809c70: push   rbx
    0x2809c71: mov    rbx,rdi
    0x2809c74: add    rsi,0x10
    0x2809c78: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2809c7d: mov    rax,rbx
    0x2809c80: pop    rbx
    0x2809c81: ret
    */
    throw "TODO: reconstruct 0x2809c70";
}
// XP2 pending 0x2809bf0
void GameCore::Cache::Unit::Trade::Fill(const GameCore::Unit::Trade * pkUnitTrade, GameCore::UnitTrade::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2809bf0: push   r15
    0x2809bf2: push   r14
    0x2809bf4: push   rbx
    0x2809bf5: sub    rsp,0x10
    0x2809bf9: mov    r14,rsi
    0x2809bfc: mov    rbx,rdi
    0x2809bff: lea    r15,[rsp+0x8]
    0x2809c04: mov    rdi,r15
    0x2809c07: mov    rsi,rbx
    0x2809c0a: call   1f45bd0 <GameCore::Unit::Trade::GetLastOriginTradeCity() const@plt>
    0x2809c0f: mov    rdi,r14
    0x2809c12: mov    rsi,r15
    0x2809c15: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2809c1a: lea    r15,[rsp+0x8]
    0x2809c1f: mov    rdi,r15
    0x2809c22: mov    rsi,rbx
    0x2809c25: call   1dff800 <GameCore::Unit::Trade::GetLastDestinationTradeCity() const@plt>
    0x2809c2a: lea    rdi,[r14+0x8]
    0x2809c2e: mov    rsi,r15
    0x2809c31: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2809c36: add    rsp,0x10
    0x2809c3a: pop    rbx
    0x2809c3b: pop    r14
    0x2809c3d: pop    r15
    0x2809c3f: ret
    */
    throw "TODO: reconstruct 0x2809bf0";
}
#endif // XP2 scaffold
