#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

// XP2 pending 0x2434d00
PlayerEffect::~PlayerEffect() {
    /* XP2 assembly
    0x2434d00: ud2
    */
    xp2::unimplemented(0x2434d00);
}

// XP2 pending 0x2468a90
PlayerEffect::PlayerEffect() {
    /* XP2 assembly
    0x2468a90: push   rbx
    0x2468a91: mov    rbx,rdi
    0x2468a94: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2468a99: mov    rax,QWORD PTR [rip+0x16b4048]        # 3b1cae8 <vtable for GameEffects::Effects::PlayerEffect+0xd24b0>
    0x2468aa0: add    rax,0x10
    0x2468aa4: mov    QWORD PTR [rbx],rax
    0x2468aa7: pop    rbx
    0x2468aa8: ret
    */
    xp2::unimplemented(0x2468a90);
}

} // namespace xp2::GameEffects::Effects
