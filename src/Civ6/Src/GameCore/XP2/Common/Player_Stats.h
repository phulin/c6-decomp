#pragma once

#include <cstddef>
#include <string>
#include <EASTL/vector.h>

class GameAttribute;
namespace GameCore::Cache::Player { class Stats; }
namespace GameCore::City { class Instance; }
namespace GameCore::Game { struct PlayerRandomDamageArray; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player { class Stats; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Stats &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Stats &);
}

namespace GameCore::Player {

class Stats {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Stats &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Stats &);
    friend class GameCore::Cache::Player::Stats;
public:
    static const int PLAYER_STATS_LOGGING = 1986865513;
    static const int PLAYER_STATS_LOGGING_2 = 58273524;
private:
    FAutoArchiveClassContainer<GameCore::Player::Stats> m_syncArchive;
    FAutoVariable<int, GameCore::Player::Stats> m_iMaxMeleeStrengthTrained;
    FAutoVariable<int, GameCore::Player::Stats> m_iMaxRangedStrengthTrained;
    FAutoVariable<int, GameCore::Player::Stats> m_iMaxBombardStrengthTrained;
    FAutoVariable<int, GameCore::Player::Stats> m_iMilitaryStrength;
    FAutoVariable<int, GameCore::Player::Stats> m_iAirMilitaryStrength;
    FAutoVariable<int, GameCore::Player::Stats> m_iLandMilitaryStrength;
    FAutoVariable<int, GameCore::Player::Stats> m_iNavalMilitaryStrength;
    FAutoVariable<int, GameCore::Player::Stats> m_iMilitaryStrengthFromGold;
    FAutoVariable<int, GameCore::Player::Stats> m_iBarbariansKilled;
    FAutoVariable<int, GameCore::Player::Stats> m_iBarbarianCampsCleared;
    FAutoVariable<int, GameCore::Player::Stats> m_iTilesPillaged;
    FAutoVariable<int, GameCore::Player::Stats> m_iCitiesRevolted;
    FAutoVariable<int, GameCore::Player::Stats> m_iCitiesAnnexed;
    FAutoVariable<int, GameCore::Player::Stats> m_iWMDCityHits;
    FAutoVariable<int, GameCore::Player::Stats> m_iTotalCitiesLostToDisloyalty;
    FAutoVariable<int, GameCore::Player::Stats> m_iTotalCitiesGainedFromDisloyalty;
    FAutoVariable<int, GameCore::Player::Stats> m_iTotalNumberOfAlliancesFormed;
    FAutoVariable<int, GameCore::Player::Stats> m_iTotalNumberOfEmergencyAlliancesFormed;
    FAutoVariable<int, GameCore::Player::Stats> m_iGoldSpentLevying;
    FAutoVariable<int, GameCore::Player::Stats> m_iEmergenciesJoined;
    FAutoVariable<TrackedValue, GameCore::Player::Stats> m_iDiplomaticVictoryPoints;
    FAutoVariable<int, GameCore::Player::Stats> m_iTotalGovernorsAppointed;
    FAutoVariable<int, GameCore::Player::Stats> m_iTotalGovernorAssignments;
    FAutoVariable<int, GameCore::Player::Stats> m_iLifetimeFavor;
    FAutoVariable<int, GameCore::Player::Stats> m_iCurrentTurnFavor;
    FAutoVariable<int, GameCore::Player::Stats> m_iLastTurnFavor;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Stats> m_xScienceVictoryPoints;
    FAutoVariable<FixedPointT<8>, GameCore::Player::Stats> m_xScienceVictoryPointsPerTurn;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats> m_aiNumUnitsConstructed;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats> m_aiNumProjectsAdvanced;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Stats> m_aiWondersLostPlots;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Stats> m_axCachedYields;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats> m_aRemovedFeatureCounts;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats> m_aNationalParkCounts;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats> m_aPlacedForestCounts;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats> m_aKnownWMDCounts;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats> m_aClearedBanditCampCounts;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats> m_aCityStateWarCounts;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::Player::Stats> m_aPlayersRevived;
    FAutoVariable<int, GameCore::Player::Stats> m_FertilityAddedByDroughts;
    FAutoVariable<int, GameCore::Player::Stats> m_TilesDamagedByDroughts;
    FAutoVariable<int, GameCore::Player::Stats> m_PopulationLostByDroughts;
    FAutoVariable<int, GameCore::Player::Stats> m_UnitsKilledByDroughts;
    FAutoVariable<int, GameCore::Player::Stats> m_FertilityAddedByFloods;
    FAutoVariable<int, GameCore::Player::Stats> m_TilesDamagedByFloods;
    FAutoVariable<int, GameCore::Player::Stats> m_PopulationLostByFloods;
    FAutoVariable<int, GameCore::Player::Stats> m_UnitsKilledByFloods;
    FAutoVariable<int, GameCore::Player::Stats> m_FertilityAddedByStorms;
    FAutoVariable<int, GameCore::Player::Stats> m_TilesDamagedByStorms;
    FAutoVariable<int, GameCore::Player::Stats> m_PopulationLostByStorms;
    FAutoVariable<int, GameCore::Player::Stats> m_UnitsKilledByStorms;
    FAutoVariable<int, GameCore::Player::Stats> m_FertilityAddedByVolcanos;
    FAutoVariable<int, GameCore::Player::Stats> m_TilesDamagedByVolcanos;
    FAutoVariable<int, GameCore::Player::Stats> m_PopulationLostByVolcanos;
    FAutoVariable<int, GameCore::Player::Stats> m_UnitsKilledByVolcanos;
    const GameCore::Player::Instance * m_pPlayer;
    GameCore::Message::Handle m_onCityTransferred;
    GameCore::Message::Handle m_OnRandomEventDamageEventHandle;
public:
    // XP2 declaration 0x2b7dbc0
    Stats(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2b7f0e0
    ~Stats();
    // XP2 declaration 0x2b7f6a0
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2b7f670
    void Uninitialize();
    // XP2 declaration 0x2b7d5b0
    void Reset();
    // XP2 declaration 0x2b85320
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2b7fc20
    void DoTurnActivate();
    // XP2 declaration 0x2b80280
    int GetNumCities() const;
    // XP2 declaration 0x2b802a0
    int GetPopulation() const;
    // XP2 declaration 0x2b80370
    int GetNumImprovedTiles() const;
    // XP2 declaration 0x24292f0
    int GetNumCitiesRevolted() const;
    // XP2 declaration 0x24292e0
    int GetNumCitiesAnnexed() const;
    // XP2 declaration 0x2b80640
    int GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const;
    // XP2 declaration 0x2b80470
    int GetNumDifferentTerrainTypesForCities() const;
    // XP2 declaration 0x2b80770
    int GetNumOwnedTiles() const;
    // XP2 declaration 0x2b807f0
    int GetNumOwnedCoastalLandTiles() const;
    // XP2 declaration 0x2b80880
    int GetOverallHappiness() const;
    // XP2 declaration 0x2b80950
    int GetNumUnpillagedImprovements() const;
    // XP2 declaration 0x2645850
    int GetNumCivicsCompleted() const;
    int GetNumCivicsCompletedPerEra(GameCore::EraTypes) const;
    // XP2 declaration 0x2b80a10
    int GetNumCivicsCulturevated() const;
    // XP2 declaration 0x2b80a40
    int GetNumCivicsCulturevatedPerEra(GameCore::EraTypes eEra) const;
    // XP2 declaration 0x2b80ad0
    int GetNumTechsResearched() const;
    // XP2 declaration 0x2b80b00
    int GetNumTechnologiesResearchedPerEra(GameCore::EraTypes eEra) const;
    // XP2 declaration 0x2b80b90
    int GetNumBuildingsOfType(GameCore::BuildingTypes eBuilding) const;
    // XP2 declaration 0x2b80bb0
    int GetNumBuildingsCompleted() const;
    // XP2 declaration 0x2b80c40
    int GetNumWonders() const;
    // XP2 declaration 0x2b80d70
    int GetNumThemedBuildings() const;
    // XP2 declaration 0x2b80eb0
    int GetNumUnitsOfType(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation, bool bIncludeLevied, bool bIncludeInTraining) const;
    // XP2 declaration 0x2b810c0
    int GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes eClass) const;
    // XP2 declaration 0x2b811e0
    int GetNumCombatUnits() const;
    // XP2 declaration 0x2b812c0
    int GetNumLandUnits() const;
    // XP2 declaration 0x2b813c0
    int GetNumReligiousUnits(bool includeHealers) const;
    // XP2 declaration 0x2b814f0
    int GetNumCorps() const;
    // XP2 declaration 0x2b81610
    int GetNumArmy() const;
    // XP2 declaration 0x2b81730
    int GetNumFleet() const;
    // XP2 declaration 0x2b81850
    int GetNumArmada() const;
    // XP2 declaration 0x2b81970
    int GetNumNavalUnits() const;
    // XP2 declaration 0x2b81a70
    int GetMaxMeleeStrengthTrained() const;
    // XP2 declaration 0x2b81a80
    int GetMaxRangedStrengthTrained() const;
    // XP2 declaration 0x2b81aa0
    int GetMaxBombardStrengthTrained() const;
    // XP2 declaration 0x2b81bf0
    void UpdateMaxMeleeStrengthTrained(int iNewUnitStrength);
    // XP2 declaration 0x2b81c10
    void UpdateMaxRangedStrengthTrained(int iNewUnitStrength);
    // XP2 declaration 0x2b81c30
    void UpdateMaxBombardStrengthTrained(int iNewUnitStrength);
    // XP2 declaration 0x2b81af0
    void UnitConstructed(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2b81c90
    void UnitUpgraded(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2b81d00
    int GetNumUnitsConstructed(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2b81b60
    bool IsUnitAffectMaxStrengthStats(GameCore::UnitTypes eUnitType) const;
    // XP2 declaration 0x2425d20
    int GetBarbariansKilled() const;
    // XP2 declaration 0x2849bf0
    void ChangeBarbariansKilled(int iDelta);
    // XP2 declaration 0x2425d30
    int GetBarbarianCampsCleared() const;
    // XP2 declaration 0x263d280
    void ChangeBarbarianCampsCleared(int iDelta);
    // XP2 declaration 0x2b81ab0
    int GetMilitaryStrength(GameCore::DomainTypes eDomain, bool includeGold) const;
    // XP2 declaration 0x2b81d40
    GameCore::UnitTypes GetBestUnitOfPromotionClass(GameCore::UnitPromotionClassTypes eClass) const;
    // XP2 declaration 0x2b81ed0
    GameCore::UnitTypes GetBestUnitOfDomain(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x2425f30
    int GetWMDCityHits() const noexcept;
    // XP2 declaration 0x2b82050
    int GetNumWMDsOfType(GameCore::WMDTypes eWMD) const;
    // XP2 declaration 0x2b820a0
    void ChangeWMDCityHits(int iDelta);
    // XP2 declaration 0x28e0a50
    void ChangeNumPillagedTiles(int iDelta);
    // XP2 declaration 0x24274d0
    int GetNumtTilesPillaged() const;
    // XP2 declaration 0x2b82100
    int GetNumDistrictsOfType(GameCore::DistrictTypes eDistrict, bool bIncludeUnderConstruction, bool bIncludeCivUnique, bool bIsIncludePillaged) const;
    // XP2 declaration 0x2b82250
    int GetNumDistrictsCompleted(bool bSpecialtyDistrictsOnly, bool bIncludeCivUnique) const;
    // XP2 declaration 0x2b82300
    int GetNumDistrictsPossible() const;
    // XP2 declaration 0x2b823d0
    int GetNumUniqueDistrictsCompleted(bool bSpecialtyDistrictsOnly) const;
    // XP2 declaration 0x2b82470
    int GetNumUniqueDistrictsAvailable(bool bSpecialtyDistrictsOnly) const;
    // XP2 declaration 0x2b82530
    GameCore::FixedPoint GetAverageNumConstructableDistricts() const;
    // XP2 declaration 0x2b82640
    int GetNumImprovementsOfType(GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2b842f0
    int CalculateImprovedTilePercentage() const;
    // XP2 declaration 0x2b826f0
    void ProjectAdvanced(GameCore::ProjectTypes eProject);
    // XP2 declaration 0x2b82740
    int GetNumProjectsAdvanced(GameCore::ProjectTypes eProject) const;
    // XP2 declaration 0x2b82780
    int GetNumCitiesFollowingReligion(bool bMustHaveFoundedReligion) const;
    // XP2 declaration 0x2b828b0
    int GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2b829a0
    int GetNumFollowers(bool bMustHaveFoundedReligion, bool bMustHaveMajorityReligion) const;
    // XP2 declaration 0x2b82b40
    int GetNumForeignCitiesFollowingReligion(bool bMustHaveFoundedReligion) const;
    // XP2 declaration 0x2b82cd0
    int GetNumForeignFollowers(bool bMustHaveFoundedReligion) const;
    // XP2 declaration 0x2b82e60
    int GetNumBeliefsInReligion() const;
    // XP2 declaration 0x2b82e90
    int GetNumDistrictsFollowingReligion(GameCore::DistrictTypes eDistrict, bool bMustHaveFoundedReligion) const;
    // XP2 declaration 0x2b83140
    int GetNumHolySitesFollowingReligion(bool bMustHaveFoundedReligion) const;
    // XP2 declaration 0x2b82ff0
    int GetNumCitiesFollowingReligionWithWonder(bool bMustHaveFoundedReligion) const;
    // XP2 declaration 0x2b83210
    int GetNumGreatPeopleEarned() const;
    // XP2 declaration 0x2b83240
    int GetNumGreatWorks() const;
    // XP2 declaration 0x2b80080
    GameCore::FixedPoint GetYield(GameCore::YieldTypes eYield, bool useChachedValue) const;
    // XP2 declaration 0x2b845f0
    GameCore::FixedPoint GetTileYields() const;
    // XP2 declaration 0x2b83f90
    GameCore::FixedPoint GetBuildingYields() const;
    // XP2 declaration 0x2b84710
    GameCore::FixedPoint GetDistrictYields() const;
    // XP2 declaration 0x2b840b0
    GameCore::FixedPoint GetPopulationYields() const;
    // XP2 declaration 0x2b841d0
    GameCore::FixedPoint GetOutgoingTradeRouteYields() const;
    // XP2 declaration 0x2b83350
    GameAttribute CalculateTourism(bool bIncludeSteps) const;
    // XP2 declaration 0x2b83580
    GameCore::FixedPoint GetTourism() const;
    // XP2 declaration 0x2b835d0
    int GetTotalCitiesLostToDisloyalty() const;
    // XP2 declaration 0x2b835e0
    int GetTotalCitiesGainedFromDisloyalty() const;
    // XP2 declaration 0x2b835f0
    int GetTotalNumberOfAlliancesFormed() const;
    // XP2 declaration 0x2b83600
    int GetTotalNumberOfEmergencyAlliancesFormed() const;
    // XP2 declaration 0x2b83610
    int GetGoldSpentLevying() const;
    // XP2 declaration 0x2b83620
    void ChangeGoldSpentLevying(int iDelta);
    // XP2 declaration 0x2b83640
    int GetEmergenciesJoined() const;
    // XP2 declaration 0x2b83650
    void ChangeEmergenciesJoined(int iDelta);
    // XP2 declaration 0x2b83670
    int GetNewFavor() const;
    // XP2 declaration 0x2b83680
    const TrackedValue & GetDiplomaticVictoryPoints() const;
    // XP2 declaration 0x2b83690
    TrackedValue & ChangeDiplomaticVictoryPoints();
    // XP2 declaration 0x2b836a0
    void ChangeDiplomaticVictoryPointsBasedOnTooltip(std::string sTooltip, int iChangeAmount);
    // XP2 declaration 0x2b837a0
    void SendDiploVPSignal(int iChangeAmount, bool bFromResolution);
    // XP2 declaration 0x2b838c0
    int GetTotalGovernorsAppointed() const;
    // XP2 declaration 0x2b838d0
    int GetTotalGovernorAssignments() const;
    // XP2 declaration 0x2b837f0
    GameCore::FixedPoint GetScienceVictoryPoints() const;
    // XP2 declaration 0x2b801e0
    void ChangeScienceVictoryPoints(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2b801c0
    GameCore::FixedPoint GetScienceVictoryPointsPerTurn() const;
    // XP2 declaration 0x2b83810
    void ChangeScienceVictoryPointsPerTurn(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x2b83850
    GameCore::FixedPoint GetScienceVictoryPointsTotalNeeded() const;
    // XP2 declaration 0x2b838e0
    int GetFertilityAddedByDroughts() const;
    // XP2 declaration 0x2b838f0
    int GetTilesDamagedByDroughts() const;
    // XP2 declaration 0x2b83900
    int GetPopulationLostByDroughts() const;
    // XP2 declaration 0x2b83910
    int GetUnitsKilledByDroughts() const;
    // XP2 declaration 0x2b83920
    int GetFertilityAddedByFloods() const;
    // XP2 declaration 0x2b83930
    int GetTilesDamagedByFloods() const;
    // XP2 declaration 0x2b83940
    int GetPopulationLostByFloods() const;
    // XP2 declaration 0x2b83950
    int GetUnitsKilledByFloods() const;
    // XP2 declaration 0x2b83960
    int GetFertilityAddedByStorms() const;
    // XP2 declaration 0x2b83970
    int GetTilesDamagedByStorms() const;
    // XP2 declaration 0x2b83980
    int GetPopulationLostByStorms() const;
    // XP2 declaration 0x2b83990
    int GetUnitsKilledByStorms() const;
    // XP2 declaration 0x2b839a0
    int GetFertilityAddedByVolcanos() const;
    // XP2 declaration 0x2b839b0
    int GetTilesDamagedByVolcanos() const;
    // XP2 declaration 0x2b839c0
    int GetPopulationLostByVolcanos() const;
    // XP2 declaration 0x2b839d0
    int GetUnitsKilledByVolcanos() const;
    // XP2 declaration 0x2b839e0
    void LogStats();
    // XP2 declaration 0x2b84830
    void OnPlayerRemovedPlotFeature(GameCore::Map::Plot::Instance * pPlot, GameCore::FeatureTypes removedFeatureType);
    // XP2 declaration 0x2b848a0
    int GetMetOtherPlayerPlotFeatureRemovedCount(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2b848c0
    void OnNationalParkConstructed(GameCore::PlayerTypes constructingPlayer, GameCore::PlotCoord plotLoc);
    // XP2 declaration 0x2b84920
    int GetMetOtherPlayerParkConstructedCount(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2b84940
    void OnPlayerPlacedFeature(GameCore::Map::Plot::Instance * pPlot, GameCore::FeatureTypes placedFeatureType);
    // XP2 declaration 0x2b84950
    void OnPlayerPlacedForest(GameCore::Map::Plot::Instance * pPlot, GameCore::FeatureTypes placedFeatureType);
    // XP2 declaration 0x2b849e0
    int GetMetOtherPlayerPlacedForestCount(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2b84a00
    void OnPlayerBuiltWMD(GameCore::Player::Instance * builder, int count);
    // XP2 declaration 0x2b84a90
    int GetOtherPlayerKnownWMDCount(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2b84ab0
    void OnPlayerClearedBanditCamp(GameCore::ImprovementTypes impType, const GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2b84b60
    int GetMetOtherPlayerClearedBanditCampCount(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2ab7730
    void ChangeMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer, int delta);
    // XP2 declaration 0x2425420
    int GetMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2ab77d0
    void ChangePlayerRevived(GameCore::PlayerTypes otherPlayer, bool newData);
    // XP2 declaration 0x27ea8d0
    bool GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const;
    // XP2 declaration 0x2b7f910
    void OnCityTransferred(const GameCore::City::Instance * city, GameCore::PlayerTypes toPlayer, GameCore::CityTransferTypes reason);
    // XP2 declaration 0x2b84b80
    void AddWonderLostPlot(int iPlotIndex);
    // XP2 declaration 0x2b84ba0
    bool IsWonderLostPlot(int iPlotIndex) const;
private:
    // XP2 declaration 0x2b7fe40
    int CalculateMilitaryStrength(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x2b81c50
    void IncrementNumUnitsConstructed(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2b82700
    void IncrementNumProjectsAdvanced(GameCore::ProjectTypes eProject);
    // XP2 declaration 0x2b7f9c0
    void OnRandomEventDamage(GameCore::RandomEventTypes eEvent, const GameCore::Game::PlayerRandomDamageArray & damages);
};

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Player {
inline int Stats::GetMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer) const {
    return m_aCityStateWarCounts.get()[static_cast<size_t>(otherPlayer)];
}
}
namespace GameCore::Player {
inline int Stats::GetBarbariansKilled() const {
    return m_iBarbariansKilled.get();
}
}
namespace GameCore::Player {
inline int Stats::GetBarbarianCampsCleared() const {
    return m_iBarbarianCampsCleared.get();
}
}
namespace GameCore::Player {
inline int Stats::GetWMDCityHits() const noexcept {
    return m_iWMDCityHits.get();
}
}
namespace GameCore::Player {
inline int Stats::GetNumCitiesAnnexed() const {
    return m_iCitiesAnnexed.get();
}
}
namespace GameCore::Player {
inline int Stats::GetNumCitiesRevolted() const {
    return m_iCitiesRevolted.get();
}
}
namespace GameCore::Player {
inline void Stats::ChangeBarbarianCampsCleared(int iDelta) {
    m_iBarbarianCampsCleared += iDelta;
}
}
namespace GameCore::Player {
inline int Stats::GetNumCivicsCompleted() const {
    return GetNumCivicsCulturevated();
}
}
namespace GameCore::Player {
inline void Stats::ChangeBarbariansKilled(int iDelta) {
    m_iBarbariansKilled += iDelta;
}
}
namespace GameCore::Player {
inline void Stats::ChangeNumPillagedTiles(int iDelta) {
    m_iTilesPillaged += iDelta;
}
}
namespace GameCore::Player {
inline void Stats::ChangeMetCityStateWarCounts(GameCore::PlayerTypes otherPlayer, int delta) {
    m_aCityStateWarCounts.edit()[static_cast<size_t>(otherPlayer)] += delta;
}
}
namespace GameCore::Player {
inline void Stats::ChangePlayerRevived(GameCore::PlayerTypes otherPlayer, bool newData) {
    m_aPlayersRevived.edit()[static_cast<size_t>(otherPlayer)] = newData;
}
}
namespace GameCore::Player {
inline bool Stats::GetHasRevivedPlayer(GameCore::PlayerTypes otherPlayer) const {
    return m_aPlayersRevived.get()[static_cast<size_t>(otherPlayer)] != 0;
}
}
inline int GameCore::Player::Stats::GetNumtTilesPillaged() const { return m_iTilesPillaged.get(); }

namespace GameCore::Player {
inline const GameCore::Player::Instance & Stats::GetPlayer() const {
    return *m_pPlayer;
}
}
