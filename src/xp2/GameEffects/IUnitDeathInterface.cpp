#include "xp2/GameEffects/IUnitDeathInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2424a80
IUnitDeathInterface::IUnitDeathInterface() {
    /* XP2 assembly
    0x2424a80: mov    rax,QWORD PTR [rip+0x16f0f09]        # 3b15990 <vtable for GameEffects::IUnitDeathInterface+0xa4fc0>
    0x2424a87: add    rax,0x10
    0x2424a8b: mov    QWORD PTR [rdi],rax
    0x2424a8e: ret
    */
    xp2::unimplemented(0x2424a80);
}

} // namespace xp2::GameEffects
