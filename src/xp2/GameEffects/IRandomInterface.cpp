#include "xp2/GameEffects/IRandomInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2424990
IRandomInterface::IRandomInterface() {
    /* XP2 assembly
    0x2424990: mov    rax,QWORD PTR [rip+0x16f3299]        # 3b17c30 <vtable for GameEffects::IRandomInterface+0xa7290>
    0x2424997: add    rax,0x10
    0x242499b: mov    QWORD PTR [rdi],rax
    0x242499e: ret
    */
    xp2::unimplemented(0x2424990);
}

} // namespace xp2::GameEffects
