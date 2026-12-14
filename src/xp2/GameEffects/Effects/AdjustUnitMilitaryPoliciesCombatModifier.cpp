#include "xp2/GameEffects/Effects/AdjustUnitMilitaryPoliciesCombatModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23597f0
const char * AdjustUnitMilitaryPoliciesCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x23597f0: lea    rax,[rip+0xb3f9fc]        # 2e991f3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ac3>
    0x23597f7: ret
    */
    xp2::unimplemented(0x23597f0);
}

// XP2 pending 0x2359800
void AdjustUnitMilitaryPoliciesCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359800: ret
    */
    xp2::unimplemented(0x2359800);
}

// XP2 pending 0x2433310
AdjustUnitMilitaryPoliciesCombatModifier::~AdjustUnitMilitaryPoliciesCombatModifier() {
    /* XP2 assembly
    0x2433310: push   rbx
    0x2433311: mov    rbx,rdi
    0x2433314: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433319: mov    rdi,rbx
    0x243331c: pop    rbx
    0x243331d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433310);
}

// XP2 pending 0x24c18e0
AdjustUnitMilitaryPoliciesCombatModifier::AdjustUnitMilitaryPoliciesCombatModifier() {
    /* XP2 assembly
    0x24c18e0: push   rbx
    0x24c18e1: mov    rbx,rdi
    0x24c18e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c18e9: mov    rax,QWORD PTR [rip+0x1652b38]        # 3b14428 <vtable for GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier+0xd0810>
    0x24c18f0: add    rax,0x10
    0x24c18f4: mov    QWORD PTR [rbx],rax
    0x24c18f7: pop    rbx
    0x24c18f8: ret
    */
    xp2::unimplemented(0x24c18e0);
}

} // namespace xp2::GameEffects::Effects
