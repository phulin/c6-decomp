#include "xp2/GameEffects/Effects/AdjustUnitStrengthReductionForDamageModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x235b770
const char * AdjustUnitStrengthReductionForDamageModifier::GetTypeName() {
    /* XP2 assembly
    0x235b770: lea    rax,[rip+0xab7c0c]        # 2e13383 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x18d3>
    0x235b777: ret
    */
    xp2::unimplemented(0x235b770);
}

// XP2 pending 0x235b780
void AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235b780: ret
    */
    xp2::unimplemented(0x235b780);
}

// XP2 pending 0x2433730
AdjustUnitStrengthReductionForDamageModifier::~AdjustUnitStrengthReductionForDamageModifier() {
    /* XP2 assembly
    0x2433730: push   rbx
    0x2433731: mov    rbx,rdi
    0x2433734: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433739: mov    rdi,rbx
    0x243373c: pop    rbx
    0x243373d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2433730);
}

// XP2 pending 0x24c9b10
AdjustUnitStrengthReductionForDamageModifier::AdjustUnitStrengthReductionForDamageModifier() {
    /* XP2 assembly
    0x24c9b10: push   rbx
    0x24c9b11: mov    rbx,rdi
    0x24c9b14: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c9b19: mov    rax,QWORD PTR [rip+0x16468a8]        # 3b103c8 <vtable for GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier+0xcb8c0>
    0x24c9b20: add    rax,0x10
    0x24c9b24: mov    QWORD PTR [rbx],rax
    0x24c9b27: pop    rbx
    0x24c9b28: ret
    */
    xp2::unimplemented(0x24c9b10);
}

} // namespace xp2::GameEffects::Effects
