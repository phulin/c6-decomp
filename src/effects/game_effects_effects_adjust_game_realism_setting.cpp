
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGameRealismSetting
// XP2 pending 0x2437930
GameEffects::Effects::AdjustGameRealismSetting::~AdjustGameRealismSetting() {
    /* XP2 assembly
    0x2437930: push   rbx
    0x2437931: mov    rbx,rdi
    0x2437934: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437939: mov    rdi,rbx
    0x243793c: pop    rbx
    0x243793d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437930";
}
// XP2 pending 0x25f2b00
GameEffects::Effects::AdjustGameRealismSetting::AdjustGameRealismSetting() {
    /* XP2 assembly
    0x25f2b00: push   rbx
    0x25f2b01: mov    rbx,rdi
    0x25f2b04: call   1e18760 <GameEffects::Effects::GameEffect::GameEffect()@plt>
    0x25f2b09: mov    rax,QWORD PTR [rip+0x1520aa0]        # 3b135b0 <vtable for GameEffects::Effects::AdjustGameRealismSetting+0xb9ba8>
    0x25f2b10: add    rax,0x10
    0x25f2b14: mov    QWORD PTR [rbx],rax
    0x25f2b17: pop    rbx
    0x25f2b18: ret
    */
    throw "TODO: reconstruct 0x25f2b00";
}
// XP2 pending 0x23d04a0
const char * GameEffects::Effects::AdjustGameRealismSetting::GetTypeName() {
    /* XP2 assembly
    0x23d04a0: lea    rax,[rip+0xad2238]        # 2ea26df <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcfaf>
    0x23d04a7: ret
    */
    throw "TODO: reconstruct 0x23d04a0";
}
// XP2 pending 0x23d04b0
void GameEffects::Effects::AdjustGameRealismSetting::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d04b0: ret
    */
    throw "TODO: reconstruct 0x23d04b0";
}
// XP2 pending 0x23d04c0
bool GameEffects::Effects::AdjustGameRealismSetting::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23d04c0: push   rbx
    0x23d04c1: sub    rsp,0x30
    0x23d04c5: mov    rbx,rdi
    0x23d04c8: lea    rdi,[rsp+0x10]
    0x23d04cd: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x23d04d2: lea    rsi,[rip+0xad2229]        # 2ea2702 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcfd2>
    0x23d04d9: mov    rdi,rsp
    0x23d04dc: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x23d04e1: call   1ea3d00 <GameCore::Definitions::GetRealismSettingDefinitions()@plt>
    0x23d04e6: mov    rsi,QWORD PTR [rsp]
    0x23d04ea: mov    rdx,QWORD PTR [rsp+0x8]
    0x23d04ef: lea    rdi,[rsp+0x10]
    0x23d04f4: mov    r8,0xffffffffffffffff
    0x23d04fb: mov    rcx,rax
    0x23d04fe: call   1f36120 <unsigned long GameEffects::ArgumentProcessor::GetDefinitionHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RealismSetting> const&, unsigned long) const@plt>
    0x23d0503: mov    DWORD PTR [rbx+0x8],eax
    0x23d0506: lea    rdi,[rsp+0x10]
    0x23d050b: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d0510: mov    al,0x1
    0x23d0512: add    rsp,0x30
    0x23d0516: pop    rbx
    0x23d0517: ret
    0x23d0518: mov    rbx,rax
    0x23d051b: lea    rdi,[rsp+0x10]
    0x23d0520: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23d0525: mov    rdi,rbx
    0x23d0528: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23d04c0";
}
// XP2 pending 0x23d0530
bool GameEffects::Effects::AdjustGameRealismSetting::Apply(GameEffects::GameReference object) {
    /* XP2 assembly
    0x23d0530: push   rbx
    0x23d0531: mov    rbx,rdi
    0x23d0534: call   1ebf080 <GameCore::Game::RandomEvents::Edit()@plt>
    0x23d0539: mov    esi,DWORD PTR [rbx+0x8]
    0x23d053c: mov    rdi,rax
    0x23d053f: call   1e4be00 <GameCore::Game::RandomEvents::SetRealism(GameCore::RealismSettingTypes)@plt>
    0x23d0544: mov    al,0x1
    0x23d0546: pop    rbx
    0x23d0547: ret
    */
    throw "TODO: reconstruct 0x23d0530";
}
// XP2 pending 0x23d0550
bool GameEffects::Effects::AdjustGameRealismSetting::Remove(GameEffects::GameReference object) {
    /* XP2 assembly
    0x23d0550: xor    eax,eax
    0x23d0552: ret
    */
    throw "TODO: reconstruct 0x23d0550";
}
#endif // XP2 scaffold
