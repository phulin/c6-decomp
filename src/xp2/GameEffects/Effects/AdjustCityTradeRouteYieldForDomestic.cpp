#include "xp2/GameEffects/Effects/AdjustCityTradeRouteYieldForDomestic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2348030
const char * AdjustCityTradeRouteYieldForDomestic::GetTypeName() {
    /* XP2 assembly
    0x2348030: lea    rax,[rip+0xb4f51c]        # 2e97553 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e23>
    0x2348037: ret
    */
    xp2::unimplemented(0x2348030);
}

// XP2 pending 0x2348040
void AdjustCityTradeRouteYieldForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348040: ret
    */
    xp2::unimplemented(0x2348040);
}

// XP2 pending 0x2431520
AdjustCityTradeRouteYieldForDomestic::~AdjustCityTradeRouteYieldForDomestic() {
    /* XP2 assembly
    0x2431520: push   rbx
    0x2431521: mov    rbx,rdi
    0x2431524: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431529: mov    rdi,rbx
    0x243152c: pop    rbx
    0x243152d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431520);
}

// XP2 pending 0x2479f70
AdjustCityTradeRouteYieldForDomestic::AdjustCityTradeRouteYieldForDomestic() {
    /* XP2 assembly
    0x2479f70: push   rbx
    0x2479f71: mov    rbx,rdi
    0x2479f74: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2479f79: mov    rax,QWORD PTR [rip+0x1697f58]        # 3b11ed8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic+0xd65c0>
    0x2479f80: add    rax,0x10
    0x2479f84: mov    QWORD PTR [rbx],rax
    0x2479f87: pop    rbx
    0x2479f88: ret
    */
    xp2::unimplemented(0x2479f70);
}

} // namespace xp2::GameEffects::Effects
