
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerImprovedRouteLevel
// XP2 pending 0x2432100
GameEffects::Effects::AdjustPlayerImprovedRouteLevel::~AdjustPlayerImprovedRouteLevel() {
    /* XP2 assembly
    0x2432100: push   rbx
    0x2432101: mov    rbx,rdi
    0x2432104: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432109: mov    rdi,rbx
    0x243210c: pop    rbx
    0x243210d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432100";
}
// XP2 pending 0x2496760
GameEffects::Effects::AdjustPlayerImprovedRouteLevel::AdjustPlayerImprovedRouteLevel() {
    /* XP2 assembly
    0x2496760: push   rbx
    0x2496761: mov    rbx,rdi
    0x2496764: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2496769: mov    rax,QWORD PTR [rip+0x1679f40]        # 3b106b0 <vtable for GameEffects::Effects::AdjustPlayerImprovedRouteLevel+0xd1918>
    0x2496770: add    rax,0x10
    0x2496774: mov    QWORD PTR [rbx],rax
    0x2496777: pop    rbx
    0x2496778: ret
    */
    throw "TODO: reconstruct 0x2496760";
}
// XP2 pending 0x234ebd0
const char * GameEffects::Effects::AdjustPlayerImprovedRouteLevel::GetTypeName() {
    /* XP2 assembly
    0x234ebd0: lea    rax,[rip+0xb4943c]        # 2e98013 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28e3>
    0x234ebd7: ret
    */
    throw "TODO: reconstruct 0x234ebd0";
}
// XP2 pending 0x234ebe0
void GameEffects::Effects::AdjustPlayerImprovedRouteLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ebe0: ret
    */
    throw "TODO: reconstruct 0x234ebe0";
}
// XP2 pending 0x234ebf0
bool GameEffects::Effects::AdjustPlayerImprovedRouteLevel::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x234ebf0: push   rbx
    0x234ebf1: sub    rsp,0x40
    0x234ebf5: mov    rbx,rdi
    0x234ebf8: lea    rdi,[rsp+0x20]
    0x234ebfd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x234ec02: lea    rsi,[rip+0xc1a015]        # 2f68c1e <Serialization::CurrentVersion+0x62>
    0x234ec09: lea    rdi,[rsp+0x10]
    0x234ec0e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x234ec13: mov    rdi,rsp
    0x234ec16: xor    esi,esi
    0x234ec18: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x234ec1d: mov    rdx,QWORD PTR [rsp+0x10]
    0x234ec22: mov    rcx,QWORD PTR [rsp+0x18]
    0x234ec27: lea    rdi,[rsp+0x8]
    0x234ec2c: lea    rsi,[rsp+0x20]
    0x234ec31: mov    r8,rsp
    0x234ec34: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x234ec39: lea    rdi,[rsp+0x8]
    0x234ec3e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x234ec43: mov    DWORD PTR [rbx+0x8],eax
    0x234ec46: lea    rdi,[rsp+0x20]
    0x234ec4b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234ec50: mov    al,0x1
    0x234ec52: add    rsp,0x40
    0x234ec56: pop    rbx
    0x234ec57: ret
    0x234ec58: jmp    234ec5a
    0x234ec5a: mov    rbx,rax
    0x234ec5d: lea    rdi,[rsp+0x20]
    0x234ec62: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x234ec67: mov    rdi,rbx
    0x234ec6a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x234ebf0";
}
// XP2 pending 0x234ec70
bool GameEffects::Effects::AdjustPlayerImprovedRouteLevel::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x234ec70: push   rbx
    0x234ec71: mov    rbx,rdi
    0x234ec74: mov    rdi,rsi
    0x234ec77: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x234ec7c: mov    esi,DWORD PTR [rbx+0x8]
    0x234ec7f: mov    rdi,rax
    0x234ec82: call   1f349f0 <GameCore::Player::Trade::ChangeImprovedRouteLevel(int)@plt>
    0x234ec87: mov    al,0x1
    0x234ec89: pop    rbx
    0x234ec8a: ret
    */
    throw "TODO: reconstruct 0x234ec70";
}
// XP2 pending 0x234ec90
bool GameEffects::Effects::AdjustPlayerImprovedRouteLevel::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x234ec90: push   rbx
    0x234ec91: mov    rbx,rdi
    0x234ec94: mov    rdi,rsi
    0x234ec97: call   1e6dc60 <GameCore::Player::Instance::EditTrade()@plt>
    0x234ec9c: xor    esi,esi
    0x234ec9e: sub    esi,DWORD PTR [rbx+0x8]
    0x234eca1: mov    rdi,rax
    0x234eca4: call   1f349f0 <GameCore::Player::Trade::ChangeImprovedRouteLevel(int)@plt>
    0x234eca9: mov    al,0x1
    0x234ecab: pop    rbx
    0x234ecac: ret
    */
    throw "TODO: reconstruct 0x234ec90";
}
#endif // XP2 scaffold
