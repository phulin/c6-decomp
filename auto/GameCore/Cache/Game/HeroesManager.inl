#pragma once
#include "GameCore/Cache/Game/HeroesManager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
namespace GameCore::Cache::Game {
}
namespace GameCore::Cache::Game {
}
namespace GameCore::Cache::Game {
inline void HeroesManager::Uninitialize() {}
}
namespace GameCore::Cache::Game {
inline void HeroesManager::Initialize(const GameCore::Game::HeroesManager* pkGameHeroesManager) {
    Fill(pkGameHeroesManager, m_kValues);
}
}
namespace GameCore::Cache::Game {
inline void HeroesManager::Check(const GameCore::Game::HeroesManager* pkGameHeroesManager, const Values&) {
    Values kValues;
    Fill(pkGameHeroesManager, kValues);
}
}
namespace GameCore::Cache::Game {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void HeroesManager::Update(const Values& kValues) { m_kValues = kValues; }
}
