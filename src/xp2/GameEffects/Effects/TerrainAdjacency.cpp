#include "xp2/GameEffects/Effects/TerrainAdjacency.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23af240
const char * TerrainAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23af240: lea    rax,[rip+0xa6491c]        # 2e13b63 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x20b3>
    0x23af247: ret
    */
    xp2::unimplemented(0x23af240);
}

// XP2 pending 0x23af250
void TerrainAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af250: push   r14
    0x23af252: push   rbx
    0x23af253: push   rax
    0x23af254: mov    rbx,rdi
    0x23af257: lea    rsi,[rip+0xae9958]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23af25e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af263: lea    rsi,[rip+0xbd1282]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23af26a: mov    rdi,rax
    0x23af26d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af272: mov    rdi,rax
    0x23af275: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af27a: lea    rsi,[rip+0xb5f843]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x23af281: mov    rdi,rbx
    0x23af284: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af289: lea    rsi,[rip+0xbd07cd]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23af290: mov    rdi,rax
    0x23af293: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af298: mov    rdi,rax
    0x23af29b: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af2a0: lea    rsi,[rip+0xb818e1]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23af2a7: mov    rdi,rbx
    0x23af2aa: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af2af: lea    r14,[rip+0xae9427]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23af2b6: mov    rdi,rax
    0x23af2b9: mov    rsi,r14
    0x23af2bc: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af2c1: lea    rsi,[rip+0xaec522]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23af2c8: mov    rdi,rax
    0x23af2cb: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af2d0: mov    rdi,rax
    0x23af2d3: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af2d8: lea    rsi,[rip+0xb73edc]        # 2f231bb <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0x3ab>
    0x23af2df: mov    rdi,rbx
    0x23af2e2: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af2e7: mov    rdi,rax
    0x23af2ea: mov    rsi,r14
    0x23af2ed: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af2f2: lea    rsi,[rip+0xaefc6b]        # 2e9ef64 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9834>
    0x23af2f9: mov    rdi,rax
    0x23af2fc: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af301: mov    rdi,rax
    0x23af304: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23af309: lea    rsi,[rip+0xae7e04]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23af310: mov    rdi,rbx
    0x23af313: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23af318: mov    rdi,rax
    0x23af31b: mov    rsi,r14
    0x23af31e: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23af323: lea    rsi,[rip+0xae93bc]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23af32a: mov    rdi,rax
    0x23af32d: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af332: mov    rdi,rax
    0x23af335: add    rsp,0x8
    0x23af339: pop    rbx
    0x23af33a: pop    r14
    0x23af33c: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23af250);
}

// XP2 pending 0x2436ea0
// XP2 pending 0x2436ed0
TerrainAdjacency::~TerrainAdjacency() {
    /* XP2 assembly
    0x2436ea0: push   rbx
    0x2436ea1: mov    rbx,rdi
    0x2436ea4: mov    rax,QWORD PTR [rip+0x16e5325]        # 3b1c1d0 <vtable for GameEffects::Effects::TerrainAdjacency+0xc6a18>
    0x2436eab: add    rax,0x10
    0x2436eaf: mov    QWORD PTR [rbx],rax
    0x2436eb2: lea    rdi,[rbx+0x20]
    0x2436eb6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436ebb: mov    rdi,rbx
    0x2436ebe: pop    rbx
    0x2436ebf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436ed0: push   rbx
    0x2436ed1: mov    rbx,rdi
    0x2436ed4: call   1e33370 <GameEffects::Effects::TerrainAdjacency::~TerrainAdjacency()@plt>
    0x2436ed9: mov    rdi,rbx
    0x2436edc: pop    rbx
    0x2436edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436ea0);
}

// XP2 pending 0x25a35a0
TerrainAdjacency::TerrainAdjacency() {
    /* XP2 assembly
    0x25a35a0: push   r14
    0x25a35a2: push   rbx
    0x25a35a3: push   rax
    0x25a35a4: mov    rbx,rdi
    0x25a35a7: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a35ac: mov    rax,QWORD PTR [rip+0x1578c1d]        # 3b1c1d0 <vtable for GameEffects::Effects::TerrainAdjacency+0xc6a18>
    0x25a35b3: add    rax,0x10
    0x25a35b7: mov    QWORD PTR [rbx],rax
    0x25a35ba: lea    rdi,[rbx+0x20]
    0x25a35be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x25a35c3: add    rsp,0x8
    0x25a35c7: pop    rbx
    0x25a35c8: pop    r14
    0x25a35ca: ret
    0x25a35cb: mov    r14,rax
    0x25a35ce: mov    rdi,rbx
    0x25a35d1: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25a35d6: mov    rdi,r14
    0x25a35d9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25a35a0);
}

} // namespace xp2::GameEffects::Effects
