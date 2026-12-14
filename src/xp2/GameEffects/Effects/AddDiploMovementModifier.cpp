#include "xp2/GameEffects/Effects/AddDiploMovementModifier.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23a0e50
const char * AddDiploMovementModifier::GetTypeName() {
    /* XP2 assembly
    0x23a0e50: lea    rax,[rip+0xafcd97]        # 2e9dbee <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x84be>
    0x23a0e57: ret
    */
    xp2::unimplemented(0x23a0e50);
}

// XP2 pending 0x23a0e60
void AddDiploMovementModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a0e60: ret
    */
    xp2::unimplemented(0x23a0e60);
}

// XP2 pending 0x2435790
AddDiploMovementModifier::~AddDiploMovementModifier() {
    /* XP2 assembly
    0x2435790: push   rbx
    0x2435791: mov    rbx,rdi
    0x2435794: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435799: mov    rdi,rbx
    0x243579c: pop    rbx
    0x243579d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2435790);
}

// XP2 pending 0x25726c0
AddDiploMovementModifier::AddDiploMovementModifier() {
    /* XP2 assembly
    0x25726c0: push   rbx
    0x25726c1: mov    rbx,rdi
    0x25726c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25726c9: mov    rax,QWORD PTR [rip+0x159ef80]        # 3b11650 <vtable for GameEffects::Effects::AddDiploMovementModifier+0xc1a58>
    0x25726d0: add    rax,0x10
    0x25726d4: mov    QWORD PTR [rbx],rax
    0x25726d7: pop    rbx
    0x25726d8: ret
    */
    xp2::unimplemented(0x25726c0);
}

} // namespace xp2::GameEffects::Effects
