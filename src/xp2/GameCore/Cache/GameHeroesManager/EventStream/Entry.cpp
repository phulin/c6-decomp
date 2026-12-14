#include "xp2/GameCore/Cache/GameHeroesManager/EventStream/Entry.hpp"

namespace xp2::GameCore::Cache::GameHeroesManager::EventStream {

// XP2 pending 0x275cca0
Entry::Entry() {
    /* XP2 assembly
    0x275cca0: jmp    1f9c140 <GameCore::Cache::Game::HeroesManager::Values::Values()@plt>
    */
    xp2::unimplemented(0x275cca0);
}

// XP2 pending 0x275d660
Entry::~Entry() {
    /* XP2 assembly
    0x275d660: jmp    1e11bc0 <GameCore::Cache::Game::HeroesManager::Values::~Values()@plt>
    */
    xp2::unimplemented(0x275d660);
}

} // namespace xp2::GameCore::Cache::GameHeroesManager::EventStream
