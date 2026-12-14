#include "xp2/GameCore/Cache/UnitExperience/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::UnitExperience::EventStream {

// XP2 pending 0x2802050
Entry::Entry() {
    /* XP2 assembly
    0x2802050: add    rdi,0x8
    0x2802054: jmp    1e99110 <GameCore::Cache::Unit::Experience::Values::Values()@plt>
    */
    xp2::unimplemented(0x2802050);
}

// XP2 pending 0x2802a10
Entry::~Entry() {
    /* XP2 assembly
    0x2802a10: add    rdi,0x8
    0x2802a14: jmp    1e16c60 <GameCore::Cache::Unit::Experience::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2802a10);
}

} // namespace xp2::GameCore::Cache::UnitExperience::EventStream
