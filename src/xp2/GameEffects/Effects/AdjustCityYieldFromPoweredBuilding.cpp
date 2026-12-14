#include "xp2/GameEffects/Effects/AdjustCityYieldFromPoweredBuilding.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cf5d0
const char * AdjustCityYieldFromPoweredBuilding::GetTypeName() {
    /* XP2 assembly
    0x23cf5d0: lea    rax,[rip+0xad2f09]        # 2ea24e0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xcdb0>
    0x23cf5d7: ret
    */
    xp2::unimplemented(0x23cf5d0);
}

// XP2 pending 0x23cf5e0
void AdjustCityYieldFromPoweredBuilding::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cf5e0: ret
    */
    xp2::unimplemented(0x23cf5e0);
}

// XP2 pending 0x2437790
AdjustCityYieldFromPoweredBuilding::~AdjustCityYieldFromPoweredBuilding() {
    /* XP2 assembly
    0x2437790: push   rbx
    0x2437791: mov    rbx,rdi
    0x2437794: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437799: mov    rdi,rbx
    0x243779c: pop    rbx
    0x243779d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437790);
}

// XP2 pending 0x25ee520
AdjustCityYieldFromPoweredBuilding::AdjustCityYieldFromPoweredBuilding() {
    /* XP2 assembly
    0x25ee520: push   rbx
    0x25ee521: mov    rbx,rdi
    0x25ee524: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25ee529: mov    rax,QWORD PTR [rip+0x152b6e0]        # 3b19c10 <vtable for GameEffects::Effects::AdjustCityYieldFromPoweredBuilding+0xc0a18>
    0x25ee530: add    rax,0x10
    0x25ee534: mov    QWORD PTR [rbx],rax
    0x25ee537: pop    rbx
    0x25ee538: ret
    */
    xp2::unimplemented(0x25ee520);
}

} // namespace xp2::GameEffects::Effects
