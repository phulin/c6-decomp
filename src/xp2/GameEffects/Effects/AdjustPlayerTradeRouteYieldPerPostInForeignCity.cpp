#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerPostInForeignCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351aa0
const char * AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeName() {
    /* XP2 assembly
    0x2351aa0: lea    rax,[rip+0xb46a4e]        # 2e984f5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2dc5>
    0x2351aa7: ret
    */
    xp2::unimplemented(0x2351aa0);
}

// XP2 pending 0x2351ab0
void AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351ab0: ret
    */
    xp2::unimplemented(0x2351ab0);
}

// XP2 pending 0x2432570
AdjustPlayerTradeRouteYieldPerPostInForeignCity::~AdjustPlayerTradeRouteYieldPerPostInForeignCity() {
    /* XP2 assembly
    0x2432570: push   rbx
    0x2432571: mov    rbx,rdi
    0x2432574: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432579: mov    rdi,rbx
    0x243257c: pop    rbx
    0x243257d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432570);
}

// XP2 pending 0x24a1760
AdjustPlayerTradeRouteYieldPerPostInForeignCity::AdjustPlayerTradeRouteYieldPerPostInForeignCity() {
    /* XP2 assembly
    0x24a1760: push   rbx
    0x24a1761: mov    rbx,rdi
    0x24a1764: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a1769: mov    rax,QWORD PTR [rip+0x166d3f8]        # 3b0eb68 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity+0xce9e0>
    0x24a1770: add    rax,0x10
    0x24a1774: mov    QWORD PTR [rbx],rax
    0x24a1777: pop    rbx
    0x24a1778: ret
    */
    xp2::unimplemented(0x24a1760);
}

} // namespace xp2::GameEffects::Effects
