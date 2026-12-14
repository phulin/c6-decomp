#include "xp2/GameEffects/Effects/AdjustAdjacentCityRiverBuildingProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cce90
const char * AdjustAdjacentCityRiverBuildingProduction::GetTypeName() {
    /* XP2 assembly
    0x23cce90: lea    rax,[rip+0xad50e4]        # 2ea1f7b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc84b>
    0x23cce97: ret
    */
    xp2::unimplemented(0x23cce90);
}

// XP2 pending 0x23ccea0
void AdjustAdjacentCityRiverBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ccea0: ret
    */
    xp2::unimplemented(0x23ccea0);
}

// XP2 pending 0x2437320
AdjustAdjacentCityRiverBuildingProduction::~AdjustAdjacentCityRiverBuildingProduction() {
    /* XP2 assembly
    0x2437320: push   rbx
    0x2437321: mov    rbx,rdi
    0x2437324: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437329: mov    rdi,rbx
    0x243732c: pop    rbx
    0x243732d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437320);
}

// XP2 pending 0x25e2e60
AdjustAdjacentCityRiverBuildingProduction::AdjustAdjacentCityRiverBuildingProduction() {
    /* XP2 assembly
    0x25e2e60: push   rbx
    0x25e2e61: mov    rbx,rdi
    0x25e2e64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e2e69: mov    rax,QWORD PTR [rip+0x1531830]        # 3b146a0 <vtable for GameEffects::Effects::AdjustAdjacentCityRiverBuildingProduction+0xbc9c8>
    0x25e2e70: add    rax,0x10
    0x25e2e74: mov    QWORD PTR [rbx],rax
    0x25e2e77: pop    rbx
    0x25e2e78: ret
    */
    xp2::unimplemented(0x25e2e60);
}

} // namespace xp2::GameEffects::Effects
