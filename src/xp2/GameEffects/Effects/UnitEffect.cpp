#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2424860
UnitEffect::UnitEffect() {
    /* XP2 assembly
    0x2424860: push   rbx
    0x2424861: mov    rbx,rdi
    0x2424864: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2424869: mov    rax,QWORD PTR [rip+0x16f1c20]        # 3b16490 <vtable for GameEffects::Effects::UnitEffect+0xcba18>
    0x2424870: add    rax,0x10
    0x2424874: mov    QWORD PTR [rbx],rax
    0x2424877: pop    rbx
    0x2424878: ret
    */
    xp2::unimplemented(0x2424860);
}

// XP2 pending 0x2434e30
UnitEffect::~UnitEffect() {
    /* XP2 assembly
    0x2434e30: ud2
    */
    xp2::unimplemented(0x2434e30);
}

} // namespace xp2::GameEffects::Effects
