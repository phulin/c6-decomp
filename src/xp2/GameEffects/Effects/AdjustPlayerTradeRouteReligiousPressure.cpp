#include "xp2/GameEffects/Effects/AdjustPlayerTradeRouteReligiousPressure.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d57a0
const char * AdjustPlayerTradeRouteReligiousPressure::GetTypeName() {
    /* XP2 assembly
    0x23d57a0: lea    rax,[rip+0xacde4b]        # 2ea35f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xdec2>
    0x23d57a7: ret
    */
    xp2::unimplemented(0x23d57a0);
}

// XP2 pending 0x23d57b0
void AdjustPlayerTradeRouteReligiousPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d57b0: ret
    */
    xp2::unimplemented(0x23d57b0);
}

// XP2 pending 0x2438120
AdjustPlayerTradeRouteReligiousPressure::~AdjustPlayerTradeRouteReligiousPressure() {
    /* XP2 assembly
    0x2438120: push   rbx
    0x2438121: mov    rbx,rdi
    0x2438124: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438129: mov    rdi,rbx
    0x243812c: pop    rbx
    0x243812d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2438120);
}

// XP2 pending 0x2607720
AdjustPlayerTradeRouteReligiousPressure::AdjustPlayerTradeRouteReligiousPressure() {
    /* XP2 assembly
    0x2607720: push   rbx
    0x2607721: mov    rbx,rdi
    0x2607724: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2607729: mov    rax,QWORD PTR [rip+0x1517848]        # 3b1ef78 <vtable for GameEffects::Effects::AdjustPlayerTradeRouteReligiousPressure+0xc2f30>
    0x2607730: add    rax,0x10
    0x2607734: mov    QWORD PTR [rbx],rax
    0x2607737: pop    rbx
    0x2607738: ret
    */
    xp2::unimplemented(0x2607720);
}

} // namespace xp2::GameEffects::Effects
