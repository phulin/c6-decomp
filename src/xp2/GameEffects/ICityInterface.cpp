#include "xp2/GameEffects/ICityInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fc20
ICityInterface::ICityInterface() {
    /* XP2 assembly
    0x242fc20: mov    rax,QWORD PTR [rip+0x16f0309]        # 3b1ff30 <vtable for GameEffects::ICityInterface+0xaf3e0>
    0x242fc27: add    rax,0x10
    0x242fc2b: mov    QWORD PTR [rdi],rax
    0x242fc2e: ret
    */
    xp2::unimplemented(0x242fc20);
}

} // namespace xp2::GameEffects
