#include "xp2/GameCore/Cache/GameNationalParks/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::GameNationalParks::EventStream {

// XP2 pending 0x2765c30
Entry::Entry() {
    /* XP2 assembly
    0x2765c30: jmp    1f33ac0 <GameCore::Cache::Game::NationalParks::Values::Values()@plt>
    */
    xp2::unimplemented(0x2765c30);
}

// XP2 pending 0x27665f0
Entry::~Entry() {
    /* XP2 assembly
    0x27665f0: jmp    1f2d520 <GameCore::Cache::Game::NationalParks::Values::~Values()@plt>
    */
    xp2::unimplemented(0x27665f0);
}

} // namespace xp2::GameCore::Cache::GameNationalParks::EventStream
