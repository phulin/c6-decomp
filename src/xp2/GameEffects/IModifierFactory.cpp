#include "xp2/GameEffects/IModifierFactory.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x241b720
IModifierFactory::IModifierFactory() {
    /* XP2 assembly
    0x241b720: mov    rax,QWORD PTR [rip+0x16f8b99]        # 3b142c0 <vtable for GameEffects::IModifierFactory+0xa42b8>
    0x241b727: add    rax,0x10
    0x241b72b: mov    QWORD PTR [rdi],rax
    0x241b72e: ret
    */
    xp2::unimplemented(0x241b720);
}

// XP2 pending 0x2430a60
// XP2 pending 0x2438fb0
IModifierFactory::~IModifierFactory() {
    /* XP2 assembly
    0x2430a60: ret
    */
    /* XP2 assembly
    0x2438fb0: ud2
    */
    xp2::unimplemented(0x2430a60);
}

} // namespace xp2::GameEffects
