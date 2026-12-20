#pragma once

#include "FAutoArchive.hpp"
#include "GameAttribute.hpp"
#include "GameCore/Player/ProjectStats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Simulation/Stats/History.hpp"
#include "XP2/Types.hpp"

#include <cstddef>
#include <functional>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace GameCore::Game { struct Culture; struct Signals; struct Techs; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::Player { struct Congress; class Treasury; }
namespace Simulation { struct CityYields; class Economic; }
namespace Simulation::Combat { struct MeleeUnit; }
namespace Simulation::FoundCity { struct Player; }
namespace Simulation::Initialization { struct GrantPlayer; }
namespace Simulation::PlotYield { struct Plot; }
namespace Simulation::Score { struct Player; }

namespace Simulation::Stats {

struct Training;
struct Unit;
struct UnitDefinition;

[[nodiscard]] bool IsMountain(const PlotYield::Plot& plot);
[[nodiscard]] Int GetDiplomaticFavor(const GameCore::Player::Congress& player);
[[nodiscard]] Int GetYieldFromDistricts(const CityYields& city, Int yield);

}

namespace GameCore::Player {

struct Stats {
    static Stats Construct(Simulation::Initialization::GrantPlayer&, Congress&);
    const Treasury& treasury;
    Congress& congress;
    std::span<const Simulation::Stats::Unit> units{};
    std::span<const Simulation::CityYields* const> cities{};
    std::span<const Simulation::Stats::UnitDefinition> definitions{};
    std::size_t yield_count = 6, project_count = 0;
    std::span<const Simulation::Stats::Int> yield_order{}; // Empty uses ascending collection indices.
    // Bind the same player for training and knowledge queries. The score view
    // holds the pillaged tile count. Both can be absent for turn activation.
    Simulation::Initialization::GrantPlayer* player = nullptr;
    Simulation::Score::Player* score = nullptr;
    bool ever_alive = true, scratch = false;
    std::function<void(Simulation::Stats::Signal, bool subscribe)> subscription{};
    std::function<void(Simulation::Stats::Int player)> science_changed{};
    std::function<void(Simulation::Stats::Int player, Simulation::Stats::Int change, bool flag)> diplomatic_changed{};
    std::function<void(Simulation::Stats::Int player, Simulation::Stats::Int total)> city_hits_changed{};

    Simulation::Stats::History history{};
    std::vector<Simulation::Stats::Int> constructed = std::vector<Simulation::Stats::Int>(definitions.size());
    Simulation::ProjectStats projects{std::vector<Simulation::Stats::Int>(project_count)};
    std::vector<Simulation::Stats::Int> lost_plots{};
    std::vector<Simulation::Stats::Int> yields_q8 = std::vector<Simulation::Stats::Int>(yield_count);

    GameCore::Game::Signals* game_signals = nullptr;
    FAutoArchiveClassContainer<Stats> m_syncArchive{*this, "PlayerStats"};
    FAutoVariable<::TrackedValue, Stats> m_iDiplomaticVictoryPoints{
        "m_iDiplomaticVictoryPoints", m_syncArchive, ::TrackedValue(true, {})};

