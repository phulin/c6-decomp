#include "xp2/GameEffects/IGameInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2424970
IGameInterface::IGameInterface() {
    /* XP2 assembly
    0x2424970: mov    rax,QWORD PTR [rip+0x16f7229]        # 3b1bba0 <vtable for GameEffects::IGameInterface+0xab250>
    0x2424977: add    rax,0x10
    0x242497b: mov    QWORD PTR [rdi],rax
    0x242497e: ret
    */
    xp2::unimplemented(0x2424970);
}

} // namespace xp2::GameEffects
