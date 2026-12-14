#pragma once

#include "xp2/types.hpp"
#include "GameCore/Cache/Game/HeroesManager.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream {

class Entry {
public:
    // XP2 declaration 0x275cca0
    Entry();
    // XP2 declaration 0x275d660
    ~Entry();
private:
    GameCore::Cache::Game::HeroesManager::Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::GameHeroesManager::EventStream
