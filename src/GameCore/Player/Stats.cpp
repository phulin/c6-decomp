#include "GameCore/Player/TreasuryAccess.inl"
#include "c6elems.hpp"
#include "GameCore/Congress/Discussion.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Player/ReligionAccess.inl"
#include "Localization/String.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameAttribute.inl"
#include "GameCore/Definition/TerrainClass.inl"
#include "GameCore/Definition/Terrain.inl"
#include "GameCore/Player/Instance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableCopy.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameAttribute.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include <algorithm>

// Both terrain bit accesses in GetNumDifferentTerrainTypesForCities can unwind.
extern template bool& Types::Vector<bool, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b7dbc0
Stats::Stats(const GameCore::Player::Instance* player)
    : m_syncArchive(*this, AutoVariableString("PlayerStats"), AutoVariable::GetSyncManager()),
      m_iMaxMeleeStrengthTrained("m_iMaxMeleeStrengthTrained", m_syncArchive),
      m_iMaxRangedStrengthTrained("m_iMaxRangedStrengthTrained", m_syncArchive),
      m_iMaxBombardStrengthTrained("m_iMaxBombardStrengthTrained", m_syncArchive),
      m_iMilitaryStrength("m_iMilitaryStrength", m_syncArchive),
      m_iAirMilitaryStrength("m_iAirMilitaryStrength", m_syncArchive),
      m_iLandMilitaryStrength("m_iLandMilitaryStrength", m_syncArchive),
      m_iNavalMilitaryStrength("m_iNavalMilitaryStrength", m_syncArchive),
      m_iMilitaryStrengthFromGold("m_iMilitaryStrengthFromGold", m_syncArchive, 0, false),
      m_iBarbariansKilled("m_iBarbariansKilled", m_syncArchive),
      m_iBarbarianCampsCleared("m_iBarbarianCampsCleared", m_syncArchive),
      m_iTilesPillaged("m_iTilesPillaged", m_syncArchive),
      m_iCitiesRevolted("m_iCitiesRevolted", m_syncArchive),
      m_iCitiesAnnexed("m_iCitiesAnnexed", m_syncArchive),
      m_iWMDCityHits("m_iWMDCityHits", m_syncArchive),
      m_iTotalCitiesLostToDisloyalty("m_iTotalCitiesLostToDisloyalty", m_syncArchive),
      m_iTotalCitiesGainedFromDisloyalty("m_iTotalCitiesGainedFromDisloyalty", m_syncArchive),
      m_iTotalNumberOfAlliancesFormed("m_iTotalNumberOfAlliancesFormed", m_syncArchive),
      m_iTotalNumberOfEmergencyAlliancesFormed("m_iTotalNumberOfEmergencyAlliancesFormed", m_syncArchive),
      m_iGoldSpentLevying("m_iGoldSpentLevying", m_syncArchive),
      m_iEmergenciesJoined("m_iEmergenciesJoined", m_syncArchive),
      m_iDiplomaticVictoryPoints("m_iDiplomaticVictoryPoints", m_syncArchive),
      m_iTotalGovernorsAppointed("m_iTotalGovernorsAppointed", m_syncArchive),
      m_iTotalGovernorAssignments("m_iTotalGovernorAssignments", m_syncArchive),
      m_iLifetimeFavor("m_iLifetimeFavor", m_syncArchive),
      m_iCurrentTurnFavor("m_iCurrentTurnFavor", m_syncArchive),
      m_iLastTurnFavor("m_iLastTurnFavor", m_syncArchive),
      m_xScienceVictoryPoints("m_xScienceVictoryPoints", m_syncArchive),
      m_xScienceVictoryPointsPerTurn("m_xScienceVictoryPointsPerTurn", m_syncArchive),
      m_aiNumUnitsConstructed("m_aiNumUnitsConstructed", m_syncArchive),
      m_aiNumProjectsAdvanced("m_aiNumProjectsAdvanced", m_syncArchive),
      m_aiWondersLostPlots("m_aiWondersLostPlots", m_syncArchive),
      m_axCachedYields("m_axCachedYields", m_syncArchive),
      m_aRemovedFeatureCounts("m_aRemovedFeatureCounts", m_syncArchive),
      m_aNationalParkCounts("m_aNationalParkCounts", m_syncArchive),
      m_aPlacedForestCounts("m_aPlacedForestCounts", m_syncArchive),
      m_aKnownWMDCounts("m_aKnownWMDCounts", m_syncArchive),
      m_aClearedBanditCampCounts("m_aClearedBanditCampCounts", m_syncArchive),
      m_aCityStateWarCounts("m_aCityStateWarCounts", m_syncArchive),
      m_aPlayersRevived("m_aPlayersRevived", m_syncArchive),
      m_FertilityAddedByDroughts("m_FertilityAddedByDroughts", m_syncArchive),
      m_TilesDamagedByDroughts("m_TilesDamagedByDroughts", m_syncArchive),
      m_PopulationLostByDroughts("m_PopulationLostByDroughts", m_syncArchive),
      m_UnitsKilledByDroughts("m_UnitsKilledByDroughts", m_syncArchive),
      m_FertilityAddedByFloods("m_FertilityAddedByFloods", m_syncArchive),
      m_TilesDamagedByFloods("m_TilesDamagedByFloods", m_syncArchive),
      m_PopulationLostByFloods("m_PopulationLostByFloods", m_syncArchive),
      m_UnitsKilledByFloods("m_UnitsKilledByFloods", m_syncArchive),
      m_FertilityAddedByStorms("m_FertilityAddedByStorms", m_syncArchive),
      m_TilesDamagedByStorms("m_TilesDamagedByStorms", m_syncArchive),
      m_PopulationLostByStorms("m_PopulationLostByStorms", m_syncArchive),
      m_UnitsKilledByStorms("m_UnitsKilledByStorms", m_syncArchive),
      m_FertilityAddedByVolcanos("m_FertilityAddedByVolcanos", m_syncArchive),
      m_TilesDamagedByVolcanos("m_TilesDamagedByVolcanos", m_syncArchive),
      m_PopulationLostByVolcanos("m_PopulationLostByVolcanos", m_syncArchive),
      m_UnitsKilledByVolcanos("m_UnitsKilledByVolcanos", m_syncArchive),
      m_pPlayer(player) {}

// Linux XP2 RVA 0x2b7f6a0
void Stats::Initialize(GameCore::Player::Instance* pkPlayer) {
    m_pPlayer = pkPlayer;
    if (pkPlayer->IsScratch()) {
        m_syncArchive.SetID(0xffffffffu);
    } else {
        const ComponentID id(GetPlayer().GetID(), 0, ComponentID::PLAYER_STATS);
        m_syncArchive.SetID(id.GetBits());
    }
    m_aRemovedFeatureCounts.edit().assign(64, 0);
    m_aNationalParkCounts.edit().assign(64, 0);
    m_aPlacedForestCounts.edit().assign(64, 0);
    m_aKnownWMDCounts.edit().assign(64, 0);
    m_aClearedBanditCampCounts.edit().assign(64, 0);
    m_aCityStateWarCounts.edit().assign(64, 0);
    m_aPlayersRevived.edit().assign(64, 0);
    auto& signals = Context::Globals::GetGame()->GetSignals();
    m_onCityTransferred = signals.OnCityTransferred.Subscribe(
        Message::Slot(this, &Stats::OnCityTransferred));
    if (!pkPlayer->IsScratch()) {
        m_OnRandomEventDamageEventHandle = signals.OnRandomEventDamage.Subscribe(
            Message::Slot(this, &Stats::OnRandomEventDamage));
    }
    Reset();
}

