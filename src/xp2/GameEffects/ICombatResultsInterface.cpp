#include "xp2/GameEffects/ICombatResultsInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2424a70
ICombatResultsInterface::ICombatResultsInterface() {
    /* XP2 assembly
    0x2424a70: mov    rax,QWORD PTR [rip+0x16f4789]        # 3b19200 <vtable for GameEffects::ICombatResultsInterface+0xa8848>
    0x2424a77: add    rax,0x10
    0x2424a7b: mov    QWORD PTR [rdi],rax
    0x2424a7e: ret
    */
    xp2::unimplemented(0x2424a70);
}

} // namespace xp2::GameEffects
