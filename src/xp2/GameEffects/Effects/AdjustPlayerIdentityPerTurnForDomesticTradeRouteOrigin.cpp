#include "xp2/GameEffects/Effects/AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a77a0
const char * AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeName() {
    /* XP2 assembly
    0x23a77a0: lea    rax,[rip+0xaf7228]        # 2e9e9cf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x929f>
    0x23a77a7: ret
    */
    xp2::unimplemented(0x23a77a0);
}

// XP2 pending 0x23a77b0
void AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a77b0: ret
    */
    xp2::unimplemented(0x23a77b0);
}

// XP2 pending 0x24362b0
AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::~AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin() {
    /* XP2 assembly
    0x24362b0: push   rbx
    0x24362b1: mov    rbx,rdi
    0x24362b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24362b9: mov    rdi,rbx
    0x24362bc: pop    rbx
    0x24362bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24362b0);
}

// XP2 pending 0x258e6a0
AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin() {
    /* XP2 assembly
    0x258e6a0: push   rbx
    0x258e6a1: mov    rbx,rdi
    0x258e6a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258e6a9: mov    rax,QWORD PTR [rip+0x157b9f0]        # 3b0a0a0 <vtable for GameEffects::Effects::AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin+0xb70e8>
    0x258e6b0: add    rax,0x10
    0x258e6b4: mov    QWORD PTR [rbx],rax
    0x258e6b7: add    rbx,0x8
    0x258e6bb: mov    rdi,rbx
    0x258e6be: pop    rbx
    0x258e6bf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x258e6a0);
}

} // namespace xp2::GameEffects::Effects
