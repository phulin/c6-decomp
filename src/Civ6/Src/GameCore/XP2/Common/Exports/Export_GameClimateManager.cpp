#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameClimateManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameClimateManager.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c86f40
GameClimateManager::GameClimateManager(const GameCore::Cache::Game::Climate::Manager * cached)
    : m_pkInstance(nullptr), m_pkCacheInstance(cached) {}

// Linux XP2 RVA 0x2c86f00
GameClimateManager::GameClimateManager(const GameCore::Game::Climate::Manager * live)
    : m_pkInstance(live), m_pkCacheInstance(nullptr) {}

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

// Linux XP2 RVA 0x2c87930
GameCore::RandomEventTypes GameClimateManager::GetActiveDroughtTypeAtPlot(int iPlotIndex) const {
    if (m_pkInstance) return m_pkInstance->GetDroughtModel().GetActiveDroughtTypeAtPlot(iPlotIndex);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetDroughtModel().GetActiveDroughtTypeAtPlot(iPlotIndex);
    return static_cast<GameCore::RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2c87590
GameCore::RandomEventTypes GameClimateManager::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetActiveStormTypeAtPlot(iPlotIndex);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetActiveStormTypeAtPlot(iPlotIndex);
    return static_cast<GameCore::RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2c872c0
int GameClimateManager::GetCO2FootprintModifier() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetCO2FootprintModifier();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetCO2FootprintModifier();
    return 0;
}

// Linux XP2 RVA 0x2c87a90
int GameClimateManager::GetClimateChangeFromRealism() const {
    if (m_pkInstance) return m_pkInstance->GetClimateModel().GetClimateChangeFromRealism();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetClimateModel().GetClimateChangeFromRealism();
    return 0;
}

// Linux XP2 RVA 0x2c87ac0
int GameClimateManager::GetClimateChangeFromTemperature() const {
    if (m_pkInstance) return m_pkInstance->GetClimateModel().GetClimateChangeFromTemperature();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetClimateModel().GetClimateChangeFromTemperature();
    return 0;
}

// Linux XP2 RVA 0x2c87a60
int GameClimateManager::GetClimateChangeLevel() const {
    if (m_pkInstance) return m_pkInstance->GetClimateModel().GetClimateChangeLevel();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetClimateModel().GetClimateChangeLevel();
    return 0;
}

// Linux XP2 RVA 0x2c872f0
GameCore::DeforestationTypes GameClimateManager::GetDeforestationType() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetDeforestationType();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetDeforestationType();
    return static_cast<GameCore::DeforestationTypes>(-1);
}

// Linux XP2 RVA 0x2c87330
int GameClimateManager::GetNextIceLossTurns() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetNextIceLossTurns();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetNextIceLossTurns();
    return -1;
}

// Linux XP2 RVA 0x2c87370
int GameClimateManager::GetNextSeaLevelRiseTurns() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetNextSeaLevelRiseTurns();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetNextSeaLevelRiseTurns();
    return -1;
}

// Linux XP2 RVA 0x2c87160
int GameClimateManager::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetPlayerCO2Footprint(ePlayer, bLastTurn);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetPlayerCO2Footprint(ePlayer, bLastTurn);
    return 0;
}

// Linux XP2 RVA 0x2c871f0
int GameClimateManager::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetPlayerLastTurnCO2(ePlayer);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetPlayerLastTurnCO2(ePlayer);
    return 0;
}

// Linux XP2 RVA 0x2c87400
int GameClimateManager::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    if (m_pkInstance) return m_pkInstance->GetResourceModel().GetPlayerResourceCO2Footprint(ePlayer, eResource, bLastTurn);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetResourceModel().GetPlayerResourceCO2Footprint(ePlayer, eResource, bLastTurn);
    return 0;
}

// Linux XP2 RVA 0x2c873b0
int GameClimateManager::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    if (m_pkInstance) return m_pkInstance->GetResourceModel().GetPlayerResourceConsumption(ePlayer, eResource, bLastTurn);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetResourceModel().GetPlayerResourceConsumption(ePlayer, eResource, bLastTurn);
    return 0;
}

// Linux XP2 RVA 0x2c871b0
int GameClimateManager::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetPlayerThisTurnCO2(ePlayer);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetPlayerThisTurnCO2(ePlayer);
    return 0;
}

