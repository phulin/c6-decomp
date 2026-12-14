#include "xp2/GameCore/AI/CollectionIndexData.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20e8bd0
CollectionIndexData::CollectionIndexData() {
    /* XP2 assembly
    0x20e8bd0: mov    BYTE PTR [rdi],0x0
    0x20e8bd3: mov    QWORD PTR [rdi+0x4],0x0
    0x20e8bdb: mov    DWORD PTR [rdi+0xc],0x0
    0x20e8be2: ret
    */
    xp2::unimplemented(0x20e8bd0);
}

} // namespace xp2::GameCore::AI
