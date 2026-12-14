
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyoneTradeToFavor
// XP2 pending 0x2437470
GameEffects::Effects::AdjustAnyoneTradeToFavor::~AdjustAnyoneTradeToFavor() {
    /* XP2 assembly
    0x2437470: push   rbx
    0x2437471: mov    rbx,rdi
    0x2437474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437479: mov    rdi,rbx
    0x243747c: pop    rbx
    0x243747d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437470";
}
// XP2 pending 0x25e5ef0
GameEffects::Effects::AdjustAnyoneTradeToFavor::AdjustAnyoneTradeToFavor() {
    /* XP2 assembly
    0x25e5ef0: push   rbx
    0x25e5ef1: mov    rbx,rdi
    0x25e5ef4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e5ef9: mov    rax,QWORD PTR [rip+0x152a050]        # 3b0ff50 <vtable for GameEffects::Effects::AdjustAnyoneTradeToFavor+0xb7ce8>
    0x25e5f00: add    rax,0x10
    0x25e5f04: mov    QWORD PTR [rbx],rax
    0x25e5f07: pop    rbx
    0x25e5f08: ret
    */
    throw "TODO: reconstruct 0x25e5ef0";
}
// XP2 pending 0x23cdbf0
const char * GameEffects::Effects::AdjustAnyoneTradeToFavor::GetTypeName() {
    /* XP2 assembly
    0x23cdbf0: lea    rax,[rip+0xa44c24]        # 2e1281b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0xd6b>
    0x23cdbf7: ret
    */
    throw "TODO: reconstruct 0x23cdbf0";
}
// XP2 pending 0x23cdc00
void GameEffects::Effects::AdjustAnyoneTradeToFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cdc00: ret
    */
    throw "TODO: reconstruct 0x23cdc00";
}
// XP2 pending 0x23cdc10
bool GameEffects::Effects::AdjustAnyoneTradeToFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23cdc10: push   rbx
    0x23cdc11: sub    rsp,0x40
    0x23cdc15: mov    rbx,rdi
    0x23cdc18: lea    rdi,[rsp+0x20]
    0x23cdc1d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23cdc22: lea    rsi,[rip+0xacaf8d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23cdc29: lea    rdi,[rsp+0x10]
    0x23cdc2e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23cdc33: mov    rdi,rsp
    0x23cdc36: mov    esi,0x1
    0x23cdc3b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23cdc40: mov    rdx,QWORD PTR [rsp+0x10]
    0x23cdc45: mov    rcx,QWORD PTR [rsp+0x18]
    0x23cdc4a: lea    rdi,[rsp+0x8]
    0x23cdc4f: lea    rsi,[rsp+0x20]
    0x23cdc54: mov    r8,rsp
    0x23cdc57: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23cdc5c: lea    rdi,[rsp+0x8]
    0x23cdc61: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23cdc66: mov    DWORD PTR [rbx+0x8],eax
    0x23cdc69: lea    rdi,[rsp+0x20]
    0x23cdc6e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23cdc73: mov    al,0x1
    0x23cdc75: add    rsp,0x40
    0x23cdc79: pop    rbx
    0x23cdc7a: ret
    0x23cdc7b: jmp    23cdc7d
    0x23cdc7d: mov    rbx,rax
    0x23cdc80: lea    rdi,[rsp+0x20]
    0x23cdc85: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23cdc8a: mov    rdi,rbx
    0x23cdc8d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cdc10";
}
// XP2 pending 0x23cdca0
bool GameEffects::Effects::AdjustAnyoneTradeToFavor::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23cdca0: push   rbx
    0x23cdca1: mov    rbx,rdi
    0x23cdca4: mov    rdi,rsi
    0x23cdca7: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23cdcac: mov    esi,DWORD PTR [rbx+0x8]
    0x23cdcaf: mov    rdi,rax
    0x23cdcb2: call   1e2c8c0 <GameCore::Player::Trade::ChangeAnyoneTradeToFavor(int)@plt>
    0x23cdcb7: mov    al,0x1
    0x23cdcb9: pop    rbx
    0x23cdcba: ret
    */
    throw "TODO: reconstruct 0x23cdca0";
}
// XP2 pending 0x23cdcc0
bool GameEffects::Effects::AdjustAnyoneTradeToFavor::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23cdcc0: push   rbx
    0x23cdcc1: mov    rbx,rdi
    0x23cdcc4: mov    rdi,rsi
    0x23cdcc7: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23cdccc: xor    esi,esi
    0x23cdcce: sub    esi,DWORD PTR [rbx+0x8]
    0x23cdcd1: mov    rdi,rax
    0x23cdcd4: call   1e2c8c0 <GameCore::Player::Trade::ChangeAnyoneTradeToFavor(int)@plt>
    0x23cdcd9: xor    eax,eax
    0x23cdcdb: pop    rbx
    0x23cdcdc: ret
    */
    throw "TODO: reconstruct 0x23cdcc0";
}
#endif // XP2 scaffold
