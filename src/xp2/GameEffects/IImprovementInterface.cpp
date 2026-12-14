#include "xp2/GameEffects/IImprovementInterface.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x242fe20
IImprovementInterface::IImprovementInterface() {
    /* XP2 assembly
    0x242fe20: mov    rax,QWORD PTR [rip+0x16e6321]        # 3b16148 <vtable for GameEffects::IImprovementInterface+0xa5518>
    0x242fe27: add    rax,0x10
    0x242fe2b: mov    QWORD PTR [rdi],rax
    0x242fe2e: ret
    */
    xp2::unimplemented(0x242fe20);
}

} // namespace xp2::GameEffects
