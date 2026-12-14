#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteOriginYieldForSuzerainRoute.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2351270
const char * AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName() {
    /* XP2 assembly
    0x2351270: lea    rax,[rip+0xb4718e]        # 2e98405 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2cd5>
    0x2351277: ret
    */
    xp2::unimplemented(0x2351270);
}

// XP2 pending 0x2351280
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2351280: ret
    */
    xp2::unimplemented(0x2351280);
}

// XP2 pending 0x24324d0
AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::~AdjustPlayerTradeRouteOriginYieldForSuzerainRoute() {
    /* XP2 assembly
    0x24324d0: push   rbx
    0x24324d1: mov    rbx,rdi
    0x24324d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24324d9: mov    rdi,rbx
    0x24324dc: pop    rbx
    0x24324dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24324d0);
}

// XP2 pending 0x249fbf0
AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute() {
    /* XP2 assembly
    0x249fbf0: push   rbx
    0x249fbf1: mov    rbx,rdi
    0x249fbf4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249fbf9: mov    rax,QWORD PTR [rip+0x167fb90]        # 3b1f790 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute+0xdf928>
    0x249fc00: add    rax,0x10
    0x249fc04: mov    QWORD PTR [rbx],rax
    0x249fc07: add    rbx,0xc
    0x249fc0b: mov    rdi,rbx
    0x249fc0e: pop    rbx
    0x249fc0f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x249fbf0);
}

} // namespace xp2::GameEffects::Effects
