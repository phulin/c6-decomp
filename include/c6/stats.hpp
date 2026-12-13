#pragma once

#include "c6/city_yield.hpp"
#include "c6/combat.hpp"
#include "c6/congress.hpp"
#include "c6/treasury.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6::initialization { struct GrantPlayer; struct GameSignals; }
namespace c6::score { struct Player; }

namespace c6::stats {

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
    const combat::MeleeUnit& melee;
    Int type, domain;
    Int ranged = 0, bombard = 0, ranged_modifier = 0, bombard_modifier = 0;
    bool levied = false, no_formation = false; // native -1 vs standard 0
    Int spread_charges = 0, heal_charges = 0;

    [[nodiscard]] Int GetDamage() const;
    [[nodiscard]] Int GetRangedCombat() const;
    [[nodiscard]] Int GetBombardCombat() const;
};

struct Training {
    const research::GameTechs& techs;
    const civics::GameCulture& culture;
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

[[nodiscard]] bool IsMountain(const plot_yield::Plot& plot);
[[nodiscard]] Int GetDiplomaticFavor(const congress::Player& player);
[[nodiscard]] Int GetYieldFromDistricts(const CityYields& city, Int yield);

struct Stats;

struct AdjustPlayerScienceVPPerTurn {
    Int amount_q8 = 0;
    bool Initialize(Int value_q8 = 0);
    bool Apply(Stats&) const;
    bool Remove(Stats&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerScienceVPPerTurn
public:
    // XP2 declaration 0x2437fe0
    virtual ~AdjustPlayerScienceVPPerTurn();  // virtual slot 0
    // XP2 declaration 0x2604150
    AdjustPlayerScienceVPPerTurn();
    // XP2 declaration 0x23d4c60
    static const char * GetTypeName();
    // XP2 declaration 0x23d4c70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Stats {
    const Treasury& treasury;
    congress::Player& congress;
    std::span<const Unit> units{};
    std::span<const CityYields* const> cities{};
    std::span<const UnitDefinition> definitions{};
    std::size_t yield_count = 6, project_count = 0;
    std::span<const Int> yield_order{}; // Empty uses ascending collection indices.
    // Bind the same player for training and knowledge queries. The score view
    // holds the pillaged tile count. Both can be absent for turn activation.
    initialization::GrantPlayer* player = nullptr;
    score::Player* score = nullptr;
    bool ever_alive = true, scratch = false;
    std::function<void(Signal, bool subscribe)> subscription{};
    std::function<void(Int player)> science_changed{};
    std::function<void(Int player, Int change, bool flag)> diplomatic_changed{};
    std::function<void(Int player, Int total)> city_hits_changed{};

    History history{};
    std::vector<Int> constructed = std::vector<Int>(definitions.size());
    ProjectStats projects{std::vector<Int>(project_count)};
    std::vector<Int> lost_plots{};
    std::vector<Int> yields_q8 = std::vector<Int>(yield_count);

    initialization::GameSignals* game_signals = nullptr;

    void Initialize(initialization::GrantPlayer& owner, bool is_scratch);
    void Uninitialize();
    void Reset();
    [[nodiscard]] const initialization::GrantPlayer* GetPlayer() const;
    void DoTurnActivate();
    [[nodiscard]] Int CalculateMilitaryStrength(Int domain) const;
    [[nodiscard]] Int GetMilitaryStrength(Int domain, bool include_gold) const;
    [[nodiscard]] Int GetYield(Int yield, bool cached) const;
    [[nodiscard]] Int GetBuildingYields() const;
    [[nodiscard]] Int GetPopulationYields() const;
    [[nodiscard]] Int GetOutgoingTradeRouteYields() const;
    [[nodiscard]] Int GetTileYields() const;
    [[nodiscard]] Int GetDistrictYields() const;
    [[nodiscard]] Int GetNewFavor() const;
    [[nodiscard]] Int GetScienceVictoryPoints() const;
    [[nodiscard]] Int GetScienceVictoryPointsPerTurn() const;
    [[nodiscard]] Int GetScienceVictoryPointsTotalNeeded(Int required, const Economic& economic) const;
    void ChangeScienceVictoryPoints(Int delta_q8);
    void ChangeScienceVictoryPointsPerTurn(Int delta_q8);
    [[nodiscard]] const Int& GetDiplomaticVictoryPoints() const;
    [[nodiscard]] Int& ChangeDiplomaticVictoryPoints();
    void AddDiplomaticStep(Hash source, Int priority, Int delta_q8);
    void ChangeDiplomaticVictoryPointsBasedOnTooltip(const char* tooltip, Int delta);
    void SendDiploVPSignal(Int delta, bool flag) const;

    [[nodiscard]] Int GetNumGreatWorks() const;
    [[nodiscard]] Int GetNumCivicsCulturevated(const civics::GameCulture&) const;
    [[nodiscard]] Int GetNumCivicsCompleted(const civics::GameCulture&) const;
    [[nodiscard]] Int GetNumCivicsCulturevatedPerEra(const civics::GameCulture&, Int era) const;
    [[nodiscard]] Int GetNumTechsResearched() const;
    [[nodiscard]] Int GetNumTechnologiesResearchedPerEra(const research::GameTechs&, Int era) const;

    [[nodiscard]] Int GetNumBuildingsOfType(Int type) const;
    [[nodiscard]] Int GetOverallHappiness() const;
    [[nodiscard]] Int GetNumOwnedTiles(const plot_yield::Rules& map) const;
    [[nodiscard]] Int GetNumOwnedCoastalLandTiles(const plot_yield::Rules& map,
        const std::function<bool(Int plot, Int minimum)>& coastal_land) const;
    [[nodiscard]] Int GetNumImprovedTiles(const plot_yield::Rules& map, Int camp) const;
    [[nodiscard]] Int GetNumImprovementsOfType(const plot_yield::Rules& map, Int type) const;
    [[nodiscard]] Int GetNumUnpillagedImprovements(const plot_yield::Rules& map,
        std::span<const Int> improvement_plots) const;
    [[nodiscard]] Int CalculateImprovedTilePercentage(const plot_yield::Rules& map,
        std::span<const std::vector<Int>> purchased_by_city) const;

    [[nodiscard]] Int GetBestUnitOfPromotionClass(Int promotion, const Training& training) const;
    [[nodiscard]] Int GetBestUnitOfDomain(Int domain, const Training& training) const;
    [[nodiscard]] Int GetNumUnitsOfType(Int type, Int formation, bool levies, bool production) const;
    [[nodiscard]] Int GetNumUnitsOfPromotionClass(Int promotion) const;
    [[nodiscard]] Int GetNumCombatUnits() const;
    [[nodiscard]] Int GetNumLandUnits() const;
    [[nodiscard]] Int GetNumNavalUnits() const;
    [[nodiscard]] Int GetNumReligiousUnits(bool healers) const;
    [[nodiscard]] Int GetNumCorps() const;
    [[nodiscard]] Int GetNumArmy() const;
    [[nodiscard]] Int GetNumFleet() const;
    [[nodiscard]] Int GetNumArmada() const;
    [[nodiscard]] Int GetMaxMeleeStrengthTrained() const;
    [[nodiscard]] Int GetMaxRangedStrengthTrained(Int minimum_city_strike) const;
    [[nodiscard]] Int GetMaxBombardStrengthTrained() const;
    void UpdateMaxBombardStrengthTrained(Int strength);
    [[nodiscard]] bool IsUnitAffectMaxStrengthStats(Int type) const;
    void IncrementNumUnitsConstructed(Int type);
    [[nodiscard]] Int GetNumUnitsConstructed(Int type) const;
    void UnitConstructed(const Unit& unit);
    void UnitUpgraded(const Unit& unit);

    void OnCityTransferred(Int city_owner, Int other_player, Hash transfer);
    [[nodiscard]] Int GetNumCitiesRevolted() const;
    [[nodiscard]] Int GetNumCitiesAnnexed() const;
    [[nodiscard]] Int GetTotalCitiesLostToDisloyalty() const;
    [[nodiscard]] Int GetTotalCitiesGainedFromDisloyalty() const;
    [[nodiscard]] Int GetTotalNumberOfAlliancesFormed() const;
    [[nodiscard]] Int GetTotalNumberOfEmergencyAlliancesFormed() const;
    [[nodiscard]] Int GetTotalGovernorsAppointed() const;
    [[nodiscard]] Int GetTotalGovernorAssignments() const;
    void ChangeBarbariansKilled(Int delta);
    [[nodiscard]] Int GetBarbariansKilled() const;
    void ChangeBarbarianCampsCleared(Int delta);
    [[nodiscard]] Int GetBarbarianCampsCleared() const;
    void ChangeNumPillagedTiles(Int delta);
    void ChangeWMDCityHits(Int delta);
    [[nodiscard]] Int GetWMDCityHits() const;
    void ChangeGoldSpentLevying(Int delta);
    [[nodiscard]] Int GetGoldSpentLevying() const;
    void ChangeEmergenciesJoined(Int delta);
    [[nodiscard]] Int GetEmergenciesJoined() const;
    void AddWonderLostPlot(Int index);
    [[nodiscard]] bool IsWonderLostPlot(Int index) const;

    void OnPlayerRemovedPlotFeature(Int owner, Int feature);
    void OnNationalParkConstructed(Int owner, PlotCoord plot);
    void OnPlayerPlacedFeature(Int owner, Int feature);
    void OnPlayerPlacedForest(Int owner, Int feature, Int forest);
    void OnPlayerBuiltWMD(Int owner, Int delta);
    void OnPlayerClearedBanditCamp(Int improvement, const combat::MeleeUnit& unit, Int camp);
    void ChangeMetCityStateWarCounts(Int other, Int delta);
    void ChangePlayerRevived(Int other, bool value);
    [[nodiscard]] Int GetMetOtherPlayerPlotFeatureRemovedCount(Int other) const;
    [[nodiscard]] Int GetMetOtherPlayerParkConstructedCount(Int other) const;
    [[nodiscard]] Int GetMetOtherPlayerPlacedForestCount(Int other) const;
    [[nodiscard]] Int GetOtherPlayerKnownWMDCount(Int other) const;
    [[nodiscard]] Int GetMetOtherPlayerClearedBanditCampCount(Int other) const;
    [[nodiscard]] Int GetMetCityStateWarCounts(Int other) const;
    [[nodiscard]] bool GetHasRevivedPlayer(Int other) const;

    void OnRandomEventDamage(std::optional<Hash> effect, std::span<const Damage> by_player);
    [[nodiscard]] Int GetFertilityAddedByDroughts() const;
    [[nodiscard]] Int GetTilesDamagedByDroughts() const;
    [[nodiscard]] Int GetPopulationLostByDroughts() const;
    [[nodiscard]] Int GetUnitsKilledByDroughts() const;
    [[nodiscard]] Int GetFertilityAddedByFloods() const;
    [[nodiscard]] Int GetTilesDamagedByFloods() const;
    [[nodiscard]] Int GetPopulationLostByFloods() const;
    [[nodiscard]] Int GetUnitsKilledByFloods() const;
    [[nodiscard]] Int GetFertilityAddedByStorms() const;
    [[nodiscard]] Int GetTilesDamagedByStorms() const;
    [[nodiscard]] Int GetPopulationLostByStorms() const;
    [[nodiscard]] Int GetUnitsKilledByStorms() const;
    [[nodiscard]] Int GetFertilityAddedByVolcanos() const;
    [[nodiscard]] Int GetTilesDamagedByVolcanos() const;
    [[nodiscard]] Int GetPopulationLostByVolcanos() const;
    [[nodiscard]] Int GetUnitsKilledByVolcanos() const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Stats
public:
    // XP2 declaration 0x2b7dbc0  stock constructor
    Stats(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2b7f0e0
    ~Stats();
    // XP2 declaration 0x2b80640
    int GetNumCitiesOnLandmassOfSize(int iMinSize, int iMaxSize) const;
    // No separate body
    int GetNumCivicsCompletedPerEra(GameCore::EraTypes) const;
    // XP2 declaration 0x2b80d70  stock behavior
    int GetNumThemedBuildings() const;
    // XP2 declaration 0x2b82050
    int GetNumWMDsOfType(GameCore::WMDTypes eWMD) const;
    // XP2 declaration 0x2b82300
    int GetNumDistrictsPossible() const;
    // XP2 declaration 0x2b828b0
    int GetNumMyCitiesFollowingSpecificReligion(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2b839e0
    void LogStats();
#endif // XP2 scaffold
};

} // namespace c6::stats
