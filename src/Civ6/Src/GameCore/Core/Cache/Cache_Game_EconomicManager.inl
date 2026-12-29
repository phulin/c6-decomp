#pragma once

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
namespace GameCore::Cache::Game::Economic {
inline void Manager::Update(const GameCore::Game::Economic::Manager* pkEconomicManager, bool, bool) {
    Fill(pkEconomicManager, m_kValues);
}
}
