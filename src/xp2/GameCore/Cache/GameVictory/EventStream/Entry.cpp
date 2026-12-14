#include "xp2/GameCore/Cache/GameVictory/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::GameVictory::EventStream {

// XP2 pending 0x276bbb0
Entry::Entry() {
    /* XP2 assembly
    0x276bbb0: jmp    1eea4f0 <GameCore::Cache::Game::VictoryManager::Values::Values()@plt>
    */
    xp2::unimplemented(0x276bbb0);
}

// XP2 pending 0x276c570
Entry::~Entry() {
    /* XP2 assembly
    0x276c570: jmp    1e91cc0 <GameCore::Cache::Game::VictoryManager::Values::~Values()@plt>
    */
    xp2::unimplemented(0x276c570);
}

} // namespace xp2::GameCore::Cache::GameVictory::EventStream
