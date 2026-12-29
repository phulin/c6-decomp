#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ManagerResourceModel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_BarbarianTribe_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "EASTL/list.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/AtmosphereModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/DroughtModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOffModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ResourceModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/SeaLevelModel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/StormModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerChoices1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerScores1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.parts/PlayerThresholds1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Ai_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Ai_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"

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
                C6_SRC_XP2_CACHE("Cache_Game_Climate.cpp"), 302, 51, 0) Manager();
}

// Linux XP2 RVA 0x27300d0
void Manager::Initialize(GameCore::Game::IInstance* pkParent) { m_pkParent = pkParent; }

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

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Cache::Game::Climate {
Manager::Manager() {}
}

// XP2 emits the cache records' implicit constructors and assignments
// through these container operations.
using StormList = eastl::vector<GameCore::StormID>;
using DroughtList = eastl::vector<GameCore::DroughtID>;
using GossipList = eastl::list<GameCore::Cache::Game::Gossip::OccurenceString>;
using GovernorList = eastl::vector<GameCore::Cache::Governor::Instance>;
using PlayerAiEntry = GameCore::Cache::PlayerAi::EventStream::Entry;
using EmergencyInfo = GameCore::Cache::Emergency::Manager::EmergencyInfoCache;

// Linux XP2 RVA 0x2730190
template StormList& StormList::operator=(const StormList&);

// Linux XP2 RVA 0x2730280
template DroughtList& DroughtList::operator=(const DroughtList&);

// Linux XP2 RVA 0x27569e0
template void GossipList::clear();

// Linux XP2 RVA 0x2757120
template GossipList::iterator GossipList::insert(GossipList::const_iterator, const GossipList::value_type&);

// Linux XP2 RVA 0x27d8080
template void GovernorList::push_back(const GovernorList::value_type&);

// Linux XP2 RVA 0x2706ed0
template void GameCore::Cache::EventStreamPolicy::FreeNode(
    GameCore::Cache::AiGrandStrategic::EventStream::EventEntryVector&, unsigned);

// Linux XP2 RVA 0x27c6e10
template void GameCore::Cache::EventStreamPolicy::FreeNode(
    GameCore::Cache::PlayerAi::EventStream::EventEntryVector&, unsigned);

// Linux XP2 RVA 0x27c6d10
template GameCore::Cache::BlockAllocatorEventStreamNodePolicy<PlayerAiEntry>::BlockAllocatorEventStreamNodePolicy(
    const PlayerAiEntry&);

// Linux XP2 RVA 0x272e820
template void ::Types::Vector<EmergencyInfo, ::Types::LinearAlloc::Default<1, 0>>::resize(size_t);

#ifdef _MSC_VER
// Windows event handlers call FreeNode across translation units.
// Instantiate it with the same entry types and block sizes as the managers.
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.parts/EventInstanceEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.parts/EventManagerEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventCarbonSequesteredEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventClimateEventVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventDroughtEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventOneOffEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventResourceConsumedEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventStormEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.parts/GameEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.parts/GamePauseEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.parts/FalloutEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.parts/ReactorEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.parts/MomentEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.parts/RebuildEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventPlotAppealEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventPlotEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventPlotPropertiesEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventVisibilityEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_EventStream.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_EventStream.parts/EventCoastalLowLandEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.parts/EventPlayerEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.parts/EventPlayerInitializationEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.parts/EventPlayerManagerEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_InfluenceMap_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_InfluenceMap_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.parts/EventEntryVector.hpp"

namespace GameCore::Cache {
template void EventStreamPolicy::FreeNode(CityBuildQueue::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(CityBuildings::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(CityCitizens::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(District::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Emergency::EventStream::EventInstanceEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Emergency::EventStream::EventManagerEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventCarbonSequesteredEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventClimateEventVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventDroughtEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventOneOffEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventResourceConsumedEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventStormEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::EventStream::GameEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::EventStream::GamePauseEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Fallout::EventStream::FalloutEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Fallout::EventStream::ReactorEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameEras::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameGreatPeople::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameHistoryManager::EventStream::MomentEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameHistoryManager::EventStream::RebuildEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameNationalParks::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameReligion::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameVictory::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventPlotAppealEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventPlotEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventPlotPropertiesEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventVisibilityEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::Terrain::EventStream::EventCoastalLowLandEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(ObjectPairing::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Player::EventStream::EventPlayerEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Player::EventStream::EventPlayerInitializationEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Player::EventStream::EventPlayerManagerEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerCulture::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerDiplomacy::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerGovernors::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerGreatPeoplePoints::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerImprovements::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerInfluence::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerInfluenceMap::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerReligion::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerResources::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerStats::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerTechs::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerTrade::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerWMDs::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Unit::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitAbility::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitArchaeology::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitExperience::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitGreatPerson::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitRockBand::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitTrade::EventStream::EventEntryVector&, unsigned);

} // namespace GameCore::Cache
#endif

namespace GameCore::Cache::Game::Climate {

// Linux XP2 RVA 0x27300e0
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27300f0
void Manager::Reset() {}

} // namespace GameCore::Cache::Game::Climate
