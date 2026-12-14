#include "xp2/GameCore/Cache/UnitAbility/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::UnitAbility::EventStream {

// XP2 pending 0x27fbbb0
Entry::Entry() {
    /* XP2 assembly
    0x27fbbb0: add    rdi,0x8
    0x27fbbb4: jmp    1e863a0 <GameCore::UnitAbility::Reflection::Variants1::Variants1()@plt>
    */
    xp2::unimplemented(0x27fbbb0);
}

// XP2 pending 0x27fc570
Entry::~Entry() {
    /* XP2 assembly
    0x27fc570: add    rdi,0x8
    0x27fc574: jmp    1edff90 <GameCore::UnitAbility::Reflection::Variants1::~Variants1()@plt>
    */
    xp2::unimplemented(0x27fc570);
}

} // namespace xp2::GameCore::Cache::UnitAbility::EventStream
