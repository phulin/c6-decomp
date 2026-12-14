#include "xp2/GameEffects/Effects/AdjustAllGreatWorksTourismModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23cd2d0
const char * AdjustAllGreatWorksTourismModifier::GetTypeName() {
    /* XP2 assembly
    0x23cd2d0: lea    rax,[rip+0xad4d6a]        # 2ea2041 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc911>
    0x23cd2d7: ret
    */
    xp2::unimplemented(0x23cd2d0);
}

// XP2 pending 0x23cd2e0
void AdjustAllGreatWorksTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd2e0: ret
    */
    xp2::unimplemented(0x23cd2e0);
}

// XP2 pending 0x24373a0
AdjustAllGreatWorksTourismModifier::~AdjustAllGreatWorksTourismModifier() {
    /* XP2 assembly
    0x24373a0: push   rbx
    0x24373a1: mov    rbx,rdi
    0x24373a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24373a9: mov    rdi,rbx
    0x24373ac: pop    rbx
    0x24373ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x24373a0);
}

// XP2 pending 0x25e43e0
AdjustAllGreatWorksTourismModifier::AdjustAllGreatWorksTourismModifier() {
    /* XP2 assembly
    0x25e43e0: push   rbx
    0x25e43e1: mov    rbx,rdi
    0x25e43e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e43e9: mov    rax,QWORD PTR [rip+0x15262a0]        # 3b0a690 <vtable for GameEffects::Effects::AdjustAllGreatWorksTourismModifier+0xb2738>
    0x25e43f0: add    rax,0x10
    0x25e43f4: mov    QWORD PTR [rbx],rax
    0x25e43f7: pop    rbx
    0x25e43f8: ret
    */
    xp2::unimplemented(0x25e43e0);
}

} // namespace xp2::GameEffects::Effects
