#include "xp2/GameEffects/IAllianceInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fb80
IAllianceInterface::IAllianceInterface() {
    /* XP2 assembly
    0x242fb80: mov    rax,QWORD PTR [rip+0x16e74b9]        # 3b17040 <vtable for GameEffects::IAllianceInterface+0xa6538>
    0x242fb87: add    rax,0x10
    0x242fb8b: mov    QWORD PTR [rdi],rax
    0x242fb8e: ret
    */
    xp2::unimplemented(0x242fb80);
}

} // namespace xp2::GameEffects