// Linux XP2 RVA 0x2c87780
int GameClimateManager::GetPreviousStormDistanceFromPlot(int iPlotIndex) const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetPreviousStormDistanceFromPlot(iPlotIndex);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetPreviousStormDistanceFromPlot(iPlotIndex);
    return 0;
}

// Linux XP2 RVA 0x2c870c0
float GameClimateManager::GetTemperatureChange() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetTemperatureChange();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetTemperatureChange();
    return 0.0f;
}

// Linux XP2 RVA 0x2c87130
int GameClimateManager::GetTotalCO2Footprint() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetTotalCO2Footprint();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetTotalCO2Footprint();
    return 0;
}

// Linux XP2 RVA 0x2c87260
int GameClimateManager::GetTurnFirstResourceConsumed() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetTurnFirstResourceConsumed();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetTurnFirstResourceConsumed();
    return 0;
}

// Linux XP2 RVA 0x2c87620
bool GameClimateManager::HaveActiveStorm() const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().HaveActiveStorm();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().HaveActiveStorm();
    return false;
}

// Linux XP2 RVA 0x2c86ff0
void GameClimateManager::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c875d0
GameCore::StormID GameClimateManager::GetActiveStormAtPlot(int iPlotIndex) const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetActiveStormIDAtPlot(iPlotIndex);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetActiveStormIDAtPlot(iPlotIndex);
    return GameCore::StormID();
}

// Linux XP2 RVA 0x2c87000
int GameClimateManager::GetClimateChangeForLastSeaLevelEvent() const {
    if (m_pkInstance) return m_pkInstance->GetSeaLevelModel().GetClimateChangeForLastSeaLevelEvent();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetSeaLevelModel().GetClimateChangeForLastSeaLevelEvent();
    return 0;
}

// Linux XP2 RVA 0x2c870f0
GameCore::FixedPoint GameClimateManager::GetCurrentAverageTemperature() const {
    if (m_pkInstance) return m_pkInstance->GetAtmosphereModel().GetCurrentAverageTemperature();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetAtmosphereModel().GetCurrentAverageTemperature();
    return FixedPointT<8u>(0);
}

// Linux XP2 RVA 0x2c87970
uint GameClimateManager::GetDroughtPlots(const GameCore::DroughtID kDrought, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const {
    if (m_pkInstance) {
        auto& droughtModel = m_pkInstance->GetDroughtModel();
        return droughtModel.GetDroughtPlots(kDrought, kPlots);
    }
    if (m_pkCacheInstance) {
        auto& droughtModel2 = m_pkCacheInstance->GetDroughtModel();
        return droughtModel2.GetDroughtPlots(kDrought, kPlots);
    }
    return 0;
}

// Linux XP2 RVA 0x2c87650
GameCore::StormID GameClimateManager::GetFirstActiveStorm() const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetFirstActiveStorm();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetFirstActiveStorm();
    return GameCore::StormID(0);
}

// Linux XP2 RVA 0x2c87690
GameCore::StormID GameClimateManager::GetNextActiveStorm(const GameCore::StormID kID) const {
    if (m_pkInstance) {
        auto& stormModel = m_pkInstance->GetStormModel();
        return stormModel.GetNextActiveStorm(kID);
    }
    if (m_pkCacheInstance) {
        auto& stormModel2 = m_pkCacheInstance->GetStormModel();
        return stormModel2.GetNextActiveStorm(kID);
    }
    return GameCore::StormID();
}

// Linux XP2 RVA 0x2c87510
int GameClimateManager::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetNumActiveStorms(eEvent, eSeverity);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetNumActiveStorms(eEvent, eSeverity);
    return 0;
}

// Linux XP2 RVA 0x2c87560
int GameClimateManager::GetNumActiveStorms() const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetNumActiveStorms();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetNumActiveStorms();
    return 0;
}

// Linux XP2 RVA 0x2c874e0
int GameClimateManager::GetNumStorms() const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetNumStorms();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetNumStorms();
    return 0;
}

