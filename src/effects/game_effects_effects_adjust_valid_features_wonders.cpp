
#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustValidFeaturesWonders
// XP2 pending 0x2433860
GameEffects::Effects::AdjustValidFeaturesWonders::~AdjustValidFeaturesWonders() {
    /* XP2 assembly
    0x2433860: push   rbx
    0x2433861: mov    rbx,rdi
    0x2433864: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433869: mov    rdi,rbx
    0x243386c: pop    rbx
    0x243386d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433860";
}
// XP2 pending 0x24cc640
GameEffects::Effects::AdjustValidFeaturesWonders::AdjustValidFeaturesWonders() {
    /* XP2 assembly
    0x24cc640: push   rbx
    0x24cc641: mov    rbx,rdi
    0x24cc644: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24cc649: mov    rax,QWORD PTR [rip+0x1649110]        # 3b15760 <vtable for GameEffects::Effects::AdjustValidFeaturesWonders+0xd0758>
    0x24cc650: add    rax,0x10
    0x24cc654: mov    QWORD PTR [rbx],rax
    0x24cc657: pop    rbx
    0x24cc658: ret
    */
    throw "TODO: reconstruct 0x24cc640";
}
// XP2 pending 0x235c370
const char * GameEffects::Effects::AdjustValidFeaturesWonders::GetTypeName() {
    /* XP2 assembly
    0x235c370: lea    rax,[rip+0xab720e]        # 2e13585 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1ad5>
    0x235c377: ret
    */
    throw "TODO: reconstruct 0x235c370";
}
// XP2 pending 0x235c380
void GameEffects::Effects::AdjustValidFeaturesWonders::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235c380: ret
    */
    throw "TODO: reconstruct 0x235c380";
}
// XP2 pending 0x235c390
bool GameEffects::Effects::AdjustValidFeaturesWonders::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235c390: push   rbx
    0x235c391: sub    rsp,0x30
    0x235c395: mov    rbx,rdi
    0x235c398: lea    rdi,[rsp+0x10]
    0x235c39d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235c3a2: lea    rsi,[rip+0xc24998]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x235c3a9: mov    rdi,rsp
    0x235c3ac: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235c3b1: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x235c3b6: mov    rsi,QWORD PTR [rsp]
    0x235c3ba: mov    rdx,QWORD PTR [rsp+0x8]
    0x235c3bf: lea    rdi,[rsp+0x10]
    0x235c3c4: mov    r8d,0xffffffff
    0x235c3ca: mov    rcx,rax
    0x235c3cd: call   1eabc20 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&, unsigned int) const@plt>
    0x235c3d2: mov    DWORD PTR [rbx+0x8],eax
    0x235c3d5: lea    rdi,[rsp+0x10]
    0x235c3da: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235c3df: mov    al,0x1
    0x235c3e1: add    rsp,0x30
    0x235c3e5: pop    rbx
    0x235c3e6: ret
    0x235c3e7: mov    rbx,rax
    0x235c3ea: lea    rdi,[rsp+0x10]
    0x235c3ef: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235c3f4: mov    rdi,rbx
    0x235c3f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235c390";
}
// XP2 pending 0x235c400
bool GameEffects::Effects::AdjustValidFeaturesWonders::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235c400: push   rbx
    0x235c401: mov    rbx,rdi
    0x235c404: mov    rdi,rsi
    0x235c407: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x235c40c: mov    esi,DWORD PTR [rbx+0x8]
    0x235c40f: mov    edx,0x1
    0x235c414: mov    rdi,rax
    0x235c417: call   1f29780 <GameCore::City::BuildQueue::SetModifierValidFeatureWonders(GameCore::FeatureTypes, bool)@plt>
    0x235c41c: mov    al,0x1
    0x235c41e: pop    rbx
    0x235c41f: ret
    */
    throw "TODO: reconstruct 0x235c400";
}
// XP2 pending 0x235c420
bool GameEffects::Effects::AdjustValidFeaturesWonders::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235c420: push   rbx
    0x235c421: mov    rbx,rdi
    0x235c424: mov    rdi,rsi
    0x235c427: call   1eace90 <GameCore::City::Instance::EditBuildQueue()@plt>
    0x235c42c: mov    esi,DWORD PTR [rbx+0x8]
    0x235c42f: xor    edx,edx
    0x235c431: mov    rdi,rax
    0x235c434: call   1f29780 <GameCore::City::BuildQueue::SetModifierValidFeatureWonders(GameCore::FeatureTypes, bool)@plt>
    0x235c439: mov    al,0x1
    0x235c43b: pop    rbx
    0x235c43c: ret
    */
    throw "TODO: reconstruct 0x235c420";
}
#endif // XP2 scaffold
