#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "GameCore/Game/Climate/CarbonSequestered.hpp"
#include "GameCore/Game/Climate/Drought.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/Climate/Storm.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Game/Climate/Footprint.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/VariantKey.hpp"
#include "GameCore/Configuration/Game/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Map/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/MapTemperature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Types/Functions.inl"
#include "Types/Vector.inl"
#include "GameCore/DroughtID.inl"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/ClimateDataModel.hpp"
#include "GameCore/Game/Climate/DroughtModel.hpp"
#include "GameCore/Game/Climate/StormModel.hpp"
#include "GameCore/Game/Climate/NotificationData.hpp"
#include "GameCore/OneOffID.inl"
#include "GameCore/StormID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Map_XP2.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.inl"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"

namespace GameCore::Configuration::Map {
extern Data::VariantKey Key_StartingTemperatureAverageValue;
extern Data::VariantKey Key_MapTemperatureType;
}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2967940
ClimateData::ClimateData() {}

// Linux XP2 RVA 0x2967d70
ClimateData::ClimateData(FAutoArchive & kParentArchive)
    : m_aResourcesExpended(AutoVariableString("m_aResourcesExpended"), kParentArchive),
      m_aCO2ByUsageType(AutoVariableString("m_aCO2ByUsageType"), kParentArchive),
      m_aCarbonSequestered(AutoVariableString("m_aCarbonSequestered"), kParentArchive),
      m_iClimateChangeForLastSeaLevelEvent(AutoVariableString("m_iClimateChangeForLastSeaLevelEvent"), kParentArchive),
      m_iSeverityForLastSeaLevelEvent(AutoVariableString("m_iSeverityForLastSeaLevelEvent"), kParentArchive),
      m_iTilesFlooded(AutoVariableString("m_iTilesFlooded"), kParentArchive),
      m_iTilesSubmerged(AutoVariableString("m_iTilesSubmerged"), kParentArchive),
      m_iTotalForestedTiles(AutoVariableString("m_iTotalForestedTiles"), kParentArchive),
      m_iTurnFirstResourceConsumed(AutoVariableString("m_iTurnFirstResourceConsumed"), kParentArchive),
      m_iCumulativeDeforestationPoints(AutoVariableString("m_iCumulativeDeforestationPoints"), kParentArchive),
      m_iCO2FootprintModifier(AutoVariableString("m_iCO2FootprintModifier"), kParentArchive),
      m_eDeforestationType(AutoVariableString("m_eDeforestationType"), kParentArchive),
      m_iNextIceLossTurns(AutoVariableString("m_iNextIceLossTurns"), kParentArchive),
      m_iNextSeaLevelRiseTurns(AutoVariableString("m_iNextSeaLevelRiseTurns"), kParentArchive),
      m_bHaltFloodFertility(AutoVariableString("m_bHaltFloodFertility"), kParentArchive),
      m_bHaltStormFertility(AutoVariableString("m_bHaltStormFertility"), kParentArchive),
      m_iFertilityRemovalChance(AutoVariableString("m_iFertilityRemovalChance"), kParentArchive),
      m_aThisTurnCO2Footprint(AutoVariableString("m_aThisTurnCO2Footprint"), kParentArchive),
      m_aLastTurnCO2Footprint(AutoVariableString("m_aLastTurnCO2Footprint"), kParentArchive),
      m_iLastTurnWorstCO2Footprint(AutoVariableString("m_iLastTurnWorstCO2Footprint"), kParentArchive),
      m_iLastTurnAverageCO2Footprint(AutoVariableString("m_iLastTurnAverageCO2Footprint"), kParentArchive),
      m_aStorms(AutoVariableString("m_aStorms"), kParentArchive),
      m_aDroughts(AutoVariableString("m_aDroughts"), kParentArchive),
      m_aOneOffs(AutoVariableString("m_aOneOffs"), kParentArchive) {}

