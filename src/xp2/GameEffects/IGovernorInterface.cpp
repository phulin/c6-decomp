#include "xp2/GameEffects/IGovernorInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fd80
IGovernorInterface::IGovernorInterface() {
    /* XP2 assembly
    0x242fd80: mov    rax,QWORD PTR [rip+0x16ebb41]        # 3b1b8c8 <vtable for GameEffects::IGovernorInterface+0xaacc8>
    0x242fd87: add    rax,0x10
    0x242fd8b: mov    QWORD PTR [rdi],rax
    0x242fd8e: ret
    */
    xp2::unimplemented(0x242fd80);
}

} // namespace xp2::GameEffects
