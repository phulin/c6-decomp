#include "xp2/GameEffects/Effects/AddDiploCombatModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a0b40
const char * AddDiploCombatModifier::GetTypeName() {
    /* XP2 assembly
    0x23a0b40: lea    rax,[rip+0xafcfaf]        # 2e9daf6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x83c6>
    0x23a0b47: ret
    */
    xp2::unimplemented(0x23a0b40);
}

// XP2 pending 0x23a0b50
void AddDiploCombatModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a0b50: ret
    */
    xp2::unimplemented(0x23a0b50);
}

// XP2 pending 0x2435770
AddDiploCombatModifier::~AddDiploCombatModifier() {
    /* XP2 assembly
    0x2435770: push   rbx
    0x2435771: mov    rbx,rdi
    0x2435774: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435779: mov    rdi,rbx
    0x243577c: pop    rbx
    0x243577d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435770);
}

// XP2 pending 0x2572160
AddDiploCombatModifier::AddDiploCombatModifier() {
    /* XP2 assembly
    0x2572160: push   rbx
    0x2572161: mov    rbx,rdi
    0x2572164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2572169: mov    rax,QWORD PTR [rip+0x159d060]        # 3b0f1d0 <vtable for GameEffects::Effects::AddDiploCombatModifier+0xbf678>
    0x2572170: add    rax,0x10
    0x2572174: mov    QWORD PTR [rbx],rax
    0x2572177: pop    rbx
    0x2572178: ret
    */
    xp2::unimplemented(0x2572160);
}

} // namespace xp2::GameEffects::Effects
