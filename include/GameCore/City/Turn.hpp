#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/City/GrowthSources.hpp"
#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/City/Culture/TourismModifier.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace Simulation { struct City; struct BuildingCompletion; struct PowerCity; struct PowerNetwork; }
namespace GameCore::City { struct Instance; }
namespace Simulation::Map { struct CityPlotView; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace Simulation::Initialization { struct GrantPlayer; struct StartingGrants; }

namespace Simulation {

// Indexed by map plot. Resource visibility and current whole yields are
// evaluated for the expanding city's owner.
struct CulturePlot {
    std::int32_t owner = -1;
    std::uint32_t purchased_by_city = 0;
    bool visible_resource = false;
    bool water = false;
    bool natural_wonder = false;
    std::int32_t improvement = -1;
    std::span<const std::int32_t> yields{};
};

// PLOT_INFLUENCE_* global parameters for the standard XP2 rules.
struct PlotInfluenceParameters {
    std::int32_t max_distance = 5;
    std::int32_t distance_multiplier = 100;
    std::int32_t ring_cost = 100;
    std::int32_t water_cost = 25;
    std::int32_t improvement_cost = -5;
    std::int32_t resource_cost = -105;
    std::int32_t natural_wonder_cost = -105;
    std::int32_t yield_point_cost = -1;
};

struct PlotInfluence {
    struct Live {
        const GameCore::Map::Improvement::Yields& yields;
        const Map::CityPlotView& purchases;
    };
    std::span<const CulturePlot> plots;
    std::int32_t center;
    std::int32_t owner;
    std::uint32_t city;
    PlotInfluenceParameters costs{};
    std::int32_t barbarian_camp = -1;
    // With a live map, read only the fields reached by the ranking pass.
    const Live* live = nullptr;
};

// The list and ownership queries must reflect each completed annexation.
struct BorderExpansion {
    const GameCore::Map::IInstance& map;
    GameCore::Random& gameplay;
    bool capability = false;
    bool has_city = true;
    std::optional<bool> can_annex{};  // Missing civilization level if disengaged.
    std::int32_t first_cost = 0;
    std::int32_t later_multiplier = 0;
    float later_exponent = 0;
    std::function<std::int32_t()> culture_yield_q8{};
    std::function<std::vector<std::int32_t>()> buyable_plots{};
    std::function<std::int32_t(std::int32_t)> owner{};
    std::function<void(PlotCoord)> annex{};
};

}

namespace GameCore::City {

struct Culture {
    Instance* parent = nullptr;
    std::int32_t stored_q8 = 0;
    std::int32_t plots_acquired = 0; // Net annexations, including founding, purchases and transfers.
    std::int32_t plots_from_culture = 0; // Successful culture expansions only.
    std::int32_t expansion_modifier = 0;
    std::int32_t expended_person_tiles = 0;
    std::int32_t next_plot = -1;
    std::int32_t per_feature = 0, citizens_per_work = 0;
    bool no_expansion = false;

    struct GreatWorkYield {
        std::int32_t object, yield, change, percent;
        bool operator==(const GreatWorkYield&) const = default;
    };
    std::vector<Simulation::Tourism::Modifier> tourism_modifiers{};
    std::int32_t min_era = -1, enhanced_percent = 0;
    std::int32_t improvement_percent = 0, park_percent = 0, green_percent = 0;
    std::vector<GreatWorkYield> great_work_yields{};

    [[nodiscard]] static Culture Construct() noexcept;
    ~Culture();
    Culture& operator=(const Culture&);
    void Reset();
    void Initialize(Instance&);
    [[nodiscard]] Instance& EditCity();
    [[nodiscard]] const Instance& GetCity() const;
    [[nodiscard]] const Simulation::Initialization::GrantPlayer& GetPlayer(const Simulation::Initialization::StartingGrants&) const;
    [[nodiscard]] Simulation::Initialization::GrantPlayer& EditPlayer(Simulation::Initialization::StartingGrants&) const;
    [[nodiscard]] std::int32_t GetCultureYield() const;
    void ChangeTourism(ImprovementTypes, GreatWorkObjectTypes, bool wonder, bool religious,
                       int scalingFactor, int modifierId);
    void ChangeImprovementTourismModifier(std::int32_t delta);
    void ChangeNationalParkTourismModifier(std::int32_t delta);
    void ChangeTourismPerFeature(std::int32_t delta);
    void ChangeLoyaltyFromGreatWorksCitizen(std::int32_t delta);
    void ChangeTourismFromGreenEnergyModifier(std::int32_t delta);
    [[nodiscard]] std::int32_t GetTourismFromGreenEnergyModifier() const;
    [[nodiscard]] std::int32_t GetTourismFromGreenEnergy() const;
    void SetMinEraEnhancedTourismModifier(std::int32_t era, std::int32_t percent);
    [[nodiscard]] std::int32_t GetMinEraEnhancedTourism() const;
    [[nodiscard]] std::int32_t GetEnhancedTourismModifier() const;
    void ChangeGreatWorkYieldModifier(std::int32_t object, std::int32_t yield,
                                     std::int32_t change, std::int32_t percent);
    [[nodiscard]] std::int32_t GetGreatWorkYieldModifier(std::int32_t object, std::int32_t yield) const;
    [[nodiscard]] std::int32_t GetGreatWorkYieldChange(std::int32_t object, std::int32_t yield) const;

