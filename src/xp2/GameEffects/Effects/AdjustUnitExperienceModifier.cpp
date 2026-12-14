#include "xp2/GameEffects/Effects/AdjustUnitExperienceModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23575a0
const char * AdjustUnitExperienceModifier::GetTypeName() {
    /* XP2 assembly
    0x23575a0: lea    rax,[rip+0xabbb46]        # 2e130ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x163d>
    0x23575a7: ret
    */
    xp2::unimplemented(0x23575a0);
}

// XP2 pending 0x23575b0
void AdjustUnitExperienceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23575b0: ret
    */
    xp2::unimplemented(0x23575b0);
}

// XP2 pending 0x2432f50
AdjustUnitExperienceModifier::~AdjustUnitExperienceModifier() {
    /* XP2 assembly
    0x2432f50: push   rbx
    0x2432f51: mov    rbx,rdi
    0x2432f54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f59: mov    rdi,rbx
    0x2432f5c: pop    rbx
    0x2432f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2432f50);
}

// XP2 pending 0x24b87b0
AdjustUnitExperienceModifier::AdjustUnitExperienceModifier() {
    /* XP2 assembly
    0x24b87b0: push   rbx
    0x24b87b1: mov    rbx,rdi
    0x24b87b4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b87b9: mov    rax,QWORD PTR [rip+0x1659d40]        # 3b12500 <vtable for GameEffects::Effects::AdjustUnitExperienceModifier+0xcf9c8>
    0x24b87c0: add    rax,0x10
    0x24b87c4: mov    QWORD PTR [rbx],rax
    0x24b87c7: pop    rbx
    0x24b87c8: ret
    */
    xp2::unimplemented(0x24b87b0);
}

} // namespace xp2::GameEffects::Effects
