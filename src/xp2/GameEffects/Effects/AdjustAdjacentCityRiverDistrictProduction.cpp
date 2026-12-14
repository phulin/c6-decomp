#include "xp2/GameEffects/Effects/AdjustAdjacentCityRiverDistrictProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23ccf70
const char * AdjustAdjacentCityRiverDistrictProduction::GetTypeName() {
    /* XP2 assembly
    0x23ccf70: lea    rax,[rip+0xad503a]        # 2ea1fb1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc881>
    0x23ccf77: ret
    */
    xp2::unimplemented(0x23ccf70);
}

// XP2 pending 0x23ccf80
void AdjustAdjacentCityRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ccf80: ret
    */
    xp2::unimplemented(0x23ccf80);
}

// XP2 pending 0x2437340
AdjustAdjacentCityRiverDistrictProduction::~AdjustAdjacentCityRiverDistrictProduction() {
    /* XP2 assembly
    0x2437340: push   rbx
    0x2437341: mov    rbx,rdi
    0x2437344: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437349: mov    rdi,rbx
    0x243734c: pop    rbx
    0x243734d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437340);
}

// XP2 pending 0x25e33c0
AdjustAdjacentCityRiverDistrictProduction::AdjustAdjacentCityRiverDistrictProduction() {
    /* XP2 assembly
    0x25e33c0: push   rbx
    0x25e33c1: mov    rbx,rdi
    0x25e33c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e33c9: mov    rax,QWORD PTR [rip+0x1525dc8]        # 3b09198 <vtable for GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction+0xb1420>
    0x25e33d0: add    rax,0x10
    0x25e33d4: mov    QWORD PTR [rbx],rax
    0x25e33d7: pop    rbx
    0x25e33d8: ret
    */
    xp2::unimplemented(0x25e33c0);
}

} // namespace xp2::GameEffects::Effects
