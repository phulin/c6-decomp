#include "xp2/GameEffects/Effects/AdjustBuildingPurchaseCost.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2345400
const char * AdjustBuildingPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x2345400: lea    rax,[rip+0xb51e2e]        # 2e97235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b05>
    0x2345407: ret
    */
    xp2::unimplemented(0x2345400);
}

// XP2 pending 0x2345410
void AdjustBuildingPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2345410: ret
    */
    xp2::unimplemented(0x2345410);
}

// XP2 pending 0x24310a0
AdjustBuildingPurchaseCost::~AdjustBuildingPurchaseCost() {
    /* XP2 assembly
    0x24310a0: push   rbx
    0x24310a1: mov    rbx,rdi
    0x24310a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24310a9: mov    rdi,rbx
    0x24310ac: pop    rbx
    0x24310ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24310a0);
}

// XP2 pending 0x246ec20
AdjustBuildingPurchaseCost::AdjustBuildingPurchaseCost() {
    /* XP2 assembly
    0x246ec20: push   rbx
    0x246ec21: mov    rbx,rdi
    0x246ec24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246ec29: mov    rax,QWORD PTR [rip+0x169ff60]        # 3b0eb90 <vtable for GameEffects::Effects::AdjustBuildingPurchaseCost+0xd4738>
    0x246ec30: add    rax,0x10
    0x246ec34: mov    QWORD PTR [rbx],rax
    0x246ec37: pop    rbx
    0x246ec38: ret
    */
    xp2::unimplemented(0x246ec20);
}

} // namespace xp2::GameEffects::Effects
