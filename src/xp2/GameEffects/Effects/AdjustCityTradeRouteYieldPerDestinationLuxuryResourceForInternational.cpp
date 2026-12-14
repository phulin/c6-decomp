#include "xp2/GameEffects/Effects/AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2348330
const char * AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348330: lea    rax,[rip+0xac9e49]        # 2e12180 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x6d0>
    0x2348337: ret
    */
    xp2::unimplemented(0x2348330);
}

// XP2 pending 0x2348340
void AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348340: ret
    */
    xp2::unimplemented(0x2348340);
}

// XP2 pending 0x2431560
AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::~AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational() {
    /* XP2 assembly
    0x2431560: push   rbx
    0x2431561: mov    rbx,rdi
    0x2431564: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431569: mov    rdi,rbx
    0x243156c: pop    rbx
    0x243156d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2431560);
}

// XP2 pending 0x247aa60
AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational() {
    /* XP2 assembly
    0x247aa60: push   rbx
    0x247aa61: mov    rbx,rdi
    0x247aa64: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247aa69: mov    rax,QWORD PTR [rip+0x169e988]        # 3b193f8 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational+0xdd9a0>
    0x247aa70: add    rax,0x10
    0x247aa74: mov    QWORD PTR [rbx],rax
    0x247aa77: add    rbx,0xc
    0x247aa7b: mov    rdi,rbx
    0x247aa7e: pop    rbx
    0x247aa7f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x247aa60);
}

} // namespace xp2::GameEffects::Effects