    void Initialize(Simulation::Initialization::GrantPlayer& owner, bool is_scratch);
    void Uninitialize();
    void Reset();
    [[nodiscard]] const Simulation::Initialization::GrantPlayer* GetPlayer() const;
    void DoTurnActivate();
    [[nodiscard]] Simulation::Stats::Int CalculateMilitaryStrength(Simulation::Stats::Int domain) const;
    [[nodiscard]] Simulation::Stats::Int GetMilitaryStrength(Simulation::Stats::Int domain, bool include_gold) const;
    [[nodiscard]] Simulation::Stats::Int GetYield(Simulation::Stats::Int yield, bool cached) const;
    [[nodiscard]] Simulation::Stats::Int GetBuildingYields() const;
    [[nodiscard]] Simulation::Stats::Int GetPopulationYields() const;
    [[nodiscard]] Simulation::Stats::Int GetOutgoingTradeRouteYields() const;
    [[nodiscard]] Simulation::Stats::Int GetTileYields() const;
    [[nodiscard]] Simulation::Stats::Int GetDistrictYields() const;
    [[nodiscard]] Simulation::Stats::Int GetNewFavor() const;
    [[nodiscard]] Simulation::Stats::Int GetScienceVictoryPoints() const;
    [[nodiscard]] Simulation::Stats::Int GetScienceVictoryPointsPerTurn() const;
    [[nodiscard]] Simulation::Stats::Int GetScienceVictoryPointsTotalNeeded(Simulation::Stats::Int required, const Simulation::Economic& economic) const;
    void ChangeScienceVictoryPoints(Simulation::Stats::Int delta_q8);
    void ChangeScienceVictoryPointsPerTurn(Simulation::Stats::Int delta_q8);
    [[nodiscard]] const ::TrackedValue& GetDiplomaticVictoryPoints() const;
    [[nodiscard]] ::TrackedValue& ChangeDiplomaticVictoryPoints();
    void ChangeDiplomaticVictoryPointsBasedOnTooltip(std::string tooltip, int delta);
    void SendDiploVPSignal(int delta, bool flag);

    [[nodiscard]] Simulation::Stats::Int GetNumGreatWorks() const;
    [[nodiscard]] Simulation::Stats::Int GetNumCivicsCulturevated(const GameCore::Game::Culture&) const;
    [[nodiscard]] Simulation::Stats::Int GetNumCivicsCompleted(const GameCore::Game::Culture&) const;
    [[nodiscard]] Simulation::Stats::Int GetNumCivicsCulturevatedPerEra(const GameCore::Game::Culture&, Simulation::Stats::Int era) const;
    [[nodiscard]] Simulation::Stats::Int GetNumTechsResearched() const;
    [[nodiscard]] Simulation::Stats::Int GetNumTechnologiesResearchedPerEra(const GameCore::Game::Techs&, Simulation::Stats::Int era) const;

    [[nodiscard]] Simulation::Stats::Int GetNumThemedBuildings() const;
    [[nodiscard]] Simulation::Stats::Int GetNumBuildingsOfType(Simulation::Stats::Int type) const;
    [[nodiscard]] Simulation::Stats::Int GetOverallHappiness() const;
    [[nodiscard]] Simulation::Stats::Int GetNumOwnedTiles(const GameCore::Map::Improvement::Yields& map) const;
    [[nodiscard]] Simulation::Stats::Int GetNumOwnedCoastalLandTiles(const GameCore::Map::Improvement::Yields& map,
        const std::function<bool(Simulation::Stats::Int plot, Simulation::Stats::Int minimum)>& coastal_land) const;
    [[nodiscard]] Simulation::Stats::Int GetNumImprovedTiles(const GameCore::Map::Improvement::Yields& map, Simulation::Stats::Int camp) const;
    [[nodiscard]] Simulation::Stats::Int GetNumImprovementsOfType(const GameCore::Map::Improvement::Yields& map, Simulation::Stats::Int type) const;
    [[nodiscard]] Simulation::Stats::Int GetNumUnpillagedImprovements(const GameCore::Map::Improvement::Yields& map,
        std::span<const Simulation::Stats::Int> improvement_plots) const;
    [[nodiscard]] Simulation::Stats::Int CalculateImprovedTilePercentage(const GameCore::Map::Improvement::Yields& map,
        std::span<const std::vector<Simulation::Stats::Int>> purchased_by_city) const;