// Linux XP2 RVA 0x2b7f910
void Stats::OnCityTransferred(const GameCore::City::Instance* city, GameCore::PlayerTypes toPlayer,
    GameCore::CityTransferTypes reason) {
    if (reason != GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY) return;
    if (city->GetOwner() == m_pPlayer->GetID()) {
        ++m_iCitiesRevolted;
    } else if (toPlayer == m_pPlayer->GetID()) {
        ++m_iCitiesAnnexed;
    }
}

// Linux XP2 RVA 0x2b7f9c0
void Stats::OnRandomEventDamage(GameCore::RandomEventTypes eEvent,
    const GameCore::Game::PlayerRandomDamageArray& damages) {
    if (!GetPlayer().WasEverAlive() || GetPlayer().IsScratch()) return;
    const auto playerID = GetPlayer().GetID();
    const auto* event = Definitions::GetRandomEventDefinitions().Find(static_cast<uint>(eEvent));
    if (!event) return;

    switch (event->GetEffectOperatorTypeHash()) {
    case 0x949223bau:
        m_FertilityAddedByDroughts.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByDroughts.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByDroughts.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByDroughts.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    case 0x4916dab4u:
        m_FertilityAddedByFloods.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByFloods.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByFloods.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByFloods.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    case 0xf927ed0au:
        m_FertilityAddedByStorms.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByStorms.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByStorms.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByStorms.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    case 0x31fbdf53u:
        m_FertilityAddedByVolcanos.edit() += damages.GetFertilityAdded(playerID);
        m_PopulationLostByVolcanos.edit() += damages.GetKilledPopCount(playerID);
        m_TilesDamagedByVolcanos.edit() += damages.GetAffectedTilesCount(playerID);
        m_UnitsKilledByVolcanos.edit() += damages.GetKilledUnitsCount(playerID);
        break;
    }
}

// Linux XP2 RVA 0x2b7d5b0
void Stats::Reset() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_aiNumUnitsConstructed.edit().clear();
    m_aiNumUnitsConstructed.edit().resize(units.GetCount(), 0);
    const auto& projects = Definitions::GetProjectDefinitions();
    m_aiNumProjectsAdvanced.edit().clear();
    m_aiNumProjectsAdvanced.edit().resize(projects.GetCount(), 0);
    m_aiWondersLostPlots.edit().clear();
    m_axCachedYields.edit().clear();
    auto& cachedYields = m_axCachedYields.edit();
    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    cachedYields.resize(yieldCount, GameCore::FixedPoint(0));
    m_iMaxMeleeStrengthTrained = 0;
    m_iMaxRangedStrengthTrained = 0;
    m_iMaxBombardStrengthTrained = 0;
    m_iMilitaryStrength = 0;
    m_iMilitaryStrengthFromGold = 0;
    m_iAirMilitaryStrength = 0;
    m_iLandMilitaryStrength = 0;
    m_iNavalMilitaryStrength = 0;
    m_iBarbariansKilled = 0;
    m_iBarbarianCampsCleared = 0;
    m_iTilesPillaged = 0;
    m_iWMDCityHits = 0;
    m_iCitiesRevolted = 0;
    m_iCitiesAnnexed = 0;
    m_iTotalCitiesLostToDisloyalty = 0;
    m_iTotalCitiesGainedFromDisloyalty = 0;
    m_iTotalNumberOfAlliancesFormed = 0;
    m_iTotalNumberOfEmergencyAlliancesFormed = 0;
    m_iGoldSpentLevying = 0;
    m_iEmergenciesJoined = 0;
    m_iTotalGovernorsAppointed = 0;
    m_iTotalGovernorAssignments = 0;
    m_iDiplomaticVictoryPoints.edit() = TrackedValue(true, GameCore::FixedPoint(0));
    m_iLastTurnFavor = 0;
    m_iLifetimeFavor = 0;
    m_iCurrentTurnFavor = 0;
    m_xScienceVictoryPoints = GameCore::FixedPoint(0);
    m_xScienceVictoryPointsPerTurn = GameCore::FixedPoint(0);
    m_aRemovedFeatureCounts.edit().assign(64, 0);
    m_aNationalParkCounts.edit().assign(64, 0);
    m_aPlacedForestCounts.edit().assign(64, 0);
    m_aKnownWMDCounts.edit().assign(64, 0);
    m_aClearedBanditCampCounts.edit().assign(64, 0);
    m_aCityStateWarCounts.edit().assign(64, 0);
    m_aPlayersRevived.edit().assign(64, 0);
    m_FertilityAddedByDroughts = 0;
    m_TilesDamagedByDroughts = 0;
    m_PopulationLostByDroughts = 0;
    m_UnitsKilledByDroughts = 0;
    m_FertilityAddedByFloods = 0;
    m_TilesDamagedByFloods = 0;
    m_PopulationLostByFloods = 0;
    m_UnitsKilledByFloods = 0;
    m_FertilityAddedByStorms = 0;
    m_TilesDamagedByStorms = 0;
    m_PopulationLostByStorms = 0;
    m_UnitsKilledByStorms = 0;
    m_FertilityAddedByVolcanos = 0;
    m_TilesDamagedByVolcanos = 0;
    m_PopulationLostByVolcanos = 0;
    m_UnitsKilledByVolcanos = 0;
}

// Linux XP2 RVA 0x2b7f0e0
Stats::~Stats() {
    Uninitialize();
}

// Linux XP2 RVA 0x2b83690
TrackedValue & Stats::ChangeDiplomaticVictoryPoints() {
    return m_iDiplomaticVictoryPoints.edit();
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2425420
int Stats::GetMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer) const {
    return m_aCityStateWarCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2425d20
int Stats::GetBarbariansKilled() const {
    return m_iBarbariansKilled.get();
}

// Linux XP2 RVA 0x2425d30
int Stats::GetBarbarianCampsCleared() const {
    return m_iBarbarianCampsCleared.get();
}

// Linux XP2 RVA 0x2425f30
int Stats::GetWMDCityHits() const noexcept {
    return m_iWMDCityHits.get();
}

// Linux XP2 RVA 0x24292e0
int Stats::GetNumCitiesAnnexed() const {
    return m_iCitiesAnnexed.get();
}

// Linux XP2 RVA 0x24292f0
int Stats::GetNumCitiesRevolted() const {
    return m_iCitiesRevolted.get();
}

// Linux XP2 RVA 0x263d280
void Stats::ChangeBarbarianCampsCleared(int iDelta) {
    m_iBarbarianCampsCleared = m_iBarbarianCampsCleared.get() + iDelta;
}

// Linux XP2 RVA 0x2645850
int Stats::GetNumCivicsCompleted() const {
    return GetNumCivicsCulturevated();
}

// Linux XP2 RVA 0x2849bf0
void Stats::ChangeBarbariansKilled(int iDelta) {
    m_iBarbariansKilled = m_iBarbariansKilled.get() + iDelta;
}

// Linux XP2 RVA 0x28e0a50
void Stats::ChangeNumPillagedTiles(int iDelta) {
    m_iTilesPillaged = m_iTilesPillaged.get() + iDelta;
}

// Linux XP2 RVA 0x2ab7730
void Stats::ChangeMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer, int delta) {
    m_aCityStateWarCounts.edit()[static_cast<size_t>(otherPlayer)] += delta;
}

// Linux XP2 RVA 0x2ab77d0
void Stats::ChangePlayerRevived(GameCore::PlayerTypes otherPlayer, bool newData) {
    m_aPlayersRevived.edit()[static_cast<size_t>(otherPlayer)] = newData;
}

