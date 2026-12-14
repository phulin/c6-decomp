#include "xp2/GameEffects/Effects/AdjustAllGreatWorksYieldsModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cd3b0
const char * AdjustAllGreatWorksYieldsModifier::GetTypeName() {
    /* XP2 assembly
    0x23cd3b0: lea    rax,[rip+0xad4cb9]        # 2ea2070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc940>
    0x23cd3b7: ret
    */
    xp2::unimplemented(0x23cd3b0);
}

// XP2 pending 0x23cd3c0
void AdjustAllGreatWorksYieldsModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd3c0: ret
    */
    xp2::unimplemented(0x23cd3c0);
}

// XP2 pending 0x24373c0
AdjustAllGreatWorksYieldsModifier::~AdjustAllGreatWorksYieldsModifier() {
    /* XP2 assembly
    0x24373c0: push   rbx
    0x24373c1: mov    rbx,rdi
    0x24373c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24373c9: mov    rdi,rbx
    0x24373cc: pop    rbx
    0x24373cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24373c0);
}

// XP2 pending 0x25e4940
AdjustAllGreatWorksYieldsModifier::AdjustAllGreatWorksYieldsModifier() {
    /* XP2 assembly
    0x25e4940: push   rbx
    0x25e4941: mov    rbx,rdi
    0x25e4944: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e4949: mov    rax,QWORD PTR [rip+0x1522b80]        # 3b074d0 <vtable for GameEffects::Effects::AdjustAllGreatWorksYieldsModifier+0xaf4d8>
    0x25e4950: add    rax,0x10
    0x25e4954: mov    QWORD PTR [rbx],rax
    0x25e4957: pop    rbx
    0x25e4958: ret
    */
    xp2::unimplemented(0x25e4940);
}

} // namespace xp2::GameEffects::Effects
