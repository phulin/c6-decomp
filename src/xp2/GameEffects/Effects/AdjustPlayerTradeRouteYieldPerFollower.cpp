#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerFollower.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23514d0
const char * AdjustPlayerTradeRouteYieldPerFollower::GetTypeName() {
    /* XP2 assembly
    0x23514d0: lea    rax,[rip+0xb46f6f]        # 2e98446 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2d16>
    0x23514d7: ret
    */
    xp2::unimplemented(0x23514d0);
}

// XP2 pending 0x23514e0
void AdjustPlayerTradeRouteYieldPerFollower::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23514e0: ret
    */
    xp2::unimplemented(0x23514e0);
}

// XP2 pending 0x2432510
AdjustPlayerTradeRouteYieldPerFollower::~AdjustPlayerTradeRouteYieldPerFollower() {
    /* XP2 assembly
    0x2432510: push   rbx
    0x2432511: mov    rbx,rdi
    0x2432514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432519: mov    rdi,rbx
    0x243251c: pop    rbx
    0x243251d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432510);
}

// XP2 pending 0x24a06f0
AdjustPlayerTradeRouteYieldPerFollower::AdjustPlayerTradeRouteYieldPerFollower() {
    /* XP2 assembly
    0x24a06f0: push   rbx
    0x24a06f1: mov    rbx,rdi
    0x24a06f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a06f9: mov    rax,QWORD PTR [rip+0x167b8a8]        # 3b1bfa8 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower+0xdc000>
    0x24a0700: add    rax,0x10
    0x24a0704: mov    QWORD PTR [rbx],rax
    0x24a0707: add    rbx,0x8
    0x24a070b: mov    rdi,rbx
    0x24a070e: pop    rbx
    0x24a070f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24a06f0);
}

} // namespace xp2::GameEffects::Effects
