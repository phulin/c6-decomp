#pragma once

#include "c6/geometry.hpp"
#include "c6/production.hpp"
#include "c6/random.hpp"
#include "c6/tourism_modifier.hpp"

#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace c6::found_city { struct Record; }
namespace c6::map { struct CityPlots; }
namespace c6::plot_yield { struct Rules; }
namespace c6::unit_lifetime { struct Manager; }
namespace c6::initialization { struct GrantPlayer; struct StartingGrants; }

namespace c6 {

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
        const plot_yield::Rules& yields;
        const map::CityPlots& purchases;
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
    const Map& map;
    Random& gameplay;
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

struct CityCulture {
    found_city::Record* parent = nullptr;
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
    std::vector<tourism::Modifier> tourism_modifiers{};
    std::int32_t min_era = -1, enhanced_percent = 0;
    std::int32_t improvement_percent = 0, park_percent = 0, green_percent = 0;
    std::vector<GreatWorkYield> great_work_yields{};

    [[nodiscard]] static CityCulture Construct() noexcept;
    ~CityCulture();
    CityCulture& operator=(const CityCulture&);
    void Reset();
    void Initialize(found_city::Record&);
    [[nodiscard]] found_city::Record& EditCity();
    [[nodiscard]] const found_city::Record& GetCity() const;
    [[nodiscard]] const initialization::GrantPlayer& GetPlayer(const initialization::StartingGrants&) const;
    [[nodiscard]] initialization::GrantPlayer& EditPlayer(initialization::StartingGrants&) const;
    [[nodiscard]] std::int32_t GetCultureYield() const;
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
        const BorderExpansion& border, const Economic& economic) const;
    [[nodiscard]] std::int32_t GetTurnsLeft(const BorderExpansion&, const Economic&) const;
    void GetBuyablePlotList(const Map& map, const PlotInfluence& rules,
        std::vector<std::int32_t>& candidates) const;
    [[nodiscard]] const Map::Plot* GetNextBuyablePlot(const BorderExpansion& border) const;
    void DoBorderExpansion(const BorderExpansion& border, const Economic& economic);
};

struct DistrictCombat;

struct CityDefenses {
    bool free_cities = false;
    std::optional<std::int32_t> free_city_defenses{};
    std::int32_t urban_defenses = 0;
    std::int32_t max_ranged_strength_trained = 0;
    std::span<const std::optional<std::int32_t>> building_hit_points{};
    std::span<const std::uint32_t> districts{};
    std::function<DistrictCombat*(std::uint32_t)> find_district{};
};

struct CityCombat {
    std::int32_t attacks_per_turn = 1;
    std::int32_t ranged_modifier = 0;
    std::int32_t hit_points_modifier = 0;
    std::int32_t outer_strength = 0, inner_strength = 0;
    bool siege_protection = false;
    std::int32_t anti_air = 0, city_bonus = 0, friendly_bonus = 0, attack_range_modifier = 0;
    found_city::Record* parent = nullptr;

    void Initialize(found_city::Record&);
    [[nodiscard]] found_city::Record& EditCity();
    [[nodiscard]] const found_city::Record& GetCity() const;
    void ChangeAttackRangeModifier(std::int32_t delta) noexcept;
    void ChangeInnerDefenseStrengthModifier(std::int32_t delta) noexcept;
    void ChangeOuterDefenseStrengthModifier(std::int32_t delta) noexcept;
    void ChangeAntiAirDefenseBonus(std::int32_t delta) noexcept;
    void ChangeCityCombatBonus(std::int32_t delta) noexcept;
    void ChangeCityFriendlyCombatBonus(std::int32_t delta) noexcept;
    void SetSiegeProtection(bool value, unit_lifetime::Manager&);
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
        const CityDefenses& defenses, const CityBuildings& buildings) const;
    void Restore(const CityDefenses& defenses, const CityBuildings& buildings) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Combat
