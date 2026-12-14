#include "xp2/GameEffects/Effects/GrantUnitWithExperience.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x236e8b0
const char * GrantUnitWithExperience::GetTypeName() {
    /* XP2 assembly
    0x236e8b0: lea    rax,[rip+0xb2cb27]        # 2e9b3de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cae>
    0x236e8b7: ret
    */
    xp2::unimplemented(0x236e8b0);
}

// XP2 pending 0x236e8c0
void GrantUnitWithExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236e8c0: push   rbx
    0x236e8c1: mov    rbx,rdi
    0x236e8c4: lea    rsi,[rip+0xc14291]        # 2f82b5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x25c>
    0x236e8cb: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e8d0: lea    rsi,[rip+0xc11c15]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236e8d7: mov    rdi,rax
    0x236e8da: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e8df: mov    rdi,rax
    0x236e8e2: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236e8e7: lea    rsi,[rip+0xb9b18c]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x236e8ee: mov    rdi,rbx
    0x236e8f1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e8f6: lea    rsi,[rip+0xb29de0]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236e8fd: mov    rdi,rax
    0x236e900: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e905: lea    rsi,[rip+0xb2ca0d]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x236e90c: mov    rdi,rax
    0x236e90f: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236e914: mov    rdi,rax
    0x236e917: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236e91c: lea    rsi,[rip+0xb2c67c]        # 2e9af9f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x586f>
    0x236e923: mov    rdi,rbx
    0x236e926: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e92b: lea    rsi,[rip+0xb2c9f1]        # 2e9b323 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bf3>
    0x236e932: mov    rdi,rax
    0x236e935: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x236e93a: lea    rsi,[rip+0xb296a2]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x236e941: mov    rdi,rax
    0x236e944: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e949: lea    rsi,[rip+0xac0f13]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x236e950: mov    rdi,rax
    0x236e953: pop    rbx
    0x236e954: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    xp2::unimplemented(0x236e8c0);
}

// XP2 pending 0x2434a10
GrantUnitWithExperience::~GrantUnitWithExperience() {
    /* XP2 assembly
    0x2434a10: push   rbx
    0x2434a11: mov    rbx,rdi
    0x2434a14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a19: mov    rdi,rbx
    0x2434a1c: pop    rbx
    0x2434a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2434a10);
}

// XP2 pending 0x24f1ff0
GrantUnitWithExperience::GrantUnitWithExperience() {
    /* XP2 assembly
    0x24f1ff0: push   rbx
    0x24f1ff1: mov    rbx,rdi
    0x24f1ff4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f1ff9: mov    rax,QWORD PTR [rip+0x162d580]        # 3b1f580 <vtable for GameEffects::Effects::GrantUnitWithExperience+0xd5cf8>
    0x24f2000: add    rax,0x10
    0x24f2004: mov    QWORD PTR [rbx],rax
    0x24f2007: pop    rbx
    0x24f2008: ret
    */
    xp2::unimplemented(0x24f1ff0);
}

} // namespace xp2::GameEffects::Effects
