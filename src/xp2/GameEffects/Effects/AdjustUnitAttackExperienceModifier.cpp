#include "xp2/GameEffects/Effects/AdjustUnitAttackExperienceModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23553f0
const char * AdjustUnitAttackExperienceModifier::GetTypeName() {
    /* XP2 assembly
    0x23553f0: lea    rax,[rip+0xb43654]        # 2e98a4b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x331b>
    0x23553f7: ret
    */
    xp2::unimplemented(0x23553f0);
}

// XP2 pending 0x2355400
void AdjustUnitAttackExperienceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355400: ret
    */
    xp2::unimplemented(0x2355400);
}

// XP2 pending 0x2432bb0
AdjustUnitAttackExperienceModifier::~AdjustUnitAttackExperienceModifier() {
    /* XP2 assembly
    0x2432bb0: push   rbx
    0x2432bb1: mov    rbx,rdi
    0x2432bb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432bb9: mov    rdi,rbx
    0x2432bbc: pop    rbx
    0x2432bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432bb0);
}

// XP2 pending 0x24b0be0
AdjustUnitAttackExperienceModifier::AdjustUnitAttackExperienceModifier() {
    /* XP2 assembly
    0x24b0be0: push   rbx
    0x24b0be1: mov    rbx,rdi
    0x24b0be4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b0be9: mov    rax,QWORD PTR [rip+0x1665968]        # 3b16558 <vtable for GameEffects::Effects::AdjustUnitAttackExperienceModifier+0xd4880>
    0x24b0bf0: add    rax,0x10
    0x24b0bf4: mov    QWORD PTR [rbx],rax
    0x24b0bf7: pop    rbx
    0x24b0bf8: ret
    */
    xp2::unimplemented(0x24b0be0);
}

} // namespace xp2::GameEffects::Effects
