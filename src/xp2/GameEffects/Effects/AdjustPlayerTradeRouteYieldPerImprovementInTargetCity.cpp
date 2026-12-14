#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerImprovementInTargetCity.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351660
const char * AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeName() {
    /* XP2 assembly
    0x2351660: lea    rax,[rip+0xb46e13]        # 2e9847a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d4a>
    0x2351667: ret
    */
    xp2::unimplemented(0x2351660);
}

// XP2 pending 0x2351670
void AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351670: ret
    */
    xp2::unimplemented(0x2351670);
}

// XP2 pending 0x2432530
AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::~AdjustPlayerTradeRouteYieldPerImprovementInTargetCity() {
    /* XP2 assembly
    0x2432530: push   rbx
    0x2432531: mov    rbx,rdi
    0x2432534: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432539: mov    rdi,rbx
    0x243253c: pop    rbx
    0x243253d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432530);
}

// XP2 pending 0x24a0c60
AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity() {
    /* XP2 assembly
    0x24a0c60: push   rbx
    0x24a0c61: mov    rbx,rdi
    0x24a0c64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a0c69: mov    rax,QWORD PTR [rip+0x167e6d8]        # 3b1f348 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity+0xdf300>
    0x24a0c70: add    rax,0x10
    0x24a0c74: mov    QWORD PTR [rbx],rax
    0x24a0c77: pop    rbx
    0x24a0c78: ret
    */
    xp2::unimplemented(0x24a0c60);
}

} // namespace xp2::GameEffects::Effects
