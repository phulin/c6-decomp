#include "xp2/GameEffects/IPlotInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2424980
IPlotInterface::IPlotInterface() {
    /* XP2 assembly
    0x2424980: mov    rax,QWORD PTR [rip+0x16f42a1]        # 3b18c28 <vtable for GameEffects::IPlotInterface+0xa82b8>
    0x2424987: add    rax,0x10
    0x242498b: mov    QWORD PTR [rdi],rax
    0x242498e: ret
    */
    xp2::unimplemented(0x2424980);
}

} // namespace xp2::GameEffects