    [[nodiscard]] std::int32_t GetCurrentCityCulture() const noexcept;
    [[nodiscard]] std::int32_t GetNextPlot() const noexcept;
    void ChangeBorderExpansionModifier(std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetBorderExpansionModifier() const noexcept;
    void SetNoCultureBorderExpansion(bool value) noexcept;
    [[nodiscard]] bool GetNoCultureBorderExpansion() const noexcept;
    [[nodiscard]] std::int32_t GetCultureCostNextPlot(
        const Simulation::BorderExpansion& border, const Simulation::Economic& economic) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(const Simulation::BorderExpansion&, const Simulation::Economic&) const;
    void GetBuyablePlotList(const GameCore::Map::IInstance& map, const Simulation::PlotInfluence& rules,
        std::vector<std::int32_t>& candidates) const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetNextBuyablePlot(const Simulation::BorderExpansion& border) const;
    void DoBorderExpansion(const Simulation::BorderExpansion& border, const Simulation::Economic& economic);

public:
    // XP2 declaration 0x2882430
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace GameCore::District { struct Combat; }

namespace Simulation {

struct CityDefenses {
    bool free_cities = false;
    std::optional<std::int32_t> free_city_defenses{};
    std::int32_t urban_defenses = 0;
    std::int32_t max_ranged_strength_trained = 0;
    std::span<const std::optional<std::int32_t>> building_hit_points{};
    std::span<const std::uint32_t> districts{};
    std::function<GameCore::District::Combat*(std::uint32_t)> find_district{};
};

}

namespace GameCore::City {

struct Combat {
    std::int32_t attacks_per_turn = 1;
    std::int32_t ranged_modifier = 0;
    std::int32_t hit_points_modifier = 0;
    std::int32_t outer_strength = 0, inner_strength = 0;
    bool siege_protection = false;
    std::int32_t anti_air = 0, city_bonus = 0, friendly_bonus = 0, attack_range_modifier = 0;
    Instance* parent = nullptr;

    void Initialize(Instance&);
    [[nodiscard]] Instance& EditCity();
    [[nodiscard]] const Instance& GetCity() const;
    void ChangeAttackRangeModifier(std::int32_t delta) noexcept;
    void ChangeInnerDefenseStrengthModifier(std::int32_t delta) noexcept;
    void ChangeOuterDefenseStrengthModifier(std::int32_t delta) noexcept;
    void ChangeAntiAirDefenseBonus(std::int32_t delta) noexcept;
    void ChangeCityCombatBonus(std::int32_t delta) noexcept;
    void ChangeCityFriendlyCombatBonus(std::int32_t delta) noexcept;
    void SetSiegeProtection(bool value);
    [[nodiscard]] std::int32_t GetInnerDefenseStrengthModifier() const noexcept;
    [[nodiscard]] std::int32_t GetOuterDefenseStrengthModifier() const noexcept;
    [[nodiscard]] std::int32_t GetAntiAirDefenseBonus() const noexcept;
    [[nodiscard]] std::int32_t GetCityCombatBonus() const noexcept;
    [[nodiscard]] std::int32_t GetCityFriendlyCombatBonus() const noexcept;
    [[nodiscard]] std::int32_t GetAttackRangeModifier() const noexcept;
    [[nodiscard]] bool HasSiegeProtection() const noexcept;

    void ChangeAttacksPerTurn(std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetAttacksPerTurn() const noexcept;
    void ChangeRangedStrikeStrengthModifier(std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetRangedStrikeStrengthModifier() const noexcept;
    void ChangeHitPointsModifier(std::int32_t delta) noexcept;
    [[nodiscard]] std::int32_t GetHitPointsModifier() const noexcept;
    [[nodiscard]] std::int32_t GetOuterDefenseHitPoints(
        const Simulation::CityDefenses& defenses, const Buildings& buildings) const;
    void Restore(const Simulation::CityDefenses& defenses, const Buildings& buildings) const;

public:
    // XP2 declaration 0x2872030
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x28adcb0
    static void Construct();
    // XP2 declaration 0x28ae750
    void Destruct();
    // XP2 declaration 0x28ae770
    GameCore::City::Combat & Assign(GameCore::City::Combat &&);
};

} // namespace GameCore::City

namespace Simulation {

enum class Defense : std::uint32_t { garrison = 0x5e97d629, outer = 0x6da56a3d };

}

namespace GameCore::District {

struct Combat {
    std::optional<std::int32_t> hit_points{};  // Absent definition or no hit points.
    std::int32_t damage = 0;
    std::int32_t outer_damage = 0;
    std::int32_t attacks_remaining = 0;
    bool has_city = true;  // Result of the city lookup after CanAttack.

    Simulation::DistrictWork* parent = nullptr;
    void Initialize(Simulation::DistrictWork*);
    [[nodiscard]] std::int32_t GetDamage(Simulation::Defense type) const noexcept;
    [[nodiscard]] std::int32_t GetMaxDamage(Simulation::Defense type, std::int32_t outer_hp) const noexcept;
    [[nodiscard]] bool HasWalls(std::int32_t outer_hp) const noexcept;
    [[nodiscard]] std::int32_t GetAttackStrength(bool ignore_walls, std::int32_t outer_hp,
        std::int32_t max_ranged, const GameCore::City::Combat& city) const noexcept;
    [[nodiscard]] bool CanAttack(std::int32_t outer_hp, std::int32_t max_ranged,
        const GameCore::City::Combat& city) const noexcept;
    void Restore(std::int32_t outer_hp, std::int32_t max_ranged, const GameCore::City::Combat& city) noexcept;

public:
    // XP2 declaration 0x2921270
    static void Construct();
    // XP2 declaration 0x2921280
    void Destruct();
};

} // namespace GameCore::District

namespace Simulation {

struct BuildingPower {
    std::int32_t building;  // Resolved base definition index, -1 if missing.
    std::int32_t required;  // Whole units.
};

struct ProjectPower {
    std::int32_t project;
    std::int32_t required;
    std::optional<bool> fully_powered{};
};

struct PowerRules {
    bool major = true;
    std::span<const BuildingPower> buildings{};  // Building_XP2 collection order.
    std::span<const ProjectPower> projects{};  // Joined to base definitions by hash.
    // Empty signal models no game. Otherwise dispatch even when first_power is false.
    std::function<void(bool first_power)> signal{};
    std::function<void(std::uint32_t event)> report{};
};

struct PowerContext {
    const GameCore::City::Buildings& buildings;
    const GameCore::City::BuildQueue& queue;
    const PowerRules& rules;
};

}

namespace GameCore::City {

struct FreePowerSource {
    // Linux XP2 RVA 0x28c0c20
    FreePowerSource& operator=(FreePowerSource&&) noexcept = default;
    // Linux XP2 RVA 0x28c0bd0
    FreePowerSource(FreePowerSource&&) noexcept = default;
    // Linux XP2 RVA 0x28b7070
    FreePowerSource(const FreePowerSource&) = default;
    // Linux XP2 RVA 0x28b6f50
    FreePowerSource& operator=(const FreePowerSource&) = default;
    FreePowerSource();
    std::int32_t amount_q8, type, count;
    Simulation::PlotCoord plot;

    FreePowerSource(std::int32_t amount_q8, std::int32_t type, std::int32_t count, Simulation::PlotCoord plot);
    [[nodiscard]] bool Matches(std::int32_t type, Simulation::PlotCoord plot) const;
    bool operator==(const FreePowerSource&) const = default;

public:
    // XP2 declaration 0x28c0500
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct TemporaryPowerSource {
    // Linux XP2 RVA 0x28c1240
    TemporaryPowerSource& operator=(TemporaryPowerSource&&) noexcept = default;
    // Linux XP2 RVA 0x28c10a0
    TemporaryPowerSource(TemporaryPowerSource&&) noexcept = default;
    // Linux XP2 RVA 0x28b7380
    TemporaryPowerSource(const TemporaryPowerSource&) = default;
    // Linux XP2 RVA 0x28b7250
    TemporaryPowerSource& operator=(const TemporaryPowerSource&) = default;
    TemporaryPowerSource();
    std::int32_t amount_q8, resource;
    Simulation::WorkerCityID generator;

    TemporaryPowerSource(std::int32_t amount_q8, std::int32_t resource, Simulation::WorkerCityID generator);
    [[nodiscard]] bool Matches(std::int32_t resource, Simulation::WorkerCityID generator) const;
    bool operator==(const TemporaryPowerSource&) const = default;

public:
    // XP2 declaration 0x28c0570
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct GeneratedPowerSource {
    GeneratedPowerSource();
    // Linux XP2 RVA 0x28b7990
    GeneratedPowerSource(const GeneratedPowerSource&) = default;
    // Linux XP2 RVA 0x28c1ad0
    GeneratedPowerSource(GeneratedPowerSource&&) noexcept = default;
    // Linux XP2 RVA 0x28b7850
    GeneratedPowerSource& operator=(const GeneratedPowerSource&) = default;
    // Linux XP2 RVA 0x28c1cb0
    GeneratedPowerSource& operator=(GeneratedPowerSource&&) noexcept = default;

    std::int32_t amount_q8, resource, fuel_q8;
    Simulation::WorkerCityID recipient;
    Simulation::PlotCoord plot;

    GeneratedPowerSource(std::int32_t amount_q8, std::int32_t resource, std::int32_t fuel_q8,
        Simulation::WorkerCityID recipient, Simulation::PlotCoord plot);
    [[nodiscard]] bool Matches(std::int32_t resource, Simulation::WorkerCityID recipient, Simulation::PlotCoord plot) const;
    bool operator==(const GeneratedPowerSource&) const = default;

public:
    // XP2 declaration 0x28c0660
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct RequiredPowerSource {
    // Linux XP2 RVA 0x28c1760
    RequiredPowerSource& operator=(RequiredPowerSource&&) noexcept = default;
    RequiredPowerSource();
    // Linux XP2 RVA 0x28c15d0
    RequiredPowerSource(RequiredPowerSource&&) noexcept = default;
    // Linux XP2 RVA 0x28b7690
    RequiredPowerSource(const RequiredPowerSource&) = default;
    // Linux XP2 RVA 0x28b7570
    RequiredPowerSource& operator=(const RequiredPowerSource&) = default;
    std::int32_t amount_q8;
    std::int32_t building;
    std::int32_t project;

    RequiredPowerSource(std::int32_t amount_q8, std::int32_t building, std::int32_t project) noexcept;
    [[nodiscard]] bool Matches(std::int32_t building, std::int32_t project) const noexcept;
    bool operator==(const RequiredPowerSource&) const = default;

public:
    // XP2 declaration 0x28c0600
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct Power {
    [[nodiscard]] static Power Construct() noexcept;
    std::int32_t free_q8 = 0;
    std::int32_t temporary_q8 = 0;
    std::int32_t required_q8 = 0;
    std::int32_t required_from_modifiers_q8 = 0;
    std::vector<RequiredPowerSource> sources{};
    bool ever_powered = false;
    std::int32_t free_percent = 0;
    std::int32_t last_notification_turn = 0;
    std::vector<FreePowerSource> free_sources{};
    std::vector<TemporaryPowerSource> temporary_sources{};
    std::vector<GeneratedPowerSource> generated_sources{};

    const Instance* parent = nullptr;

    void Initialize(const Instance&);
    [[nodiscard]] const Instance& GetCity() const;
    void InitializeLists();
    void ResetTemporaryPower();
    void ChangeFreePower(FixedPoint delta, FreePowerSourceTypes source, PlotCoord plot);
    void ChangeGeneratedPower(std::int32_t delta_q8, std::int32_t resource, std::int32_t fuel_q8,
        Simulation::WorkerCityID recipient, Simulation::PlotCoord plot);
    void ChangeTemporaryPower(std::int32_t delta_q8, std::int32_t resource, std::int32_t fuel_q8,
        Simulation::WorkerCityID generator, Simulation::PlotCoord plot, const Simulation::PowerCity& target, const Simulation::PowerNetwork& network);
    void CheckNotifications(const Simulation::PowerCity& target, const Simulation::PowerNetwork& network);

    [[nodiscard]] std::int32_t GetModifiedFreePower() const noexcept;
    [[nodiscard]] std::int32_t GetFreePower() const noexcept;
    [[nodiscard]] std::int32_t GetTemporaryPower() const noexcept;
    [[nodiscard]] std::int32_t GetRequiredPower() const noexcept;
    [[nodiscard]] std::int32_t GetMissingPower() const noexcept;
    [[nodiscard]] bool IsFullyPoweredByActiveProject(const Simulation::PowerContext& context) const;
    [[nodiscard]] bool IsFullyPowered(const Simulation::PowerContext& context) const;
    void ResetRequiredPower() noexcept;
    void ChangeRequiredPower(std::int32_t delta_q8, std::int32_t building, std::int32_t project);
    void ChangeRequiredPowerFromModifiers(FixedPoint delta);
    void ChangeModifiedFreePower(std::int32_t delta, const Simulation::PowerContext& context);
    void RecalculatePower(const Simulation::PowerContext& context);
    void DoTurnActivate(const Simulation::PowerContext& context);

public:
    [[nodiscard]] const std::vector<FreePowerSource>& GetFreePowerSources() const;
    [[nodiscard]] const std::vector<TemporaryPowerSource>& GetTemporaryPowerSources() const;
    [[nodiscard]] const std::vector<RequiredPowerSource>& GetRequiredPowerSources() const;
    [[nodiscard]] const std::vector<GeneratedPowerSource>& GetGeneratedPowerSources() const;
    // XP2 declaration 0x28b68f0
    GameCore::City::Power & Assign(const GameCore::City::Power &);
    // XP2 declaration 0x28be660
    void Destruct();
    [[nodiscard]] std::int32_t GetFreePowerAtPlot(Simulation::PlotCoord location) const noexcept;
    // XP2 declaration 0x28bf750
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation {

struct CityYields;
struct ActivationCity;
namespace Identity { struct Context; }

}

namespace GameCore::City { struct CulturalIdentity; }

namespace Simulation {

struct CityIdentity {
    GameCore::City::CulturalIdentity& local;
    const Identity::Context& world;
    ActivationCity& record;
};

// Borrowed inputs for one activation. The completion object supplies the live
// building collection, economic rules and current era to all stages.
struct CityTurnInputs {
    const BuildingCompletion& completion;
    const BorderExpansion& border;
    std::function<void()> activate_identity;
    std::function<void()> assign_citizens;
    ProductionRules production{};
    std::int32_t yield_q8 = 0;
    std::int32_t base_q8 = 0;
    GrowthSources growth{};
    std::int32_t loyalty_q8 = 100 * 256;
    std::int32_t city_modifier_q8 = 0;
    std::int32_t start_era_growth_percent = 0;
    CityDefenses defenses{};
    PowerRules power{};
    // When bound, both growth and the later assignment pass use this city's
    // citizens. Otherwise the host supplies the assignment callback above.
    const PopulationEffects* population = nullptr;
    // Use this city's live production and food instead of resolved values.
    CityYields* yields = nullptr;
    std::optional<CityIdentity> identity{};
    const GrowthRates* start_era_rates = nullptr;
    GrowthTurn growth_turn{};
};

struct CityTurnState {
    City& city;
    GameCore::City::BuildQueue& queue;
    GameCore::City::Citizens& citizens;
    GameCore::City::Culture culture = GameCore::City::Culture::Construct();
    GameCore::City::Combat combat{};
    GameCore::City::Power power = GameCore::City::Power::Construct();
    PowerRules power_rules{};
    bool project_production = false;

    [[nodiscard]] bool GetProjectProduction() const noexcept;
    void SetProjectProduction(bool value) noexcept;
    [[nodiscard]] GrowthInputs ResolveGrowth(const CityTurnInputs& inputs) const;
};

}

namespace GameCore::City {

struct TurnManager {
    Simulation::CityTurnState* state = nullptr;
    void Initialize(Instance&);
    void DoFoundCity();
    void DoTurnActivate(const Simulation::CityTurnInputs& inputs) const;
    void DoTurn();
    void DoTurnDeactivate();

public:
    // XP2 declaration 0x28c8f10
    static void Construct();
    // XP2 declaration 0x28c8f20
    void Destruct();
};

} // namespace GameCore::City
