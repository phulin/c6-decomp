#include "xp2/GameCore/Cache/GameReligion/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::GameReligion::EventStream {

// XP2 pending 0x2768e20
Entry::Entry() {
    /* XP2 assembly
    0x2768e20: jmp    1f89e20 <GameCore::Cache::Game::Religion::Values::Values()@plt>
    */
    xp2::unimplemented(0x2768e20);
}

// XP2 pending 0x27697e0
Entry::~Entry() {
    /* XP2 assembly
    0x27697e0: jmp    1fb5850 <GameCore::Cache::Game::Religion::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27697e0);
}

} // namespace xp2::GameCore::Cache::GameReligion::EventStream
