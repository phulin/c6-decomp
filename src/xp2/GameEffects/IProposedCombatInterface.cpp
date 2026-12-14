#include "xp2/GameEffects/IProposedCombatInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242ff50
IProposedCombatInterface::IProposedCombatInterface() {
    /* XP2 assembly
    0x242ff50: mov    rax,QWORD PTR [rip+0x16e19b1]        # 3b11908 <vtable for GameEffects::IProposedCombatInterface+0xa0c70>
    0x242ff57: add    rax,0x10
    0x242ff5b: mov    QWORD PTR [rdi],rax
    0x242ff5e: ret
    */
    xp2::unimplemented(0x242ff50);
}

} // namespace xp2::GameEffects
