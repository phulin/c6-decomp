#include "xp2/GameEffects/Effects/GovernorEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x23adf00
bool GovernorEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    /* XP2 assembly
    0x23adf00: mov    al,0x1
    0x23adf02: ret
    */
    xp2::unimplemented(0x23adf00);
}

// XP2 pending 0x2436d00
GovernorEffect::~GovernorEffect() {
    /* XP2 assembly
    0x2436d00: ud2
    */
    xp2::unimplemented(0x2436d00);
}

// XP2 pending 0x25834f0
GovernorEffect::GovernorEffect() {
    /* XP2 assembly
    0x25834f0: push   rbx
    0x25834f1: mov    rbx,rdi
    0x25834f4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25834f9: mov    rax,QWORD PTR [rip+0x1584f90]        # 3b08490 <vtable for GameEffects::Effects::GovernorEffect+0xb3258>
    0x2583500: add    rax,0x10
    0x2583504: mov    QWORD PTR [rbx],rax
    0x2583507: pop    rbx
    0x2583508: ret
    */
    xp2::unimplemented(0x25834f0);
}

} // namespace xp2::GameEffects::Effects
