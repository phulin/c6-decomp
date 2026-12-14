#include "xp2/GameEffects/Effects/GameEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2434320
GameEffect::~GameEffect() {
    /* XP2 assembly
    0x2434320: ud2
    */
    xp2::unimplemented(0x2434320);
}

// XP2 pending 0x248d020
GameEffect::GameEffect() {
    /* XP2 assembly
    0x248d020: push   rbx
    0x248d021: mov    rbx,rdi
    0x248d024: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x248d029: mov    rax,QWORD PTR [rip+0x168b758]        # 3b18788 <vtable for GameEffects::Effects::GameEffect+0xd0d20>
    0x248d030: add    rax,0x10
    0x248d034: mov    QWORD PTR [rbx],rax
    0x248d037: pop    rbx
    0x248d038: ret
    */
    xp2::unimplemented(0x248d020);
}

} // namespace xp2::GameEffects::Effects
