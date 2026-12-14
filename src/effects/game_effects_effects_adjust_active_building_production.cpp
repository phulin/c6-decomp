
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustActiveBuildingProduction
// XP2 pending 0x2430f70
GameEffects::Effects::AdjustActiveBuildingProduction::~AdjustActiveBuildingProduction() {
    /* XP2 assembly
    0x2430f70: push   rbx
    0x2430f71: mov    rbx,rdi
    0x2430f74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430f79: mov    rdi,rbx
    0x2430f7c: pop    rbx
    0x2430f7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430f70";
}
// XP2 pending 0x246c050
GameEffects::Effects::AdjustActiveBuildingProduction::AdjustActiveBuildingProduction() {
    /* XP2 assembly
    0x246c050: push   rbx
    0x246c051: mov    rbx,rdi
    0x246c054: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246c059: mov    rax,QWORD PTR [rip+0x169e048]        # 3b0a0a8 <vtable for GameEffects::Effects::AdjustActiveBuildingProduction+0xd0150>
    0x246c060: add    rax,0x10
    0x246c064: mov    QWORD PTR [rbx],rax
    0x246c067: pop    rbx
    0x246c068: ret
    */
    throw "TODO: reconstruct 0x246c050";
}
// XP2 pending 0x23446f0
const char * GameEffects::Effects::AdjustActiveBuildingProduction::GetTypeName() {
    /* XP2 assembly
    0x23446f0: lea    rax,[rip+0xb52a7a]        # 2e97171 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1a41>
    0x23446f7: ret
    */
    throw "TODO: reconstruct 0x23446f0";
}
// XP2 pending 0x2344700
void GameEffects::Effects::AdjustActiveBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344700: ret
    */
    throw "TODO: reconstruct 0x2344700";
}
// XP2 pending 0x2344710
bool GameEffects::Effects::AdjustActiveBuildingProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x2344710: push   rbx
    0x2344711: sub    rsp,0x50
    0x2344715: mov    rbx,rdi
    0x2344718: lea    rdi,[rsp+0x30]
    0x234471d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x2344722: lea    rsi,[rip+0xb5448d]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x2344729: lea    rdi,[rsp+0x20]
    0x234472e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2344733: mov    rdi,rsp
    0x2344736: xor    esi,esi
    0x2344738: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x234473d: mov    rdx,QWORD PTR [rsp+0x20]
    0x2344742: mov    rcx,QWORD PTR [rsp+0x28]
    0x2344747: lea    rdi,[rsp+0x8]
    0x234474c: lea    rsi,[rsp+0x30]
    0x2344751: mov    r8,rsp
    0x2344754: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x2344759: lea    rdi,[rsp+0x8]
    0x234475e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2344763: mov    DWORD PTR [rbx+0xc],eax
    0x2344766: lea    rsi,[rip+0xbca0bb]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x234476d: lea    rdi,[rsp+0x10]
    0x2344772: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x2344777: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x234477c: mov    rsi,QWORD PTR [rsp+0x10]
    0x2344781: mov    rdx,QWORD PTR [rsp+0x18]
    0x2344786: lea    rdi,[rsp+0x30]
    0x234478b: mov    r8d,0xffffffff
    0x2344791: mov    rcx,rax
    0x2344794: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x2344799: mov    DWORD PTR [rbx+0x8],eax
    0x234479c: lea    rdi,[rsp+0x30]
    0x23447a1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23447a6: mov    al,0x1
    0x23447a8: add    rsp,0x50
    0x23447ac: pop    rbx
    0x23447ad: ret
    0x23447ae: jmp    23447b2
    0x23447b0: jmp    23447b2
    0x23447b2: mov    rbx,rax
    0x23447b5: lea    rdi,[rsp+0x30]
    0x23447ba: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x23447bf: mov    rdi,rbx
    0x23447c2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2344710";
}
// XP2 pending 0x23447d0
bool GameEffects::Effects::AdjustActiveBuildingProduction::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x23447d0: push   r14
    0x23447d2: push   rbx
    0x23447d3: push   rax
    0x23447d4: mov    r14,rdi
    0x23447d7: mov    rdi,rsi
    0x23447da: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x23447df: mov    rbx,rax
    0x23447e2: mov    rdi,rbx
    0x23447e5: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x23447ea: mov    esi,DWORD PTR [r14+0x8]
    0x23447ee: cmp    eax,esi
    0x23447f0: jne    23447fe
    0x23447f2: mov    edx,DWORD PTR [r14+0xc]
    0x23447f6: mov    rdi,rbx
    0x23447f9: call   1ef6dd0 <GameCore::City::BuildQueue::ChangeProductionModifier(GameCore::BuildingTypes, int)@plt>
    0x23447fe: mov    al,0x1
    0x2344800: add    rsp,0x8
    0x2344804: pop    rbx
    0x2344805: pop    r14
    0x2344807: ret
    */
    throw "TODO: reconstruct 0x23447d0";
}
// XP2 pending 0x2344810
bool GameEffects::Effects::AdjustActiveBuildingProduction::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x2344810: push   rbx
    0x2344811: mov    rbx,rdi
    0x2344814: mov    rdi,rsi
    0x2344817: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x234481c: mov    esi,DWORD PTR [rbx+0x8]
    0x234481f: xor    edx,edx
    0x2344821: sub    edx,DWORD PTR [rbx+0xc]
    0x2344824: mov    rdi,rax
    0x2344827: call   1ef6dd0 <GameCore::City::BuildQueue::ChangeProductionModifier(GameCore::BuildingTypes, int)@plt>
    0x234482c: mov    al,0x1
    0x234482e: pop    rbx
    0x234482f: ret
    */
    throw "TODO: reconstruct 0x2344810";
}
#endif // XP2 scaffold
