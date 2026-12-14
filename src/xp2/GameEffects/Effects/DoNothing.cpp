#include "xp2/GameEffects/Effects/DoNothing.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2327d80
void DoNothing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2327d80: ret
    */
    xp2::unimplemented(0x2327d80);
}

// XP2 pending 0x2430a40
DoNothing::~DoNothing() {
    /* XP2 assembly
    0x2430a40: push   rbx
    0x2430a41: mov    rbx,rdi
    0x2430a44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430a49: mov    rdi,rbx
    0x2430a4c: pop    rbx
    0x2430a4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430a40);
}

// XP2 pending 0x243fdf0
DoNothing::DoNothing() {
    /* XP2 assembly
    0x243fdf0: push   rbx
    0x243fdf1: mov    rbx,rdi
    0x243fdf4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x243fdf9: mov    rax,QWORD PTR [rip+0x16e1070]        # 3b20e70 <vtable for GameEffects::Effects::DoNothing+0xe8758>
    0x243fe00: add    rax,0x10
    0x243fe04: mov    QWORD PTR [rbx],rax
    0x243fe07: pop    rbx
    0x243fe08: ret
    */
    xp2::unimplemented(0x243fdf0);
}

} // namespace xp2::GameEffects::Effects
