#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteByBonusTypeModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d5650
const char * AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeName() {
    /* XP2 assembly
    0x23d5650: lea    rax,[rip+0xacdf58]        # 2ea35af <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xde7f>
    0x23d5657: ret
    */
    xp2::unimplemented(0x23d5650);
}

// XP2 pending 0x23d5660
void AdjustPlayerTradeRouteByBonusTypeModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5660: ret
    */
    xp2::unimplemented(0x23d5660);
}

// XP2 pending 0x2438100
AdjustPlayerTradeRouteByBonusTypeModifier::~AdjustPlayerTradeRouteByBonusTypeModifier() {
    /* XP2 assembly
    0x2438100: push   rbx
    0x2438101: mov    rbx,rdi
    0x2438104: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438109: mov    rdi,rbx
    0x243810c: pop    rbx
    0x243810d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438100);
}

// XP2 pending 0x26071c0
AdjustPlayerTradeRouteByBonusTypeModifier::AdjustPlayerTradeRouteByBonusTypeModifier() {
    /* XP2 assembly
    0x26071c0: push   rbx
    0x26071c1: mov    rbx,rdi
    0x26071c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26071c9: mov    rax,QWORD PTR [rip+0x15010e0]        # 3b082b0 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteByBonusTypeModifier+0xac308>
    0x26071d0: add    rax,0x10
    0x26071d4: mov    QWORD PTR [rbx],rax
    0x26071d7: pop    rbx
    0x26071d8: ret
    */
    xp2::unimplemented(0x26071c0);
}

} // namespace xp2::GameEffects::Effects
