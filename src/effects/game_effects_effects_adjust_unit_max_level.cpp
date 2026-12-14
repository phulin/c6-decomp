
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMaxLevel
// XP2 pending 0x24332d0
GameEffects::Effects::AdjustUnitMaxLevel::~AdjustUnitMaxLevel() {
    /* XP2 assembly
    0x24332d0: push   rbx
    0x24332d1: mov    rbx,rdi
    0x24332d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24332d9: mov    rdi,rbx
    0x24332dc: pop    rbx
    0x24332dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24332d0";
}
// XP2 pending 0x24c0e20
GameEffects::Effects::AdjustUnitMaxLevel::AdjustUnitMaxLevel() {
    /* XP2 assembly
    0x24c0e20: push   rbx
    0x24c0e21: mov    rbx,rdi
    0x24c0e24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24c0e29: mov    rax,QWORD PTR [rip+0x165a130]        # 3b1af60 <vtable for GameEffects::Effects::AdjustUnitMaxLevel+0xd7488>
    0x24c0e30: add    rax,0x10
    0x24c0e34: mov    QWORD PTR [rbx],rax
    0x24c0e37: pop    rbx
    0x24c0e38: ret
    */
    throw "TODO: reconstruct 0x24c0e20";
}
// XP2 pending 0x2359600
const char * GameEffects::Effects::AdjustUnitMaxLevel::GetTypeName() {
    /* XP2 assembly
    0x2359600: lea    rax,[rip+0xb3fb8e]        # 2e99195 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a65>
    0x2359607: ret
    */
    throw "TODO: reconstruct 0x2359600";
}
// XP2 pending 0x2359610
void GameEffects::Effects::AdjustUnitMaxLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359610: ret
    */
    throw "TODO: reconstruct 0x2359610";
}
// XP2 pending 0x2359620
bool GameEffects::Effects::AdjustUnitMaxLevel::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2359620: push   rbx
    0x2359621: sub    rsp,0x40
    0x2359625: mov    rbx,rdi
    0x2359628: lea    rdi,[rsp+0x20]
    0x235962d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2359632: lea    rsi,[rip+0xb3f57d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2359639: lea    rdi,[rsp+0x10]
    0x235963e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2359643: mov    rdi,rsp
    0x2359646: xor    esi,esi
    0x2359648: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x235964d: mov    rdx,QWORD PTR [rsp+0x10]
    0x2359652: mov    rcx,QWORD PTR [rsp+0x18]
    0x2359657: lea    rdi,[rsp+0x8]
    0x235965c: lea    rsi,[rsp+0x20]
    0x2359661: mov    r8,rsp
    0x2359664: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2359669: lea    rdi,[rsp+0x8]
    0x235966e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2359673: mov    DWORD PTR [rbx+0x8],eax
    0x2359676: lea    rdi,[rsp+0x20]
    0x235967b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2359680: mov    al,0x1
    0x2359682: add    rsp,0x40
    0x2359686: pop    rbx
    0x2359687: ret
    0x2359688: jmp    235968a
    0x235968a: mov    rbx,rax
    0x235968d: lea    rdi,[rsp+0x20]
    0x2359692: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2359697: mov    rdi,rbx
    0x235969a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2359620";
}
// XP2 pending 0x23596a0
bool GameEffects::Effects::AdjustUnitMaxLevel::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x23596a0: push   rax
    0x23596a1: mov    eax,DWORD PTR [rdi+0x8]
    0x23596a4: mov    rdi,rsi
    0x23596a7: mov    esi,eax
    0x23596a9: call   1f97660 <GameCore::City::Instance::ChangeMaxUnitLevel(int)@plt>
    0x23596ae: mov    al,0x1
    0x23596b0: pop    rcx
    0x23596b1: ret
    */
    throw "TODO: reconstruct 0x23596a0";
}
// XP2 pending 0x23596c0
bool GameEffects::Effects::AdjustUnitMaxLevel::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x23596c0: push   rax
    0x23596c1: mov    eax,DWORD PTR [rdi+0x8]
    0x23596c4: neg    eax
    0x23596c6: mov    rdi,rsi
    0x23596c9: mov    esi,eax
    0x23596cb: call   1f97660 <GameCore::City::Instance::ChangeMaxUnitLevel(int)@plt>
    0x23596d0: mov    al,0x1
    0x23596d2: pop    rcx
    0x23596d3: ret
    */
    throw "TODO: reconstruct 0x23596c0";
}
#endif // XP2 scaffold
