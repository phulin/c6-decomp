#include "xp2/GameEffects/Effects/DistrictAdjacency.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ad3a0
const char * DistrictAdjacency::GetTypeName() {
    /* XP2 assembly
    0x23ad3a0: lea    rax,[rip+0xaf20a8]        # 2e9f44f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9d1f>
    0x23ad3a7: ret
    */
    xp2::unimplemented(0x23ad3a0);
}

// XP2 pending 0x23ad3b0
void DistrictAdjacency::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ad3b0: push   r14
    0x23ad3b2: push   rbx
    0x23ad3b3: push   rax
    0x23ad3b4: mov    rbx,rdi
    0x23ad3b7: lea    rsi,[rip+0xaeb7f8]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x23ad3be: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad3c3: lea    rsi,[rip+0xbd3122]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x23ad3ca: mov    rdi,rax
    0x23ad3cd: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad3d2: mov    rdi,rax
    0x23ad3d5: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23ad3da: lea    rsi,[rip+0xb616e3]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x23ad3e1: mov    rdi,rbx
    0x23ad3e4: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad3e9: lea    rsi,[rip+0xbd266d]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23ad3f0: mov    rdi,rax
    0x23ad3f3: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad3f8: mov    rdi,rax
    0x23ad3fb: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23ad400: lea    rsi,[rip+0xae9d0d]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x23ad407: mov    rdi,rbx
    0x23ad40a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad40f: lea    r14,[rip+0xaeb2c7]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23ad416: mov    rdi,rax
    0x23ad419: mov    rsi,r14
    0x23ad41c: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad421: lea    rsi,[rip+0xaeb2be]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x23ad428: mov    rdi,rax
    0x23ad42b: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23ad430: mov    rdi,rax
    0x23ad433: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23ad438: lea    rsi,[rip+0xb83749]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23ad43f: mov    rdi,rbx
    0x23ad442: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23ad447: mov    rdi,rax
    0x23ad44a: mov    rsi,r14
    0x23ad44d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23ad452: lea    rsi,[rip+0xaee391]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23ad459: mov    rdi,rax
    0x23ad45c: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23ad461: mov    rdi,rax
    0x23ad464: add    rsp,0x8
    0x23ad468: pop    rbx
    0x23ad469: pop    r14
    0x23ad46b: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23ad3b0);
}

// XP2 pending 0x2436be0
// XP2 pending 0x2436c10
DistrictAdjacency::~DistrictAdjacency() {
    /* XP2 assembly
    0x2436be0: push   rbx
    0x2436be1: mov    rbx,rdi
    0x2436be4: mov    rax,QWORD PTR [rip+0x16e9d75]        # 3b20960 <vtable for GameEffects::Effects::DistrictAdjacency+0xcbae8>
    0x2436beb: add    rax,0x10
    0x2436bef: mov    QWORD PTR [rbx],rax
    0x2436bf2: lea    rdi,[rbx+0x18]
    0x2436bf6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2436bfb: mov    rdi,rbx
    0x2436bfe: pop    rbx
    0x2436bff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2436c10: push   rbx
    0x2436c11: mov    rbx,rdi
    0x2436c14: call   1efd400 <GameEffects::Effects::DistrictAdjacency::~DistrictAdjacency()@plt>
    0x2436c19: mov    rdi,rbx
    0x2436c1c: pop    rbx
    0x2436c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436be0);
}

// XP2 pending 0x259e900
DistrictAdjacency::DistrictAdjacency() {
    /* XP2 assembly
    0x259e900: push   r14
    0x259e902: push   rbx
    0x259e903: push   rax
    0x259e904: mov    rbx,rdi
    0x259e907: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x259e90c: mov    rax,QWORD PTR [rip+0x158204d]        # 3b20960 <vtable for GameEffects::Effects::DistrictAdjacency+0xcbae8>
    0x259e913: add    rax,0x10
    0x259e917: mov    QWORD PTR [rbx],rax
    0x259e91a: lea    rdi,[rbx+0x18]
    0x259e91e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x259e923: add    rsp,0x8
    0x259e927: pop    rbx
    0x259e928: pop    r14
    0x259e92a: ret
    0x259e92b: mov    r14,rax
    0x259e92e: mov    rdi,rbx
    0x259e931: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x259e936: mov    rdi,r14
    0x259e939: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x259e900);
}

} // namespace xp2::GameEffects::Effects
