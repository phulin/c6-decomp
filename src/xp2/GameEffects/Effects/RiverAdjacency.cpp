#include "xp2/GameEffects/Effects/RiverAdjacency.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aef40
const char * RiverAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23aef40: lea    rax,[rip+0xaf06b0]        # 2e9f5f7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9ec7>
    0x23aef47: ret
    */
    xp2::unimplemented(0x23aef40);
}

// XP2 pending 0x23aef50
void RiverAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aef50: push   r14
    0x23aef52: push   rbx
    0x23aef53: push   rax
    0x23aef54: mov    rbx,rdi
    0x23aef57: lea    rsi,[rip+0xae9c58]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23aef5e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aef63: lea    rsi,[rip+0xbd1582]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23aef6a: mov    rdi,rax
    0x23aef6d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aef72: mov    rdi,rax
    0x23aef75: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23aef7a: lea    rsi,[rip+0xb5fb43]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x23aef81: mov    rdi,rbx
    0x23aef84: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aef89: lea    rsi,[rip+0xbd0acd]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23aef90: mov    rdi,rax
    0x23aef93: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aef98: mov    rdi,rax
    0x23aef9b: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23aefa0: lea    rsi,[rip+0xb81be1]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23aefa7: mov    rdi,rbx
    0x23aefaa: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aefaf: lea    r14,[rip+0xae9727]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23aefb6: mov    rdi,rax
    0x23aefb9: mov    rsi,r14
    0x23aefbc: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aefc1: lea    rsi,[rip+0xaec822]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23aefc8: mov    rdi,rax
    0x23aefcb: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23aefd0: mov    rdi,rax
    0x23aefd3: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23aefd8: lea    rsi,[rip+0xae8135]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23aefdf: mov    rdi,rbx
    0x23aefe2: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aefe7: mov    rdi,rax
    0x23aefea: mov    rsi,r14
    0x23aefed: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aeff2: lea    rsi,[rip+0xae96ed]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23aeff9: mov    rdi,rax
    0x23aeffc: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23af001: mov    rdi,rax
    0x23af004: add    rsp,0x8
    0x23af008: pop    rbx
    0x23af009: pop    r14
    0x23af00b: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23aef50);
}

// XP2 pending 0x2436e50
// XP2 pending 0x2436e80
RiverAdjacency::~RiverAdjacency() {
    /* XP2 assembly
    0x2436e50: push   rbx
    0x2436e51: mov    rbx,rdi
    0x2436e54: mov    rax,QWORD PTR [rip+0x16d8a25]        # 3b0f880 <vtable for GameEffects::Effects::RiverAdjacency+0xba168>
    0x2436e5b: add    rax,0x10
    0x2436e5f: mov    QWORD PTR [rbx],rax
    0x2436e62: lea    rdi,[rbx+0x18]
    0x2436e66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436e6b: mov    rdi,rbx
    0x2436e6e: pop    rbx
    0x2436e6f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436e80: push   rbx
    0x2436e81: mov    rbx,rdi
    0x2436e84: call   1f2ad20 <GameEffects::Effects::RiverAdjacency::~RiverAdjacency()@plt>
    0x2436e89: mov    rdi,rbx
    0x2436e8c: pop    rbx
    0x2436e8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436e50);
}

// XP2 pending 0x25a2fd0
RiverAdjacency::RiverAdjacency() {
    /* XP2 assembly
    0x25a2fd0: push   r14
    0x25a2fd2: push   rbx
    0x25a2fd3: push   rax
    0x25a2fd4: mov    rbx,rdi
    0x25a2fd7: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25a2fdc: mov    rax,QWORD PTR [rip+0x156c89d]        # 3b0f880 <vtable for GameEffects::Effects::RiverAdjacency+0xba168>
    0x25a2fe3: add    rax,0x10
    0x25a2fe7: mov    QWORD PTR [rbx],rax
    0x25a2fea: lea    rdi,[rbx+0x18]
    0x25a2fee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x25a2ff3: add    rsp,0x8
    0x25a2ff7: pop    rbx
    0x25a2ff8: pop    r14
    0x25a2ffa: ret
    0x25a2ffb: mov    r14,rax
    0x25a2ffe: mov    rdi,rbx
    0x25a3001: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x25a3006: mov    rdi,r14
    0x25a3009: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25a2fd0);
}

} // namespace xp2::GameEffects::Effects
