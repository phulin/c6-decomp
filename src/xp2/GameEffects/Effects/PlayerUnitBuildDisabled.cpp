#include "xp2/GameEffects/Effects/PlayerUnitBuildDisabled.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23aec80
const char * PlayerUnitBuildDisabled::GetTypeName() {
    /* XP2 assembly
    0x23aec80: lea    rax,[rip+0xaf08dd]        # 2e9f564 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9e34>
    0x23aec87: ret
    */
    xp2::unimplemented(0x23aec80);
}

// XP2 pending 0x23aec90
void PlayerUnitBuildDisabled::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23aec90: push   rax
    0x23aec91: lea    rsi,[rip+0xb5ade2]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x23aec98: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23aec9d: lea    rsi,[rip+0xae9a39]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23aeca4: mov    rdi,rax
    0x23aeca7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23aecac: lea    rsi,[rip+0xaec666]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x23aecb3: mov    rdi,rax
    0x23aecb6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23aecbb: mov    rdi,rax
    0x23aecbe: pop    rax
    0x23aecbf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x23aec90);
}

// XP2 pending 0x2436e10
PlayerUnitBuildDisabled::~PlayerUnitBuildDisabled() {
    /* XP2 assembly
    0x2436e10: push   rbx
    0x2436e11: mov    rbx,rdi
    0x2436e14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436e19: mov    rdi,rbx
    0x2436e1c: pop    rbx
    0x2436e1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436e10);
}

// XP2 pending 0x25a24d0
PlayerUnitBuildDisabled::PlayerUnitBuildDisabled() {
    /* XP2 assembly
    0x25a24d0: push   rbx
    0x25a24d1: mov    rbx,rdi
    0x25a24d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25a24d9: mov    rax,QWORD PTR [rip+0x1575430]        # 3b17910 <vtable for GameEffects::Effects::PlayerUnitBuildDisabled+0xc2338>
    0x25a24e0: add    rax,0x10
    0x25a24e4: mov    QWORD PTR [rbx],rax
    0x25a24e7: pop    rbx
    0x25a24e8: ret
    */
    xp2::unimplemented(0x25a24d0);
}

} // namespace xp2::GameEffects::Effects
