#include "xp2/GameEffects/Effects/AdjustCityHousingPerDistrict.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2f10
const char * AdjustCityHousingPerDistrict::GetTypeName() {
    /* XP2 assembly
    0x23a2f10: lea    rax,[rip+0xafaf68]        # 2e9de7f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x874f>
    0x23a2f17: ret
    */
    xp2::unimplemented(0x23a2f10);
}

// XP2 pending 0x23a2f20
void AdjustCityHousingPerDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2f20: ret
    */
    xp2::unimplemented(0x23a2f20);
}

// XP2 pending 0x2435ad0
AdjustCityHousingPerDistrict::~AdjustCityHousingPerDistrict() {
    /* XP2 assembly
    0x2435ad0: push   rbx
    0x2435ad1: mov    rbx,rdi
    0x2435ad4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435ad9: mov    rdi,rbx
    0x2435adc: pop    rbx
    0x2435add: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435ad0);
}

// XP2 pending 0x257a250
AdjustCityHousingPerDistrict::AdjustCityHousingPerDistrict() {
    /* XP2 assembly
    0x257a250: push   rbx
    0x257a251: mov    rbx,rdi
    0x257a254: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257a259: mov    rax,QWORD PTR [rip+0x1597fe8]        # 3b12248 <vtable for GameEffects::Effects::AdjustCityHousingPerDistrict+0xc1810>
    0x257a260: add    rax,0x10
    0x257a264: mov    QWORD PTR [rbx],rax
    0x257a267: pop    rbx
    0x257a268: ret
    */
    xp2::unimplemented(0x257a250);
}

} // namespace xp2::GameEffects::Effects
