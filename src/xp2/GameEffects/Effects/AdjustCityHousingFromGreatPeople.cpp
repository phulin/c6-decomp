#include "xp2/GameEffects/Effects/AdjustCityHousingFromGreatPeople.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2346fb0
const char * AdjustCityHousingFromGreatPeople::GetTypeName() {
    /* XP2 assembly
    0x2346fb0: lea    rax,[rip+0xb5048b]        # 2e97442 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d12>
    0x2346fb7: ret
    */
    xp2::unimplemented(0x2346fb0);
}

// XP2 pending 0x2346fc0
void AdjustCityHousingFromGreatPeople::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2346fc0: ret
    */
    xp2::unimplemented(0x2346fc0);
}

// XP2 pending 0x2431320
AdjustCityHousingFromGreatPeople::~AdjustCityHousingFromGreatPeople() {
    /* XP2 assembly
    0x2431320: push   rbx
    0x2431321: mov    rbx,rdi
    0x2431324: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431329: mov    rdi,rbx
    0x243132c: pop    rbx
    0x243132d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431320);
}

// XP2 pending 0x2474800
AdjustCityHousingFromGreatPeople::AdjustCityHousingFromGreatPeople() {
    /* XP2 assembly
    0x2474800: push   rbx
    0x2474801: mov    rbx,rdi
    0x2474804: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2474809: mov    rax,QWORD PTR [rip+0x1698b48]        # 3b0d358 <vtable for GameEffects::Effects::AdjustCityHousingFromGreatPeople+0xd2440>
    0x2474810: add    rax,0x10
    0x2474814: mov    QWORD PTR [rbx],rax
    0x2474817: pop    rbx
    0x2474818: ret
    */
    xp2::unimplemented(0x2474800);
}

} // namespace xp2::GameEffects::Effects
