#include "xp2/GameCore/Cache/CityBuildings/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::CityBuildings::EventStream {

// XP2 pending 0x270f2d0
Entry::Entry() {
    /* XP2 assembly
    0x270f2d0: add    rdi,0x8
    0x270f2d4: jmp    1f125a0 <GameCore::Cache::City::Buildings::Values::Values()@plt>
    */
    xp2::unimplemented(0x270f2d0);
}

// XP2 pending 0x270fc90
Entry::~Entry() {
    /* XP2 assembly
    0x270fc90: add    rdi,0x8
    0x270fc94: jmp    1e115f0 <GameCore::Cache::City::Buildings::Values::~Values()@plt>
    */
    xp2::unimplemented(0x270fc90);
}

} // namespace xp2::GameCore::Cache::CityBuildings::EventStream
