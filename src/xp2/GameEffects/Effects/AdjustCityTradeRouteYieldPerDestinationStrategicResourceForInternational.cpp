#include "xp2/GameEffects/Effects/AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2348630
const char * AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348630: lea    rax,[rip+0xac9ba0]        # 2e121d7 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x727>
    0x2348637: ret
    */
    xp2::unimplemented(0x2348630);
}

// XP2 pending 0x2348640
void AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348640: ret
    */
    xp2::unimplemented(0x2348640);
}

// XP2 pending 0x24315a0
AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational() {
    /* XP2 assembly
    0x24315a0: push   rbx
    0x24315a1: mov    rbx,rdi
    0x24315a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24315a9: mov    rdi,rbx
    0x24315ac: pop    rbx
    0x24315ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24315a0);
}

// XP2 pending 0x247b530
AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational() {
    /* XP2 assembly
    0x247b530: push   rbx
    0x247b531: mov    rbx,rdi
    0x247b534: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247b539: mov    rax,QWORD PTR [rip+0x169de08]        # 3b19348 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational+0xdd7b0>
    0x247b540: add    rax,0x10
    0x247b544: mov    QWORD PTR [rbx],rax
    0x247b547: pop    rbx
    0x247b548: ret
    */
    xp2::unimplemented(0x247b530);
}

} // namespace xp2::GameEffects::Effects