public:
    // XP2 declaration 0x28adcb0
    CityCombat();
    // XP2 declaration 0x28ae750
    ~CityCombat();
    // XP2 declaration 0x28ae770
    GameCore::City::Combat & operator=(GameCore::City::Combat &&);
    // No separate body
    void SetOuterDefenseStrengthModifier(int);
    // No separate body
    void SetInnerDefenseStrengthModifier(int);
    // No separate body
    void SetRangedStrikeStrengthModifier(int);
    // No separate body
    void SetHitPointsModifier(int);
    // No separate body
    void SetAttackRangeModifier(int);
    // XP2 declaration 0x2872030
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

enum class Defense : std::uint32_t { garrison = 0x5e97d629, outer = 0x6da56a3d };

struct DistrictCombat {
    std::optional<std::int32_t> hit_points{};  // Absent definition or no hit points.
    std::int32_t damage = 0;
    std::int32_t outer_damage = 0;
    std::int32_t attacks_remaining = 0;
    bool has_city = true;  // Result of the city lookup after CanAttack.

    DistrictWork* parent = nullptr;
    void Initialize(DistrictWork*);
    [[nodiscard]] std::int32_t GetDamage(Defense type) const noexcept;
    [[nodiscard]] std::int32_t GetMaxDamage(Defense type, std::int32_t outer_hp) const noexcept;
    [[nodiscard]] bool HasWalls(std::int32_t outer_hp) const noexcept;
    [[nodiscard]] std::int32_t GetAttackStrength(bool ignore_walls, std::int32_t outer_hp,
        std::int32_t max_ranged, const CityCombat& city) const noexcept;
    [[nodiscard]] bool CanAttack(std::int32_t outer_hp, std::int32_t max_ranged,
        const CityCombat& city) const noexcept;
    void Restore(std::int32_t outer_hp, std::int32_t max_ranged, const CityCombat& city) noexcept;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::District::Combat
public:
    // XP2 declaration 0x2921270
    DistrictCombat();
    // XP2 declaration 0x2921280
    ~DistrictCombat();
#endif // XP2 scaffold
};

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
    const CityBuildings& buildings;
    const CityBuildQueue& queue;
    const PowerRules& rules;
};

struct FreePowerSource {
    std::int32_t amount_q8, type, count;
    PlotCoord plot;

