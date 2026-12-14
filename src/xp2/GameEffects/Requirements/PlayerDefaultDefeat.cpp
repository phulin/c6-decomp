#include "xp2/GameEffects/Requirements/PlayerDefaultDefeat.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x237d2d0
const char * PlayerDefaultDefeat::GetTypeName() {
    /* XP2 assembly
    0x237d2d0: lea    rax,[rip+0xb1eefa]        # 2e9c1d1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6aa1>
    0x237d2d7: ret
    */
    xp2::unimplemented(0x237d2d0);
}

// XP2 pending 0x237d2e0
void PlayerDefaultDefeat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237d2e0: push   r15
    0x237d2e2: push   r14
    0x237d2e4: push   rbx
    0x237d2e5: mov    rbx,rdi
    0x237d2e8: lea    rsi,[rip+0xb1ef04]        # 2e9c1f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ac3>
    0x237d2ef: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x237d2f4: mov    rdi,rbx
    0x237d2f7: call   1efed40 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlayerInterface>()@plt>
    0x237d2fc: lea    rsi,[rip+0xb1ef04]        # 2e9c207 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6ad7>
    0x237d303: mov    rdi,rbx
    0x237d306: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x237d30b: lea    rsi,[rip+0xb1ef41]        # 2e9c253 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6b23>
    0x237d312: mov    rdi,rbx
    0x237d315: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x237d31a: lea    rsi,[rip+0xb1ef3f]        # 2e9c260 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6b30>
    0x237d321: mov    rdi,rax
    0x237d324: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x237d329: lea    r14,[rip+0xb1acb3]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x237d330: mov    rdi,rax
    0x237d333: mov    rsi,r14
    0x237d336: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x237d33b: lea    r15,[rip+0xb1bdae]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x237d342: mov    rdi,rax
    0x237d345: mov    rsi,r15
    0x237d348: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x237d34d: lea    rsi,[rip+0xb1ef4e]        # 2e9c2a2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6b72>
    0x237d354: mov    rdi,rbx
    0x237d357: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x237d35c: lea    rsi,[rip+0xb1ef4b]        # 2e9c2ae <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6b7e>
    0x237d363: mov    rdi,rax
    0x237d366: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x237d36b: mov    rdi,rax
    0x237d36e: mov    rsi,r14
    0x237d371: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x237d376: mov    rdi,rax
    0x237d379: mov    rsi,r15
    0x237d37c: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x237d381: lea    rsi,[rip+0xb8c6f2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x237d388: mov    rdi,rbx
    0x237d38b: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x237d390: lea    rsi,[rip+0xb1ef58]        # 2e9c2ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x6bbf>
    0x237d397: mov    rdi,rax
    0x237d39a: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x237d39f: lea    rsi,[rip+0xb1b337]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x237d3a6: mov    rdi,rax
    0x237d3a9: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x237d3ae: lea    rsi,[rip+0xb1df64]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x237d3b5: mov    rdi,rax
    0x237d3b8: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x237d3bd: lea    rsi,[rip+0xa7cf61]        # 2dfa325 <_fini+0x351>
    0x237d3c4: mov    rdi,rax
    0x237d3c7: pop    rbx
    0x237d3c8: pop    r14
    0x237d3ca: pop    r15
    0x237d3cc: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x237d2e0);
}

// XP2 pending 0x237d7f0
PlayerDefaultDefeat::~PlayerDefaultDefeat() {
    /* XP2 assembly
    0x237d7f0: push   rbx
    0x237d7f1: mov    rbx,rdi
    0x237d7f4: call   1eee4f0 <GameEffects::Requirements::PlayerDefaultDefeat::~PlayerDefaultDefeat()@plt>
    0x237d7f9: mov    rdi,rbx
    0x237d7fc: pop    rbx
    0x237d7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x237d7f0);
}

} // namespace xp2::GameEffects::Requirements
