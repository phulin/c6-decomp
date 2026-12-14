#include "xp2/GameEffects/Effects/AdjustCityHousingFromGreatWorks.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347090
const char * AdjustCityHousingFromGreatWorks::GetTypeName() {
    /* XP2 assembly
    0x2347090: lea    rax,[rip+0xb503d8]        # 2e9746f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1d3f>
    0x2347097: ret
    */
    xp2::unimplemented(0x2347090);
}

// XP2 pending 0x23470a0
void AdjustCityHousingFromGreatWorks::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23470a0: ret
    */
    xp2::unimplemented(0x23470a0);
}

// XP2 pending 0x2431340
AdjustCityHousingFromGreatWorks::~AdjustCityHousingFromGreatWorks() {
    /* XP2 assembly
    0x2431340: push   rbx
    0x2431341: mov    rbx,rdi
    0x2431344: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431349: mov    rdi,rbx
    0x243134c: pop    rbx
    0x243134d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431340);
}

// XP2 pending 0x2474d60
AdjustCityHousingFromGreatWorks::AdjustCityHousingFromGreatWorks() {
    /* XP2 assembly
    0x2474d60: push   rbx
    0x2474d61: mov    rbx,rdi
    0x2474d64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2474d69: mov    rax,QWORD PTR [rip+0x169f4b8]        # 3b14228 <vtable for GameEffects::Effects::AdjustCityHousingFromGreatWorks+0xd9270>
    0x2474d70: add    rax,0x10
    0x2474d74: mov    QWORD PTR [rbx],rax
    0x2474d77: pop    rbx
    0x2474d78: ret
    */
    xp2::unimplemented(0x2474d60);
}

} // namespace xp2::GameEffects::Effects
