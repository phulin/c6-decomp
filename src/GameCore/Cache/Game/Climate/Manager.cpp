#include "FAutoVariableCopy.inl"
#include "CoreComponentContainer.inl"
#include "GameCore/Cache/Game/Climate/Manager.inl"
#include "GameCore/Cache/Game/Climate/ClimateEventUpdateData.hpp"
#include "GameCore/Cache/Game/Climate/DroughtUpdateData.hpp"
#include "GameCore/Cache/Game/Climate/StormUpdateData.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Cache/Game/Instance.hpp"
#include "GameCore/DroughtID.inl"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "au/GameCore/Cache/Game/Climate/Manager.cpp.h"

namespace GameCore::Cache::Game::Climate {

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID = 0;

// Linux XP2 RVA 0x272f130
void ClimateDataHandler::Update(const GameCore::Game::Climate::ClimateData& kSource) {
    m_iClimateChangeForLastSeaLevelEvent = kSource.m_iClimateChangeForLastSeaLevelEvent;
    m_iSeverityForLastSeaLevelEvent = kSource.m_iSeverityForLastSeaLevelEvent;
    m_aResourcesExpended = kSource.m_aResourcesExpended;
    m_aCarbonSequestered = kSource.m_aCarbonSequestered;
    m_iTilesFlooded = kSource.m_iTilesFlooded;
    m_iTilesSubmerged = kSource.m_iTilesSubmerged;
    m_iTotalForestedTiles = kSource.m_iTotalForestedTiles;
    m_iTurnFirstResourceConsumed = kSource.m_iTurnFirstResourceConsumed;
    m_iCumulativeDeforestationPoints = kSource.m_iCumulativeDeforestationPoints;
    m_iCO2FootprintModifier = kSource.m_iCO2FootprintModifier;
    m_eDeforestationType = kSource.m_eDeforestationType;
    m_iNextIceLossTurns = kSource.m_iNextIceLossTurns;
    m_iNextSeaLevelRiseTurns = kSource.m_iNextSeaLevelRiseTurns;
    m_bHaltFloodFertility = kSource.m_bHaltFloodFertility;
    m_bHaltStormFertility = kSource.m_bHaltStormFertility;
    m_iFertilityRemovalChance = kSource.m_iFertilityRemovalChance;
    m_aStorms = kSource.m_aStorms;
    m_aActiveStorms = kSource.m_aActiveStorms;
    m_aDroughts = kSource.m_aDroughts;
    m_aActiveDroughts = kSource.m_aActiveDroughts;
    m_aOneOffs = kSource.m_aOneOffs;
}

// Linux XP2 RVA 0x272f3b0
void ClimateDataHandler::Update(const ClimateEventUpdateData& kSource) {
    m_iClimateChangeForLastSeaLevelEvent = kSource.m_iClimateChangeForLastSeaLevelEvent;
    m_iSeverityForLastSeaLevelEvent = kSource.m_iSeverityForLastSeaLevelEvent;
    m_iTilesFlooded = kSource.m_iTilesFlooded;
    m_iTilesSubmerged = kSource.m_iTilesSubmerged;
    m_iTotalForestedTiles = kSource.m_iTotalForestedTiles;
    m_iTurnFirstResourceConsumed = kSource.m_iTurnFirstResourceConsumed;
    m_iCumulativeDeforestationPoints = kSource.m_iCumulativeDeforestationPoints;
    m_iCO2FootprintModifier = kSource.m_iCO2FootprintModifier;
    m_eDeforestationType = kSource.m_eDeforestationType;
    m_iNextIceLossTurns = kSource.m_iNextIceLossTurns;
    m_iNextSeaLevelRiseTurns = kSource.m_iNextSeaLevelRiseTurns;
    m_bHaltFloodFertility = kSource.m_bHaltFloodFertility;
    m_bHaltStormFertility = kSource.m_bHaltStormFertility;
    m_iFertilityRemovalChance = kSource.m_iFertilityRemovalChance;
}

// Linux XP2 RVA 0x272f540
void ClimateDataHandler::Add(const ResourceConsumedUpdateData& kSource) { m_aResourcesExpended.edit().push_back(kSource); }

// Linux XP2 RVA 0x272f560
void ClimateDataHandler::Add(const StormUpdateData& kSource) {
    m_aStorms.edit().push_back(kSource.m_kStorm);
    if (m_aStorms.edit().back().m_bActive) m_aActiveStorms.push_back(GameCore::StormID(kSource.m_uiID));
}

// Linux XP2 RVA 0x272f5f0
void ClimateDataHandler::Add(StormUpdateData& kSource) {
    m_aStorms.edit().push_back(std::move(kSource.m_kStorm));
    if (m_aStorms.edit().back().m_bActive) m_aActiveStorms.push_back(GameCore::StormID(kSource.m_uiID));
}

// Linux XP2 RVA 0x272f680
void ClimateDataHandler::Update(const StormUpdateData& kSource) {
    if (kSource.m_uiID < m_aStorms.get().size()) {
        m_aStorms.edit()[kSource.m_uiID] = kSource.m_kStorm;
        if (!m_aStorms.edit()[kSource.m_uiID].m_bActive) RemoveActiveStorm(GameCore::StormID(kSource.m_uiID));
    }
}

// Linux XP2 RVA 0x272f730
void ClimateDataHandler::RemoveActiveStorm(GameCore::StormID kID) {
    for (auto it = m_aActiveStorms.begin(); it != m_aActiveStorms.end(); ++it) {
        if (*it == kID) {
            m_aActiveStorms.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x272f7c0
void ClimateDataHandler::Update(StormUpdateData& kSource) {
    if (kSource.m_uiID < m_aStorms.get().size()) {
        m_aStorms.edit()[kSource.m_uiID] = std::move(kSource.m_kStorm);
        if (!m_aStorms.edit()[kSource.m_uiID].m_bActive) RemoveActiveStorm(GameCore::StormID(kSource.m_uiID));
    }
}

// Linux XP2 RVA 0x272f870
void ClimateDataHandler::Add(const DroughtUpdateData& kSource) {
    m_aDroughts.edit().push_back(kSource.m_kDrought);
    if (m_aDroughts.edit().back().m_bActive) m_aActiveDroughts.push_back(GameCore::DroughtID(kSource.m_uiID));
}

// Linux XP2 RVA 0x272f900
void ClimateDataHandler::Add(DroughtUpdateData& kSource) {
    m_aDroughts.edit().push_back(std::move(kSource.m_kDrought));
    if (m_aDroughts.edit().back().m_bActive) m_aActiveDroughts.push_back(GameCore::DroughtID(kSource.m_uiID));
}

// Linux XP2 RVA 0x272f990
void ClimateDataHandler::Update(const DroughtUpdateData& kSource) {
    if (kSource.m_uiID < m_aDroughts.get().size()) {
        m_aDroughts.edit()[kSource.m_uiID] = kSource.m_kDrought;
        if (!m_aDroughts.edit()[kSource.m_uiID].m_bActive) RemoveActiveDrought(GameCore::DroughtID(kSource.m_uiID));
    }
}

// Linux XP2 RVA 0x272fa40
void ClimateDataHandler::RemoveActiveDrought(GameCore::DroughtID kID) {
    for (auto it = m_aActiveDroughts.begin(); it != m_aActiveDroughts.end(); ++it) {
        if (*it == kID) {
            m_aActiveDroughts.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x272fad0
void ClimateDataHandler::Update(DroughtUpdateData& kSource) {
    if (kSource.m_uiID < m_aDroughts.get().size()) {
        m_aDroughts.edit()[kSource.m_uiID] = std::move(kSource.m_kDrought);
        if (!m_aDroughts.edit()[kSource.m_uiID].m_bActive) RemoveActiveDrought(GameCore::DroughtID(kSource.m_uiID));
    }
}

// Linux XP2 RVA 0x272fb80
void ClimateDataHandler::Add(const CarbonSequesteredUpdateData& kSource) {
    for (auto& entry : m_aCarbonSequestered.edit()) {
        if (entry.m_ePlayer == kSource.m_ePlayer) {
            entry = kSource;
            return;
        }
    }
    m_aCarbonSequestered.edit().push_back(kSource);
}

// Linux XP2 RVA 0x272fc10
void ClimateDataHandler::Add(const OneOffUpdateData& kSource) { m_aOneOffs.edit().push_back(kSource); }

// Linux XP2 RVA 0x272fc40
void ClimateDataHandler::Fill(ClimateEventUpdateData* pkBuffer) const {
    if (pkBuffer) {
        const auto& values = GameCore::Game::Climate::Manager::Get().GetClimateModel().GetValues();
        pkBuffer->m_iClimateChangeForLastSeaLevelEvent = values.m_iClimateChangeForLastSeaLevelEvent.get();
        pkBuffer->m_iSeverityForLastSeaLevelEvent = values.m_iSeverityForLastSeaLevelEvent.get();
        pkBuffer->m_iTilesFlooded = values.m_iTilesFlooded.get();
        pkBuffer->m_iTilesSubmerged = values.m_iTilesSubmerged.get();
        pkBuffer->m_iTotalForestedTiles = values.m_iTotalForestedTiles.get();
        pkBuffer->m_iTurnFirstResourceConsumed = values.m_iTurnFirstResourceConsumed.get();
        pkBuffer->m_iCumulativeDeforestationPoints = values.m_iCumulativeDeforestationPoints.get();
        pkBuffer->m_iCO2FootprintModifier = values.m_iCO2FootprintModifier.get();
        pkBuffer->m_eDeforestationType = values.m_eDeforestationType.get();
        pkBuffer->m_iNextIceLossTurns = values.m_iNextIceLossTurns.get();
        pkBuffer->m_iNextSeaLevelRiseTurns = values.m_iNextSeaLevelRiseTurns.get();
        pkBuffer->m_bHaltFloodFertility = values.m_bHaltFloodFertility.get();
        pkBuffer->m_bHaltStormFertility = values.m_bHaltStormFertility.get();
        pkBuffer->m_iFertilityRemovalChance = values.m_iFertilityRemovalChance.get();
    }
}

// Linux XP2 RVA 0x272fcf0
void ClimateDataHandler::Fill(ResourceConsumedUpdateData* pkBuffer) const {
    const auto& values = GameCore::Game::Climate::Manager::Get().GetClimateModel().GetValues();
    if (pkBuffer) {
        if (!values.m_aResourcesExpended.get().empty()) *pkBuffer = values.m_aResourcesExpended.get().back();
    }
}

// Linux XP2 RVA 0x272fd40
void ClimateDataHandler::Fill(StormUpdateData* pkBuffer) const {
    const auto& values = GameCore::Game::Climate::Manager::Get().GetClimateModel().GetValues();
    if (pkBuffer) {
        if (!values.m_aStorms.get().empty()) {
            if (pkBuffer->m_uiID == ~0u) {
                pkBuffer->m_uiID = values.m_aStorms.get().size() - 1;
                pkBuffer->m_kStorm = values.m_aStorms.get().back();
            } else if (pkBuffer->m_uiID < values.m_aStorms.get().size()) {
                pkBuffer->m_kStorm = values.m_aStorms.get()[pkBuffer->m_uiID];
            } else {
                pkBuffer->m_uiID = ~0u;
            }
        }
    }
}

// Linux XP2 RVA 0x272fdd0
void ClimateDataHandler::Fill(DroughtUpdateData* pkBuffer) const {
    const auto& values = GameCore::Game::Climate::Manager::Get().GetClimateModel().GetValues();
    if (pkBuffer) {
        if (!values.m_aDroughts.get().empty()) {
            if (pkBuffer->m_uiID == ~0u) {
                pkBuffer->m_uiID = values.m_aDroughts.get().size() - 1;
                pkBuffer->m_kDrought = values.m_aDroughts.get().back();
            } else if (pkBuffer->m_uiID < values.m_aDroughts.get().size()) {
                pkBuffer->m_kDrought = values.m_aDroughts.get()[pkBuffer->m_uiID];
            } else {
                pkBuffer->m_uiID = ~0u;
            }
        }
    }
}

// Linux XP2 RVA 0x272fe60
void ClimateDataHandler::Fill(CarbonSequesteredUpdateData* pkBuffer) const {
    const auto& values = GameCore::Game::Climate::Manager::Get().GetClimateModel().GetValues();
    if (pkBuffer) {
        if (!values.m_aCarbonSequestered.get().empty()) *pkBuffer = values.m_aCarbonSequestered.get().back();
    }
}

// Linux XP2 RVA 0x272feb0
void ClimateDataHandler::Fill(OneOffUpdateData* pkBuffer) const {
    const auto& values = GameCore::Game::Climate::Manager::Get().GetClimateModel().GetValues();
    if (pkBuffer) {
        if (!values.m_aOneOffs.get().empty()) *pkBuffer = values.m_aOneOffs.get().back();
    }
}

// Linux XP2 RVA 0x272ff10
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(GameCore::Cache::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x272ff30
Manager& Manager::Edit() {
    return *static_cast<Manager*>(GameCore::Cache::Game::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x272ff50
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Cache::Game::EditInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = GameCore::Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x272ffd0
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.cpp", 302, 51, 0) Manager();
}



// Linux XP2 RVA 0x27300d0
void Manager::Initialize(GameCore::Game::IInstance* pkParent) { m_pkParent = pkParent; }

// Linux XP2 RVA 0x27300e0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27300f0
void Manager::Reset() {}

// Linux XP2 RVA 0x2730100
void Manager::InitializeCache(bool) { Manager::UpdateCache(false, false); }

// Linux XP2 RVA 0x2730110
void Manager::UpdateCache(bool, bool bSyncCheck) {
    if (bSyncCheck) {
        ClimateDataHandler scratch;
        scratch.Update(GameCore::Game::Climate::Manager::Get().GetValues());
    }
    m_kValues.Update(GameCore::Game::Climate::Manager::Get().GetValues());
}

} // namespace GameCore::Cache::Game::Climate

#include "AutoVariableBodies.hpp"

namespace GameCore::Cache::Game::Climate {
Manager::Manager() {}
}

namespace GameCore::Cache::Game::Climate {
Manager::~Manager() {}
}
