#include "xp2/GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::UnitRockBand::EventStream {

// XP2 pending 0x2808b30
Entry::Entry() {
    /* XP2 assembly
    0x2808b30: add    rdi,0x8
    0x2808b34: jmp    1f64c50 <GameCore::UnitRockBand::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x2808b30);
}

} // namespace xp2::GameCore::Cache::UnitRockBand::EventStream
