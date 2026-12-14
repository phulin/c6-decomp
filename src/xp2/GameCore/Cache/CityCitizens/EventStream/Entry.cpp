#include "xp2/GameCore/Cache/CityCitizens/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::CityCitizens::EventStream {

// XP2 pending 0x2711100
Entry::Entry() {
    /* XP2 assembly
    0x2711100: add    rdi,0x8
    0x2711104: jmp    1f9fe10 <GameCore::Cache::City::Citizens::Values::Values()@plt>
    */
    xp2::unimplemented(0x2711100);
}

// XP2 pending 0x2711ac0
Entry::~Entry() {
    /* XP2 assembly
    0x2711ac0: add    rdi,0x8
    0x2711ac4: jmp    1ea05a0 <GameCore::Cache::City::Citizens::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2711ac0);
}

} // namespace xp2::GameCore::Cache::CityCitizens::EventStream
