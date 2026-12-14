#include "xp2/GameCore/AI/Operation/TeamRequirement.hpp"

namespace xp2::GameCore::AI::Operation {

// XP2 pending 0x2169d00
TeamRequirement::TeamRequirement() {
    /* XP2 assembly
    0x2169d00: pcmpeqd xmm0,xmm0
    0x2169d04: movdqu XMMWORD PTR [rdi],xmm0
    0x2169d08: movabs rax,0x3f80000000000000
    0x2169d12: mov    QWORD PTR [rdi+0x10],rax
    0x2169d16: mov    BYTE PTR [rdi+0x18],0x0
    0x2169d1a: ret
    */
    xp2::unimplemented(0x2169d00);
}

} // namespace xp2::GameCore::AI::Operation
