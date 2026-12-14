#include "xp2/GameEffects/Effects/AdjustCityReligiousCombatBonus.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a37e0
const char * AdjustCityReligiousCombatBonus::GetTypeName() {
    /* XP2 assembly
    0x23a37e0: lea    rax,[rip+0xafa7b7]        # 2e9df9e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x886e>
    0x23a37e7: ret
    */
    xp2::unimplemented(0x23a37e0);
}

// XP2 pending 0x23a37f0
void AdjustCityReligiousCombatBonus::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a37f0: ret
    */
    xp2::unimplemented(0x23a37f0);
}

// XP2 pending 0x2435bf0
AdjustCityReligiousCombatBonus::~AdjustCityReligiousCombatBonus() {
    /* XP2 assembly
    0x2435bf0: push   rbx
    0x2435bf1: mov    rbx,rdi
    0x2435bf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435bf9: mov    rdi,rbx
    0x2435bfc: pop    rbx
    0x2435bfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435bf0);
}

// XP2 pending 0x257d2f0
AdjustCityReligiousCombatBonus::AdjustCityReligiousCombatBonus() {
    /* XP2 assembly
    0x257d2f0: push   rbx
    0x257d2f1: mov    rbx,rdi
    0x257d2f4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257d2f9: mov    rax,QWORD PTR [rip+0x1589a90]        # 3b06d90 <vtable for GameEffects::Effects::AdjustCityReligiousCombatBonus+0xb5db8>
    0x257d300: add    rax,0x10
    0x257d304: mov    QWORD PTR [rbx],rax
    0x257d307: pop    rbx
    0x257d308: ret
    */
    xp2::unimplemented(0x257d2f0);
}

} // namespace xp2::GameEffects::Effects
