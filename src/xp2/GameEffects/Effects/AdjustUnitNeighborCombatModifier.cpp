#include "xp2/GameEffects/Effects/AdjustUnitNeighborCombatModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359b50
const char * AdjustUnitNeighborCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x2359b50: lea    rax,[rip+0xb3f704]        # 2e9925b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3b2b>
    0x2359b57: ret
    */
    xp2::unimplemented(0x2359b50);
}

// XP2 pending 0x2359b60
void AdjustUnitNeighborCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359b60: ret
    */
    xp2::unimplemented(0x2359b60);
}

// XP2 pending 0x24333c0
AdjustUnitNeighborCombatModifier::~AdjustUnitNeighborCombatModifier() {
    /* XP2 assembly
    0x24333c0: push   rbx
    0x24333c1: mov    rbx,rdi
    0x24333c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24333c9: mov    rdi,rbx
    0x24333cc: pop    rbx
    0x24333cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24333c0);
}

// XP2 pending 0x24c2e60
AdjustUnitNeighborCombatModifier::AdjustUnitNeighborCombatModifier() {
    /* XP2 assembly
    0x24c2e60: push   rbx
    0x24c2e61: mov    rbx,rdi
    0x24c2e64: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c2e69: mov    rax,QWORD PTR [rip+0x165ba08]        # 3b1e878 <vtable for GameEffects::Effects::AdjustUnitNeighborCombatModifier+0xda9e0>
    0x24c2e70: add    rax,0x10
    0x24c2e74: mov    QWORD PTR [rbx],rax
    0x24c2e77: pop    rbx
    0x24c2e78: ret
    */
    xp2::unimplemented(0x24c2e60);
}

} // namespace xp2::GameEffects::Effects