// Linux XP2 RVA 0x2c87490
int GameClimateManager::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    if (m_pkInstance) return m_pkInstance->GetStormModel().GetNumStorms(eEvent, eSeverity);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetStormModel().GetNumStorms(eEvent, eSeverity);
    return 0;
}

// Linux XP2 RVA 0x2c87450
int GameClimateManager::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    if (m_pkInstance) return m_pkInstance->GetResourceModel().GetPlayerCarbonSequestered(ePlayer);
    if (m_pkCacheInstance) return m_pkCacheInstance->GetResourceModel().GetPlayerCarbonSequestered(ePlayer);
    return 0;
}

// Linux XP2 RVA 0x2c87030
int GameClimateManager::GetSeverityForLastSeaLevelEvent() const {
    if (m_pkInstance) return m_pkInstance->GetSeaLevelModel().GetSeverityForLastSeaLevelEvent();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetSeaLevelModel().GetSeverityForLastSeaLevelEvent();
    return 0;
}

// Linux XP2 RVA 0x2c879e0
bool GameClimateManager::GetStormDataByID(const GameCore::StormID kStorm, GameCore::Interfaces::StormData1 * pStormData) const {
    if (m_pkInstance) {
        auto& stormModel = m_pkInstance->GetStormModel();
        auto* stormByID = stormModel.GetStormByID(kStorm);
        if (stormByID) {
            pStormData->m_eStormType = stormByID->m_eStormType;
            pStormData->m_eCurrentDirection = stormByID->m_eCurrentDirection;
            return true;
        }
        return false;
    }
    if (m_pkCacheInstance) {
        auto& stormModel2 = m_pkCacheInstance->GetStormModel();
        auto* stormByID2 = stormModel2.GetStormByID(kStorm);
        if (stormByID2) {
            pStormData->m_eStormType = stormByID2->m_eStormType;
            pStormData->m_eCurrentDirection = stormByID2->m_eCurrentDirection;
            return true;
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2c87710
uint GameClimateManager::GetStormPlots(const GameCore::StormID kStorm, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const {
    if (m_pkInstance) {
        auto& stormModel = m_pkInstance->GetStormModel();
        return stormModel.GetStormPlots(kStorm, kPlots);
    }
    if (m_pkCacheInstance) {
        auto& stormModel2 = m_pkCacheInstance->GetStormModel();
        return stormModel2.GetStormPlots(kStorm, kPlots);
    }
    return 0;
}

// Linux XP2 RVA 0x2c87060
int GameClimateManager::GetTilesFlooded() const {
    if (m_pkInstance) return m_pkInstance->GetSeaLevelModel().GetTilesFlooded();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetSeaLevelModel().GetTilesFlooded();
    return 0;
}

// Linux XP2 RVA 0x2c87090
int GameClimateManager::GetTilesSubmerged() const {
    if (m_pkInstance) return m_pkInstance->GetSeaLevelModel().GetTilesSubmerged();
    if (m_pkCacheInstance) return m_pkCacheInstance->GetSeaLevelModel().GetTilesSubmerged();
    return 0;
}

// Linux XP2 RVA 0x2c877c0
bool GameClimateManager::IsStormRevealed(const GameCore::StormID kStorm, GameCore::PlayerTypes ePlayer) const {
    if (m_pkInstance) {
        auto& stormModel = m_pkInstance->GetStormModel();
        return stormModel.IsStormRevealed(kStorm, ePlayer);
    }
    if (m_pkCacheInstance) {
        auto& stormModel2 = m_pkCacheInstance->GetStormModel();
        return stormModel2.IsStormRevealed(kStorm, ePlayer);
    }
    return false;
}

// Linux XP2 RVA 0x2c86f90
void * GameClimateManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IGameClimateManager1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameCulture.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameEras.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameHistoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_GameTechs.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_MapFeature.h"
#include "Civ6/Src/GameCore/Core/Exports/Export_MapImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerCulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerGovernors.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_PlayerStats.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_UnitOperations.h"

namespace GameCore::Exports {

void GameClimateManager::operator delete(void* p) { Context::Free(p); }

GameClimateManager::~GameClimateManager() = default;

// Linux XP2 RVA 0x2c86ef0
void* GameClimateManager::operator new(size_t bytes) { return Context::Allocate(bytes); }

} // namespace GameCore::Exports