// Linux XP2 RVA 0x29686e0
void ClimateData::Initialize() {
    m_aResourcesExpended.edit().clear();
    m_aCarbonSequestered.edit().clear();
    m_iClimateChangeForLastSeaLevelEvent = -1;
    m_iSeverityForLastSeaLevelEvent = 0;
    m_iTilesFlooded = 0;
    m_iTilesSubmerged = 0;
    m_iTotalForestedTiles = -1;
    m_iTurnFirstResourceConsumed = -1;
    m_iCumulativeDeforestationPoints = 0;
    m_iCO2FootprintModifier = 0;
    m_eDeforestationType = static_cast<GameCore::DeforestationTypes>(-1);
    m_iNextIceLossTurns = -1;
    m_iNextSeaLevelRiseTurns = -1;
    m_bHaltFloodFertility = false;
    m_bHaltStormFertility = false;
    m_iFertilityRemovalChance = 0;
    m_aThisTurnCO2Footprint.edit().clear();
    m_aThisTurnCO2Footprint.edit().resize(64, 0);
    m_aLastTurnCO2Footprint.edit().clear();
    m_aLastTurnCO2Footprint.edit().resize(64, 0);
    m_iLastTurnWorstCO2Footprint = 0;
    m_iLastTurnAverageCO2Footprint = 0;
    m_aStorms.edit().clear();
    m_aDroughts.edit().clear();
    m_aOneOffs.edit().clear();
    InitializeLists();
}

// Linux XP2 RVA 0x2968950
void ClimateData::InitializeLists() {
    m_aActiveStorms.clear();
    uint uiID = 0;
    for (const GameCore::Game::Climate::Storm & kStorm : m_aStorms.get()) {
        if (kStorm.m_bActive) m_aActiveStorms.push_back(GameCore::StormID(uiID));
        ++uiID;
    }

    m_aActiveDroughts.clear();
    uiID = 0;
    for (const GameCore::Game::Climate::Drought & kDrought : m_aDroughts.get()) {
        if (kDrought.m_bActive) m_aActiveDroughts.push_back(GameCore::DroughtID(uiID));
        ++uiID;
    }

    m_aActiveOneOffs.clear();
    const int iTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() + 1;
    uiID = 0;
    for (const GameCore::Game::Climate::OneOff & kEvent : m_aOneOffs.get()) {
        const auto * pEventDef = GameCore::Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(kEvent.m_eEventType));
        if (pEventDef && pEventDef->GetDuration() + kEvent.m_iStartTurn > iTurn)
            m_aActiveOneOffs.push_back(GameCore::OneOffID(uiID));
        ++uiID;
    }
    auto & aCO2ByUsageType = m_aCO2ByUsageType.edit();
    const int iZero = 0;
    aCO2ByUsageType.assign(static_cast<uint>(4), iZero);
}

// Linux XP2 RVA 0x2968d10
GameCore::FixedPoint ClimateData::GetCurrentAverageTemperature() const {
    GameCore::FixedPoint xStartingTemperatureAverage(8.5f);
    const auto & kConfiguration = GameCore::Configuration::Game::GetInstance();
    const Data::TypedVariantMap & kMapConfigValues = kConfiguration.GetMapConfiguration().GetValues();
    const Data::TypedVariant * pkValue = kMapConfigValues.FindVariant(GameCore::Configuration::Map::Key_StartingTemperatureAverageValue);
    if (pkValue) {
        xStartingTemperatureAverage = static_cast<float>(*pkValue);
    } else {
        pkValue = kMapConfigValues.FindVariant(GameCore::Configuration::Map::Key_MapTemperatureType);
        if (pkValue) {
            const uint uiMapTemperatureType = static_cast<uint>(*pkValue);
            const auto & pMapTemperatures = GameCore::Definitions::GetMapTemperatureDefinitions();
            const auto * pTemperature = pMapTemperatures.Find(uiMapTemperatureType);
            if (pTemperature && pTemperature->GetAverageStartingTemperature().IsValid())
                xStartingTemperatureAverage = pTemperature->GetAverageStartingTemperature().Get();
        }
    }
    GameCore::FixedPoint xCurrentAverageTemperature = xStartingTemperatureAverage + GameCore::FixedPoint(GetTemperatureChange());
    return xCurrentAverageTemperature;
}

