#include "xp2/GameCore/Cache/PlayerResources/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::PlayerResources::EventStream {

// XP2 pending 0x27e93c0
Entry::Entry() {
    /* XP2 assembly
    0x27e93c0: add    rdi,0x8
    0x27e93c4: jmp    1e24a20 <GameCore::Cache::Player::Resources::Values::Values()@plt>
    */
    xp2::unimplemented(0x27e93c0);
}

// XP2 pending 0x27e9d80
Entry::~Entry() {
    /* XP2 assembly
    0x27e9d80: add    rdi,0x8
    0x27e9d84: jmp    1e4bf50 <GameCore::Cache::Player::Resources::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27e9d80);
}

} // namespace xp2::GameCore::Cache::PlayerResources::EventStream
