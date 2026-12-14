#include "xp2/GameCore/Game/Gossip/RockConcertData.hpp"

namespace xp2::GameCore::Game::Gossip {

// XP2 pending 0x29cbff0
RockConcertData::RockConcertData() {
    /* XP2 assembly
    0x29cbff0: add    rdi,0x8
    0x29cbff4: jmp    1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    */
    xp2::unimplemented(0x29cbff0);
}

// XP2 pending 0x29cc0a0
RockConcertData::~RockConcertData() {
    /* XP2 assembly
    0x29cc0a0: add    rdi,0x8
    0x29cc0a4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    xp2::unimplemented(0x29cc0a0);
}

} // namespace xp2::GameCore::Game::Gossip
