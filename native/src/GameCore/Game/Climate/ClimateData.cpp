#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Game/Climate/Footprint.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/OneOffID.hpp"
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
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2968b20
int ClimateData::GetClimateChangeFromRealism() const {
    const auto realism = RandomEvents::Get().GetRealism();
    const auto* row = Definitions::GetRealismSettingDefinitions().At(static_cast<unsigned>(realism));
    return row ? row->GetClimateChangePoints() : 0;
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

} // namespace GameCore::Game::Climate
