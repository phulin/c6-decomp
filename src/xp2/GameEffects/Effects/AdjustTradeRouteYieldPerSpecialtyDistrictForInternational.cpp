#include "xp2/GameEffects/Effects/AdjustTradeRouteYieldPerSpecialtyDistrictForInternational.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a8bc0
const char * AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeName() {
    /* XP2 assembly
    0x23a8bc0: lea    rax,[rip+0xaf61cd]        # 2e9ed94 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9664>
    0x23a8bc7: ret
    */
    xp2::unimplemented(0x23a8bc0);
}

// XP2 pending 0x23a8bd0
void AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8bd0: ret
    */
    xp2::unimplemented(0x23a8bd0);
}

// XP2 pending 0x2436450
AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::~AdjustTradeRouteYieldPerSpecialtyDistrictForInternational() {
    /* XP2 assembly
    0x2436450: push   rbx
    0x2436451: mov    rbx,rdi
    0x2436454: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436459: mov    rdi,rbx
    0x243645c: pop    rbx
    0x243645d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436450);
}

// XP2 pending 0x2592d20
AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational() {
    /* XP2 assembly
    0x2592d20: push   rbx
    0x2592d21: mov    rbx,rdi
    0x2592d24: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2592d29: mov    rax,QWORD PTR [rip+0x1583548]        # 3b16278 <vtable for GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational+0xc2a80>
    0x2592d30: add    rax,0x10
    0x2592d34: mov    QWORD PTR [rbx],rax
    0x2592d37: add    rbx,0xc
    0x2592d3b: mov    rdi,rbx
    0x2592d3e: pop    rbx
    0x2592d3f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x2592d20);
}

} // namespace xp2::GameEffects::Effects
