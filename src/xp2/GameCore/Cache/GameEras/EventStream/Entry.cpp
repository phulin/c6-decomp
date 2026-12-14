#include "xp2/GameCore/Cache/GameEras/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::GameEras::EventStream {

// XP2 pending 0x274dca0
Entry::Entry() {
    /* XP2 assembly
    0x274dca0: jmp    1fa7a30 <GameCore::Cache::Game::Eras::Values::Values()@plt>
    */
    xp2::unimplemented(0x274dca0);
}

// XP2 pending 0x274e660
Entry::~Entry() {
    /* XP2 assembly
    0x274e660: jmp    1f3b3e0 <GameCore::Cache::Game::Eras::Values::~Values()@plt>
    */
    xp2::unimplemented(0x274e660);
}

} // namespace xp2::GameCore::Cache::GameEras::EventStream
