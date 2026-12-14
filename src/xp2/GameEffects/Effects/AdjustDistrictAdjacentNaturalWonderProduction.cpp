#include "xp2/GameEffects/Effects/AdjustDistrictAdjacentNaturalWonderProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cfcc0
const char * AdjustDistrictAdjacentNaturalWonderProduction::GetTypeName() {
    /* XP2 assembly
    0x23cfcc0: lea    rax,[rip+0xad28f1]        # 2ea25b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xce88>
    0x23cfcc7: ret
    */
    xp2::unimplemented(0x23cfcc0);
}

// XP2 pending 0x23cfcd0
void AdjustDistrictAdjacentNaturalWonderProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cfcd0: ret
    */
    xp2::unimplemented(0x23cfcd0);
}

// XP2 pending 0x2437850
AdjustDistrictAdjacentNaturalWonderProduction::~AdjustDistrictAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x2437850: push   rbx
    0x2437851: mov    rbx,rdi
    0x2437854: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437859: mov    rdi,rbx
    0x243785c: pop    rbx
    0x243785d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437850);
}

// XP2 pending 0x25f0560
AdjustDistrictAdjacentNaturalWonderProduction::AdjustDistrictAdjacentNaturalWonderProduction() {
    /* XP2 assembly
    0x25f0560: push   rbx
    0x25f0561: mov    rbx,rdi
    0x25f0564: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f0569: mov    rax,QWORD PTR [rip+0x1516bc0]        # 3b07130 <vtable for GameEffects::Effects::AdjustDistrictAdjacentNaturalWonderProduction+0xadb88>
    0x25f0570: add    rax,0x10
    0x25f0574: mov    QWORD PTR [rbx],rax
    0x25f0577: pop    rbx
    0x25f0578: ret
    */
    xp2::unimplemented(0x25f0560);
}

} // namespace xp2::GameEffects::Effects