    [[nodiscard]] Simulation::Stats::Int GetBestUnitOfPromotionClass(Simulation::Stats::Int promotion, const Simulation::Stats::Training& training) const;
    [[nodiscard]] Simulation::Stats::Int GetBestUnitOfDomain(Simulation::Stats::Int domain, const Simulation::Stats::Training& training) const;
    [[nodiscard]] Simulation::Stats::Int GetNumUnitsOfType(Simulation::Stats::Int type, Simulation::Stats::Int formation, bool levies, bool production) const;
    [[nodiscard]] Simulation::Stats::Int GetNumUnitsOfPromotionClass(Simulation::Stats::Int promotion) const;
    [[nodiscard]] Simulation::Stats::Int GetNumCombatUnits() const;
    [[nodiscard]] Simulation::Stats::Int GetNumLandUnits() const;
    [[nodiscard]] Simulation::Stats::Int GetNumNavalUnits() const;
    [[nodiscard]] Simulation::Stats::Int GetNumReligiousUnits(bool healers) const;
    [[nodiscard]] Simulation::Stats::Int GetNumCorps() const;
    [[nodiscard]] Simulation::Stats::Int GetNumArmy() const;
    [[nodiscard]] Simulation::Stats::Int GetNumFleet() const;
    [[nodiscard]] Simulation::Stats::Int GetNumArmada() const;
    [[nodiscard]] Simulation::Stats::Int GetMaxMeleeStrengthTrained() const;
    [[nodiscard]] Simulation::Stats::Int GetMaxRangedStrengthTrained(Simulation::Stats::Int minimum_city_strike) const;
    [[nodiscard]] Simulation::Stats::Int GetMaxBombardStrengthTrained() const;
    void UpdateMaxBombardStrengthTrained(Simulation::Stats::Int strength);
    [[nodiscard]] bool IsUnitAffectMaxStrengthStats(Simulation::Stats::Int type) const;
    void IncrementNumUnitsConstructed(Simulation::Stats::Int type);
    [[nodiscard]] Simulation::Stats::Int GetNumUnitsConstructed(Simulation::Stats::Int type) const;
    void UnitConstructed(const Simulation::Stats::Unit& unit);
    void UnitUpgraded(const Simulation::Stats::Unit& unit);

    void OnCityTransferred(Simulation::Stats::Int city_owner, Simulation::Stats::Int other_player, Simulation::Stats::Hash transfer);
    [[nodiscard]] static Simulation::Stats::Int GetNumDistrictsPossible(const Simulation::FoundCity::Player&, Simulation::Stats::Int population_per);
    [[nodiscard]] Simulation::Stats::Int GetNumCitiesRevolted() const;
    [[nodiscard]] Simulation::Stats::Int GetNumCitiesAnnexed() const;
    [[nodiscard]] Simulation::Stats::Int GetTotalCitiesLostToDisloyalty() const;
    [[nodiscard]] Simulation::Stats::Int GetTotalCitiesGainedFromDisloyalty() const;
    [[nodiscard]] Simulation::Stats::Int GetTotalNumberOfAlliancesFormed() const;
    [[nodiscard]] Simulation::Stats::Int GetTotalNumberOfEmergencyAlliancesFormed() const;
    [[nodiscard]] Simulation::Stats::Int GetTotalGovernorsAppointed() const;
    [[nodiscard]] Simulation::Stats::Int GetTotalGovernorAssignments() const;
    void ChangeBarbariansKilled(Simulation::Stats::Int delta);
    [[nodiscard]] Simulation::Stats::Int GetBarbariansKilled() const;
    void ChangeBarbarianCampsCleared(Simulation::Stats::Int delta);
    [[nodiscard]] Simulation::Stats::Int GetBarbarianCampsCleared() const;
    void ChangeNumPillagedTiles(Simulation::Stats::Int delta);
    void ChangeWMDCityHits(Simulation::Stats::Int delta);
    [[nodiscard]] Simulation::Stats::Int GetWMDCityHits() const;
    void ChangeGoldSpentLevying(Simulation::Stats::Int delta);
    [[nodiscard]] Simulation::Stats::Int GetGoldSpentLevying() const;
    void ChangeEmergenciesJoined(Simulation::Stats::Int delta);
    [[nodiscard]] Simulation::Stats::Int GetEmergenciesJoined() const;
    void AddWonderLostPlot(Simulation::Stats::Int index);
    [[nodiscard]] bool IsWonderLostPlot(Simulation::Stats::Int index) const;

