#include "xp2/GameEffects/Effects/AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23550e0
const char * AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeName() {
    /* XP2 assembly
    0x23550e0: lea    rax,[rip+0xb438ba]        # 2e989a1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3271>
    0x23550e7: ret
    */
    xp2::unimplemented(0x23550e0);
}

// XP2 pending 0x23550f0
void AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23550f0: ret
    */
    xp2::unimplemented(0x23550f0);
}

// XP2 pending 0x2432b50
AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::~AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic() {
    /* XP2 assembly
    0x2432b50: push   rbx
    0x2432b51: mov    rbx,rdi
    0x2432b54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432b59: mov    rdi,rbx
    0x2432b5c: pop    rbx
    0x2432b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432b50);
}

// XP2 pending 0x24afbb0
AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic() {
    /* XP2 assembly
    0x24afbb0: push   rbx
    0x24afbb1: mov    rbx,rdi
    0x24afbb4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24afbb9: mov    rax,QWORD PTR [rip+0x1664e10]        # 3b149d0 <vtable for GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic+0xd2ed8>
    0x24afbc0: add    rax,0x10
    0x24afbc4: mov    QWORD PTR [rbx],rax
    0x24afbc7: add    rbx,0xc
    0x24afbcb: mov    rdi,rbx
    0x24afbce: pop    rbx
    0x24afbcf: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x24afbb0);
}

} // namespace xp2::GameEffects::Effects
