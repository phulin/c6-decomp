#include "xp2/GameEffects/Effects/AdjustCityYieldModifierPerGovernorTitle.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3ec0
const char * AdjustCityYieldModifierPerGovernorTitle::GetTypeName() {
    /* XP2 assembly
    0x23a3ec0: lea    rax,[rip+0xafa174]        # 2e9e03b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x890b>
    0x23a3ec7: ret
    */
    xp2::unimplemented(0x23a3ec0);
}

// XP2 pending 0x23a3ed0
void AdjustCityYieldModifierPerGovernorTitle::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3ed0: ret
    */
    xp2::unimplemented(0x23a3ed0);
}

// XP2 pending 0x2435cb0
AdjustCityYieldModifierPerGovernorTitle::~AdjustCityYieldModifierPerGovernorTitle() {
    /* XP2 assembly
    0x2435cb0: push   rbx
    0x2435cb1: mov    rbx,rdi
    0x2435cb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435cb9: mov    rdi,rbx
    0x2435cbc: pop    rbx
    0x2435cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435cb0);
}

// XP2 pending 0x257f360
AdjustCityYieldModifierPerGovernorTitle::AdjustCityYieldModifierPerGovernorTitle() {
    /* XP2 assembly
    0x257f360: push   rbx
    0x257f361: mov    rbx,rdi
    0x257f364: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257f369: mov    rax,QWORD PTR [rip+0x15a13b0]        # 3b20720 <vtable for GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle+0xcf398>
    0x257f370: add    rax,0x10
    0x257f374: mov    QWORD PTR [rbx],rax
    0x257f377: add    rbx,0xc
    0x257f37b: mov    rdi,rbx
    0x257f37e: pop    rbx
    0x257f37f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x257f360);
}

} // namespace xp2::GameEffects::Effects
