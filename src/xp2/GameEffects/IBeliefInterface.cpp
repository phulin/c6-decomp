#include "xp2/GameEffects/IBeliefInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fbc0
IBeliefInterface::IBeliefInterface() {
    /* XP2 assembly
    0x242fbc0: mov    rax,QWORD PTR [rip+0x16e0751]        # 3b10318 <vtable for GameEffects::IBeliefInterface+0x9f7f8>
    0x242fbc7: add    rax,0x10
    0x242fbcb: mov    QWORD PTR [rdi],rax
    0x242fbce: ret
    */
    xp2::unimplemented(0x242fbc0);
}

} // namespace xp2::GameEffects