// Linux XP2 RVA 0x2b801c0
GameCore::FixedPoint Stats::GetScienceVictoryPointsPerTurn() const {
    return m_xScienceVictoryPointsPerTurn.get();
}

// Linux XP2 RVA 0x2b81a70
int Stats::GetMaxMeleeStrengthTrained() const {
    return m_iMaxMeleeStrengthTrained.get();
}

// Linux XP2 RVA 0x2b81aa0
int Stats::GetMaxBombardStrengthTrained() const {
    return m_iMaxBombardStrengthTrained.get();
}

// Linux XP2 RVA 0x2b835d0
int Stats::GetTotalCitiesLostToDisloyalty() const {
    return m_iTotalCitiesLostToDisloyalty.get();
}

// Linux XP2 RVA 0x2b835e0
int Stats::GetTotalCitiesGainedFromDisloyalty() const {
    return m_iTotalCitiesGainedFromDisloyalty.get();
}

// Linux XP2 RVA 0x2b835f0
int Stats::GetTotalNumberOfAlliancesFormed() const {
    return m_iTotalNumberOfAlliancesFormed.get();
}

// Linux XP2 RVA 0x2b83600
int Stats::GetTotalNumberOfEmergencyAlliancesFormed() const {
    return m_iTotalNumberOfEmergencyAlliancesFormed.get();
}

// Linux XP2 RVA 0x2b83610
int Stats::GetGoldSpentLevying() const {
    return m_iGoldSpentLevying.get();
}

// Linux XP2 RVA 0x2b83620
void Stats::ChangeGoldSpentLevying(int iDelta) {
    m_iGoldSpentLevying = m_iGoldSpentLevying.get() + iDelta;
}

// Linux XP2 RVA 0x2b83640
int Stats::GetEmergenciesJoined() const {
    return m_iEmergenciesJoined.get();
}

// Linux XP2 RVA 0x2b83650
void Stats::ChangeEmergenciesJoined(int iDelta) {
    m_iEmergenciesJoined = m_iEmergenciesJoined.get() + iDelta;
}

// Linux XP2 RVA 0x2b83680
const TrackedValue & Stats::GetDiplomaticVictoryPoints() const {
    return m_iDiplomaticVictoryPoints.get();
}

// Linux XP2 RVA 0x2b837f0
GameCore::FixedPoint Stats::GetScienceVictoryPoints() const {
    return m_xScienceVictoryPoints.get();
}

// Linux XP2 RVA 0x2b83810
void Stats::ChangeScienceVictoryPointsPerTurn(GameCore::FixedPoint xDelta) {
    m_xScienceVictoryPointsPerTurn = m_xScienceVictoryPointsPerTurn.get() + xDelta;
}

// Linux XP2 RVA 0x2b838c0
int Stats::GetTotalGovernorsAppointed() const {
    return m_iTotalGovernorsAppointed.get();
}

// Linux XP2 RVA 0x2b838d0
int Stats::GetTotalGovernorAssignments() const {
    return m_iTotalGovernorAssignments.get();
}

// Linux XP2 RVA 0x2b838e0
int Stats::GetFertilityAddedByDroughts() const {
    return m_FertilityAddedByDroughts.get();
}

// Linux XP2 RVA 0x2b838f0
int Stats::GetTilesDamagedByDroughts() const {
    return m_TilesDamagedByDroughts.get();
}

// Linux XP2 RVA 0x2b83900
int Stats::GetPopulationLostByDroughts() const {
    return m_PopulationLostByDroughts.get();
}

// Linux XP2 RVA 0x2b83910
int Stats::GetUnitsKilledByDroughts() const {
    return m_UnitsKilledByDroughts.get();
}

// Linux XP2 RVA 0x2b83920
int Stats::GetFertilityAddedByFloods() const {
    return m_FertilityAddedByFloods.get();
}

// Linux XP2 RVA 0x2b83930
int Stats::GetTilesDamagedByFloods() const {
    return m_TilesDamagedByFloods.get();
}

// Linux XP2 RVA 0x2b83940
int Stats::GetPopulationLostByFloods() const {
    return m_PopulationLostByFloods.get();
}

// Linux XP2 RVA 0x2b83950
int Stats::GetUnitsKilledByFloods() const {
    return m_UnitsKilledByFloods.get();
}

// Linux XP2 RVA 0x2b83960
int Stats::GetFertilityAddedByStorms() const {
    return m_FertilityAddedByStorms.get();
}

// Linux XP2 RVA 0x2b83970
int Stats::GetTilesDamagedByStorms() const {
    return m_TilesDamagedByStorms.get();
}

// Linux XP2 RVA 0x2b83980
int Stats::GetPopulationLostByStorms() const {
    return m_PopulationLostByStorms.get();
}

// Linux XP2 RVA 0x2b83990
int Stats::GetUnitsKilledByStorms() const {
    return m_UnitsKilledByStorms.get();
}

// Linux XP2 RVA 0x2b839a0
int Stats::GetFertilityAddedByVolcanos() const {
    return m_FertilityAddedByVolcanos.get();
}

// Linux XP2 RVA 0x2b839b0
int Stats::GetTilesDamagedByVolcanos() const {
    return m_TilesDamagedByVolcanos.get();
}

// Linux XP2 RVA 0x2b839c0
int Stats::GetPopulationLostByVolcanos() const {
    return m_PopulationLostByVolcanos.get();
}

// Linux XP2 RVA 0x2b839d0
int Stats::GetUnitsKilledByVolcanos() const {
    return m_UnitsKilledByVolcanos.get();
}

// Linux XP2 RVA 0x2b848a0
int Stats::GetMetOtherPlayerPlotFeatureRemovedCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aRemovedFeatureCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84920
int Stats::GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aNationalParkCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84940
void Stats::OnPlayerPlacedFeature(GameCore::Map::Plot::Instance * pPlot, GameCore::FeatureTypes placedFeatureType) {}

// Linux XP2 RVA 0x2b849e0
int Stats::GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aPlacedForestCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84a90
int Stats::GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aKnownWMDCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84b60
int Stats::GetMetOtherPlayerClearedBanditCampCount(GameCore::PlayerTypes otherPlayer) const {
    return m_aClearedBanditCampCounts.get()[static_cast<size_t>(otherPlayer)];
}

// Linux XP2 RVA 0x2b84b80
void Stats::AddWonderLostPlot(int iPlotIndex) {
    m_aiWondersLostPlots.edit().push_back(iPlotIndex);
}

// Linux XP2 RVA 0x2b85320
const GameCore::Player::Instance & Stats::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x27ea8d0
bool Stats::GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const {
    return m_aPlayersRevived.get()[static_cast<size_t>(otherPlayer)] != 0;
}

// Linux XP2 RVA 0x2b7f670
void Stats::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_onCityTransferred.Unsubscribe();
    m_OnRandomEventDamageEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2b80b90
int Stats::GetNumBuildingsOfType(GameCore::BuildingTypes eBuilding) const {
    return GetPlayer().GetCities().GetNumBuildings(eBuilding);
}

// Linux XP2 RVA 0x2b81a80
int Stats::GetMaxRangedStrengthTrained() const {
    const int minimum = Context::Globals::GetParameters()->COMBAT_MINIMUM_CITY_STRIKE_STRENGTH();
    const int strength = m_iMaxRangedStrengthTrained.get();
    return strength >= minimum ? strength : minimum;
}

// Linux XP2 RVA 0x2b81c30
void Stats::UpdateMaxBombardStrengthTrained(int iNewUnitStrength) {
    if (m_iMaxBombardStrengthTrained.get() < iNewUnitStrength) m_iMaxBombardStrengthTrained = iNewUnitStrength;
}

