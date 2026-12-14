
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerScienceVP
// XP2 pending 0x2437fc0
GameEffects::Effects::AdjustPlayerScienceVP::~AdjustPlayerScienceVP() {
    /* XP2 assembly
    0x2437fc0: push   rbx
    0x2437fc1: mov    rbx,rdi
    0x2437fc4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437fc9: mov    rdi,rbx
    0x2437fcc: pop    rbx
    0x2437fcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437fc0";
}
// XP2 pending 0x2603bb0
GameEffects::Effects::AdjustPlayerScienceVP::AdjustPlayerScienceVP() {
    /* XP2 assembly
    0x2603bb0: push   rbx
    0x2603bb1: mov    rbx,rdi
    0x2603bb4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2603bb9: mov    rax,QWORD PTR [rip+0x150d3c0]        # 3b10f80 <vtable for GameEffects::Effects::AdjustPlayerScienceVP+0xb5618>
    0x2603bc0: add    rax,0x10
    0x2603bc4: mov    QWORD PTR [rbx],rax
    0x2603bc7: add    rbx,0x8
    0x2603bcb: mov    rdi,rbx
    0x2603bce: pop    rbx
    0x2603bcf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x2603bb0";
}
// XP2 pending 0x23d4b30
const char * GameEffects::Effects::AdjustPlayerScienceVP::GetTypeName() {
    /* XP2 assembly
    0x23d4b30: lea    rax,[rip+0xace8ee]        # 2ea3425 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdcf5>
    0x23d4b37: ret
    */
    throw "TODO: reconstruct 0x23d4b30";
}
// XP2 pending 0x23d4b40
void GameEffects::Effects::AdjustPlayerScienceVP::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d4b40: ret
    */
    throw "TODO: reconstruct 0x23d4b40";
}
// XP2 pending 0x23d4b50
bool GameEffects::Effects::AdjustPlayerScienceVP::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d4b50: push   rbx
    0x23d4b51: sub    rsp,0x40
    0x23d4b55: mov    rbx,rdi
    0x23d4b58: lea    rdi,[rsp+0x20]
    0x23d4b5d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d4b62: lea    rsi,[rip+0xac404d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23d4b69: lea    rdi,[rsp+0x10]
    0x23d4b6e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d4b73: mov    rdi,rsp
    0x23d4b76: xor    esi,esi
    0x23d4b78: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x23d4b7d: mov    rdx,QWORD PTR [rsp+0x10]
    0x23d4b82: mov    rcx,QWORD PTR [rsp+0x18]
    0x23d4b87: lea    rdi,[rsp+0x8]
    0x23d4b8c: lea    rsi,[rsp+0x20]
    0x23d4b91: mov    r8,rsp
    0x23d4b94: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x23d4b99: add    rbx,0x8
    0x23d4b9d: lea    rsi,[rsp+0x8]
    0x23d4ba2: mov    rdi,rbx
    0x23d4ba5: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x23d4baa: lea    rdi,[rsp+0x20]
    0x23d4baf: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d4bb4: mov    al,0x1
    0x23d4bb6: add    rsp,0x40
    0x23d4bba: pop    rbx
    0x23d4bbb: ret
    0x23d4bbc: jmp    23d4bbe
    0x23d4bbe: mov    rbx,rax
    0x23d4bc1: lea    rdi,[rsp+0x20]
    0x23d4bc6: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d4bcb: mov    rdi,rbx
    0x23d4bce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d4b50";
}
// XP2 pending 0x23d4be0
bool GameEffects::Effects::AdjustPlayerScienceVP::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d4be0: push   r14
    0x23d4be2: push   rbx
    0x23d4be3: push   rax
    0x23d4be4: mov    rbx,rdi
    0x23d4be7: mov    rdi,rsi
    0x23d4bea: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x23d4bef: mov    r14,rax
    0x23d4bf2: lea    rsi,[rbx+0x8]
    0x23d4bf6: mov    rbx,rsp
    0x23d4bf9: mov    rdi,rbx
    0x23d4bfc: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x23d4c01: mov    rdi,r14
    0x23d4c04: mov    rsi,rbx
    0x23d4c07: call   1fb8888 <GameCore::Player::Stats::ChangeScienceVictoryPoints(FixedPointT<8u>)@plt>
    0x23d4c0c: mov    al,0x1
    0x23d4c0e: add    rsp,0x8
    0x23d4c12: pop    rbx
    0x23d4c13: pop    r14
    0x23d4c15: ret
    */
    throw "TODO: reconstruct 0x23d4be0";
}
// XP2 pending 0x23d4c20
bool GameEffects::Effects::AdjustPlayerScienceVP::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23d4c20: push   r14
    0x23d4c22: push   rbx
    0x23d4c23: push   rax
    0x23d4c24: mov    rbx,rdi
    0x23d4c27: mov    rdi,rsi
    0x23d4c2a: call   1ee2e50 <GameCore::Player::Instance::EditStats()@plt>
    0x23d4c2f: mov    r14,rax
    0x23d4c32: lea    rsi,[rbx+0x8]
    0x23d4c36: mov    rbx,rsp
    0x23d4c39: mov    rdi,rbx
    0x23d4c3c: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x23d4c41: mov    rdi,r14
    0x23d4c44: mov    rsi,rbx
    0x23d4c47: call   1fb8888 <GameCore::Player::Stats::ChangeScienceVictoryPoints(FixedPointT<8u>)@plt>
    0x23d4c4c: mov    al,0x1
    0x23d4c4e: add    rsp,0x8
    0x23d4c52: pop    rbx
    0x23d4c53: pop    r14
    0x23d4c55: ret
    */
    throw "TODO: reconstruct 0x23d4c20";
}
#endif // XP2 scaffold
