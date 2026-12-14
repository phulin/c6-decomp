#include "xp2/GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::CityBuildQueue::EventStream {

// XP2 pending 0x270cb10
Entry::Entry() {
    /* XP2 assembly
    0x270cb10: add    rdi,0x8
    0x270cb14: jmp    1e44520 <GameCore::Cache::City::BuildQueue::Values::Values()@plt>
    */
    xp2::unimplemented(0x270cb10);
}

// XP2 pending 0x270d4d0
Entry::~Entry() {
    /* XP2 assembly
    0x270d4d0: add    rdi,0x8
    0x270d4d4: jmp    1e7fb20 <GameCore::Cache::City::BuildQueue::Values::~Values()@plt>
    */
    xp2::unimplemented(0x270d4d0);
}

} // namespace xp2::GameCore::Cache::CityBuildQueue::EventStream
