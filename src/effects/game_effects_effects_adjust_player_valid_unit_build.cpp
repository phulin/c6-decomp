
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerValidUnitBuild
// XP2 pending 0x2432680
GameEffects::Effects::AdjustPlayerValidUnitBuild::~AdjustPlayerValidUnitBuild() {
    /* XP2 assembly
    0x2432680: push   rbx
    0x2432681: mov    rbx,rdi
    0x2432684: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432689: mov    rdi,rbx
    0x243268c: pop    rbx
    0x243268d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432680";
}
// XP2 pending 0x24a3f30
GameEffects::Effects::AdjustPlayerValidUnitBuild::AdjustPlayerValidUnitBuild() {
    /* XP2 assembly
    0x24a3f30: push   rbx
    0x24a3f31: mov    rbx,rdi
    0x24a3f34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a3f39: mov    rax,QWORD PTR [rip+0x166da60]        # 3b119a0 <vtable for GameEffects::Effects::AdjustPlayerValidUnitBuild+0xd13b8>
    0x24a3f40: add    rax,0x10
    0x24a3f44: mov    QWORD PTR [rbx],rax
    0x24a3f47: pop    rbx
    0x24a3f48: ret
    */
    throw "TODO: reconstruct 0x24a3f30";
}
// XP2 pending 0x2352300
const char * GameEffects::Effects::AdjustPlayerValidUnitBuild::GetTypeName() {
    /* XP2 assembly
    0x2352300: lea    rax,[rip+0xb462fb]        # 2e98602 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2ed2>
    0x2352307: ret
    */
    throw "TODO: reconstruct 0x2352300";
}
// XP2 pending 0x2352310
void GameEffects::Effects::AdjustPlayerValidUnitBuild::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352310: ret
    */
    throw "TODO: reconstruct 0x2352310";
}
// XP2 pending 0x2352320
bool GameEffects::Effects::AdjustPlayerValidUnitBuild::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2352320: push   rbx
    0x2352321: sub    rsp,0x30
    0x2352325: mov    rbx,rdi
    0x2352328: lea    rdi,[rsp+0x10]
    0x235232d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2352332: lea    rsi,[rip+0xbb7741]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x2352339: mov    rdi,rsp
    0x235233c: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2352341: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2352346: mov    rsi,QWORD PTR [rsp]
    0x235234a: mov    rdx,QWORD PTR [rsp+0x8]
    0x235234f: lea    rdi,[rsp+0x10]
    0x2352354: mov    r8d,0xffffffff
    0x235235a: mov    rcx,rax
    0x235235d: call   1eb2a90 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&, unsigned int) const@plt>
    0x2352362: mov    DWORD PTR [rbx+0x8],eax
    0x2352365: lea    rdi,[rsp+0x10]
    0x235236a: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235236f: mov    al,0x1
    0x2352371: add    rsp,0x30
    0x2352375: pop    rbx
    0x2352376: ret
    0x2352377: mov    rbx,rax
    0x235237a: lea    rdi,[rsp+0x10]
    0x235237f: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x2352384: mov    rdi,rbx
    0x2352387: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2352320";
}
// XP2 pending 0x2352390
bool GameEffects::Effects::AdjustPlayerValidUnitBuild::Apply(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x2352390: push   rbx
    0x2352391: mov    rbx,rdi
    0x2352394: mov    rdi,rsi
    0x2352397: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x235239c: mov    esi,DWORD PTR [rbx+0x8]
    0x235239f: mov    rdi,rax
    0x23523a2: call   1e23510 <GameCore::Player::Units::ChangeFreePass(GameCore::UnitTypes)@plt>
    0x23523a7: mov    al,0x1
    0x23523a9: pop    rbx
    0x23523aa: ret
    */
    throw "TODO: reconstruct 0x2352390";
}
// XP2 pending 0x23523b0
bool GameEffects::Effects::AdjustPlayerValidUnitBuild::Remove(GameEffects::PlayerReference object) {
    /* XP2 assembly
    0x23523b0: push   rbx
    0x23523b1: mov    rbx,rdi
    0x23523b4: mov    rdi,rsi
    0x23523b7: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x23523bc: mov    esi,DWORD PTR [rbx+0x8]
    0x23523bf: mov    rdi,rax
    0x23523c2: call   1f4efe0 <GameCore::Player::Units::RemoveFreePass(GameCore::UnitTypes)@plt>
    0x23523c7: mov    al,0x1
    0x23523c9: pop    rbx
    0x23523ca: ret
    */
    throw "TODO: reconstruct 0x23523b0";
}
#endif // XP2 scaffold
