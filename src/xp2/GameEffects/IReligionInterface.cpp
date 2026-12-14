#include "xp2/GameEffects/IReligionInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fbd0
IReligionInterface::IReligionInterface() {
    /* XP2 assembly
    0x242fbd0: mov    rax,QWORD PTR [rip+0x16dc2e1]        # 3b0beb8 <vtable for GameEffects::IReligionInterface+0x9b380>
    0x242fbd7: add    rax,0x10
    0x242fbdb: mov    QWORD PTR [rdi],rax
    0x242fbde: ret
    */
    xp2::unimplemented(0x242fbd0);
}

} // namespace xp2::GameEffects
