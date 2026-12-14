#include "xp2/GameCore/Map/Feature/Eruption.hpp"

namespace xp2::GameCore::Map::Feature {

// XP2 pending 0x2dd9750
Eruption::Eruption() {
    /* XP2 assembly
    0x2dd9750: mov    QWORD PTR [rdi],0x0
    0x2dd9757: mov    DWORD PTR [rdi+0x8],0xffffffff
    0x2dd975e: ret
    */
    xp2::unimplemented(0x2dd9750);
}

} // namespace xp2::GameCore::Map::Feature
