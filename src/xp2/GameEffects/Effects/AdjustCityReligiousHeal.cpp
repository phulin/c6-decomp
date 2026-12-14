#include "xp2/GameEffects/Effects/AdjustCityReligiousHeal.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a38c0
const char * AdjustCityReligiousHeal::GetTypeName() {
    /* XP2 assembly
    0x23a38c0: lea    rax,[rip+0xafa701]        # 2e9dfc8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8898>
    0x23a38c7: ret
    */
    xp2::unimplemented(0x23a38c0);
}

// XP2 pending 0x23a38d0
void AdjustCityReligiousHeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a38d0: ret
    */
    xp2::unimplemented(0x23a38d0);
}

// XP2 pending 0x2435c10
AdjustCityReligiousHeal::~AdjustCityReligiousHeal() {
    /* XP2 assembly
    0x2435c10: push   rbx
    0x2435c11: mov    rbx,rdi
    0x2435c14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c19: mov    rdi,rbx
    0x2435c1c: pop    rbx
    0x2435c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435c10);
}

// XP2 pending 0x257d850
AdjustCityReligiousHeal::AdjustCityReligiousHeal() {
    /* XP2 assembly
    0x257d850: push   rbx
    0x257d851: mov    rbx,rdi
    0x257d854: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257d859: mov    rax,QWORD PTR [rip+0x1589f78]        # 3b077d8 <vtable for GameEffects::Effects::AdjustCityReligiousHeal+0xb6760>
    0x257d860: add    rax,0x10
    0x257d864: mov    QWORD PTR [rbx],rax
    0x257d867: pop    rbx
    0x257d868: ret
    */
    xp2::unimplemented(0x257d850);
}

} // namespace xp2::GameEffects::Effects
