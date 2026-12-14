#include "xp2/GameEffects/IEmergencyInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fd10
IEmergencyInterface::IEmergencyInterface() {
    /* XP2 assembly
    0x242fd10: mov    rax,QWORD PTR [rip+0x16ef1a1]        # 3b1eeb8 <vtable for GameEffects::IEmergencyInterface+0xae2d0>
    0x242fd17: add    rax,0x10
    0x242fd1b: mov    QWORD PTR [rdi],rax
    0x242fd1e: ret
    */
    xp2::unimplemented(0x242fd10);
}

} // namespace xp2::GameEffects
