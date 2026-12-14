#include "xp2/GameCore/Cache/AiGrandStrategic/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::AiGrandStrategic::EventStream {

// XP2 pending 0x2707460
Entry::Entry() {
    /* XP2 assembly
    0x2707460: add    rdi,0x8
    0x2707464: jmp    1ee21f0 <GameCore::Cache::AI::GrandStrategic::Values::Values()@plt>
    */
    xp2::unimplemented(0x2707460);
}

// XP2 pending 0x2707e20
Entry::~Entry() {
    /* XP2 assembly
    0x2707e20: add    rdi,0x8
    0x2707e24: jmp    1fa9ff0 <GameCore::Cache::AI::GrandStrategic::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2707e20);
}

} // namespace xp2::GameCore::Cache::AiGrandStrategic::EventStream
