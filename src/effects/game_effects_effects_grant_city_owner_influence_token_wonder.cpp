
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder
// XP2 pending 0x2434390
GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::~GrantCityOwnerInfluenceTokenWonder() {
    /* XP2 assembly
    0x2434390: push   rbx
    0x2434391: mov    rbx,rdi
    0x2434394: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434399: mov    rdi,rbx
    0x243439c: pop    rbx
    0x243439d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434390";
}
// XP2 pending 0x24e29c0
GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::GrantCityOwnerInfluenceTokenWonder() {
    /* XP2 assembly
    0x24e29c0: push   rbx
    0x24e29c1: mov    rbx,rdi
    0x24e29c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e29c9: mov    rax,QWORD PTR [rip+0x162bdf0]        # 3b0e7c0 <vtable for GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder+0xc6ae8>
    0x24e29d0: add    rax,0x10
    0x24e29d4: mov    QWORD PTR [rbx],rax
    0x24e29d7: pop    rbx
    0x24e29d8: ret
    */
    throw "TODO: reconstruct 0x24e29c0";
}
// XP2 pending 0x2369bd0
const char * GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::GetTypeName() {
    /* XP2 assembly
    0x2369bd0: lea    rax,[rip+0xaa9d51]        # 2e13928 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e78>
    0x2369bd7: ret
    */
    throw "TODO: reconstruct 0x2369bd0";
}
// XP2 pending 0x2369be0
void GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369be0: ret
    */
    throw "TODO: reconstruct 0x2369be0";
}
// XP2 pending 0x2369bf0
bool GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2369bf0: push   rbx
    0x2369bf1: sub    rsp,0x40
    0x2369bf5: mov    rbx,rdi
    0x2369bf8: lea    rdi,[rsp+0x20]
    0x2369bfd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2369c02: lea    rsi,[rip+0xb2efad]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2369c09: lea    rdi,[rsp+0x10]
    0x2369c0e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2369c13: mov    rdi,rsp
    0x2369c16: xor    esi,esi
    0x2369c18: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2369c1d: mov    rdx,QWORD PTR [rsp+0x10]
    0x2369c22: mov    rcx,QWORD PTR [rsp+0x18]
    0x2369c27: lea    rdi,[rsp+0x8]
    0x2369c2c: lea    rsi,[rsp+0x20]
    0x2369c31: mov    r8,rsp
    0x2369c34: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2369c39: lea    rdi,[rsp+0x8]
    0x2369c3e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2369c43: mov    DWORD PTR [rbx+0xc],eax
    0x2369c46: lea    rdi,[rsp+0x20]
    0x2369c4b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2369c50: mov    al,0x1
    0x2369c52: add    rsp,0x40
    0x2369c56: pop    rbx
    0x2369c57: ret
    0x2369c58: jmp    2369c5a
    0x2369c5a: mov    rbx,rax
    0x2369c5d: lea    rdi,[rsp+0x20]
    0x2369c62: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2369c67: mov    rdi,rbx
    0x2369c6a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2369bf0";
}
// XP2 pending 0x2369c70
bool GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x2369c70: push   rax
    0x2369c71: mov    eax,DWORD PTR [rdi+0xc]
    0x2369c74: mov    rdi,rsi
    0x2369c77: mov    esi,eax
    0x2369c79: call   1f42990 <GameCore::City::Instance::ChangeWonderGrantEnvoys(int)@plt>
    0x2369c7e: mov    al,0x1
    0x2369c80: pop    rcx
    0x2369c81: ret
    */
    throw "TODO: reconstruct 0x2369c70";
}
// XP2 pending 0x2369c90
bool GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x2369c90: push   rax
    0x2369c91: mov    eax,DWORD PTR [rdi+0xc]
    0x2369c94: neg    eax
    0x2369c96: mov    rdi,rsi
    0x2369c99: mov    esi,eax
    0x2369c9b: call   1f42990 <GameCore::City::Instance::ChangeWonderGrantEnvoys(int)@plt>
    0x2369ca0: mov    al,0x1
    0x2369ca2: pop    rcx
    0x2369ca3: ret
    */
    throw "TODO: reconstruct 0x2369c90";
}
#endif // XP2 scaffold