    FreePowerSource(std::int32_t amount_q8, std::int32_t type, std::int32_t count, PlotCoord plot);
    [[nodiscard]] bool Matches(std::int32_t type, PlotCoord plot) const;
    bool operator==(const FreePowerSource&) const = default;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::FreePowerSource
public:
    // XP2 declaration 0x28b6f50
    GameCore::City::FreePowerSource & operator=(const GameCore::City::FreePowerSource &);
    // XP2 declaration 0x28b7070
    FreePowerSource(const GameCore::City::FreePowerSource &);
    // XP2 declaration 0x28c0bd0
    FreePowerSource(GameCore::City::FreePowerSource &&);
    // XP2 declaration 0x28c0c20
    GameCore::City::FreePowerSource & operator=(GameCore::City::FreePowerSource &&);
    // XP2 declaration 0x28c0a60
    FreePowerSource();
    // XP2 declaration 0x28c0500
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct TemporaryPowerSource {
    std::int32_t amount_q8, resource;
    WorkerCityID generator;

    TemporaryPowerSource(std::int32_t amount_q8, std::int32_t resource, WorkerCityID generator);
    [[nodiscard]] bool Matches(std::int32_t resource, WorkerCityID generator) const;
    bool operator==(const TemporaryPowerSource&) const = default;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::TemporaryPowerSource
public:
    // XP2 declaration 0x28b7250
    GameCore::City::TemporaryPowerSource & operator=(const GameCore::City::TemporaryPowerSource &);
    // XP2 declaration 0x28b7380
    TemporaryPowerSource(const GameCore::City::TemporaryPowerSource &);
    // XP2 declaration 0x28c10a0
    TemporaryPowerSource(GameCore::City::TemporaryPowerSource &&);
    // XP2 declaration 0x28c1240
    GameCore::City::TemporaryPowerSource & operator=(GameCore::City::TemporaryPowerSource &&);
    // XP2 declaration 0x28c10d0
    TemporaryPowerSource();
    // XP2 declaration 0x28c0570
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct GeneratedPowerSource {
    std::int32_t amount_q8, resource, fuel_q8;
    WorkerCityID recipient;
    PlotCoord plot;

    GeneratedPowerSource(std::int32_t amount_q8, std::int32_t resource, std::int32_t fuel_q8,
        WorkerCityID recipient, PlotCoord plot);
    [[nodiscard]] bool Matches(std::int32_t resource, WorkerCityID recipient, PlotCoord plot) const;
    bool operator==(const GeneratedPowerSource&) const = default;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::GeneratedPowerSource
public:
    // XP2 declaration 0x28b7850
    GameCore::City::GeneratedPowerSource & operator=(const GameCore::City::GeneratedPowerSource &);
    // XP2 declaration 0x28b7990  stock constructor
    GeneratedPowerSource(const GameCore::City::GeneratedPowerSource &);
    // XP2 declaration 0x28c1ad0  stock constructor
    GeneratedPowerSource(GameCore::City::GeneratedPowerSource &&);
    // XP2 declaration 0x28c1cb0
    GameCore::City::GeneratedPowerSource & operator=(GameCore::City::GeneratedPowerSource &&);
    // XP2 declaration 0x28c1b20
    GeneratedPowerSource();
    // XP2 declaration 0x28c0660
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct RequiredPowerSource {
    std::int32_t amount_q8;
    std::int32_t building;
    std::int32_t project;

    RequiredPowerSource(std::int32_t amount_q8, std::int32_t building, std::int32_t project) noexcept;
    [[nodiscard]] bool Matches(std::int32_t building, std::int32_t project) const noexcept;
    bool operator==(const RequiredPowerSource&) const = default;

#if 0 // XP2 scaffold
// GameCore::City::RequiredPowerSource
public:
    // XP2 declaration 0x28b7570
    GameCore::City::RequiredPowerSource & operator=(const GameCore::City::RequiredPowerSource &);
    // XP2 declaration 0x28b7690
    RequiredPowerSource(const GameCore::City::RequiredPowerSource &);
    // XP2 declaration 0x28c15d0
    RequiredPowerSource(GameCore::City::RequiredPowerSource &&);
    // XP2 declaration 0x28c1760
    GameCore::City::RequiredPowerSource & operator=(GameCore::City::RequiredPowerSource &&);
    // No separate body
    RequiredPowerSource(GameCore::FixedPoint, GameCore::BuildingTypes);
    // No separate body
    RequiredPowerSource(GameCore::FixedPoint, GameCore::ProjectTypes);
    // No separate body
    RequiredPowerSource(GameCore::FixedPoint);
    // XP2 declaration 0x28c15f0
    RequiredPowerSource();
    // XP2 declaration 0x28c0600
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct CityPower {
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

    const found_city::Record* parent = nullptr;

    void Initialize(const found_city::Record&);
    [[nodiscard]] const found_city::Record& GetCity() const;
    void InitializeLists();
    void ResetTemporaryPower();
    void ChangeFreePower(std::int32_t delta_q8, std::int32_t type, PlotCoord plot,
        const PowerContext& context);
    void ChangeGeneratedPower(std::int32_t delta_q8, std::int32_t resource, std::int32_t fuel_q8,
        WorkerCityID recipient, PlotCoord plot);
    void ChangeTemporaryPower(std::int32_t delta_q8, std::int32_t resource, std::int32_t fuel_q8,
        WorkerCityID generator, PlotCoord plot, const PowerCity& target, const PowerNetwork& network);
    void CheckNotifications(const PowerCity& target, const PowerNetwork& network);

    [[nodiscard]] std::int32_t GetModifiedFreePower() const noexcept;
    [[nodiscard]] std::int32_t GetFreePower() const noexcept;
    [[nodiscard]] std::int32_t GetTemporaryPower() const noexcept;
    [[nodiscard]] std::int32_t GetRequiredPower() const noexcept;
    [[nodiscard]] std::int32_t GetMissingPower() const noexcept;
    [[nodiscard]] bool IsFullyPoweredByActiveProject(const PowerContext& context) const;
    [[nodiscard]] bool IsFullyPowered(const PowerContext& context) const;
    void ResetRequiredPower() noexcept;
    void ChangeRequiredPower(std::int32_t delta_q8, std::int32_t building, std::int32_t project);
    void ChangeRequiredPowerFromModifiers(std::int32_t delta_q8, const PowerContext& context);
    void ChangeModifiedFreePower(std::int32_t delta, const PowerContext& context);
    void RecalculatePower(const PowerContext& context);
    void DoTurnActivate(const PowerContext& context);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Power
public:
    // XP2 declaration 0x28b68f0
    GameCore::City::Power & operator=(const GameCore::City::Power &);
    // XP2 declaration 0x28be590  stock constructor
    CityPower();
    // XP2 declaration 0x28be660
    ~CityPower();
    // No separate body
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28bed00
    GameCore::FixedPoint GetFreePowerAtPlot(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x271d3a0
    const GameCore::City::FreePowerSourceList & GetFreePowerSources() const;
    // XP2 declaration 0x271d440
    const GameCore::City::TemporaryPowerSourceList & GetTemporaryPowerSources() const;
    // XP2 declaration 0x271d4e0
    const GameCore::City::RequiredPowerSourceList & GetRequiredPowerSources() const;
    // XP2 declaration 0x271d570
    const GameCore::City::GeneratedPowerSourceList & GetGeneratedPowerSources() const;
    // XP2 declaration 0x28bf750
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct CityYields;
struct ActivationCity;
namespace identity { struct Context; struct CulturalIdentity; }

struct CityIdentity {
    identity::CulturalIdentity& local;
    const identity::Context& world;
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
    CityBuildQueue& queue;
    CityCitizens& citizens;
    CityCulture culture = CityCulture::Construct();
    CityCombat combat{};
    CityPower power{};
    bool project_production = false;

    [[nodiscard]] bool GetProjectProduction() const noexcept;
    void SetProjectProduction(bool value) noexcept;
    [[nodiscard]] GrowthInputs ResolveGrowth(const CityTurnInputs& inputs) const;
};

struct CityTurnManager {
    CityTurnState* state = nullptr;
    void Initialize(found_city::Record&);
    void DoFoundCity();
    void DoTurnActivate(const CityTurnInputs& inputs) const;

#if 0 // XP2 scaffold
// GameCore::City::TurnManager
public:
    // XP2 declaration 0x28c8f10
    CityTurnManager();
    // XP2 declaration 0x28c8f20
    ~CityTurnManager();
    // XP2 declaration 0x28c8fe0
    void DoTurn();
    // XP2 declaration 0x28c8ff0
    void DoTurnDeactivate();
#endif // XP2 scaffold
};

}  // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::City::Culture
namespace GameCore::City {
class Culture {
public:
    // No separate body
    void SetBorderExpansionModifier(int);
    // XP2 declaration 0x2882430
    AutoVariableString toString() const;
private:
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;  // offset 0x0
    GameCore::FixedPoint m_xCulture;  // offset 0x8
    int m_iPlotsAcquired;  // offset 0xc
    int m_iPlotsAcquiredFromCulture;  // offset 0x10
    int m_iBorderExpansionModifier;  // offset 0x14
    int m_iExpendedGreatPersonTiles;  // offset 0x18
    int m_iNextBuyablePlot;  // offset 0x1c
    int m_iTourismPerFeature;  // offset 0x20
    int m_iLoyaltyFromGreatWorksCitizenModifier;  // offset 0x24
    bool m_bNoCultureBorderExpansion;  // offset 0x28
    GameCore::City::TourismModifierList m_aTourismModifiers;  // offset 0x30
    GameCore::EraTypes m_eMinEraEnhancedTourism;  // offset 0x50
    int m_iEnhancedTourismModifier;  // offset 0x54
    int m_iImprovementTourismModifier;  // offset 0x58
    int m_iNationalParkTourismModifier;  // offset 0x5c
    int m_iTourismFromGreenEnergyModifier;  // offset 0x60
    GameCore::City::GreatWorkYieldModifierList m_aGreatWorkYieldModifiers;  // offset 0x68
};
}
#endif // XP2 scaffold
