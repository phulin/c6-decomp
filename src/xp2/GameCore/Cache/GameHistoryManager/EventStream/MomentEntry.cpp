#include "xp2/GameCore/Cache/GameHistoryManager/EventStream/MomentEntry.hpp"

namespace xp2::GameCore::Cache::GameHistoryManager::EventStream {

// XP2 pending 0x2761000
MomentEntry::MomentEntry() {
    /* XP2 assembly
    0x2761000: jmp    1ebd6d0 <GameCore::GameHistoryManager::Reflection::Moment1::Moment1()@plt>
    */
    xp2::unimplemented(0x2761000);
}

// XP2 pending 0x2761d70
MomentEntry::~MomentEntry() {
    /* XP2 assembly
    0x2761d70: jmp    1fa35d0 <GameCore::GameHistoryManager::Reflection::Moment1::~Moment1()@plt>
    */
    xp2::unimplemented(0x2761d70);
}

} // namespace xp2::GameCore::Cache::GameHistoryManager::EventStream
