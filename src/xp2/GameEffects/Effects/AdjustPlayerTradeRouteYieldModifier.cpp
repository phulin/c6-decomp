#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteYieldModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a8000
const char * AdjustPlayerTradeRouteYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x23a8000: lea    rax,[rip+0xaf6ca2]        # 2e9eca9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9579>
    0x23a8007: ret
    */
    xp2::unimplemented(0x23a8000);
}

// XP2 pending 0x23a8010
void AdjustPlayerTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a8010: ret
    */
    xp2::unimplemented(0x23a8010);
}

// XP2 pending 0x2436370
AdjustPlayerTradeRouteYieldModifier::~AdjustPlayerTradeRouteYieldModifier() {
    /* XP2 assembly
    0x2436370: push   rbx
    0x2436371: mov    rbx,rdi
    0x2436374: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436379: mov    rdi,rbx
    0x243637c: pop    rbx
    0x243637d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436370);
}

// XP2 pending 0x25906f0
AdjustPlayerTradeRouteYieldModifier::AdjustPlayerTradeRouteYieldModifier() {
    /* XP2 assembly
    0x25906f0: push   rbx
    0x25906f1: mov    rbx,rdi
    0x25906f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25906f9: mov    rax,QWORD PTR [rip+0x157f920]        # 3b10020 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier+0xbcca8>
    0x2590700: add    rax,0x10
    0x2590704: mov    QWORD PTR [rbx],rax
    0x2590707: pop    rbx
    0x2590708: ret
    */
    xp2::unimplemented(0x25906f0);
}

} // namespace xp2::GameEffects::Effects
