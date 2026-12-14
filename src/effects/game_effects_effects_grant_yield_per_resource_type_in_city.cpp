
#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerResourceTypeInCity
// XP2 pending 0x2434ad0
GameEffects::Effects::GrantYieldPerResourceTypeInCity::~GrantYieldPerResourceTypeInCity() {
    /* XP2 assembly
    0x2434ad0: push   rbx
    0x2434ad1: mov    rbx,rdi
    0x2434ad4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434ad9: mov    rdi,rbx
    0x2434adc: pop    rbx
    0x2434add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434ad0";
}
// XP2 pending 0x24f4080
GameEffects::Effects::GrantYieldPerResourceTypeInCity::GrantYieldPerResourceTypeInCity() {
    /* XP2 assembly
    0x24f4080: push   rbx
    0x24f4081: mov    rbx,rdi
    0x24f4084: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f4089: mov    rax,QWORD PTR [rip+0x1626eb8]        # 3b1af48 <vtable for GameEffects::Effects::GrantYieldPerResourceTypeInCity+0xd1300>
    0x24f4090: add    rax,0x10
    0x24f4094: mov    QWORD PTR [rbx],rax
    0x24f4097: pop    rbx
    0x24f4098: ret
    */
    throw "TODO: reconstruct 0x24f4080";
}
// XP2 pending 0x236f4c0
const char * GameEffects::Effects::GrantYieldPerResourceTypeInCity::GetTypeName() {
    /* XP2 assembly
    0x236f4c0: lea    rax,[rip+0xb2bfb7]        # 2e9b47e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d4e>
    0x236f4c7: ret
    */
    throw "TODO: reconstruct 0x236f4c0";
}
// XP2 pending 0x236f4d0
void GameEffects::Effects::GrantYieldPerResourceTypeInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f4d0: ret
    */
    throw "TODO: reconstruct 0x236f4d0";
}
// XP2 pending 0x236f4e0
bool GameEffects::Effects::GrantYieldPerResourceTypeInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x236f4e0: push   rbx
    0x236f4e1: sub    rsp,0x70
    0x236f4e5: mov    rbx,rdi
    0x236f4e8: lea    rdi,[rsp+0x10]
    0x236f4ed: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x236f4f2: lea    rsi,[rip+0xc117fa]        # 2f80cf3 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x533>
    0x236f4f9: lea    rdi,[rsp+0x60]
    0x236f4fe: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236f503: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x236f508: mov    rsi,QWORD PTR [rsp+0x60]
    0x236f50d: mov    rdx,QWORD PTR [rsp+0x68]
    0x236f512: lea    rdi,[rsp+0x10]
    0x236f517: mov    r8d,0xffffffff
    0x236f51d: mov    rcx,rax
    0x236f520: call   1f6def0 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource> const&, unsigned int) const@plt>
    0x236f525: mov    DWORD PTR [rbx+0x8],eax
    0x236f528: lea    rsi,[rip+0xb27be5]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x236f52f: lea    rdi,[rsp+0x50]
    0x236f534: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236f539: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x236f53e: mov    rsi,QWORD PTR [rsp+0x50]
    0x236f543: mov    rdx,QWORD PTR [rsp+0x58]
    0x236f548: lea    rdi,[rsp+0x10]
    0x236f54d: mov    r8d,0xffffffff
    0x236f553: mov    rcx,rax
    0x236f556: call   1f04d70 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&, unsigned int) const@plt>
    0x236f55b: mov    DWORD PTR [rbx+0xc],eax
    0x236f55e: lea    rsi,[rip+0xb29651]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236f565: lea    rdi,[rsp+0x40]
    0x236f56a: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236f56f: mov    rdi,rsp
    0x236f572: xor    esi,esi
    0x236f574: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236f579: mov    rdx,QWORD PTR [rsp+0x40]
    0x236f57e: mov    rcx,QWORD PTR [rsp+0x48]
    0x236f583: lea    rdi,[rsp+0x8]
    0x236f588: lea    rsi,[rsp+0x10]
    0x236f58d: mov    r8,rsp
    0x236f590: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x236f595: lea    rdi,[rsp+0x8]
    0x236f59a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x236f59f: mov    DWORD PTR [rbx+0x10],eax
    0x236f5a2: lea    rsi,[rip+0xb2befd]        # 2e9b4a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5d76>
    0x236f5a9: lea    rdi,[rsp+0x30]
    0x236f5ae: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x236f5b3: mov    rsi,QWORD PTR [rsp+0x30]
    0x236f5b8: mov    rdx,QWORD PTR [rsp+0x38]
    0x236f5bd: lea    rdi,[rsp+0x10]
    0x236f5c2: xor    ecx,ecx
    0x236f5c4: call   1f73f40 <GameEffects::ArgumentProcessor::GetBooleanValue(eastl::basic_string_view<char>, bool) const@plt>
    0x236f5c9: mov    BYTE PTR [rbx+0x14],al
    0x236f5cc: lea    rdi,[rsp+0x10]
    0x236f5d1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236f5d6: mov    al,0x1
    0x236f5d8: add    rsp,0x70
    0x236f5dc: pop    rbx
    0x236f5dd: ret
    0x236f5de: jmp    236f5e2
    0x236f5e0: jmp    236f5e2
    0x236f5e2: mov    rbx,rax
    0x236f5e5: lea    rdi,[rsp+0x10]
    0x236f5ea: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x236f5ef: mov    rdi,rbx
    0x236f5f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x236f4e0";
}
// XP2 pending 0x236f600
bool GameEffects::Effects::GrantYieldPerResourceTypeInCity::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x236f600: push   rbp
    0x236f601: push   r15
    0x236f603: push   r14
    0x236f605: push   rbx
    0x236f606: push   rax
    0x236f607: mov    r14,rsi
    0x236f60a: mov    rbx,rdi
    0x236f60d: mov    ebp,DWORD PTR [rbx+0x10]
    0x236f610: mov    rdi,r14
    0x236f613: call   1f3fc80 <GameCore::City::Instance::GetResources() const@plt>
    0x236f618: mov    esi,DWORD PTR [rbx+0x8]
    0x236f61b: movzx  edx,BYTE PTR [rbx+0x14]
    0x236f61f: mov    rdi,rax
    0x236f622: call   1e9f090 <GameCore::City::Resources::CountLocalResourceTypes(GameCore::ResourceTypes, bool) const@plt>
    0x236f627: imul   ebp,eax
    0x236f62a: mov    rdi,r14
    0x236f62d: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x236f632: mov    edi,eax
    0x236f634: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x236f639: mov    r14,rax
    0x236f63c: mov    ebx,DWORD PTR [rbx+0xc]
    0x236f63f: mov    r15,rsp
    0x236f642: mov    rdi,r15
    0x236f645: mov    esi,ebp
    0x236f647: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x236f64c: mov    rdi,r14
    0x236f64f: mov    esi,ebx
    0x236f651: mov    rdx,r15
    0x236f654: call   1e4a930 <GameCore::Player::Instance::GrantYield(GameCore::YieldTypes, FixedPointT<8u>)@plt>
    0x236f659: mov    al,0x1
    0x236f65b: add    rsp,0x8
    0x236f65f: pop    rbx
    0x236f660: pop    r14
    0x236f662: pop    r15
    0x236f664: pop    rbp
    0x236f665: ret
    */
    throw "TODO: reconstruct 0x236f600";
}
// XP2 pending 0x236f670
bool GameEffects::Effects::GrantYieldPerResourceTypeInCity::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x236f670: xor    eax,eax
    0x236f672: ret
    */
    throw "TODO: reconstruct 0x236f670";
}
// XP2 pending 0x236f680
bool GameEffects::Effects::GrantYieldPerResourceTypeInCity::SupportsRemove() const {
    /* XP2 assembly
    0x236f680: xor    eax,eax
    0x236f682: ret
    */
    throw "TODO: reconstruct 0x236f680";
}
#endif // XP2 scaffold
