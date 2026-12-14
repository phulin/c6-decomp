#include "xp2/GameEffects/Effects/AdjustGreatWorkObjectTourismModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23d13b0
const char * AdjustGreatWorkObjectTourismModifier::GetTypeName() {
    /* XP2 assembly
    0x23d13b0: lea    rax,[rip+0xad1801]        # 2ea2bb8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd488>
    0x23d13b7: ret
    */
    xp2::unimplemented(0x23d13b0);
}

// XP2 pending 0x23d13c0
void AdjustGreatWorkObjectTourismModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d13c0: ret
    */
    xp2::unimplemented(0x23d13c0);
}

// XP2 pending 0x2437a60
AdjustGreatWorkObjectTourismModifier::~AdjustGreatWorkObjectTourismModifier() {
    /* XP2 assembly
    0x2437a60: push   rbx
    0x2437a61: mov    rbx,rdi
    0x2437a64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437a69: mov    rdi,rbx
    0x2437a6c: pop    rbx
    0x2437a6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2437a60);
}

// XP2 pending 0x25f5870
AdjustGreatWorkObjectTourismModifier::AdjustGreatWorkObjectTourismModifier() {
    /* XP2 assembly
    0x25f5870: push   rbx
    0x25f5871: mov    rbx,rdi
    0x25f5874: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f5879: mov    rax,QWORD PTR [rip+0x1522048]        # 3b178c8 <vtable for GameEffects::Effects::AdjustGreatWorkObjectTourismModifier+0xbd9c0>
    0x25f5880: add    rax,0x10
    0x25f5884: mov    QWORD PTR [rbx],rax
    0x25f5887: pop    rbx
    0x25f5888: ret
    */
    xp2::unimplemented(0x25f5870);
}

} // namespace xp2::GameEffects::Effects
