#include "xp2/GameEffects/Effects/AdjustDistrictBuildingProduction.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cff10
const char * AdjustDistrictBuildingProduction::GetTypeName() {
    /* XP2 assembly
    0x23cff10: lea    rax,[rip+0xad26ff]        # 2ea2616 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcee6>
    0x23cff17: ret
    */
    xp2::unimplemented(0x23cff10);
}

// XP2 pending 0x23cff20
void AdjustDistrictBuildingProduction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cff20: ret
    */
    xp2::unimplemented(0x23cff20);
}

// XP2 pending 0x2437890
AdjustDistrictBuildingProduction::~AdjustDistrictBuildingProduction() {
    /* XP2 assembly
    0x2437890: push   rbx
    0x2437891: mov    rbx,rdi
    0x2437894: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437899: mov    rdi,rbx
    0x243789c: pop    rbx
    0x243789d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437890);
}

// XP2 pending 0x25f1020
AdjustDistrictBuildingProduction::AdjustDistrictBuildingProduction() {
    /* XP2 assembly
    0x25f1020: push   rbx
    0x25f1021: mov    rbx,rdi
    0x25f1024: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25f1029: mov    rax,QWORD PTR [rip+0x1528230]        # 3b19260 <vtable for GameEffects::Effects::AdjustDistrictBuildingProduction+0xbfb78>
    0x25f1030: add    rax,0x10
    0x25f1034: mov    QWORD PTR [rbx],rax
    0x25f1037: pop    rbx
    0x25f1038: ret
    */
    xp2::unimplemented(0x25f1020);
}

} // namespace xp2::GameEffects::Effects
