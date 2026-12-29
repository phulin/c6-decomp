#pragma once

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
namespace GameCore::Cache::Game::Economic {
}
namespace GameCore::Cache::Game::Economic {
}
namespace GameCore::Cache::Game::Economic {
inline void Manager::Update(const GameCore::Game::Economic::Manager* pkEconomicManager, bool, bool) {
    Fill(pkEconomicManager, m_kValues);
}
}
namespace GameCore::Cache::Game::Economic {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Game::Economic {
inline void Manager::Fill(const GameCore::Game::Economic::Manager* pkEconomicManager, Values& kValues) {
    if (!pkEconomicManager || !pkEconomicManager->IsActive()) return;
    kValues.m_aMapResources.clear();
    pkEconomicManager->GetMapResources(kValues.m_aMapResources);
    kValues.m_aResourceMonopolies.clear();
    pkEconomicManager->GetResourceMonopolies(kValues.m_aResourceMonopolies);
    kValues.m_aPlayerControlledResources.clear();
    pkEconomicManager->GetPlayerControlledResources(kValues.m_aPlayerControlledResources);
    kValues.m_aPlayerIndustries.clear();
    pkEconomicManager->GetPlayerIndustries(kValues.m_aPlayerIndustries);
    kValues.m_aPlayerCorporations.clear();
    pkEconomicManager->GetPlayerCorporations(kValues.m_aPlayerCorporations);
}
}
namespace GameCore::Cache::Game::Economic {
inline void Manager::Initialize(const GameCore::Game::Economic::Manager* pkParent, bool) {
    m_pkParent = pkParent;
    Update(pkParent, false, false);
}
}
