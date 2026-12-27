#include "EASTL/vector.h"
#include "GameCore/Cache/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"

namespace GameCore::Cache::Game::Economic {

// Linux XP2 RVA 0x2747e30
Manager::Manager() {}

// Linux XP2 RVA 0x2747e40
Manager::~Manager() = default;

// Linux XP2 RVA 0x2747e50
void Manager::Initialize(const GameCore::Game::Economic::Manager* pkParent, bool) {
    m_pkParent = pkParent;
    Update(pkParent, false, false);
}

// Linux XP2 RVA 0x2747e60
void Manager::Update(const GameCore::Game::Economic::Manager* pkEconomicManager, bool, bool) {
    Fill(pkEconomicManager, m_kValues);
}

// Linux XP2 RVA 0x2747e70
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2747e80
void Manager::Fill(const GameCore::Game::Economic::Manager* pkEconomicManager, Values& kValues) {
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

} // namespace GameCore::Cache::Game::Economic
