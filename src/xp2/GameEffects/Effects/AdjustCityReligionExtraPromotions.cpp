#include "xp2/GameEffects/Effects/AdjustCityReligionExtraPromotions.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347980
const char * AdjustCityReligionExtraPromotions::GetTypeName() {
    /* XP2 assembly
    0x2347980: lea    rax,[rip+0xb4fb14]        # 2e9749b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d6b>
    0x2347987: ret
    */
    xp2::unimplemented(0x2347980);
}

// XP2 pending 0x2347990
void AdjustCityReligionExtraPromotions::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347990: ret
    */
    xp2::unimplemented(0x2347990);
}

// XP2 pending 0x2431460
AdjustCityReligionExtraPromotions::~AdjustCityReligionExtraPromotions() {
    /* XP2 assembly
    0x2431460: push   rbx
    0x2431461: mov    rbx,rdi
    0x2431464: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431469: mov    rdi,rbx
    0x243146c: pop    rbx
    0x243146d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431460);
}

// XP2 pending 0x2477f30
AdjustCityReligionExtraPromotions::AdjustCityReligionExtraPromotions() {
    /* XP2 assembly
    0x2477f30: push   rbx
    0x2477f31: mov    rbx,rdi
    0x2477f34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2477f39: mov    rax,QWORD PTR [rip+0x16a6e80]        # 3b1edc0 <vtable for GameEffects::Effects::AdjustCityReligionExtraPromotions+0xe3868>
    0x2477f40: add    rax,0x10
    0x2477f44: mov    QWORD PTR [rbx],rax
    0x2477f47: pop    rbx
    0x2477f48: ret
    */
    xp2::unimplemented(0x2477f30);
}

} // namespace xp2::GameEffects::Effects