    void OnPlayerRemovedPlotFeature(Simulation::Stats::Int owner, Simulation::Stats::Int feature);
    void OnNationalParkConstructed(Simulation::Stats::Int owner, Simulation::PlotCoord plot);
    void OnPlayerPlacedFeature(Simulation::Stats::Int owner, Simulation::Stats::Int feature);
    void OnPlayerPlacedForest(Simulation::Stats::Int owner, Simulation::Stats::Int feature, Simulation::Stats::Int forest);
    void OnPlayerBuiltWMD(Simulation::Stats::Int owner, Simulation::Stats::Int delta);
    void OnPlayerClearedBanditCamp(Simulation::Stats::Int improvement, const Simulation::Combat::MeleeUnit& unit, Simulation::Stats::Int camp);
    void ChangeMetCityStateWarCounts(Simulation::Stats::Int other, Simulation::Stats::Int delta);
    void ChangePlayerRevived(Simulation::Stats::Int other, bool value);
    [[nodiscard]] Simulation::Stats::Int GetMetOtherPlayerPlotFeatureRemovedCount(Simulation::Stats::Int other) const;
    [[nodiscard]] Simulation::Stats::Int GetMetOtherPlayerParkConstructedCount(Simulation::Stats::Int other) const;
    [[nodiscard]] Simulation::Stats::Int GetMetOtherPlayerPlacedForestCount(Simulation::Stats::Int other) const;
    [[nodiscard]] Simulation::Stats::Int GetOtherPlayerKnownWMDCount(Simulation::Stats::Int other) const;
    [[nodiscard]] Simulation::Stats::Int GetMetOtherPlayerClearedBanditCampCount(Simulation::Stats::Int other) const;
    [[nodiscard]] Simulation::Stats::Int GetMetCityStateWarCounts(Simulation::Stats::Int other) const;
    [[nodiscard]] bool GetHasRevivedPlayer(Simulation::Stats::Int other) const;

    void OnRandomEventDamage(std::optional<Simulation::Stats::Hash> effect, std::span<const Simulation::Stats::Damage> by_player);
    [[nodiscard]] Simulation::Stats::Int GetFertilityAddedByDroughts() const;
    [[nodiscard]] Simulation::Stats::Int GetTilesDamagedByDroughts() const;
    [[nodiscard]] Simulation::Stats::Int GetPopulationLostByDroughts() const;
    [[nodiscard]] Simulation::Stats::Int GetUnitsKilledByDroughts() const;
    [[nodiscard]] Simulation::Stats::Int GetFertilityAddedByFloods() const;
    [[nodiscard]] Simulation::Stats::Int GetTilesDamagedByFloods() const;
    [[nodiscard]] Simulation::Stats::Int GetPopulationLostByFloods() const;
    [[nodiscard]] Simulation::Stats::Int GetUnitsKilledByFloods() const;
    [[nodiscard]] Simulation::Stats::Int GetFertilityAddedByStorms() const;
    [[nodiscard]] Simulation::Stats::Int GetTilesDamagedByStorms() const;
    [[nodiscard]] Simulation::Stats::Int GetPopulationLostByStorms() const;
    [[nodiscard]] Simulation::Stats::Int GetUnitsKilledByStorms() const;
    [[nodiscard]] Simulation::Stats::Int GetFertilityAddedByVolcanos() const;
    [[nodiscard]] Simulation::Stats::Int GetTilesDamagedByVolcanos() const;
    [[nodiscard]] Simulation::Stats::Int GetPopulationLostByVolcanos() const;
    [[nodiscard]] Simulation::Stats::Int GetUnitsKilledByVolcanos() const;

public:
    ~Stats();
    [[nodiscard]] int GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const;
    int GetNumWMDsOfType(GameCore::WMDTypes eWMD) const;
    int GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2b839e0
    void LogStats();
};

} // namespace GameCore::Player
