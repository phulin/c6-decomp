#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5bf0
const char * AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeName() {
    /* XP2 assembly
    0x23d5bf0: lea    rax,[rip+0xacda6f]        # 2ea3666 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdf36>
    0x23d5bf7: ret
    */
    xp2::unimplemented(0x23d5bf0);
}

// XP2 pending 0x23d5c00
void AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5c00: ret
    */
    xp2::unimplemented(0x23d5c00);
}

// XP2 pending 0x2438160
AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational() {
    /* XP2 assembly
    0x2438160: push   rbx
    0x2438161: mov    rbx,rdi
    0x2438164: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438169: mov    rdi,rbx
    0x243816c: pop    rbx
    0x243816d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438160);
}

// XP2 pending 0x26081e0
AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational() {
    /* XP2 assembly
    0x26081e0: push   rbx
    0x26081e1: mov    rbx,rdi
    0x26081e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26081e9: mov    rax,QWORD PTR [rip+0x150ab08]        # 3b12cf8 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational+0xb6b70>
    0x26081f0: add    rax,0x10
    0x26081f4: mov    QWORD PTR [rbx],rax
    0x26081f7: pop    rbx
    0x26081f8: ret
    */
    xp2::unimplemented(0x26081e0);
}

} // namespace xp2::GameEffects::Effects
