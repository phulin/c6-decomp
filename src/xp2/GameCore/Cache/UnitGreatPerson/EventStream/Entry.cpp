#include "xp2/GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::UnitGreatPerson::EventStream {

// XP2 pending 0x2803e60
Entry::Entry() {
    /* XP2 assembly
    0x2803e60: add    rdi,0x8
    0x2803e64: jmp    1edd150 <GameCore::UnitGreatPerson::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x2803e60);
}

// XP2 pending 0x2804820
Entry::~Entry() {
    /* XP2 assembly
    0x2804820: add    rdi,0x8
    0x2804824: jmp    1f51fb0 <GameCore::UnitGreatPerson::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x2804820);
}

} // namespace xp2::GameCore::Cache::UnitGreatPerson::EventStream
