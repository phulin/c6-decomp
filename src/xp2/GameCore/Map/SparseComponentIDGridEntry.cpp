#include "xp2/GameCore/Map/SparseComponentIDGridEntry.hpp"

namespace xp2::GameCore::Map {

// XP2 pending 0x2a4f050
SparseComponentIDGridEntry::SparseComponentIDGridEntry(unsigned int uiID, GameCore::Map::SparseComponentIDGrid * pkGrid) {
    /* XP2 assembly
    0x2a4f050: mov    DWORD PTR [rdi],esi
    0x2a4f052: mov    QWORD PTR [rdi+0x8],rdx
    0x2a4f056: ret
    */
    xp2::unimplemented(0x2a4f050);
}

} // namespace xp2::GameCore::Map
