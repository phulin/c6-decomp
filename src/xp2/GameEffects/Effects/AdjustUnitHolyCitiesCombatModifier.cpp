#include "xp2/GameEffects/Effects/AdjustUnitHolyCitiesCombatModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2358770
const char * AdjustUnitHolyCitiesCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x2358770: lea    rax,[rip+0xb40850]        # 2e98fc7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3897>
    0x2358777: ret
    */
    xp2::unimplemented(0x2358770);
}

// XP2 pending 0x2358780
void AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358780: ret
    */
    xp2::unimplemented(0x2358780);
}

// XP2 pending 0x2433160
AdjustUnitHolyCitiesCombatModifier::~AdjustUnitHolyCitiesCombatModifier() {
    /* XP2 assembly
    0x2433160: push   rbx
    0x2433161: mov    rbx,rdi
    0x2433164: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433169: mov    rdi,rbx
    0x243316c: pop    rbx
    0x243316d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433160);
}

// XP2 pending 0x24bd850
AdjustUnitHolyCitiesCombatModifier::AdjustUnitHolyCitiesCombatModifier() {
    /* XP2 assembly
    0x24bd850: push   rbx
    0x24bd851: mov    rbx,rdi
    0x24bd854: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bd859: mov    rax,QWORD PTR [rip+0x1652710]        # 3b0ff70 <vtable for GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier+0xccad8>
    0x24bd860: add    rax,0x10
    0x24bd864: mov    QWORD PTR [rbx],rax
    0x24bd867: pop    rbx
    0x24bd868: ret
    */
    xp2::unimplemented(0x24bd850);
}

} // namespace xp2::GameEffects::Effects
