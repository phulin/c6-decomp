#include "xp2/GameEffects/IPlotYieldsInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fed0
IPlotYieldsInterface::IPlotYieldsInterface() {
    /* XP2 assembly
    0x242fed0: mov    rax,QWORD PTR [rip+0x16e94d1]        # 3b193a8 <vtable for GameEffects::IPlotYieldsInterface+0xa8760>
    0x242fed7: add    rax,0x10
    0x242fedb: mov    QWORD PTR [rdi],rax
    0x242fede: ret
    */
    xp2::unimplemented(0x242fed0);
}

} // namespace xp2::GameEffects
