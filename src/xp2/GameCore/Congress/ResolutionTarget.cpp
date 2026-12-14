#include "xp2/GameCore/Congress/ResolutionTarget.hpp"

namespace xp2::GameCore::Congress {

// XP2 pending 0x2c61860
ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c61860: mov    rax,QWORD PTR [rip+0xeb6f49]        # 3b187b0 <vtable for GameCore::Congress::ResolutionTarget+0x2f118>
    0x2c61867: add    rax,0x10
    0x2c6186b: mov    QWORD PTR [rdi],rax
    0x2c6186e: ret
    */
    xp2::unimplemented(0x2c61860);
}

} // namespace xp2::GameCore::Congress