// Linux XP2 RVA 0x2968e30
int ClimateData::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    int64 iPlayerCO2Footprint = 0;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    for (GameCore::Definition::Resource * const & resource : kResources) {
        const auto & kResourceConsumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
        const auto * const & resourceConsumption = kResourceConsumptions.Find(resource->GetTypeHash());
        if (resourceConsumption) {
            const int64 iConsumption = GetPlayerResourceConsumption(ePlayer, static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), bLastTurn);
            const int64 iPowerCreated = static_cast<int64>(resourceConsumption->GetPowerProvided()) * iConsumption;
            if (iPowerCreated > 0)
                iPlayerCO2Footprint += iPowerCreated * resourceConsumption->GetCO2perkWh();
        }
    }
    const auto & kConfiguration = *GameCore::Context::Globals::GetConfiguration();
    const GameCore::GameSpeedTypes eCurrentSpeed = kConfiguration.GetGameSpeedType();
    const uint uiIndex = static_cast<uint>(GameCore::Types::GetIndex(eCurrentSpeed));
    const auto & kSpeeds = GameCore::Definitions::GetGameSpeedDefinitions();
    const int64 iMultiplier = kSpeeds.At(uiIndex)->GetCostMultiplier();
    if (iMultiplier > 0) iPlayerCO2Footprint = (iPlayerCO2Footprint / iMultiplier) * 100;
    iPlayerCO2Footprint -= GetPlayerCarbonSequestered(ePlayer);
    if (iPlayerCO2Footprint > INT64_C(2147483647999)) return 2147483647;
    return static_cast<int>(iPlayerCO2Footprint / 1000);
}

// Linux XP2 RVA 0x29690e0
int ClimateData::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    int64 iPlayerCO2Footprint = 0;
    const auto & kResources = GameCore::Definitions::GetResourceDefinitions();
    const auto & kResourceConsumptions = GameCore::Definitions::GetResource_ConsumptionDefinitions();
    const auto * pResource = kResources.Find(static_cast<uint>(eResource));
    if (pResource) {
        const auto * pResourceConsumption = kResourceConsumptions.Find(pResource->GetResourceTypeHash());
        if (pResourceConsumption) {
            const int64 iConsumption = GetPlayerResourceConsumption(ePlayer, eResource, bLastTurn);
            const int64 iPowerCreated = static_cast<int64>(pResourceConsumption->GetPowerProvided()) * iConsumption;
            if (iPowerCreated > 0)
                iPlayerCO2Footprint = iPowerCreated * pResourceConsumption->GetCO2perkWh();
        }
    }
    const auto & kConfiguration = *GameCore::Context::Globals::GetConfiguration();
    const GameCore::GameSpeedTypes eCurrentSpeed = kConfiguration.GetGameSpeedType();
    const uint uiIndex = static_cast<uint>(GameCore::Types::GetIndex(eCurrentSpeed));
    const auto & kSpeeds = GameCore::Definitions::GetGameSpeedDefinitions();
    const int64 iMultiplier = kSpeeds.At(uiIndex)->GetCostMultiplier();
    if (iMultiplier > 0) iPlayerCO2Footprint = (iPlayerCO2Footprint / iMultiplier) * 100;
    if (iPlayerCO2Footprint > INT64_C(2147483647999)) return 2147483647;
    return static_cast<int>(iPlayerCO2Footprint / 1000);
}

// Linux XP2 RVA 0x29692e0
GameCore::RandomEventTypes ClimateData::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::StormID kStormID : m_aActiveStorms) {
        const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kStormID);
        if (pkStorm) {
            GetStormPlots(*pkStorm, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return pkStorm->m_eStormType;
        }
    }
    return static_cast<GameCore::RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2969640
const GameCore::Game::Climate::Storm * ClimateData::GetActiveStormAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::StormID kStormID : m_aActiveStorms) {
        const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kStormID);
        if (pkStorm) {
            GetStormPlots(*pkStorm, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return pkStorm;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2969760
GameCore::StormID ClimateData::GetActiveStormIDAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::StormID kStormID : m_aActiveStorms) {
        const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kStormID);
        if (pkStorm) {
            GetStormPlots(*pkStorm, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return kStormID;
        }
    }
    return GameCore::StormID();
}

