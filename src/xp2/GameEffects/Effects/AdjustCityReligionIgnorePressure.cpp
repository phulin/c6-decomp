#include "xp2/GameEffects/Effects/AdjustCityReligionIgnorePressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a3630
const char * AdjustCityReligionIgnorePressure::GetTypeName() {
    /* XP2 assembly
    0x23a3630: lea    rax,[rip+0xafa93b]        # 2e9df72 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8842>
    0x23a3637: ret
    */
    xp2::unimplemented(0x23a3630);
}

// XP2 pending 0x23a3640
void AdjustCityReligionIgnorePressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a3640: ret
    */
    xp2::unimplemented(0x23a3640);
}

// XP2 pending 0x2435bb0
AdjustCityReligionIgnorePressure::~AdjustCityReligionIgnorePressure() {
    /* XP2 assembly
    0x2435bb0: push   rbx
    0x2435bb1: mov    rbx,rdi
    0x2435bb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435bb9: mov    rdi,rbx
    0x2435bbc: pop    rbx
    0x2435bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435bb0);
}

// XP2 pending 0x257c830
AdjustCityReligionIgnorePressure::AdjustCityReligionIgnorePressure() {
    /* XP2 assembly
    0x257c830: push   rbx
    0x257c831: mov    rbx,rdi
    0x257c834: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257c839: mov    rax,QWORD PTR [rip+0x159dcd8]        # 3b1a518 <vtable for GameEffects::Effects::AdjustCityReligionIgnorePressure+0xc9680>
    0x257c840: add    rax,0x10
    0x257c844: mov    QWORD PTR [rbx],rax
    0x257c847: pop    rbx
    0x257c848: ret
    */
    xp2::unimplemented(0x257c830);
}

} // namespace xp2::GameEffects::Effects
