#include "xp2/GameEffects/Effects/AdjustUnitPerLuxuryAttackModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2359f70
const char * AdjustUnitPerLuxuryAttackModifier::GetTypeName() {
    /* XP2 assembly
    0x2359f70: lea    rax,[rip+0xb3f37b]        # 2e992f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3bc2>
    0x2359f77: ret
    */
    xp2::unimplemented(0x2359f70);
}

// XP2 pending 0x2359f80
void AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359f80: ret
    */
    xp2::unimplemented(0x2359f80);
}

// XP2 pending 0x2433490
AdjustUnitPerLuxuryAttackModifier::~AdjustUnitPerLuxuryAttackModifier() {
    /* XP2 assembly
    0x2433490: push   rbx
    0x2433491: mov    rbx,rdi
    0x2433494: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433499: mov    rdi,rbx
    0x243349c: pop    rbx
    0x243349d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433490);
}

// XP2 pending 0x24c4940
AdjustUnitPerLuxuryAttackModifier::AdjustUnitPerLuxuryAttackModifier() {
    /* XP2 assembly
    0x24c4940: push   rbx
    0x24c4941: mov    rbx,rdi
    0x24c4944: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c4949: mov    rax,QWORD PTR [rip+0x164c880]        # 3b111d0 <vtable for GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier+0xcd018>
    0x24c4950: add    rax,0x10
    0x24c4954: mov    QWORD PTR [rbx],rax
    0x24c4957: pop    rbx
    0x24c4958: ret
    */
    xp2::unimplemented(0x24c4940);
}

} // namespace xp2::GameEffects::Effects
