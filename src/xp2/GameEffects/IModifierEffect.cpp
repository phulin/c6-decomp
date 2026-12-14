#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2423800
IModifierEffect::IModifierEffect() {
    /* XP2 assembly
    0x2423800: mov    rax,QWORD PTR [rip+0x16f71f1]        # 3b1a9f8 <vtable for GameEffects::IModifierEffect+0xaa110>
    0x2423807: add    rax,0x10
    0x242380b: mov    QWORD PTR [rdi],rax
    0x242380e: ret
    */
    xp2::unimplemented(0x2423800);
}

} // namespace xp2::GameEffects
