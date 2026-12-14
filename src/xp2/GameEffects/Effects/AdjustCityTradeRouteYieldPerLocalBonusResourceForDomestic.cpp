#include "xp2/GameEffects/Effects/AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23487b0
const char * AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName() {
    /* XP2 assembly
    0x23487b0: lea    rax,[rip+0xb4ee5a]        # 2e97611 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1ee1>
    0x23487b7: ret
    */
    xp2::unimplemented(0x23487b0);
}

// XP2 pending 0x23487c0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23487c0: ret
    */
    xp2::unimplemented(0x23487c0);
}

// XP2 pending 0x24315c0
AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::~AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic() {
    /* XP2 assembly
    0x24315c0: push   rbx
    0x24315c1: mov    rbx,rdi
    0x24315c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24315c9: mov    rdi,rbx
    0x24315cc: pop    rbx
    0x24315cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24315c0);
}

// XP2 pending 0x247ba90
AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic() {
    /* XP2 assembly
    0x247ba90: push   rbx
    0x247ba91: mov    rbx,rdi
    0x247ba94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247ba99: mov    rax,QWORD PTR [rip+0x16a3428]        # 3b1eec8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic+0xe3290>
    0x247baa0: add    rax,0x10
    0x247baa4: mov    QWORD PTR [rbx],rax
    0x247baa7: pop    rbx
    0x247baa8: ret
    */
    xp2::unimplemented(0x247ba90);
}

} // namespace xp2::GameEffects::Effects
