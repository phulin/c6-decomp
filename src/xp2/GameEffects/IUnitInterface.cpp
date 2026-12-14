#include "xp2/GameEffects/IUnitInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x24300f0
IUnitInterface::IUnitInterface() {
    /* XP2 assembly
    0x24300f0: mov    rax,QWORD PTR [rip+0x16e2859]        # 3b12950 <vtable for GameEffects::IUnitInterface+0xa1c98>
    0x24300f7: add    rax,0x10
    0x24300fb: mov    QWORD PTR [rdi],rax
    0x24300fe: ret
    */
    xp2::unimplemented(0x24300f0);
}

} // namespace xp2::GameEffects
