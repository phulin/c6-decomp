
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAnyonePlunderFavor
// XP2 pending 0x2437450
GameEffects::Effects::AdjustAnyonePlunderFavor::~AdjustAnyonePlunderFavor() {
    /* XP2 assembly
    0x2437450: push   rbx
    0x2437451: mov    rbx,rdi
    0x2437454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437459: mov    rdi,rbx
    0x243745c: pop    rbx
    0x243745d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437450";
}
// XP2 pending 0x25e5990
GameEffects::Effects::AdjustAnyonePlunderFavor::AdjustAnyonePlunderFavor() {
    /* XP2 assembly
    0x25e5990: push   rbx
    0x25e5991: mov    rbx,rdi
    0x25e5994: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e5999: mov    rax,QWORD PTR [rip+0x1524938]        # 3b0a2d8 <vtable for GameEffects::Effects::AdjustAnyonePlunderFavor+0xb2110>
    0x25e59a0: add    rax,0x10
    0x25e59a4: mov    QWORD PTR [rbx],rax
    0x25e59a7: pop    rbx
    0x25e59a8: ret
    */
    throw "TODO: reconstruct 0x25e5990";
}
// XP2 pending 0x23cdb00
const char * GameEffects::Effects::AdjustAnyonePlunderFavor::GetTypeName() {
    /* XP2 assembly
    0x23cdb00: lea    rax,[rip+0xad45df]        # 2ea20e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc9b6>
    0x23cdb07: ret
    */
    throw "TODO: reconstruct 0x23cdb00";
}
// XP2 pending 0x23cdb10
void GameEffects::Effects::AdjustAnyonePlunderFavor::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cdb10: ret
    */
    throw "TODO: reconstruct 0x23cdb10";
}
// XP2 pending 0x23cdb20
bool GameEffects::Effects::AdjustAnyonePlunderFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23cdb20: push   rbx
    0x23cdb21: sub    rsp,0x40
    0x23cdb25: mov    rbx,rdi
    0x23cdb28: lea    rdi,[rsp+0x20]
    0x23cdb2d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23cdb32: lea    rsi,[rip+0xacb07d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23cdb39: lea    rdi,[rsp+0x10]
    0x23cdb3e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23cdb43: mov    rdi,rsp
    0x23cdb46: mov    esi,0x1
    0x23cdb4b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23cdb50: mov    rdx,QWORD PTR [rsp+0x10]
    0x23cdb55: mov    rcx,QWORD PTR [rsp+0x18]
    0x23cdb5a: lea    rdi,[rsp+0x8]
    0x23cdb5f: lea    rsi,[rsp+0x20]
    0x23cdb64: mov    r8,rsp
    0x23cdb67: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23cdb6c: lea    rdi,[rsp+0x8]
    0x23cdb71: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23cdb76: mov    DWORD PTR [rbx+0x8],eax
    0x23cdb79: lea    rdi,[rsp+0x20]
    0x23cdb7e: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23cdb83: mov    al,0x1
    0x23cdb85: add    rsp,0x40
    0x23cdb89: pop    rbx
    0x23cdb8a: ret
    0x23cdb8b: jmp    23cdb8d
    0x23cdb8d: mov    rbx,rax
    0x23cdb90: lea    rdi,[rsp+0x20]
    0x23cdb95: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23cdb9a: mov    rdi,rbx
    0x23cdb9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23cdb20";
}
// XP2 pending 0x23cdbb0
bool GameEffects::Effects::AdjustAnyonePlunderFavor::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23cdbb0: push   rbx
    0x23cdbb1: mov    rbx,rdi
    0x23cdbb4: mov    rdi,rsi
    0x23cdbb7: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23cdbbc: mov    esi,DWORD PTR [rbx+0x8]
    0x23cdbbf: mov    rdi,rax
    0x23cdbc2: call   1e2f020 <GameCore::Player::Trade::ChangeAnyonePlunderFavor(int)@plt>
    0x23cdbc7: mov    al,0x1
    0x23cdbc9: pop    rbx
    0x23cdbca: ret
    */
    throw "TODO: reconstruct 0x23cdbb0";
}
// XP2 pending 0x23cdbd0
bool GameEffects::Effects::AdjustAnyonePlunderFavor::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23cdbd0: push   rbx
    0x23cdbd1: mov    rbx,rdi
    0x23cdbd4: mov    rdi,rsi
    0x23cdbd7: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x23cdbdc: xor    esi,esi
    0x23cdbde: sub    esi,DWORD PTR [rbx+0x8]
    0x23cdbe1: mov    rdi,rax
    0x23cdbe4: call   1e2f020 <GameCore::Player::Trade::ChangeAnyonePlunderFavor(int)@plt>
    0x23cdbe9: xor    eax,eax
    0x23cdbeb: pop    rbx
    0x23cdbec: ret
    */
    throw "TODO: reconstruct 0x23cdbd0";
}
#endif // XP2 scaffold
