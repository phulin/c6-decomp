#include "FixedPointT.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameAttribute.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include <algorithm>

namespace GameCore::Player {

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
int Stats::GetWMDCityHits() const {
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

} // namespace GameCore::Player
