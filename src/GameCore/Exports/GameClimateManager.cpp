#include "GameCore/Game/Climate/AtmosphereModel.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Exports/GameClimateManager.hpp"
#include "GameCore/Cache/Game/Climate/Manager.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Interfaces/StormData1.hpp"
#include "GameCore/StormID.hpp"
#include "au/GameCore/Exports/GameClimateManager.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86f40
GameClimateManager::GameClimateManager(const GameCore::Cache::Game::Climate::Manager * cached)
    : m_pkInstance(nullptr), m_pkCacheInstance(cached) {}

// Linux XP2 RVA 0x2c86f00
GameClimateManager::GameClimateManager(const GameCore::Game::Climate::Manager * live)
    : m_pkInstance(live), m_pkCacheInstance(nullptr) {}

} // namespace GameCore::Exports

namespace GameCore::Exports {


} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c87230
int GameClimateManager::GetTotalForestedTiles() const {
    const auto* model = m_pkInstance
        ? &m_pkInstance->GetAtmosphereModel()
        : m_pkCacheInstance ? &m_pkCacheInstance->GetAtmosphereModel() : nullptr;
    if (model) return model->GetTotalForestedTiles();
    return 0;
}

// Linux XP2 RVA 0x2c87290
int GameClimateManager::GetCumulativeDeforestationPoints() const {
    const auto* model = m_pkInstance
        ? &m_pkInstance->GetAtmosphereModel()
        : m_pkCacheInstance ? &m_pkCacheInstance->GetAtmosphereModel() : nullptr;
    if (model) return model->GetCumulativeDeforestationPoints();
    return 0;
}

// Linux XP2 RVA 0x2c87830
int GameClimateManager::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    const auto* model = m_pkInstance
        ? &m_pkInstance->GetDroughtModel()
        : m_pkCacheInstance ? &m_pkCacheInstance->GetDroughtModel() : nullptr;
    return model ? model->GetNumDroughts(eEvent, eSeverity) : 0;
}

// Linux XP2 RVA 0x2c87880
int GameClimateManager::GetNumDroughts() const {
    const auto* model = m_pkInstance
        ? &m_pkInstance->GetDroughtModel()
        : m_pkCacheInstance ? &m_pkCacheInstance->GetDroughtModel() : nullptr;
    return model ? model->GetNumDroughts() : 0;
}

// Linux XP2 RVA 0x2c878b0
int GameClimateManager::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    const auto* model = m_pkInstance
        ? &m_pkInstance->GetDroughtModel()
        : m_pkCacheInstance ? &m_pkCacheInstance->GetDroughtModel() : nullptr;
    return model ? model->GetNumActiveDroughts(eEvent, eSeverity) : 0;
}

// Linux XP2 RVA 0x2c87900
int GameClimateManager::GetNumActiveDroughts() const {
    const auto* model = m_pkInstance
        ? &m_pkInstance->GetDroughtModel()
        : m_pkCacheInstance ? &m_pkCacheInstance->GetDroughtModel() : nullptr;
    return model ? model->GetNumActiveDroughts() : 0;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
GameClimateManager::~GameClimateManager() = default;
}
