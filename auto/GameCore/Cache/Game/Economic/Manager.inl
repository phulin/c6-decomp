#pragma once
#include "GameCore/Cache/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
namespace GameCore::Cache::Game::Economic {
inline Manager::Manager() {}
}
namespace GameCore::Cache::Game::Economic {
inline Manager::~Manager() = default;
}
namespace GameCore::Cache::Game::Economic {
inline void Manager::Update(const GameCore::Game::Economic::Manager* pkEconomicManager, bool, bool) {
    Fill(pkEconomicManager, m_kValues);
}
}
namespace GameCore::Cache::Game::Economic {
inline void Manager::Uninitialize() {}
}
