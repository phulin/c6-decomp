#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::GameHeroesManager::EventStream {

class Entry {
public:
    // XP2 declaration 0x275cca0
    Entry();
    // XP2 declaration 0x275d660
    ~Entry();
private:
    xp2::Type<"GameCore::Cache::Game::HeroesManager::Values"> m_kValues;  // 0x0
};

} // namespace xp2::GameCore::Cache::GameHeroesManager::EventStream
