#include "xp2/GameEffects/Effects/AdjustCityIdentityPressureFromAges.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3370
const char * AdjustCityIdentityPressureFromAges::GetTypeName() {
    /* XP2 assembly
    0x23a3370: lea    rax,[rip+0xafaba2]        # 2e9df19 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x87e9>
    0x23a3377: ret
    */
    xp2::unimplemented(0x23a3370);
}

// XP2 pending 0x23a3380
void AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3380: ret
    */
    xp2::unimplemented(0x23a3380);
}

// XP2 pending 0x2435b50
AdjustCityIdentityPressureFromAges::~AdjustCityIdentityPressureFromAges() {
    /* XP2 assembly
    0x2435b50: push   rbx
    0x2435b51: mov    rbx,rdi
    0x2435b54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435b59: mov    rdi,rbx
    0x2435b5c: pop    rbx
    0x2435b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435b50);
}

// XP2 pending 0x257b810
AdjustCityIdentityPressureFromAges::AdjustCityIdentityPressureFromAges() {
    /* XP2 assembly
    0x257b810: push   rbx
    0x257b811: mov    rbx,rdi
    0x257b814: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257b819: mov    rax,QWORD PTR [rip+0x159d740]        # 3b18f60 <vtable for GameEffects::Effects::AdjustCityIdentityPressureFromAges+0xc82a8>
    0x257b820: add    rax,0x10
    0x257b824: mov    QWORD PTR [rbx],rax
    0x257b827: pop    rbx
    0x257b828: ret
    */
    xp2::unimplemented(0x257b810);
}

} // namespace xp2::GameEffects::Effects
