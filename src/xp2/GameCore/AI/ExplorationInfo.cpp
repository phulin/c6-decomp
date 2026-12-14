#include "xp2/GameCore/AI/ExplorationInfo.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21ac7e0
ExplorationInfo::ExplorationInfo(unsigned int cells) {
    /* XP2 assembly
    0x21ac7e0: mov    DWORD PTR [rdi],esi
    0x21ac7e2: mov    QWORD PTR [rdi+0x4],0x0
    0x21ac7ea: ret
    */
    xp2::unimplemented(0x21ac7e0);
}

} // namespace xp2::GameCore::AI
