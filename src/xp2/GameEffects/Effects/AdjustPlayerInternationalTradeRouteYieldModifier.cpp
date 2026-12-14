#include "xp2/GameEffects/Effects/AdjustPlayerInternationalTradeRouteYieldModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x234ecb0
const char * AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeName() {
    /* XP2 assembly
    0x234ecb0: lea    rax,[rip+0xb49386]        # 2e9803d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x290d>
    0x234ecb7: ret
    */
    xp2::unimplemented(0x234ecb0);
}

// XP2 pending 0x234ecc0
void AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234ecc0: ret
    */
    xp2::unimplemented(0x234ecc0);
}

// XP2 pending 0x2432120
// XP2 pending 0x2432150
AdjustPlayerInternationalTradeRouteYieldModifier::~AdjustPlayerInternationalTradeRouteYieldModifier() {
    /* XP2 assembly
    0x2432120: push   rbx
    0x2432121: mov    rbx,rdi
    0x2432124: mov    rax,QWORD PTR [rip+0x16d4bc5]        # 3b06cf0 <vtable for GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier+0xc7eb8>
    0x243212b: add    rax,0x10
    0x243212f: mov    QWORD PTR [rbx],rax
    0x2432132: lea    rdi,[rbx+0x20]
    0x2432136: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243213b: lea    rdi,[rbx+0x8]
    0x243213f: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2432144: mov    rdi,rbx
    0x2432147: pop    rbx
    0x2432148: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    /* XP2 assembly
    0x2432150: push   rbx
    0x2432151: mov    rbx,rdi
    0x2432154: call   1e2efe0 <GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier::~AdjustPlayerInternationalTradeRouteYieldModifier()@plt>
    0x2432159: mov    rdi,rbx
    0x243215c: pop    rbx
    0x243215d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432120);
}

// XP2 pending 0x2496d20
AdjustPlayerInternationalTradeRouteYieldModifier::AdjustPlayerInternationalTradeRouteYieldModifier() {
    /* XP2 assembly
    0x2496d20: push   r15
    0x2496d22: push   r14
    0x2496d24: push   rbx
    0x2496d25: mov    rbx,rdi
    0x2496d28: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2496d2d: mov    rax,QWORD PTR [rip+0x166ffbc]        # 3b06cf0 <vtable for GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier+0xc7eb8>
    0x2496d34: add    rax,0x10
    0x2496d38: mov    QWORD PTR [rbx],rax
    0x2496d3b: lea    r14,[rbx+0x8]
    0x2496d3f: mov    rdi,r14
    0x2496d42: call   1e41870 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2496d47: lea    rdi,[rbx+0x20]
    0x2496d4b: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2496d50: pop    rbx
    0x2496d51: pop    r14
    0x2496d53: pop    r15
    0x2496d55: ret
    0x2496d56: mov    r15,rax
    0x2496d59: mov    rdi,r14
    0x2496d5c: call   1fb8918 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2496d61: jmp    2496d66
    0x2496d63: mov    r15,rax
    0x2496d66: mov    rdi,rbx
    0x2496d69: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2496d6e: mov    rdi,r15
    0x2496d71: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2496d20);
}

} // namespace xp2::GameEffects::Effects
