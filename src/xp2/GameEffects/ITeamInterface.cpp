#include "xp2/GameEffects/ITeamInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fc40
ITeamInterface::ITeamInterface() {
    /* XP2 assembly
    0x242fc40: mov    rax,QWORD PTR [rip+0x16eac61]        # 3b1a8a8 <vtable for GameEffects::ITeamInterface+0xa9d08>
    0x242fc47: add    rax,0x10
    0x242fc4b: mov    QWORD PTR [rdi],rax
    0x242fc4e: ret
    */
    xp2::unimplemented(0x242fc40);
}

} // namespace xp2::GameEffects
