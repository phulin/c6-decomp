
#if 0 // XP2 scaffold
// GameEffects::Effects::CityGrantHero
// XP2 pending 0x2433ba0
GameEffects::Effects::CityGrantHero::~CityGrantHero() {
    /* XP2 assembly
    0x2433ba0: push   rbx
    0x2433ba1: mov    rbx,rdi
    0x2433ba4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433ba9: mov    rdi,rbx
    0x2433bac: pop    rbx
    0x2433bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433ba0";
}
// XP2 pending 0x24d1fb0
GameEffects::Effects::CityGrantHero::CityGrantHero() {
    /* XP2 assembly
    0x24d1fb0: push   rbx
    0x24d1fb1: mov    rbx,rdi
    0x24d1fb4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d1fb9: mov    rax,QWORD PTR [rip+0x1641438]        # 3b133f8 <vtable for GameEffects::Effects::CityGrantHero+0xcd8e8>
    0x24d1fc0: add    rax,0x10
    0x24d1fc4: mov    QWORD PTR [rbx],rax
    0x24d1fc7: pop    rbx
    0x24d1fc8: ret
    */
    throw "TODO: reconstruct 0x24d1fb0";
}
// XP2 pending 0x235ebd0
const char * GameEffects::Effects::CityGrantHero::GetTypeName() {
    /* XP2 assembly
    0x235ebd0: lea    rax,[rip+0xab4b77]        # 2e1374e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1c9e>
    0x235ebd7: ret
    */
    throw "TODO: reconstruct 0x235ebd0";
}
// XP2 pending 0x235ebe0
void GameEffects::Effects::CityGrantHero::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235ebe0: push   r14
    0x235ebe2: push   rbx
    0x235ebe3: push   rax
    0x235ebe4: mov    rbx,rdi
    0x235ebe7: lea    rsi,[rip+0xbb4d15]        # 2f13903 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x353>
    0x235ebee: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235ebf3: lea    rsi,[rip+0xb3ac15]        # 2e9980f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40df>
    0x235ebfa: mov    rdi,rax
    0x235ebfd: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235ec02: lea    r14,[rip+0xb39ad4]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x235ec09: mov    rdi,rax
    0x235ec0c: mov    rsi,r14
    0x235ec0f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235ec14: lea    rsi,[rip+0xb3ac0d]        # 2e99828 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40f8>
    0x235ec1b: mov    rdi,rax
    0x235ec1e: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x235ec23: mov    rdi,rax
    0x235ec26: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x235ec2b: lea    rsi,[rip+0xaac316]        # 2e0af48 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1a8>
    0x235ec32: mov    rdi,rbx
    0x235ec35: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235ec3a: lea    rsi,[rip+0xb3abf6]        # 2e99837 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4107>
    0x235ec41: mov    rdi,rax
    0x235ec44: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x235ec49: mov    rdi,rax
    0x235ec4c: mov    rsi,r14
    0x235ec4f: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235ec54: lea    rsi,[rip+0xb3ac25]        # 2e99880 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4150>
    0x235ec5b: mov    rdi,rax
    0x235ec5e: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x235ec63: mov    rdi,rax
    0x235ec66: add    rsp,0x8
    0x235ec6a: pop    rbx
    0x235ec6b: pop    r14
    0x235ec6d: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x235ebe0";
}
// XP2 pending 0x235ec80
bool GameEffects::Effects::CityGrantHero::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x235ec80: push   rbx
    0x235ec81: sub    rsp,0x40
    0x235ec85: mov    rbx,rdi
    0x235ec88: lea    rdi,[rsp+0x20]
    0x235ec8d: call   1eb32b0 <GameEffects::ArgumentProcessor::ArgumentProcessor(GameEffects::EffectParameters const&)@plt>
    0x235ec92: lea    rsi,[rip+0xbb4c6a]        # 2f13903 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ITradeManager, GameCore::Cache::Trade::Manager>+0x353>
    0x235ec99: lea    rdi,[rsp+0x10]
    0x235ec9e: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235eca3: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x235eca8: mov    rsi,QWORD PTR [rsp+0x10]
    0x235ecad: mov    rdx,QWORD PTR [rsp+0x18]
    0x235ecb2: lea    rdi,[rsp+0x20]
    0x235ecb7: mov    r8d,0xffffffff
    0x235ecbd: mov    rcx,rax
    0x235ecc0: call   1e77e30 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass> const&, unsigned int) const@plt>
    0x235ecc5: mov    DWORD PTR [rbx+0x8],eax
    0x235ecc8: lea    rsi,[rip+0xaac279]        # 2e0af48 <typeinfo name for GameCore::AI::GameCollectionAnalysis+0x1a8>
    0x235eccf: mov    rdi,rsp
    0x235ecd2: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x235ecd7: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x235ecdc: mov    rsi,QWORD PTR [rsp]
    0x235ece0: mov    rdx,QWORD PTR [rsp+0x8]
    0x235ece5: lea    rdi,[rsp+0x20]
    0x235ecea: mov    r8d,0xffffffff
    0x235ecf0: mov    rcx,rax
    0x235ecf3: call   1e3c300 <unsigned int GameEffects::ArgumentProcessor::GetDefinitionIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(eastl::basic_string_view<char>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&, unsigned int) const@plt>
    0x235ecf8: mov    DWORD PTR [rbx+0xc],eax
    0x235ecfb: lea    rdi,[rsp+0x20]
    0x235ed00: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235ed05: mov    al,0x1
    0x235ed07: add    rsp,0x40
    0x235ed0b: pop    rbx
    0x235ed0c: ret
    0x235ed0d: mov    rbx,rax
    0x235ed10: lea    rdi,[rsp+0x20]
    0x235ed15: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x235ed1a: mov    rdi,rbx
    0x235ed1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235ec80";
}
// XP2 pending 0x235ed30
bool GameEffects::Effects::CityGrantHero::Apply(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235ed30: push   rbp
    0x235ed31: push   r15
    0x235ed33: push   r14
    0x235ed35: push   r12
    0x235ed37: push   rbx
    0x235ed38: mov    rbx,rsi
    0x235ed3b: mov    r14,rdi
    0x235ed3e: call   1f297a0 <GameCore::Game::HeroesManager::Edit()@plt>
    0x235ed43: mov    r15,rax
    0x235ed46: mov    rdi,rbx
    0x235ed49: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x235ed4e: mov    ebp,eax
    0x235ed50: mov    r12d,DWORD PTR [r14+0x8]
    0x235ed54: mov    rdi,rbx
    0x235ed57: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x235ed5c: mov    r8d,DWORD PTR [r14+0xc]
    0x235ed60: mov    rdi,r15
    0x235ed63: mov    esi,ebp
    0x235ed65: mov    edx,r12d
    0x235ed68: mov    rcx,rax
    0x235ed6b: call   1e9c1b0 <GameCore::Game::HeroesManager::CreateHero(GameCore::PlayerTypes, GameCore::HeroClassTypes, GameCore::PlotCoord const&, GameCore::BuildingTypes)@plt>
    0x235ed70: xor    eax,eax
    0x235ed72: pop    rbx
    0x235ed73: pop    r12
    0x235ed75: pop    r14
    0x235ed77: pop    r15
    0x235ed79: pop    rbp
    0x235ed7a: ret
    */
    throw "TODO: reconstruct 0x235ed30";
}
// XP2 pending 0x235ed80
bool GameEffects::Effects::CityGrantHero::Remove(GameEffects::CityReference object) {
    /* XP2 assembly
    0x235ed80: xor    eax,eax
    0x235ed82: ret
    */
    throw "TODO: reconstruct 0x235ed80";
}
// XP2 pending 0x235ed90
bool GameEffects::Effects::CityGrantHero::SupportsRemove() const {
    /* XP2 assembly
    0x235ed90: xor    eax,eax
    0x235ed92: ret
    */
    throw "TODO: reconstruct 0x235ed90";
}
#endif // XP2 scaffold
