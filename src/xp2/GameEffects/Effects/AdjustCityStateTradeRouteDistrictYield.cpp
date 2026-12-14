#include "xp2/GameEffects/Effects/AdjustCityStateTradeRouteDistrictYield.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2347c10
const char * AdjustCityStateTradeRouteDistrictYield::GetTypeName() {
    /* XP2 assembly
    0x2347c10: lea    rax,[rip+0xb4f8d8]        # 2e974ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1dbf>
    0x2347c17: ret
    */
    xp2::unimplemented(0x2347c10);
}

// XP2 pending 0x2347c20
void AdjustCityStateTradeRouteDistrictYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347c20: ret
    */
    xp2::unimplemented(0x2347c20);
}

// XP2 pending 0x24314c0
AdjustCityStateTradeRouteDistrictYield::~AdjustCityStateTradeRouteDistrictYield() {
    /* XP2 assembly
    0x24314c0: push   rbx
    0x24314c1: mov    rbx,rdi
    0x24314c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24314c9: mov    rdi,rbx
    0x24314cc: pop    rbx
    0x24314cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24314c0);
}

// XP2 pending 0x2478f50
AdjustCityStateTradeRouteDistrictYield::AdjustCityStateTradeRouteDistrictYield() {
    /* XP2 assembly
    0x2478f50: push   rbx
    0x2478f51: mov    rbx,rdi
    0x2478f54: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2478f59: mov    rax,QWORD PTR [rip+0x168edf8]        # 3b07d58 <vtable for GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield+0xcc620>
    0x2478f60: add    rax,0x10
    0x2478f64: mov    QWORD PTR [rbx],rax
    0x2478f67: pop    rbx
    0x2478f68: ret
    */
    xp2::unimplemented(0x2478f50);
}

} // namespace xp2::GameEffects::Effects
