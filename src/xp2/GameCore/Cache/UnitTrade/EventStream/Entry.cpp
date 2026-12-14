#include "xp2/GameCore/Cache/UnitTrade/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::UnitTrade::EventStream {

// XP2 pending 0x280a600
Entry::Entry() {
    /* XP2 assembly
    0x280a600: add    rdi,0x8
    0x280a604: jmp    1fb3390 <GameCore::UnitTrade::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x280a600);
}

} // namespace xp2::GameCore::Cache::UnitTrade::EventStream
