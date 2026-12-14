#include "xp2/GameCore/Events/CacheEventStreamID.hpp"

namespace xp2::GameCore::Events {

// XP2 pending 0x2707010
CacheEventStreamID::CacheEventStreamID(unsigned int hTypeIn, unsigned int uiIDIn) {
    /* XP2 assembly
    0x2707010: mov    DWORD PTR [rdi],esi
    0x2707012: mov    DWORD PTR [rdi+0x4],edx
    0x2707015: ret
    */
    xp2::unimplemented(0x2707010);
}

} // namespace xp2::GameCore::Events
