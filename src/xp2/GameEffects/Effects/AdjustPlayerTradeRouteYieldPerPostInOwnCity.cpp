#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerPostInOwnCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351c20
const char * AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeName() {
    /* XP2 assembly
    0x2351c20: lea    rax,[rip+0xb4690e]        # 2e98535 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2e05>
    0x2351c27: ret
    */
    xp2::unimplemented(0x2351c20);
}

// XP2 pending 0x2351c30
void AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351c30: ret
    */
    xp2::unimplemented(0x2351c30);
}

// XP2 pending 0x2432590
AdjustPlayerTradeRouteYieldPerPostInOwnCity::~AdjustPlayerTradeRouteYieldPerPostInOwnCity() {
    /* XP2 assembly
    0x2432590: push   rbx
    0x2432591: mov    rbx,rdi
    0x2432594: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432599: mov    rdi,rbx
    0x243259c: pop    rbx
    0x243259d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432590);
}

// XP2 pending 0x24a1cc0
AdjustPlayerTradeRouteYieldPerPostInOwnCity::AdjustPlayerTradeRouteYieldPerPostInOwnCity() {
    /* XP2 assembly
    0x24a1cc0: push   rbx
    0x24a1cc1: mov    rbx,rdi
    0x24a1cc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a1cc9: mov    rax,QWORD PTR [rip+0x1666760]        # 3b08430 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity+0xc8208>
    0x24a1cd0: add    rax,0x10
    0x24a1cd4: mov    QWORD PTR [rbx],rax
    0x24a1cd7: pop    rbx
    0x24a1cd8: ret
    */
    xp2::unimplemented(0x24a1cc0);
}

} // namespace xp2::GameEffects::Effects
