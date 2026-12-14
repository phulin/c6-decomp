#pragma once

#include "XP2/Types.hpp"

#include "GameCore/City/Yields.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace Simulation::FoundCity { struct Player; }
namespace Simulation::Initialization { struct GrantPlayer; }
namespace GameCore::Game { struct Signals; }
namespace Simulation::Score { struct Player; }

namespace Simulation::Stats {

using Int = std::int32_t;
using Hash = std::uint32_t;

struct UnitDefinition {
    Int domain = 2;
    Int promotion_class = -1;
    bool exclude_from_strength = false; // property 0x36c125c9
    std::optional<bool> can_form{}; // nullopt for a missing XP2 row
    Int combat = 0, ranged = 0, tech = -1, civic = -1;
    bool must_purchase = false;
};

// Borrow the live melee, damage and formation state. The other base strengths
// come from the definition, with zero for a missing row.
struct Unit {
    const Combat::MeleeUnit& melee;
    Int type, domain;
    Int ranged = 0, bombard = 0, ranged_modifier = 0, bombard_modifier = 0;
    bool levied = false, no_formation = false; // native -1 vs standard 0
    Int spread_charges = 0, heal_charges = 0;

    [[nodiscard]] Int GetDamage() const;
    [[nodiscard]] Int GetRangedCombat() const;
    [[nodiscard]] Int GetBombardCombat() const;
};

struct Training {
    const GameCore::Game::Techs& techs;
    const GameCore::Game::Culture& culture;
    std::function<bool(Int type)> can_ever_train;
};

struct Damage {
    Int fertility = 0, population = 0, tiles = 0, units = 0;
    bool operator==(const Damage&) const = default;
};

struct Observations {
    using Slots = std::array<Int, 64>;
    Slots removed{}, parks{}, forests{}, known_wmd{}, camps{}, wars{}, revived{};
};

struct DiplomaticStep {
    Hash source;
    TrackedValue points;
    Int priority = 0;
    bool include_steps = true;
    std::vector<DiplomaticStep> steps{};
};

struct History {
    Int max_bombard = 0;
    Int military = 0, gold_strength = 0;
    std::array<Int, 3> strength{}; // sea, air, land
    Int barbarians = 0, camps = 0, revolted = 0, annexed = 0, city_hits = 0;
    Int lost_disloyalty = 0, gained_disloyalty = 0, alliances = 0, emergency_alliances = 0;
    Int levy_gold = 0, emergencies = 0, governors = 0, assignments = 0;
    Int previous_favor = 0, current_favor = 0, favor_gains = 0;
    Int science_q8 = 0, science_per_turn_q8 = 0;
    // Congress owns the raw total. Bounds and source history belong to this player.
    std::optional<Int> diplomatic_minimum_q8{}, diplomatic_maximum_q8{};
    bool include_diplomatic_steps = true;
    std::vector<DiplomaticStep> diplomatic_steps{};
    Observations observations{};
    Damage drought{}, flood{}, storm{}, volcano{};
};

enum class Signal { transfer, damage };

[[nodiscard]] bool IsMountain(const PlotYield::Plot& plot);
[[nodiscard]] Int GetDiplomaticFavor(const GameCore::Player::Congress& player);
[[nodiscard]] Int GetYieldFromDistricts(const CityYields& city, Int yield);

}

namespace GameCore::Player { struct Stats; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437fe0
struct AdjustPlayerScienceVPPerTurn {
    Simulation::Stats::Int amount_q8 = 0;
    bool Initialize(Simulation::Stats::Int value_q8 = 0);
    bool Apply(GameCore::Player::Stats&) const;
    bool Remove(GameCore::Player::Stats&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2604150
    static void Construct();
};

} // namespace GameEffects::Effects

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
    [[nodiscard]] const Simulation::Stats::Int& GetDiplomaticVictoryPoints() const;
    [[nodiscard]] Simulation::Stats::Int& ChangeDiplomaticVictoryPoints();
    void AddDiplomaticStep(Simulation::Stats::Hash source, Simulation::Stats::Int priority, Simulation::Stats::Int delta_q8);
    void ChangeDiplomaticVictoryPointsBasedOnTooltip(const char* tooltip, Simulation::Stats::Int delta);
    void SendDiploVPSignal(Simulation::Stats::Int delta, bool flag) const;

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
    // XP2 declaration 0x2b7f0e0
    void Destruct();
    [[nodiscard]] int GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const;
    // XP2 declaration 0x2b82050
    int GetNumWMDsOfType(GameCore::WMDTypes eWMD) const;
    int GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2b839e0
    void LogStats();
};

} // namespace GameCore::Player