// Linux XP2 RVA 0x2969a50
int ClimateData::GetPreviousStormDistanceFromPlot(int iPlotIndex) const {
    int iReturnValue = INT_MAX;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    for (const GameCore::Game::Climate::Storm & kStorm : m_aStorms.get()) {
        const int iCurrentIndex = kStorm.GetTurnEndPlot();
        if (iCurrentIndex >= 0) {
            const int iDistance = pkMap->GetPlotDistance(iPlotIndex, iCurrentIndex);
            if (iDistance < iReturnValue) iReturnValue = iDistance;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2969450
uint ClimateData::GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    aReturnValue.clear();
    const auto & kRandomEventDefinitions = GameCore::Definitions::GetRandomEventDefinitions();
    const auto * pMap = GameCore::Context::Globals::GetMap();
    if (kStorm.m_bActive) {
        const int iCurrentPlot = kStorm.m_iCurrentPlot;
        if (iCurrentPlot >= 0) {
            const auto * pCurrentPlot = pMap->GetPlot(iCurrentPlot);
            const GameCore::PlotCoord kLocation = pCurrentPlot->GetLocation();
            aReturnValue.push_back(iCurrentPlot);

            const auto * pRandomEvent = kRandomEventDefinitions.Find(static_cast<uint32>(kStorm.m_eStormType));
            if (pRandomEvent) {
                const int iHexes = pRandomEvent->GetHexes();
                if (iHexes >= 2) {
                    if (iHexes == 3) {
                        const auto * pPlot = pMap->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(0));
                        if (pPlot) aReturnValue.push_back(pPlot->GetIndex());

                        pPlot = pMap->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(5));
                        if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                    } else if (iHexes == 7) {
                        for (int iDirection = 0; iDirection < 6; ++iDirection) {
                            const auto * pPlot = pMap->GetAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(iDirection));
                            if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                        }
                    } else if (iHexes == 19) {
                        for (int iDX = -2; iDX < 3; ++iDX) {
                            for (int iDY = -2; iDY < 3; ++iDY) {
                                const auto * pPlot = pMap->GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, 2);
                                if (pPlot) aReturnValue.push_back(pPlot->GetIndex());
                            }
                        }
                    }
                }
            }
        }
    }
    return aReturnValue.size();
}

// Linux XP2 RVA 0x2969b20
bool ClimateData::IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const {
    const auto & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector aPlots;
    GetStormPlots(kStorm, aPlots);
    bool bRevealed = false;
    auto it = aPlots.begin();
    const auto end = aPlots.end();
    if (it != end) {
        do {
            const int iPlot = *it;
            bRevealed = kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlot));
            ++it;
        } while (it != end && !bRevealed);
    }
    return bRevealed;
}

// Linux XP2 RVA 0x29749f0
uint StormModel::GetStormPlots(const GameCore::Game::Climate::Storm & kStorm, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    return ClimateData::GetStormPlots(kStorm, kPlots);
}

// Linux XP2 RVA 0x2974b60
bool StormModel::IsStormRevealed(const GameCore::Game::Climate::Storm & kStorm, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsStormRevealed(kStorm, ePlayer);
}

// Linux XP2 RVA 0x2969ad0
uint ClimateData::GetStormPlots(const GameCore::StormID kID, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    const GameCore::Game::Climate::Storm * pkStorm = GetStormByID(kID);
    if (pkStorm) return GetStormPlots(*pkStorm, aReturnValue);
    aReturnValue.clear();
    return 0;
}

// Linux XP2 RVA 0x2969be0
bool ClimateData::IsStormRevealed(const GameCore::StormID kID, GameCore::PlayerTypes ePlayer) const {
    bool bReturnValue = false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetStormPlots(kID, kPlots);
    auto it = kPlots.begin();
    const auto end = kPlots.end();
    if (it != end) {
        do {
            const int iPlotIndex = *it;
            bReturnValue = kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex));
            ++it;
        } while (it != end && !bReturnValue);
    }
    return bReturnValue;
}

// Linux XP2 RVA 0x2969cb0
bool ClimateData::HasHexSufferedStorm(int iPlotIndex) const {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    (void)pkMap;
    for (const GameCore::Game::Climate::Storm & kStorm : m_aStorms.get()) {
        if (eastl::find(kStorm.m_aPlotsAffected.begin(), kStorm.m_aPlotsAffected.end(), iPlotIndex) != kStorm.m_aPlotsAffected.end())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2969e40
GameCore::RandomEventTypes ClimateData::GetActiveDroughtTypeAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::DroughtID kDroughtID : m_aActiveDroughts) {
        const GameCore::Game::Climate::Drought * pkDrought = GetDroughtByID(kDroughtID);
        if (pkDrought && pkDrought->IsActive()) {
            GetDroughtPlots(*pkDrought, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end())
                return pkDrought->m_eDroughtType;
        }
    }
    return static_cast<GameCore::RandomEventTypes>(-1);
}

// Linux XP2 RVA 0x2969fc0
uint ClimateData::GetDroughtPlots(const GameCore::Game::Climate::Drought & kDrought, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    aReturnValue.clear();
    aReturnValue = kDrought.m_aTurnEndPlots;
    return aReturnValue.size();
}

