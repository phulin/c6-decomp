#include "xp2/GameEffects/Effects/CityAdjustBuildingFeatureYieldChange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235e940
const char * CityAdjustBuildingFeatureYieldChange::GetTypeName() {
    /* XP2 assembly
    0x235e940: lea    rax,[rip+0xb3ae8f]        # 2e997d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40a6>
    0x235e947: ret
    */
    xp2::unimplemented(0x235e940);
}

// XP2 pending 0x235e950
void CityAdjustBuildingFeatureYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235e950: push   r14
    0x235e952: push   rbx
    0x235e953: push   rax
    0x235e954: mov    rbx,rdi
    0x235e957: lea    rsi,[rip+0xb3a258]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x235e95e: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e963: lea    rsi,[rip+0xc21b82]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x235e96a: mov    rdi,rax
    0x235e96d: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e972: mov    rdi,rax
    0x235e975: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x235e97a: lea    rsi,[rip+0xc223c0]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x235e981: mov    rdi,rbx
    0x235e984: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e989: lea    r14,[rip+0xb39d4d]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x235e990: mov    rdi,rax
    0x235e993: mov    rsi,r14
    0x235e996: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e99b: lea    rsi,[rip+0xb3ae60]        # 2e99802 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40d2>
    0x235e9a2: mov    rdi,rax
    0x235e9a5: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x235e9aa: mov    rdi,rax
    0x235e9ad: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x235e9b2: lea    rsi,[rip+0xb3875b]        # 2e97114 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19e4>
    0x235e9b9: mov    rdi,rbx
    0x235e9bc: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x235e9c1: mov    rdi,rax
    0x235e9c4: mov    rsi,r14
    0x235e9c7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x235e9cc: lea    rsi,[rip+0xb39d13]        # 2e986e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fb6>
    0x235e9d3: mov    rdi,rax
    0x235e9d6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x235e9db: mov    rdi,rax
    0x235e9de: add    rsp,0x8
    0x235e9e2: pop    rbx
    0x235e9e3: pop    r14
    0x235e9e5: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    xp2::unimplemented(0x235e950);
}

// XP2 pending 0x2433b70
CityAdjustBuildingFeatureYieldChange::~CityAdjustBuildingFeatureYieldChange() {
    /* XP2 assembly
    0x2433b70: push   rbx
    0x2433b71: mov    rbx,rdi
    0x2433b74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433b79: mov    rdi,rbx
    0x2433b7c: pop    rbx
    0x2433b7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433b70);
}

// XP2 pending 0x24d1a50
CityAdjustBuildingFeatureYieldChange::CityAdjustBuildingFeatureYieldChange() {
    /* XP2 assembly
    0x24d1a50: push   rbx
    0x24d1a51: mov    rbx,rdi
    0x24d1a54: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24d1a59: mov    rax,QWORD PTR [rip+0x164a3e8]        # 3b1be48 <vtable for GameEffects::Effects::CityAdjustBuildingFeatureYieldChange+0xd6468>
    0x24d1a60: add    rax,0x10
    0x24d1a64: mov    QWORD PTR [rbx],rax
    0x24d1a67: pop    rbx
    0x24d1a68: ret
    */
    xp2::unimplemented(0x24d1a50);
}

} // namespace xp2::GameEffects::Effects
