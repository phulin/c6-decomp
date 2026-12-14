#include "xp2/GameEffects/Effects/AdjustPlayerBidCostModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d2d00
const char * AdjustPlayerBidCostModifier::GetTypeName() {
    /* XP2 assembly
    0x23d2d00: lea    rax,[rip+0xad0269]        # 2ea2f70 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd840>
    0x23d2d07: ret
    */
    xp2::unimplemented(0x23d2d00);
}

// XP2 pending 0x23d2d10
void AdjustPlayerBidCostModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2d10: ret
    */
    xp2::unimplemented(0x23d2d10);
}

// XP2 pending 0x2437d00
AdjustPlayerBidCostModifier::~AdjustPlayerBidCostModifier() {
    /* XP2 assembly
    0x2437d00: push   rbx
    0x2437d01: mov    rbx,rdi
    0x2437d04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437d09: mov    rdi,rbx
    0x2437d0c: pop    rbx
    0x2437d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437d00);
}

// XP2 pending 0x25fc9b0
AdjustPlayerBidCostModifier::AdjustPlayerBidCostModifier() {
    /* XP2 assembly
    0x25fc9b0: push   rbx
    0x25fc9b1: mov    rbx,rdi
    0x25fc9b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fc9b9: mov    rax,QWORD PTR [rip+0x150ff58]        # 3b0c918 <vtable for GameEffects::Effects::AdjustPlayerBidCostModifier+0xb1cf0>
    0x25fc9c0: add    rax,0x10
    0x25fc9c4: mov    QWORD PTR [rbx],rax
    0x25fc9c7: pop    rbx
    0x25fc9c8: ret
    */
    xp2::unimplemented(0x25fc9b0);
}

} // namespace xp2::GameEffects::Effects
