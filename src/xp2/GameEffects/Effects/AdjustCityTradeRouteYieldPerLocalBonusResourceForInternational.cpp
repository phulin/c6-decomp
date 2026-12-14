#include "xp2/GameEffects/Effects/AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2348930
const char * AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeName() {
    /* XP2 assembly
    0x2348930: lea    rax,[rip+0xb4ed25]        # 2e9765c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1f2c>
    0x2348937: ret
    */
    xp2::unimplemented(0x2348930);
}

// XP2 pending 0x2348940
void AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2348940: ret
    */
    xp2::unimplemented(0x2348940);
}

// XP2 pending 0x24315e0
AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::~AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational() {
    /* XP2 assembly
    0x24315e0: push   rbx
    0x24315e1: mov    rbx,rdi
    0x24315e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24315e9: mov    rdi,rbx
    0x24315ec: pop    rbx
    0x24315ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24315e0);
}

// XP2 pending 0x247c020
AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational() {
    /* XP2 assembly
    0x247c020: push   rbx
    0x247c021: mov    rbx,rdi
    0x247c024: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x247c029: mov    rax,QWORD PTR [rip+0x1691950]        # 3b0d980 <vtable for GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational+0xd1ca8>
    0x247c030: add    rax,0x10
    0x247c034: mov    QWORD PTR [rbx],rax
    0x247c037: add    rbx,0xc
    0x247c03b: mov    rdi,rbx
    0x247c03e: pop    rbx
    0x247c03f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x247c020);
}

} // namespace xp2::GameEffects::Effects
