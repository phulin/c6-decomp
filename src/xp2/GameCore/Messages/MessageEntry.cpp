#include "xp2/GameCore/Messages/MessageEntry.hpp"

namespace xp2::GameCore::Messages {

// XP2 pending 0x2d25470
MessageEntry::~MessageEntry() {
    /* XP2 assembly
    0x2d25470: add    rdi,0x8
    0x2d25474: jmp    1e3e630 <eastl::vector<unsigned char, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x2d25470);
}

} // namespace xp2::GameCore::Messages
