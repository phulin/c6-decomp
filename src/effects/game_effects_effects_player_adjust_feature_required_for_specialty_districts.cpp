
#if 0 // XP2 scaffold
// GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts
// XP2 pending 0x2434ba0
GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts::~PlayerAdjustFeatureRequiredForSpecialtyDistricts() {
    /* XP2 assembly
    0x2434ba0: push   rbx
    0x2434ba1: mov    rbx,rdi
    0x2434ba4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ba9: mov    rdi,rbx
    0x2434bac: pop    rbx
    0x2434bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434ba0";
}
// XP2 pending 0x24f5bd0
GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts::PlayerAdjustFeatureRequiredForSpecialtyDistricts() {
    /* XP2 assembly
    0x24f5bd0: push   rbx
    0x24f5bd1: mov    rbx,rdi
    0x24f5bd4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f5bd9: mov    rax,QWORD PTR [rip+0x1615218]        # 3b0adf8 <vtable for GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts+0xc0ea0>
    0x24f5be0: add    rax,0x10
    0x24f5be4: mov    QWORD PTR [rbx],rax
    0x24f5be7: pop    rbx
    0x24f5be8: ret
    */
    throw "TODO: reconstruct 0x24f5bd0";
}
// XP2 pending 0x236fe90
const char * GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeName() {
    /* XP2 assembly
    0x236fe90: lea    rax,[rip+0xb2b6bd]        # 2e9b554 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5e24>
    0x236fe97: ret
    */
    throw "TODO: reconstruct 0x236fe90";
}
// XP2 pending 0x236fea0
void GameEffects::Effects::PlayerAdjustFeatureRequiredForSpecialtyDistricts::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236fea0: push   rax
    0x236fea1: lea    rsi,[rip+0xc10e99]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x236fea8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236fead: lea    rsi,[rip+0xb28829]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236feb4: mov    rdi,rax
    0x236feb7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236febc: lea    rsi,[rip+0xb2993f]        # 2e99802 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40d2>
    0x236fec3: mov    rdi,rax
    0x236fec6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236fecb: mov    rdi,rax
    0x236fece: pop    rax
    0x236fecf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236fea0";
}
#endif // XP2 scaffold
