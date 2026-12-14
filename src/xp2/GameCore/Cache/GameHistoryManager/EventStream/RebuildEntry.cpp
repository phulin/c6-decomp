#include "xp2/GameCore/Cache/GameHistoryManager/EventStream/RebuildEntry.hpp"

namespace xp2::GameCore::Cache::GameHistoryManager::EventStream {

// XP2 pending 0x27607f0
RebuildEntry::RebuildEntry() {
    /* XP2 assembly
    0x27607f0: jmp    1e8f9a0 <GameCore::Cache::Game::History::Manager::Values::Values()@plt>
    */
    xp2::unimplemented(0x27607f0);
}

// XP2 pending 0x2761b60
RebuildEntry::~RebuildEntry() {
    /* XP2 assembly
    0x2761b60: jmp    1f72550 <GameCore::Cache::Game::History::Manager::Values::~Values()@plt>
    */
    xp2::unimplemented(0x2761b60);
}

} // namespace xp2::GameCore::Cache::GameHistoryManager::EventStream
