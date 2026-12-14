#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5940
const char * AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeName() {
    /* XP2 assembly
    0x23d5940: lea    rax,[rip+0xacdcdf]        # 2ea3626 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdef6>
    0x23d5947: ret
    */
    xp2::unimplemented(0x23d5940);
}

// XP2 pending 0x23d5950
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5950: ret
    */
    xp2::unimplemented(0x23d5950);
}

// XP2 pending 0x2438140
AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic() {
    /* XP2 assembly
    0x2438140: push   rbx
    0x2438141: mov    rbx,rdi
    0x2438144: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438149: mov    rdi,rbx
    0x243814c: pop    rbx
    0x243814d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438140);
}

// XP2 pending 0x2607c80
AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic() {
    /* XP2 assembly
    0x2607c80: push   rbx
    0x2607c81: mov    rbx,rdi
    0x2607c84: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2607c89: mov    rax,QWORD PTR [rip+0x15159f0]        # 3b1d680 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic+0xc1598>
    0x2607c90: add    rax,0x10
    0x2607c94: mov    QWORD PTR [rbx],rax
    0x2607c97: pop    rbx
    0x2607c98: ret
    */
    xp2::unimplemented(0x2607c80);
}

} // namespace xp2::GameEffects::Effects
