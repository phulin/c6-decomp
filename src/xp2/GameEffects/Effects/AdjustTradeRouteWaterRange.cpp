#include "xp2/GameEffects/Effects/AdjustTradeRouteWaterRange.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23549a0
const char * AdjustTradeRouteWaterRange::GetTypeName() {
    /* XP2 assembly
    0x23549a0: lea    rax,[rip+0xb43f97]        # 2e9893e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x320e>
    0x23549a7: ret
    */
    xp2::unimplemented(0x23549a0);
}

// XP2 pending 0x23549b0
void AdjustTradeRouteWaterRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23549b0: ret
    */
    xp2::unimplemented(0x23549b0);
}

// XP2 pending 0x2432ab0
AdjustTradeRouteWaterRange::~AdjustTradeRouteWaterRange() {
    /* XP2 assembly
    0x2432ab0: push   rbx
    0x2432ab1: mov    rbx,rdi
    0x2432ab4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432ab9: mov    rdi,rbx
    0x2432abc: pop    rbx
    0x2432abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432ab0);
}

// XP2 pending 0x24adf80
AdjustTradeRouteWaterRange::AdjustTradeRouteWaterRange() {
    /* XP2 assembly
    0x24adf80: push   rbx
    0x24adf81: mov    rbx,rdi
    0x24adf84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24adf89: mov    rax,QWORD PTR [rip+0x165a880]        # 3b08810 <vtable for GameEffects::Effects::AdjustTradeRouteWaterRange+0xc7038>
    0x24adf90: add    rax,0x10
    0x24adf94: mov    QWORD PTR [rbx],rax
    0x24adf97: pop    rbx
    0x24adf98: ret
    */
    xp2::unimplemented(0x24adf80);
}

} // namespace xp2::GameEffects::Effects
