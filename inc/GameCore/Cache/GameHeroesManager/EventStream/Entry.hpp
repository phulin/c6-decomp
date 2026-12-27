#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/HeroesManager.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream {

struct Entry {
    GameCore::Cache::Game::HeroesManager::Values m_kValues;
};

} // namespace GameCore::Cache::GameHeroesManager::EventStream