// Linux XP2 RVA 0x2969ff0
const GameCore::Game::Climate::Drought * ClimateData::GetActiveDroughtAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::DroughtID kDroughtID : m_aActiveDroughts) {
        const GameCore::Game::Climate::Drought * pkDrought = GetDroughtByID(kDroughtID);
        if (pkDrought && pkDrought->IsActive()) {
            GetDroughtPlots(*pkDrought, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end()) return pkDrought;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x296a120
GameCore::DroughtID ClimateData::GetActiveDroughtIDAtPlot(int iPlotIndex) const {
    GameCore::Game::Climate::PlotIndexVector kPlots;
    for (const GameCore::DroughtID kDroughtID : m_aActiveDroughts) {
        const GameCore::Game::Climate::Drought * pkDrought = GetDroughtByID(kDroughtID);
        if (pkDrought && pkDrought->IsActive()) {
            GetDroughtPlots(*pkDrought, kPlots);
            if (eastl::find(kPlots.begin(), kPlots.end(), iPlotIndex) != kPlots.end()) return kDroughtID;
        }
    }
    return GameCore::DroughtID();
}

// Linux XP2 RVA 0x296a420
int ClimateData::GetPreviousDroughtDistanceFromPlot(int iPlotIndex) const {
    int iReturnValue = INT_MAX;
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    for (const GameCore::Game::Climate::Drought & kDrought : m_aDroughts.get()) {
        const int iCurrentIndex = kDrought.GetTurnEndPlot();
        if (iCurrentIndex >= 0) {
            const int iDistance = pkMap->GetPlotDistance(iPlotIndex, iCurrentIndex);
            if (iDistance < iReturnValue) iReturnValue = iDistance;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x296a530
bool ClimateData::IsDroughtRevealed(const GameCore::Game::Climate::Drought & kDrought, GameCore::PlayerTypes ePlayer) const {
    if (!kDrought.IsActive()) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetDroughtPlots(kDrought, kPlots);
    for (int iPlotIndex : kPlots)
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
    return false;
}

// Linux XP2 RVA 0x2974c10
bool DroughtModel::IsDroughtRevealed(const GameCore::Game::Climate::Drought & kDrought, GameCore::PlayerTypes ePlayer) const {
    return ClimateData::IsDroughtRevealed(kDrought, ePlayer);
}

// Linux XP2 RVA 0x296a5f0
bool ClimateData::IsDroughtRevealed(const GameCore::DroughtID kID, GameCore::PlayerTypes ePlayer) const {
    if (!IsDroughtActive(kID)) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetDroughtPlots(kID, kPlots);
    for (int iPlotIndex : kPlots)
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
    return false;
}

// Linux XP2 RVA 0x296a810
uint ClimateData::GetOneOffPlots(const GameCore::OneOffID kID, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    const GameCore::Game::Climate::OneOff * pOneOff = GetOneOffByID(kID);
    if (pOneOff) return GetOneOffPlots(*pOneOff, kPlots);
    kPlots.clear();
    return 0;
}

// Linux XP2 RVA 0x296a860
uint ClimateData::GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const {
    kPlots.clear();
    kPlots = kOneOff.GetPlots();
    return kPlots.size();
}

// Linux XP2 RVA 0x296a8a0
bool ClimateData::IsOneOffRevealed(const GameCore::OneOffID kID, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Game::Climate::OneOff * kOneOff = GetOneOffByID(kID);
    return kOneOff && IsOneOffRevealed(*kOneOff, ePlayer);
}

// Linux XP2 RVA 0x296a8f0
bool ClimateData::IsOneOffRevealed(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::PlayerTypes ePlayer) const {
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    GameCore::Game::Climate::PlotIndexVector kPlots;
    GetOneOffPlots(kOneOff, kPlots);
    for (int iPlotIndex : kPlots)
        if (kPlayer.GetVisibility().IsRevealed(static_cast<uint>(iPlotIndex))) return true;
    return false;
}

} // namespace GameCore::Game::Climate

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2968b20
int ClimateData::GetClimateChangeFromRealism() const {
    const auto realism = RandomEvents::Get().GetRealism();
    const auto* row = Definitions::GetRealismSettingDefinitions().At(static_cast<unsigned>(realism));
    return row ? row->GetClimateChangePoints() : 0;
}

// Linux XP2 RVA 0x2975300
int ClimateDataModel::GetClimateChangeFromRealism() const {
    return ClimateData::GetClimateChangeFromRealism();
}

// Linux XP2 RVA 0x2968b60
int ClimateData::GetClimateChangeFromTemperature() const {
    return FixedPointT<8>(GetTemperatureChange() * 2.0f).AsInt();
}

// Linux XP2 RVA 0x2968b90
float ClimateData::GetTemperatureChange() const {
    const auto* map = Context::Globals::GetMap();
    if (!map) return 0.0f;
    const auto* size = Definitions::GetMapDefinitions().At(static_cast<unsigned>(map->GetMapSize()));
    if (!size) return 0.0f;
    const auto* row = Definitions::GetMap_XP2Definitions().Find(size->GetMapSizeTypeHash());
    if (!row) return 0.0f;
    const int perDegree = row->GetCO2For1DegreeTempRise();
    if (perDegree < 1000) return 0.0f;
    const float divisor = static_cast<float>(perDegree / 1000);
    const float footprint = static_cast<float>(GetTotalCO2Footprint());
    return footprint / divisor;
}

// Linux XP2 RVA 0x2968c50
int ClimateData::GetTotalCO2Footprint() const {
    std::int64_t total = 0;
    for (const auto* player : Player::Manager::GetInstance().GetWasEverAliveMajors())
        total += GetPlayerCO2Footprint(player->GetID(), false);
    const int percent = static_cast<int>(GetCO2FootprintModifier() + 100u);
    const auto product = static_cast<std::int64_t>(static_cast<std::uint64_t>(total) * percent);
    constexpr int maximum = std::numeric_limits<int>::max();
    if (product > static_cast<std::int64_t>(maximum) * 100 + 99) return maximum;
    return static_cast<int>(product / 100);
}

// Linux XP2 RVA 0x296a6e0
bool ClimateData::IsDroughtRelatedImprovement(RandomEventTypes event, ImprovementTypes improvement) const {
    const auto* row = Definitions::GetRandomEventDefinitions().Find(static_cast<unsigned>(event));
    if (!row) return false;
    for (const auto* entry : row->GetPillagedImprovementCollection()) {
        const auto* definition = Definitions::GetImprovementDefinitions().Find(entry->GetImprovementType());
        if (definition->GetCollectionIndex() == static_cast<unsigned>(improvement)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2968b00
int ClimateData::GetClimateChangeLevel() const {
    return GetClimateChangeFromRealism() + GetClimateChangeFromTemperature();
}

// Linux XP2 RVA 0x29752f0
int ClimateData::GetClimateChangeForLastSeaLevelEvent() const {
    return m_iClimateChangeForLastSeaLevelEvent.get();
}

// Linux XP2 RVA 0x2975320
int ClimateData::GetSeverityForLastSeaLevelEvent() const {
    return m_iSeverityForLastSeaLevelEvent.get();
}

// Linux XP2 RVA 0x2939650
int ClimateData::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_aThisTurnCO2Footprint.get()[static_cast<uint>(ePlayer)];
}

// Linux XP2 RVA 0x2939680
int ClimateData::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    return m_aLastTurnCO2Footprint.get()[static_cast<uint>(ePlayer)];
}

// Linux XP2 RVA 0x29396b0
int ClimateData::GetLastTurnWorstCO2() const {
    return m_iLastTurnWorstCO2Footprint.get();
}

// Linux XP2 RVA 0x29396d0
int ClimateData::GetLastTurnAverageCO2() const {
    return m_iLastTurnAverageCO2Footprint.get();
}

// Linux XP2 RVA 0x2c87e30
int ClimateData::GetTilesFlooded() const {
    return m_iTilesFlooded.get();
}

// Linux XP2 RVA 0x2c87e40
int ClimateData::GetTilesSubmerged() const {
    return m_iTilesSubmerged.get();
}

// Linux XP2 RVA 0x2974390
int ClimateData::GetTotalForestedTiles() const {
    return m_iTotalForestedTiles.get();
}

// Linux XP2 RVA 0x29752c0
int ClimateData::GetTurnFirstResourceConsumed() const {
    return m_iTurnFirstResourceConsumed.get();
}

// Linux XP2 RVA 0x2c87e50
int ClimateData::GetCumulativeDeforestationPoints() const {
    return m_iCumulativeDeforestationPoints.get();
}

// Linux XP2 RVA 0x2973ee0
int ClimateData::GetCO2FootprintModifier() const {
    return m_iCO2FootprintModifier.get();
}

// Linux XP2 RVA 0x2c87e60
GameCore::DeforestationTypes ClimateData::GetDeforestationType() const {
    return m_eDeforestationType.get();
}

// Linux XP2 RVA 0x2c87e70
int ClimateData::GetNextIceLossTurns() const {
    return m_iNextIceLossTurns.get();
}

// Linux XP2 RVA 0x2c87e80
int ClimateData::GetNextSeaLevelRiseTurns() const {
    return m_iNextSeaLevelRiseTurns.get();
}

// Linux XP2 RVA 0x2dea550
bool ClimateData::HaltFloodFertility() const {
    return m_bHaltFloodFertility.get();
}

// Linux XP2 RVA 0x29753a0
bool ClimateData::HaltStormFertility() const {
    return m_bHaltStormFertility.get();
}

// Linux XP2 RVA 0x29753c0
int ClimateData::GetFertilityRemovalChance() const {
    return m_iFertilityRemovalChance.get();
}

// Linux XP2 RVA 0x2968f90
int ClimateData::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    for (const auto& item : m_aResourcesExpended.get()) {
        if (item.m_ePlayer == ePlayer && item.m_eResource == eResource) {
            if (bLastTurn) return item.m_xLastTurnAmount.AsInt();
            else return item.m_xAmount.AsInt();
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2969060
int ClimateData::GetPlayerRawResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    for (const auto& item : m_aResourcesExpended.get()) {
        if (item.m_ePlayer == ePlayer && item.m_eResource == eResource) {
            if (bLastTurn) return item.m_xRawLastTurnAmount.AsInt();
            else return item.m_xRawAmount.AsInt();
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2969010
int ClimateData::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    for (const auto& item : m_aCarbonSequestered.get())
        if (item.m_ePlayer == ePlayer) return item.m_iAmount;
    return 0;
}

// Linux XP2 RVA 0x2a13b70
const GameCore::Game::Climate::CO2ByUsageTypeList & ClimateData::GetCO2ByUsageTypeList() const {
    return m_aCO2ByUsageType.get();
}

// Linux XP2 RVA 0x2969880
int ClimateData::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& site : m_aStorms.get())
        if (site.m_eStormType == eEvent && site.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x29698e0
int ClimateData::GetNumStorms() const {
    return static_cast<int>(m_aStorms.get().size());
}

// Linux XP2 RVA 0x29698f0
int ClimateData::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (auto id : m_aActiveStorms) {
        const auto* site = GetStormByID(id);
        if (site && site->m_eStormType == eEvent && site->m_eSeverity == eSeverity) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x29699a0
int ClimateData::GetNumActiveStorms() const {
    return static_cast<int>(m_aActiveStorms.size());
}

// Linux XP2 RVA 0x29699b0
const GameCore::Game::Climate::Storm * ClimateData::GetStormByIndex(int iStormIndex) const {
    if (iStormIndex < 0 || iStormIndex >= static_cast<int>(m_aStorms.get().size())) return nullptr;
    return &m_aStorms.get()[iStormIndex];
}

// Linux XP2 RVA 0x29699f0
const GameCore::Game::Climate::Storm * ClimateData::GetActiveStormByIndex(int iStormIndex) const {
    if (static_cast<uint>(iStormIndex) >= m_aActiveStorms.size()) return nullptr;
    return GetStormByID(m_aActiveStorms[iStormIndex]);
}

// Linux XP2 RVA 0x2969400
const GameCore::Game::Climate::Storm * ClimateData::GetStormByID(const GameCore::StormID kID) const {
    // XP2 calls GetID() once before the bounds check.
    static_cast<void>(kID.GetID());
    if (kID.GetID() >= m_aStorms.get().size()) return nullptr;
    return &m_aStorms.get()[kID.GetID()];
}

// Linux XP2 RVA 0x29691f0
bool ClimateData::HaveActiveStorm() const {
    return m_aActiveStorms.size() != 0;
}

// Linux XP2 RVA 0x2969210
GameCore::StormID ClimateData::GetFirstActiveStorm() const {
    return HaveActiveStorm() ? m_aActiveStorms[0] : StormID();
}

// Linux XP2 RVA 0x2969260
GameCore::StormID ClimateData::GetNextActiveStorm(const GameCore::StormID kID) const {
    for (auto it = m_aActiveStorms.begin(); it != m_aActiveStorms.end(); ++it) {
        if (*it == kID) {
            if (++it != m_aActiveStorms.end()) return *it;
            break;
        }
    }
    return StormID();
}

// Linux XP2 RVA 0x296a250
int ClimateData::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (const auto& site : m_aDroughts.get())
        if (site.m_eDroughtType == eEvent && site.m_eSeverity == eSeverity) ++count;
    return count;
}

// Linux XP2 RVA 0x296a2b0
int ClimateData::GetNumDroughts() const {
    return static_cast<int>(m_aDroughts.get().size());
}

// Linux XP2 RVA 0x296a2c0
int ClimateData::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    int count = 0;
    for (auto id : m_aActiveDroughts) {
        const auto* site = GetDroughtByID(id);
        if (site && site->m_eDroughtType == eEvent && site->m_eSeverity == eSeverity) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x296a370
int ClimateData::GetNumActiveDroughts() const {
    return static_cast<int>(m_aActiveDroughts.size());
}

// Linux XP2 RVA 0x296a380
const GameCore::Game::Climate::Drought * ClimateData::GetDroughtByIndex(int iDroughtIndex) const {
    if (iDroughtIndex < 0 || iDroughtIndex >= static_cast<int>(m_aDroughts.get().size())) return nullptr;
    return &m_aDroughts.get()[iDroughtIndex];
}

// Linux XP2 RVA 0x296a3c0
const GameCore::Game::Climate::Drought * ClimateData::GetActiveDroughtByIndex(int iDroughtIndex) const {
    if (static_cast<uint>(iDroughtIndex) >= m_aActiveDroughts.size()) return nullptr;
    return GetDroughtByID(m_aActiveDroughts[iDroughtIndex]);
}

// Linux XP2 RVA 0x2969f70
const GameCore::Game::Climate::Drought * ClimateData::GetDroughtByID(const GameCore::DroughtID kID) const {
    // XP2 calls GetID() once before the bounds check.
    static_cast<void>(kID.GetID());
    if (kID.GetID() >= m_aDroughts.get().size()) return nullptr;
    return &m_aDroughts.get()[kID.GetID()];
}

// Linux XP2 RVA 0x2969d50
bool ClimateData::HaveActiveDrought() const {
    return m_aActiveDroughts.size() != 0;
}

// Linux XP2 RVA 0x2969d70
GameCore::DroughtID ClimateData::GetFirstActiveDrought() const {
    return HaveActiveDrought() ? m_aActiveDroughts[0] : DroughtID();
}

// Linux XP2 RVA 0x2969dc0
GameCore::DroughtID ClimateData::GetNextActiveDrought(const GameCore::DroughtID kID) const {
    for (auto it = m_aActiveDroughts.begin(); it != m_aActiveDroughts.end(); ++it) {
        if (*it == kID) {
            if (++it != m_aActiveDroughts.end()) return *it;
            break;
        }
    }
    return DroughtID();
}

// Linux XP2 RVA 0x296a4a0
uint ClimateData::GetDroughtPlots(const GameCore::DroughtID kID, GameCore::Game::Climate::PlotIndexVector & aReturnValue) const {
    if (const auto* drought = GetDroughtByID(kID)) return GetDroughtPlots(*drought, aReturnValue);
    aReturnValue.clear();
    return 0;
}

// Linux XP2 RVA 0x296a4f0
bool ClimateData::IsDroughtActive(const GameCore::DroughtID kID) const {
    const auto* drought = GetDroughtByID(kID);
    return drought && drought->IsActive();
}

// Linux XP2 RVA 0x296a780
const GameCore::Game::Climate::OneOff * ClimateData::GetOneOffByIndex(int iOneOffIndex) const {
    if (iOneOffIndex < 0 || iOneOffIndex >= static_cast<int>(m_aOneOffs.get().size())) return nullptr;
    return &m_aOneOffs.get()[iOneOffIndex];
}

// Linux XP2 RVA 0x296a7c0
const GameCore::Game::Climate::OneOff * ClimateData::GetOneOffByID(const GameCore::OneOffID kID) const {
    // XP2 calls GetID() once before the bounds check.
    static_cast<void>(kID.GetID());
    if (kID.GetID() >= m_aOneOffs.get().size()) return nullptr;
    return &m_aOneOffs.get()[kID.GetID()];
}

// Linux XP2 RVA 0x2975050
AutoVariableString CarbonSequestered::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_iAmount=%i", m_ePlayer, m_iAmount);
    return text;
}

// Linux XP2 RVA 0x2974fe0
AutoVariableString ResourceConsumed::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePlayer=%i, m_eResource=%i, m_xAmount=%i",
        m_ePlayer, m_eResource, m_xAmount.AsInt());
    return text;
}

} // namespace GameCore::Game::Climate

// Linux XP2 RVA 0x29729a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::ResourceConsumed & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x29729f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::CarbonSequestered & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
