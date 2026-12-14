#include "xp2/GameCore/Player/ResourceSourceSummary.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2b74ac0
ResourceSourceSummary::ResourceSourceSummary() {
    /* XP2 assembly
    0x2b74ac0: mov    eax,0xffffffff
    0x2b74ac5: mov    QWORD PTR [rdi],rax
    0x2b74ac8: mov    BYTE PTR [rdi+0x8],0x0
    0x2b74acc: ret
    */
    xp2::unimplemented(0x2b74ac0);
}

} // namespace xp2::GameCore::Player
