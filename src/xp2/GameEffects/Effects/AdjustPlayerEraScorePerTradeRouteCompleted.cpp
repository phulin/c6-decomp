#include "xp2/GameEffects/Effects/AdjustPlayerEraScorePerTradeRouteCompleted.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a7380
const char * AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeName() {
    /* XP2 assembly
    0x23a7380: lea    rax,[rip+0xaf7598]        # 2e9e91f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x91ef>
    0x23a7387: ret
    */
    xp2::unimplemented(0x23a7380);
}

// XP2 pending 0x23a7390
void AdjustPlayerEraScorePerTradeRouteCompleted::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a7390: ret
    */
    xp2::unimplemented(0x23a7390);
}

// XP2 pending 0x2436230
AdjustPlayerEraScorePerTradeRouteCompleted::~AdjustPlayerEraScorePerTradeRouteCompleted() {
    /* XP2 assembly
    0x2436230: push   rbx
    0x2436231: mov    rbx,rdi
    0x2436234: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2436239: mov    rdi,rbx
    0x243623c: pop    rbx
    0x243623d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2436230);
}

// XP2 pending 0x258d0f0
AdjustPlayerEraScorePerTradeRouteCompleted::AdjustPlayerEraScorePerTradeRouteCompleted() {
    /* XP2 assembly
    0x258d0f0: push   rbx
    0x258d0f1: mov    rbx,rdi
    0x258d0f4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258d0f9: mov    rax,QWORD PTR [rip+0x1591520]        # 3b1e620 <vtable for GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted+0xcb8e8>
    0x258d100: add    rax,0x10
    0x258d104: mov    QWORD PTR [rbx],rax
    0x258d107: pop    rbx
    0x258d108: ret
    */
    xp2::unimplemented(0x258d0f0);
}

} // namespace xp2::GameEffects::Effects
