#include "xp2/GameCore/Events/EventData.hpp"

namespace xp2::GameCore::Events {

// XP2 pending 0x27248c0
EventData::EventData(unsigned int hWantType) {
    /* XP2 assembly
    0x27248c0: mov    DWORD PTR [rdi],esi
    0x27248c2: ret
    */
    xp2::unimplemented(0x27248c0);
}

} // namespace xp2::GameCore::Events