// Linux XP2 RVA 0x2b83670
int Stats::GetNewFavor() const {
    return m_iCurrentTurnFavor.get() - m_iLastTurnFavor.get();
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x24274d0
int GameCore::Player::Stats::GetNumtTilesPillaged() const { return m_iTilesPillaged.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b84ba0
bool Stats::IsWonderLostPlot(int iPlotIndex) const {
    const auto& entries = m_aiWondersLostPlots.get();
    return eastl::find(entries.begin(), entries.end(), iPlotIndex) != entries.end();
}

// Linux XP2 RVA 0x2b80280
int Stats::GetNumCities() const {
    return GetPlayer().GetCities().GetList().Size();
}

// Linux XP2 RVA 0x2b802a0
int Stats::GetPopulation() const {
    uint total = 0;
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        total += it->GetPopulation();
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2b80a10
int Stats::GetNumCivicsCulturevated() const {
    return !m_pPlayer ? 0 : GetPlayer().GetCulture().GetNumCivicsCompleted(false);
}

// Linux XP2 RVA 0x2b80ad0
int Stats::GetNumTechsResearched() const {
    return !m_pPlayer ? 0 : GetPlayer().GetTechs().GetNumTechsResearched(false);
}

// Linux XP2 RVA 0x2b81ab0
int Stats::GetMilitaryStrength(DomainTypes eDomain, bool includeGold) const {
    if (eDomain != DomainTypes::DOMAIN_SEA) {
        if (eDomain != DomainTypes::DOMAIN_AIR) {
            if (eDomain == DomainTypes::DOMAIN_LAND) return m_iLandMilitaryStrength.get();
        } else {
            return m_iAirMilitaryStrength.get();
        }
    } else {
        return m_iNavalMilitaryStrength.get();
    }
    uint strengthFromGold = 0;
    if (!includeGold) strengthFromGold = static_cast<uint>(m_iMilitaryStrengthFromGold.get());
    return static_cast<int>(static_cast<uint>(m_iMilitaryStrength.get()) - strengthFromGold);
}

// Linux XP2 RVA 0x2b81bf0
void Stats::UpdateMaxMeleeStrengthTrained(int iNewUnitStrength) {
    if (iNewUnitStrength > m_iMaxMeleeStrengthTrained.get()) m_iMaxMeleeStrengthTrained = iNewUnitStrength;
}

// Linux XP2 RVA 0x2b81c10
void Stats::UpdateMaxRangedStrengthTrained(int iNewUnitStrength) {
    if (iNewUnitStrength > m_iMaxRangedStrengthTrained.get()) m_iMaxRangedStrengthTrained = iNewUnitStrength;
}

// Linux XP2 RVA 0x2b81c50
void Stats::IncrementNumUnitsConstructed(UnitTypes eUnit) {
    const auto index = static_cast<uint>(eUnit);
    if (index >= Definitions::GetUnitDefinitions().GetCount()) return;
    auto& count = m_aiNumUnitsConstructed.edit()[index];
    count = static_cast<int>(static_cast<uint>(count) + 1);
}

// Linux XP2 RVA 0x2b826f0
void Stats::ProjectAdvanced(ProjectTypes eProject) {
    IncrementNumProjectsAdvanced(eProject);
}

// Linux XP2 RVA 0x2b82700
void Stats::IncrementNumProjectsAdvanced(ProjectTypes eProject) {
    const int index = static_cast<int>(eProject);
    if (index < 0) return;
    if (index >= static_cast<int>(m_aiNumProjectsAdvanced.get().size())) return;
    auto& count = m_aiNumProjectsAdvanced.edit()[static_cast<uint>(index)];
    count = static_cast<int>(static_cast<uint>(count) + 1);
}

// Linux XP2 RVA 0x2b83580
FixedPoint Stats::GetTourism() const {
    return CalculateTourism(false).Value();
}

// Linux XP2 RVA 0x2b81d00
int Stats::GetNumUnitsConstructed(UnitTypes eUnit) const {
    const int index = static_cast<int>(eUnit);
    int count = 0;
    if (index >= 0) {
        const auto& counts = m_aiNumUnitsConstructed.get();
        if (index < static_cast<int>(counts.size())) count = counts[static_cast<uint>(index)];
    }
    return count;
}

// Linux XP2 RVA 0x2b82740
int Stats::GetNumProjectsAdvanced(ProjectTypes eProject) const {
    const int index = static_cast<int>(eProject);
    int count = 0;
    if (index >= 0) {
        const auto& counts = m_aiNumProjectsAdvanced.get();
        if (index < static_cast<int>(counts.size())) count = counts[static_cast<uint>(index)];
    }
    return count;
}

// Linux XP2 RVA 0x2b80880
int Stats::GetOverallHappiness() const {
    uint total = 0;
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        total += static_cast<uint>(it->GetGrowth().GetHappiness());
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2b80bb0
int Stats::GetNumBuildingsCompleted() const {
    uint total = 0;
    for (const auto* building : Definitions::GetBuildingDefinitions()) {
        const auto type = BuildingTypes(building->GetCollectionIndex());
        total += std::max(0, GetPlayer().GetCities().GetNumBuildings(type));
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2b813c0
int Stats::GetNumReligiousUnits(bool includeHealers) const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetReligion().GetSpreadCharges() > 0 && !it->IsDelayedDeath()) {
            ++count;
        } else if (includeHealers && it->GetReligion().GetReligiousHealCharges() > 0 && !it->IsDelayedDeath()) {
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b83210
int Stats::GetNumGreatPeopleEarned() const {
    return Game::GreatPeople::Get().GetNumPeopleReceived(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b811e0
int Stats::GetNumCombatUnits() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b812c0
int Stats::GetNumLandUnits() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_LAND) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81970
int Stats::GetNumNavalUnits() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_SEA) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b814f0
int Stats::GetNumCorps() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_LAND) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::CORPS_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81610
int Stats::GetNumArmy() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_LAND) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::ARMY_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81730
int Stats::GetNumFleet() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_SEA) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::CORPS_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81850
int Stats::GetNumArmada() const {
    int count = 0;
    for (auto it = GetPlayer().GetUnits().Begin(); it != GetPlayer().GetUnits().End(); ++it) {
        if (it->GetDomain() != DomainTypes::DOMAIN_SEA) continue;
        if (!it->IsCombat() || it->IsDelayedDeath()) continue;
        if (it->GetMilitaryFormation() != MilitaryFormationTypes::ARMY_MILITARY_FORMATION) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b81af0
void Stats::UnitConstructed(Unit::Instance * pkUnit) {
    if (IsUnitAffectMaxStrengthStats(pkUnit->GetType())) {
        UpdateMaxMeleeStrengthTrained(pkUnit->GetCombat(false));
        UpdateMaxRangedStrengthTrained(pkUnit->GetRangedCombat());
        UpdateMaxBombardStrengthTrained(pkUnit->GetBombardCombat());
    }
    IncrementNumUnitsConstructed(pkUnit->GetType());
}

// Linux XP2 RVA 0x2b81c90
void Stats::UnitUpgraded(Unit::Instance * pkUnit) {
    if (IsUnitAffectMaxStrengthStats(pkUnit->GetType())) {
        UpdateMaxMeleeStrengthTrained(pkUnit->GetCombat(false));
        UpdateMaxRangedStrengthTrained(pkUnit->GetRangedCombat());
        UpdateMaxBombardStrengthTrained(pkUnit->GetBombardCombat());
    }
}

// Linux XP2 RVA 0x2b81b60
bool Stats::IsUnitAffectMaxStrengthStats(GameCore::UnitTypes eUnitType) const {
    if (int(eUnitType) == -1) return false;
    const auto * unit = Definitions::GetUnitDefinitions().At(uint32(eUnitType));
    if (!unit) return false;
    if (Definition::Utility::NameToDomainType(unit->GetDomainHash()) == GameCore::DomainTypes::DOMAIN_AIR) return false;
    if (unit->GetProperty(0x36c125c9u)) return false;

    const auto * unitXP2 = Definitions::GetUnit_XP2Definitions().Find(unit->GetTypeHash());
    if (unitXP2 && !unitXP2->IsCanFormMilitaryFormation()) return false;
    return true;
}

// Linux XP2 RVA 0x2b82050
int Stats::GetNumWMDsOfType(GameCore::WMDTypes eWMD) const {
    (void)Definitions::GetWMDDefinitions();
    return GetPlayer().GetWMDs().GetWMDs()[int(eWMD)];
}

// Linux XP2 RVA 0x2b820a0
void Stats::ChangeWMDCityHits(int iDelta) {
    m_iWMDCityHits = int(unsigned(m_iWMDCityHits.get()) + unsigned(iDelta));
    Context::Globals::GetGame()->GetSignals().OnWMDCityHitsChanged.Dispatch(&GetPlayer(), m_iWMDCityHits.get());
}

// Linux XP2 RVA 0x2b837a0
void Stats::SendDiploVPSignal(int iChangeAmount, bool bFromResolution) {
    Context::Globals::GetGame()->GetSignals().OnDiplomaticVPChanged.Dispatch(
        GetPlayer().GetID(), iChangeAmount, bFromResolution);
}

// Linux XP2 RVA 0x2b80080
GameCore::FixedPoint Stats::GetYield(GameCore::YieldTypes eYield, bool useChachedValue) const {
    if (useChachedValue) return m_axCachedYields.get().at(static_cast<size_t>(eYield));

    GameCore::FixedPoint value(0);
    if (int(eYield) != -1) {
        for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
            value = value + city->GetYield(eYield);
        }
    }
    return value;
}

// Linux XP2 RVA 0x2b801e0
void Stats::ChangeScienceVictoryPoints(GameCore::FixedPoint xDelta) {
    m_xScienceVictoryPoints = m_xScienceVictoryPoints.get() + xDelta;
    GameCore::FixedPoint zero(0);
    if (xDelta != zero) {
        Context::Globals::GetGame()->GetSignals().OnScienceVPChanged.Dispatch(GetPlayer().GetID());
    }
}

// Linux XP2 RVA 0x2b836a0
void Stats::ChangeDiplomaticVictoryPointsBasedOnTooltip(std::string sTooltip, int iChangeAmount) {
    const auto id = GameCore::Utilities::MakeHash(sTooltip.c_str());
    const auto prior = m_iDiplomaticVictoryPoints.edit().DeleteSteps(id, false);
    m_iDiplomaticVictoryPoints.edit().AddStep(
        prior + GameCore::FixedPoint(iChangeAmount), id, 0, sTooltip.c_str(),
        (prior + GameCore::FixedPoint(iChangeAmount)).AsInt());
    SendDiploVPSignal(iChangeAmount, false);
}

// Linux XP2 RVA 0x2b83350
GameAttribute Stats::CalculateTourism(bool bIncludeSteps) const {
    GameAttribute tourism(bIncludeSteps, GameCore::FixedPoint(0), GameCore::FixedPoint(0));
    TrackedValue fromCities(false, GameCore::FixedPoint(0));
    const auto& kPlayerCities = GetPlayer().GetCities();
    for (auto city = kPlayerCities.Begin(); city != kPlayerCities.End(); ++city) {
        if (!city->IsDelayedDeath()) {
            fromCities.AddStep(GameCore::FixedPoint(city->GetCulture().GetTourism()), city->GetName());
        }
    }
    tourism.Base().AddStep(std::move(fromCities), "LOC_PLAYER_YIELD_CULTURE_FROM_CITIES");
    if (tourism.Value() != GameCore::FixedPoint(0)) {
        tourism.Modifier().AddStep(
            GameCore::FixedPoint(100) * GetPlayer().GetDiplomacy().GetTourismFromAlliances() / tourism.Value(),
            "LOC_PLAYER_YIELD_CULTURE_FROM_ALLIANCES");
    }
    return tourism;
}

// Linux XP2 RVA 0x2b80370
int Stats::GetNumImprovedTiles() const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (plot->GetOwner() != GetPlayer().GetID()) continue;
        if (int(plot->GetCityAttributes().GetDistrictType()) != -1) continue;
        const auto camp = map->GetImprovementBuilder().GetBarbarianCampImprovement();
        const auto improvement = plot->GetImprovementType();
        if (improvement != ImprovementTypes::NO_IMPROVEMENT
            && plot->GetImprovementType() != camp && !plot->IsImprovementPillaged()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80470
int Stats::GetNumDifferentTerrainTypesForCities() const {
    int iReturnValue = 0;
    const int iTerrainClassCount = Definitions::GetTerrainClassDefinitions().GetCount();
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> aTerrainClasses;
    aTerrainClasses.resize(static_cast<uint>(iTerrainClassCount), false);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        if (it->GetPlot() != nullptr) {
            const TerrainTypes eTerrain = it->GetPlot()->GetTerrainType();
            const auto& terrains = Definitions::GetTerrainDefinitions();
            const auto* terrain = terrains.Find(static_cast<uint>(eTerrain));
            if (terrain) {
                const auto& terrainClasses = terrain->GetTerrainClasses();
                for (const auto& terrainClass : terrainClasses) {
                    const int iIndex = static_cast<int>(terrainClass->GetCollectionIndex());
                    aTerrainClasses[static_cast<size_t>(iIndex)] = true;
                }
            }
        }
    }
    for (int i = 0; i < iTerrainClassCount; ++i) {
        if (aTerrainClasses[static_cast<size_t>(i)]) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b80770
int Stats::GetNumOwnedTiles() const {
    int iReturnValue = 0;
    const auto* pMap = Context::Globals::GetMap();
    const int plotCount = pMap->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* pPlot = pMap->GetPlotUnchecked(i);
        if (pPlot->GetOwner() == GetPlayer().GetID()) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b80640
int Stats::GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const {
    int count = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        const PlotCoord location = city->GetLocation();
        const auto* plot = Map::GetInstance().GetPlot(location);
        const auto* landmass = plot->GetLandmass();
        if (landmass->GetPlotCount() < iMinSize) continue;
        if (landmass->GetPlotCount() <= iMaxSize) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b807f0
int Stats::GetNumOwnedCoastalLandTiles() const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (plot->GetOwner() == GetPlayer().GetID() && plot->IsCoastalLand(-1)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b80950
int Stats::GetNumUnpillagedImprovements() const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    auto improvementPlots = GetPlayer().GetImprovements().GetImprovementPlots();
    for (auto plot = improvementPlots.begin(); plot != improvementPlots.end(); ++plot) {
        if (!map->GetPlot(*plot)->IsImprovementPillaged()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82640
int Stats::GetNumImprovementsOfType(GameCore::ImprovementTypes eImprovement) const {
    int count = 0;
    const auto* map = Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (plot->GetOwner() != GetPlayer().GetID()) continue;
        if (plot->GetImprovementType() != eImprovement) continue;
        if (!plot->IsImprovementPillaged()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82100
int Stats::GetNumDistrictsOfType(GameCore::DistrictTypes eDistrict, bool bIncludeUnderConstruction,
    bool bIncludeCivUnique, bool bIsIncludePillaged) const {
    int iReturnValue = 0;
    const auto& districts = GetPlayer().GetDistricts().GetList();
    for (auto it = districts.Begin(); it != districts.End(); it++) {
        if (it->GetType() != eDistrict) {
            if (!bIncludeCivUnique) continue;
            const DistrictTypes districtType = it->GetType();
            if (districtType != GetPlayer().GetDistricts().GetBuildDistrict(eDistrict)) continue;
        }
        if (it->IsComplete() || bIncludeUnderConstruction) {
            iReturnValue += !it->IsPillaged() || bIsIncludePillaged;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82250
int Stats::GetNumDistrictsCompleted(bool bSpecialtyDistrictsOnly, bool bIncludeCivUnique) const {
    int iReturnValue = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (bSpecialtyDistrictsOnly && !Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        const int iNumCreated = GetNumDistrictsOfType(type, false, bIncludeCivUnique, true);
        iReturnValue += std::max(0, iNumCreated);
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82300
int Stats::GetNumDistrictsPossible() const {
    int count = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        count += city->GetDistricts().GetNumAllowedDistricts();
    }
    return count;
}

// Linux XP2 RVA 0x2b823d0
int Stats::GetNumUniqueDistrictsCompleted(bool bSpecialtyDistrictsOnly) const {
    int count = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (bSpecialtyDistrictsOnly && !Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        if (GetNumDistrictsOfType(type, false, false, true) > 0) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82470
int Stats::GetNumUniqueDistrictsAvailable(bool bSpecialtyDistrictsOnly) const {
    int iReturnValue = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (bSpecialtyDistrictsOnly && !Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        if (GetPlayer().GetDistricts().HaveTechAndCivicToZone(type, nullptr)
            && GetPlayer().GetDistricts().CanEverZone(type)) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82780
int Stats::GetNumCitiesFollowingReligion(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b828b0
int Stats::GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const {
    int count = 0;
    if (int(eReligion) != -1) {
        for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b829a0
int Stats::GetNumFollowers(bool bMustHaveFoundedReligion, bool bMustHaveMajorityReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) {
                iReturnValue += city->GetReligion().GetNumFollowers(eReligion);
            } else if (bMustHaveMajorityReligion) {
                iReturnValue += city->GetReligion().GetNumFollowers(eReligion);
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82b40
int Stats::GetNumForeignCitiesFollowingReligion(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        if (player->GetID() == GetPlayer().GetID()) continue;
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82cd0
int Stats::GetNumForeignFollowers(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        if (player->GetID() == GetPlayer().GetID()) continue;
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            iReturnValue += city->GetReligion().GetNumFollowers(eReligion);
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82e60
int Stats::GetNumBeliefsInReligion() const {
    const auto* religion = GetPlayer().GetReligion().GetReligionCreated();
    return religion ? static_cast<int>(religion->m_Beliefs.size()) : 0;
}

// Linux XP2 RVA 0x2b82e90
int Stats::GetNumDistrictsFollowingReligion(GameCore::DistrictTypes eDistrict, bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() != eReligion) continue;
            iReturnValue += city->GetDistricts().GetNumDistrictsOfType(eDistrict, true, true);
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b82ff0
int Stats::GetNumCitiesFollowingReligionWithWonder(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        for (auto city = player->GetCities().Begin(); city != player->GetCities().End(); ++city) {
            if (city->GetReligion().GetMajorityReligion() == eReligion && city->GetBuildings().HasAnyWonders()) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b83140
int Stats::GetNumHolySitesFollowingReligion(bool bMustHaveFoundedReligion) const {
    int iReturnValue = 0;
    ReligionTypes eReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    if (int(eReligion) == -1 && !bMustHaveFoundedReligion) {
        eReligion = GetPlayer().GetReligion().GetReligionInMajorityOfCities();
    }
    if (int(eReligion) == -1) return iReturnValue;

    for (const auto* player : Manager::GetInstance().GetWasEverAlive()) {
        const auto* city = player->GetReligion().GetHolyCity();
        if (city && city->GetReligion().GetMajorityReligion() == eReligion) ++iReturnValue;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b83240
int Stats::GetNumGreatWorks() const {
    int iReturnValue = 0;
    const auto& kPlayerCities = GetPlayer().GetCities();
    for (auto cityIt = kPlayerCities.Begin(); cityIt != kPlayerCities.End(); ++cityIt) {
        ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0>> kList;
        const auto& culture = Context::Globals::GetPlayer(GetPlayer().GetID()).GetCulture();
        culture.GetGreatWorksInCity(cityIt->GetID(), kList);
        iReturnValue += static_cast<int>(kList.size());
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b84830
void Stats::OnPlayerRemovedPlotFeature(GameCore::Map::Plot::Instance* pPlot, GameCore::FeatureTypes) {
    const GameCore::PlayerTypes owner = pPlot->GetOwner();
    if (GetPlayer().GetID() == owner) return;
    if (!GetPlayer().GetDiplomacy().HasMet(owner)) return;
    ++m_aRemovedFeatureCounts.edit()[static_cast<size_t>(owner)];
}

// Linux XP2 RVA 0x2b848c0
void Stats::OnNationalParkConstructed(GameCore::PlayerTypes constructingPlayer, GameCore::PlotCoord) {
    if (constructingPlayer == GetPlayer().GetID()) return;
    if (!GetPlayer().GetDiplomacy().HasMet(constructingPlayer)) return;
    ++m_aNationalParkCounts.edit()[static_cast<size_t>(constructingPlayer)];
}

// Linux XP2 RVA 0x2b84950
void Stats::OnPlayerPlacedForest(GameCore::Map::Plot::Instance* pPlot, GameCore::FeatureTypes placedFeatureType) {
    const auto* forest = Definitions::GetFeatureDefinitions().Find(0x0a220944u);
    if (static_cast<int>(forest->GetCollectionIndex()) != static_cast<int>(placedFeatureType)) return;
    const GameCore::PlayerTypes owner = pPlot->GetOwner();
    if (GetPlayer().GetID() == owner) return;
    if (!GetPlayer().GetDiplomacy().HasMet(owner)) return;
    ++m_aPlacedForestCounts.edit()[static_cast<size_t>(owner)];
}

// Linux XP2 RVA 0x2b84a00
void Stats::OnPlayerBuiltWMD(GameCore::Player::Instance* builder, int count) {
    if (GetPlayer().GetID() == builder->GetID()) return;
    if (!GetPlayer().GetDiplomacy().HasMet(builder->GetID())) return;
    m_aKnownWMDCounts.edit()[static_cast<size_t>(builder->GetID())] += count;
}

// Linux XP2 RVA 0x2b84ab0
void Stats::OnPlayerClearedBanditCamp(GameCore::ImprovementTypes impType, const GameCore::Unit::Instance* pUnit) {
    if (GetPlayer().GetID() == pUnit->GetOwner()) return;
    const auto camp = Context::Globals::GetMap()->GetImprovementBuilder().GetBarbarianCampImprovement();
    if (camp == GameCore::ImprovementTypes(-1) || camp != impType) return;
    if (!GetPlayer().GetDiplomacy().HasMet(pUnit->GetOwner())) return;
    ++m_aClearedBanditCampCounts.edit()[static_cast<size_t>(pUnit->GetOwner())];
}

// Linux XP2 RVA 0x2b82530
GameCore::FixedPoint Stats::GetAverageNumConstructableDistricts() const {
    int iBuildableDistricts = 0;
    int iDistrictsConstructed = 0;
    for (const auto* district : Definitions::GetDistrictDefinitions()) {
        const DistrictTypes type = static_cast<DistrictTypes>(district->GetCollectionIndex());
        if (!Rules::Economic::Get().IsSpecialtyDistrict(type)) continue;
        if (!GetPlayer().GetDistricts().HaveTechAndCivicToZone(type, nullptr)
            || !GetPlayer().GetDistricts().CanEverZone(type)) continue;
        ++iBuildableDistricts;
        iDistrictsConstructed += GetNumDistrictsOfType(type, false, false, true);
    }
    if (iBuildableDistricts == 0) return GameCore::FixedPoint(0);
    return GameCore::FixedPoint(static_cast<float>(iDistrictsConstructed) / static_cast<float>(iBuildableDistricts));
}

// Linux XP2 RVA 0x2b83850
GameCore::FixedPoint Stats::GetScienceVictoryPointsTotalNeeded() const {
    GameCore::FixedPoint xNeeded(Context::Globals::GetParameters()->SCIENCE_VICTORY_POINTS_REQUIRED());
    xNeeded = Rules::Economic::Get().AdjustForGameSpeed(xNeeded);
    return xNeeded;
}

// Linux XP2 RVA 0x2b842f0
int Stats::CalculateImprovedTilePercentage() const {
    GameCore::Map::Instance* kMap = Context::Globals::EditMap();
    GameCore::Map::CityPlots& kMapCityPlots = kMap->GetCityPlots();
    GameCore::FixedPoint numPlots(0);
    GameCore::FixedPoint numImprovedPlots(0);
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        GameCore::Map::CityPlotArray kPlots;
        kMapCityPlots.GetPurchasedPlots(city->GetComponentID(), kPlots);
        numPlots = numPlots + GameCore::FixedPoint(static_cast<int>(kPlots.size()));
        const auto& cityDistricts = city->GetDistricts();
        for (const int kCityPlot : kPlots) {
            const auto* district = cityDistricts.GetDistrictAt(kCityPlot);
            const auto* pkPlot = kMap->GetPlot(kCityPlot);
            if (district || pkPlot->IsNaturalWonder() || pkPlot->IsMountain()) {
                numPlots = numPlots - GameCore::FixedPoint(1);
            } else {
                const ImprovementTypes improvtype = pkPlot->GetImprovementType();
                if (improvtype != ImprovementTypes::NO_IMPROVEMENT) {
                    numImprovedPlots = numImprovedPlots + GameCore::FixedPoint(1);
                }
            }
        }
    }
    if (numPlots <= GameCore::FixedPoint(0)) return 0;
    return (numImprovedPlots / numPlots * GameCore::FixedPoint(100)).AsInt();
}

// Linux XP2 RVA 0x2b80a40
int Stats::GetNumCivicsCulturevatedPerEra(GameCore::EraTypes eEra) const {
    if (!m_pPlayer) return 0;
    int count = 0;
    const auto& culture = m_pPlayer->GetCulture();
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!era) return count;
    for (const auto* civic : era->GetCivicCollectionReference()) {
        count += culture.HasCivic(CivicTypes(civic->GetCollectionIndex()));
    }
    return count;
}

// Linux XP2 RVA 0x2b80b00
int Stats::GetNumTechnologiesResearchedPerEra(GameCore::EraTypes eEra) const {
    if (!m_pPlayer) return 0;
    int count = 0;
    const auto& techs = m_pPlayer->GetTechs();
    const auto* era = Definitions::GetEraDefinitions().Find(static_cast<uint>(eEra));
    if (!era) return count;
    for (const auto* technology : era->GetTechCollectionReference()) {
        count += techs.HasTech(TechTypes(technology->GetCollectionIndex()));
    }
    return count;
}

// Linux XP2 RVA 0x2b80c40
int Stats::GetNumWonders() const {
    int iReturnValue = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        const auto& kBuildingTypes = Definitions::GetBuildingDefinitions();
        auto building = kBuildingTypes.begin();
        const auto buildingEnd = kBuildingTypes.end();
        for (; building != buildingEnd; ++building) {
            const BuildingTypes eBuilding = static_cast<BuildingTypes>((*building)->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(eBuilding) && (*building)->IsIsWonder()) ++iReturnValue;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2b80d70
int Stats::GetNumThemedBuildings() const {
    int count = 0;
    for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
        for (const auto* building : Definitions::GetBuildingDefinitions()) {
            const BuildingTypes type = static_cast<BuildingTypes>(building->GetCollectionIndex());
            if (city->GetBuildings().HasBuilding(type) && city->GetBuildings().IsBuildingThemedCorrectly(type)) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b80eb0
int Stats::GetNumUnitsOfType(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation,
    bool bIncludeLevied, bool bIncludeInTraining) const {
    int count = 0;
    for (auto unit = GetPlayer().GetUnits().Begin(); unit != GetPlayer().GetUnits().End(); ++unit) {
        if (unit->GetType() != eUnit || unit->IsDelayedDeath()) continue;
        if (!bIncludeLevied && unit->IsLevied()) continue;
        const auto formation = unit->GetMilitaryFormation();
        if (!static_cast<int>(eMilitaryFormation) && static_cast<int>(formation) == -1) {
            ++count;
        } else if (unit->GetMilitaryFormation() == eMilitaryFormation) {
            ++count;
        }
    }
    if (bIncludeInTraining) {
        for (auto city = GetPlayer().GetCities().Begin(); city != GetPlayer().GetCities().End(); ++city) {
            if (city->GetBuildQueue().GetCurrentProductionUnit() == eUnit) ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b810c0
int Stats::GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes eClass) const {
    int count = 0;
    const auto& unitDefs = Definitions::GetUnitDefinitions();
    for (auto unit = GetPlayer().GetUnits().Begin(); unit != GetPlayer().GetUnits().End(); ++unit) {
        if (unit->IsDelayedDeath()) continue;
        const auto* definition = unitDefs.At(static_cast<uint>(unit->GetType()));
        const auto* promotionClass = definition->GetPromotionClassReference();
        if (promotionClass && static_cast<int>(promotionClass->GetCollectionIndex()) == int(eClass)) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b7fe40
int Stats::CalculateMilitaryStrength(GameCore::DomainTypes eDomain) const {
    GameCore::FixedPoint powerTotal(0);
    for (auto unit = GetPlayer().GetUnits().Begin(); unit != GetPlayer().GetUnits().End(); ++unit) {
        if (int(eDomain) != -1 && unit->GetDomain() != eDomain) continue;
        const GameCore::FixedPoint power(unit->GetCombat(false) > unit->GetRangedCombat()
            ? unit->GetCombat(false) : unit->GetRangedCombat());
        powerTotal += power * GameCore::FixedPoint(unit->GetMaxDamage() - unit->GetDamage())
            / GameCore::FixedPoint(unit->GetMaxDamage());
    }
    if (int(eDomain) == -1) {
        powerTotal += GetPlayer().GetTreasury().GetGoldBalance() / GameCore::FixedPoint(12);
    }
    return powerTotal.AsInt();
}

// Linux XP2 RVA 0x2b7fc20
void Stats::DoTurnActivate() {
    m_iMilitaryStrength = CalculateMilitaryStrength(DomainTypes(-1));
    m_iAirMilitaryStrength = CalculateMilitaryStrength(DomainTypes::DOMAIN_AIR);
    m_iLandMilitaryStrength = CalculateMilitaryStrength(DomainTypes::DOMAIN_LAND);
    m_iNavalMilitaryStrength = CalculateMilitaryStrength(DomainTypes::DOMAIN_SEA);
    m_iMilitaryStrengthFromGold.edit() = (GetPlayer().GetTreasury().GetGoldBalance()
        / GameCore::FixedPoint(12)).AsInt();
    for (const auto& yieldDef : Definitions::GetYieldDefinitions()) {
        m_axCachedYields.edit()[yieldDef->GetCollectionIndex()] = GetYield(
            static_cast<YieldTypes>(yieldDef->GetCollectionIndex()), false);
    }
    m_iLastTurnFavor = m_iCurrentTurnFavor;
    m_iCurrentTurnFavor = Congress::Get(GetPlayer().GetID()).GetDiplomaticFavor();
    m_iLifetimeFavor.edit() += std::max(0, m_iCurrentTurnFavor.get() - m_iLastTurnFavor.get());
    if (GetScienceVictoryPointsPerTurn() != GameCore::FixedPoint(0)) {
        ChangeScienceVictoryPoints(GetScienceVictoryPointsPerTurn());
    }
}

// Linux XP2 RVA 0x2b81d40
GameCore::UnitTypes Stats::GetBestUnitOfPromotionClass(GameCore::UnitPromotionClassTypes eClass) const {
    UnitTypes eReturnUnit = UnitTypes(-1);
    int iMaxStrength = 0;
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    auto it = unitDefinitions.begin();
    const auto end = unitDefinitions.end();
    for (; it != end; ++it) {
        if (!m_pPlayer->GetUnits().CanEverTrain(
                static_cast<UnitTypes>((*it)->GetCollectionIndex())) || (*it)->IsMustPurchase()) continue;
        const auto* promotionClass = (*it)->GetPromotionClassReference();
        if (!promotionClass || int(promotionClass->GetCollectionIndex()) != int(eClass)) continue;
        if ((*it)->GetPrereqTechReference()
            && !m_pPlayer->GetTechs().HasTech(TechTypes((*it)->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        if ((*it)->GetPrereqCivicReference()
            && !m_pPlayer->GetCulture().HasCivic(CivicTypes((*it)->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        const int iStrength = std::max((*it)->GetCombat(), (*it)->GetRangedCombat());
        if (iStrength >= iMaxStrength) {
            iMaxStrength = iStrength;
            eReturnUnit = static_cast<UnitTypes>((*it)->GetCollectionIndex());
        }
    }
    return eReturnUnit;
}

// Linux XP2 RVA 0x2b81ed0
GameCore::UnitTypes Stats::GetBestUnitOfDomain(GameCore::DomainTypes eDomain) const {
    UnitTypes eReturnUnit = UnitTypes(-1);
    int iMaxStrength = 0;
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    auto it = unitDefinitions.begin();
    const auto end = unitDefinitions.end();
    for (; it != end; ++it) {
        if (!m_pPlayer->GetUnits().CanEverTrain(
                static_cast<UnitTypes>((*it)->GetCollectionIndex())) || (*it)->IsMustPurchase()) continue;
        if (Definition::Utility::NameToDomainType((*it)->GetDomainHash()) != eDomain) continue;
        if ((*it)->GetPrereqTechReference()
            && !m_pPlayer->GetTechs().HasTech(TechTypes((*it)->GetPrereqTechReference()->GetCollectionIndex()))) continue;
        if ((*it)->GetPrereqCivicReference()
            && !m_pPlayer->GetCulture().HasCivic(CivicTypes((*it)->GetPrereqCivicReference()->GetCollectionIndex()))) continue;
        const int iStrength = std::max((*it)->GetCombat(), (*it)->GetRangedCombat());
        if (iStrength >= iMaxStrength) {
            iMaxStrength = iStrength;
            eReturnUnit = static_cast<UnitTypes>((*it)->GetCollectionIndex());
        }
    }
    return eReturnUnit;
}

// Linux XP2 RVA 0x2b83f90
GameCore::FixedPoint Stats::GetBuildingYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromBuildings(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b840b0
GameCore::FixedPoint Stats::GetPopulationYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromPopulation(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b841d0
GameCore::FixedPoint Stats::GetOutgoingTradeRouteYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromOutgoingTradeRoutes(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b845f0
GameCore::FixedPoint Stats::GetTileYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromTiles(YieldTypes(i));
    }
    return total;
}

// Linux XP2 RVA 0x2b84710
GameCore::FixedPoint Stats::GetDistrictYields() const {
    GameCore::FixedPoint total(0);
    for (auto it = GetPlayer().GetCities().Begin(); it != GetPlayer().GetCities().End(); ++it) {
        for (int i = 0; i < NUM_YIELD_TYPES; ++i)
            total = total + it->GetYieldFromDistricts(YieldTypes(i));
    }
    return total;
}

} // namespace GameCore::Player

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
} // namespace GameCore

namespace GameCore::Player {

// Linux XP2 RVA 0x2b839e0
void Stats::LogStats() {
    Context::Globals::GetLogging()->SetLogFileName(
        0x766d2969u, L"Player_Stats.csv", 0,
        "Game Turn, Player, Num Cities, Population, Techs, Civics, Land Units, corps, Armies, Naval Units, "
        "TILES: Owned, Improved, BALANCE: Gold, Faith, YIELDS: Science, Culture, Gold, Faith, Production, Food");
    Context::Globals::GetLogging()->SetTypeEnabled(0x766d2969u, true);
    Context::Globals::GetLogging()->SetLogFileName(
        0x3792ef4u, L"Player_Stats_2.csv", 0,
        "Game Turn, Player, BY TYPE: Tiles, Buildings, Districts, Population, Outgoing Trade Routes, TOURISM, "
        "Diplo Victory, BALANCE: Favor, LIFETIME: Favor, CO2 Per Turn");
    Context::Globals::GetLogging()->SetTypeEnabled(0x3792ef4u, true);
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x766d2969u);
    auto* log2 = Context::Globals::GetLogging()->GetLogFile(0x3792ef4u);
    if (!log || !log2) return;

    const auto& configuration = Context::Globals::GetContext()->GetConfiguration();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(uint(
        configuration.GetPlayerConfiguration(uint(GetPlayer().GetID())).GetCivilizationTypeID()));
    if (!civilization) return;

    log->Message("%d, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d",
                 Context::Globals::GetGame()->GetCurrentGameTurn(),
                 Localization::Lookup(civilization->GetTypeName()).toUTF8(), GetNumCities(), GetPopulation(),
                 GetPlayer().GetTechs().GetNumTechsResearched(false),
                 GetPlayer().GetCulture().GetNumCivicsCompleted(false), GetNumLandUnits(), GetNumCorps(), GetNumArmy(),
                 GetNumNavalUnits(), GetNumOwnedTiles(), GetNumImprovedTiles(),
                 GetPlayer().GetTreasury().GetGoldBalance().AsInt(), GetPlayer().GetReligion().GetFaithBalance().AsInt(),
                 GetPlayer().GetTechs().GetScienceYield().AsInt(), GetPlayer().GetCulture().GetCultureYield().AsInt(),
                 GetPlayer().GetTreasury().GetGoldYield().AsInt(), GetPlayer().GetReligion().GetFaithYield().AsInt(),
                 GetYield(YIELD_PRODUCTION, false).AsInt(), GetYield(YIELD_FOOD, false).AsInt());
    log2->Message("%d, %s, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d", Context::Globals::GetGame()->GetCurrentGameTurn(),
                  Localization::Lookup(civilization->GetTypeName()).toUTF8(), GetNumOwnedTiles(),
                  GetBuildingYields().AsInt(), GetNumDistrictsCompleted(true, true), GetPopulationYields().AsInt(),
                  GetOutgoingTradeRouteYields().AsInt(),
                  Game::Climate::Manager::Get().GetPlayerThisTurnCO2(GetPlayer().GetID()) -
                      Game::Climate::Manager::Get().GetPlayerLastTurnCO2(GetPlayer().GetID()));
}

} // namespace GameCore::Player
