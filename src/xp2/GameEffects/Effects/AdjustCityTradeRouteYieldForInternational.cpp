#include "xp2/GameEffects/Effects/AdjustCityTradeRouteYieldForInternational.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23481b0
const char * AdjustCityTradeRouteYieldForInternational::GetTypeName() {
    /* XP2 assembly
    0x23481b0: lea    rax,[rip+0xb4f3ce]        # 2e97585 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1e55>
    0x23481b7: ret
    */
    xp2::unimplemented(0x23481b0);
}

// XP2 pending 0x23481c0
void AdjustCityTradeRouteYieldForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23481c0: ret
    */
    xp2::unimplemented(0x23481c0);
}

// XP2 pending 0x2431540
AdjustCityTradeRouteYieldForInternational::~AdjustCityTradeRouteYieldForInternational() {
    /* XP2 assembly
    0x2431540: push   rbx
    0x2431541: mov    rbx,rdi
    0x2431544: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431549: mov    rdi,rbx
    0x243154c: pop    rbx
    0x243154d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431540);
}

// XP2 pending 0x247a4d0
AdjustCityTradeRouteYieldForInternational::AdjustCityTradeRouteYieldForInternational() {
    /* XP2 assembly
    0x247a4d0: push   rbx
    0x247a4d1: mov    rbx,rdi
    0x247a4d4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247a4d9: mov    rax,QWORD PTR [rip+0x16a2400]        # 3b1c8e0 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldForInternational+0xe0f28>
    0x247a4e0: add    rax,0x10
    0x247a4e4: mov    QWORD PTR [rbx],rax
    0x247a4e7: pop    rbx
    0x247a4e8: ret
    */
    xp2::unimplemented(0x247a4d0);
}

} // namespace xp2::GameEffects::Effects
