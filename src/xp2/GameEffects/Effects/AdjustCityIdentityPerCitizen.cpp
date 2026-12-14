#include "xp2/GameEffects/Effects/AdjustCityIdentityPerCitizen.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a2ff0
const char * AdjustCityIdentityPerCitizen::GetTypeName() {
    /* XP2 assembly
    0x23a2ff0: lea    rax,[rip+0xafaeb0]        # 2e9dea7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8777>
    0x23a2ff7: ret
    */
    xp2::unimplemented(0x23a2ff0);
}

// XP2 pending 0x23a3000
void AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3000: ret
    */
    xp2::unimplemented(0x23a3000);
}

// XP2 pending 0x2435af0
AdjustCityIdentityPerCitizen::~AdjustCityIdentityPerCitizen() {
    /* XP2 assembly
    0x2435af0: push   rbx
    0x2435af1: mov    rbx,rdi
    0x2435af4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435af9: mov    rdi,rbx
    0x2435afc: pop    rbx
    0x2435afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435af0);
}

// XP2 pending 0x257a7e0
AdjustCityIdentityPerCitizen::AdjustCityIdentityPerCitizen() {
    /* XP2 assembly
    0x257a7e0: push   rbx
    0x257a7e1: mov    rbx,rdi
    0x257a7e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257a7e9: mov    rax,QWORD PTR [rip+0x158d4a8]        # 3b07c98 <vtable for GameEffects::Effects::AdjustCityIdentityPerCitizen+0xb71c0>
    0x257a7f0: add    rax,0x10
    0x257a7f4: mov    QWORD PTR [rbx],rax
    0x257a7f7: add    rbx,0x8
    0x257a7fb: mov    rdi,rbx
    0x257a7fe: pop    rbx
    0x257a7ff: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x257a7e0);
}

} // namespace xp2::GameEffects::Effects
