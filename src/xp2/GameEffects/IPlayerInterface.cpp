#include "xp2/GameEffects/IPlayerInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fc30
IPlayerInterface::IPlayerInterface() {
    /* XP2 assembly
    0x242fc30: mov    rax,QWORD PTR [rip+0x16d9be1]        # 3b09818 <vtable for GameEffects::IPlayerInterface+0x98ca0>
    0x242fc37: add    rax,0x10
    0x242fc3b: mov    QWORD PTR [rdi],rax
    0x242fc3e: ret
    */
    xp2::unimplemented(0x242fc30);
}

} // namespace xp2::GameEffects
