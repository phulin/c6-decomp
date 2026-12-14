#include "xp2/GameEffects/Effects/AdjustUnitIgnoreRangedVsDistrictPenalty.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d7f40
const char * AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeName() {
    /* XP2 assembly
    0x23d7f40: lea    rax,[rip+0xacbdd9]        # 2ea3d20 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe5f0>
    0x23d7f47: ret
    */
    xp2::unimplemented(0x23d7f40);
}

// XP2 pending 0x23d7f50
void AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7f50: ret
    */
    xp2::unimplemented(0x23d7f50);
}

// XP2 pending 0x24385b0
AdjustUnitIgnoreRangedVsDistrictPenalty::~AdjustUnitIgnoreRangedVsDistrictPenalty() {
    /* XP2 assembly
    0x24385b0: push   rbx
    0x24385b1: mov    rbx,rdi
    0x24385b4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24385b9: mov    rdi,rbx
    0x24385bc: pop    rbx
    0x24385bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24385b0);
}

// XP2 pending 0x2613340
AdjustUnitIgnoreRangedVsDistrictPenalty::AdjustUnitIgnoreRangedVsDistrictPenalty() {
    /* XP2 assembly
    0x2613340: push   rbx
    0x2613341: mov    rbx,rdi
    0x2613344: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2613349: mov    rax,QWORD PTR [rip+0x14f37e0]        # 3b06b30 <vtable for GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty+0xa9508>
    0x2613350: add    rax,0x10
    0x2613354: mov    QWORD PTR [rbx],rax
    0x2613357: pop    rbx
    0x2613358: ret
    */
    xp2::unimplemented(0x2613340);
}

} // namespace xp2::GameEffects::Effects
