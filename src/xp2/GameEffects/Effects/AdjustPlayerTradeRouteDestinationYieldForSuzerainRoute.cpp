#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2350f70
const char * AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeName() {
    /* XP2 assembly
    0x2350f70: lea    rax,[rip+0xb47448]        # 2e983bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2c8f>
    0x2350f77: ret
    */
    xp2::unimplemented(0x2350f70);
}

// XP2 pending 0x2350f80
void AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350f80: ret
    */
    xp2::unimplemented(0x2350f80);
}

// XP2 pending 0x2432490
AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::~AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute() {
    /* XP2 assembly
    0x2432490: push   rbx
    0x2432491: mov    rbx,rdi
    0x2432494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432499: mov    rdi,rbx
    0x243249c: pop    rbx
    0x243249d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432490);
}

// XP2 pending 0x249f0b0
AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute() {
    /* XP2 assembly
    0x249f0b0: push   rbx
    0x249f0b1: mov    rbx,rdi
    0x249f0b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249f0b9: mov    rax,QWORD PTR [rip+0x167a668]        # 3b19728 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute+0xd9a00>
    0x249f0c0: add    rax,0x10
    0x249f0c4: mov    QWORD PTR [rbx],rax
    0x249f0c7: add    rbx,0xc
    0x249f0cb: mov    rdi,rbx
    0x249f0ce: pop    rbx
    0x249f0cf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x249f0b0);
}

} // namespace xp2::GameEffects::Effects
