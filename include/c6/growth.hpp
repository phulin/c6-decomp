#pragma once

#include <array>
#include <cstdint>
#include <iosfwd>
#include <span>
#include <vector>

namespace c6 {

enum class Happiness : std::int32_t {
    None = -1, Revolt, Unrest, Unhappy, Displeased, Content, Happy, Ecstatic
};

class Economic {
public:
    explicit constexpr Economic(std::int32_t speed_percent, bool amenities_enabled = true) noexcept
        : speed_percent_(speed_percent), amenities_enabled_(amenities_enabled) {}

    [[nodiscard]] constexpr bool AmenitiesEnabled() const noexcept { return amenities_enabled_; }

    // Threshold and consumption count whole food.
    [[nodiscard]] std::int32_t GetGrowthThreshold(std::int32_t population) const;
    [[nodiscard]] std::int32_t AdjustForGameSpeed(std::int32_t value_q8) const;
    [[nodiscard]] std::int32_t GetFoodConsumption(std::int32_t population) const;
    [[nodiscard]] std::int32_t GetHousingSurplusReduction(std::int64_t housing_surplus) const;
    [[nodiscard]] std::int32_t GetAmenitiesNeeded(std::int32_t population) const;
    [[nodiscard]] Happiness GetHappinessFromSurplusAmenities(std::int32_t surplus) const noexcept;
    // This result is a signed percentage in Q8. +10% is 2560.
    [[nodiscard]] std::int32_t GetHappinessGrowthModifier(Happiness happiness) const noexcept;

private:
    std::int32_t speed_percent_;
    bool amenities_enabled_;
};

struct City;

// Borrowed query data. One row per building definition with local ownership
// and, for regional entertainment, all copies in the owner's cities.
struct RegionalBuilding {
    std::int32_t distance;
    std::int32_t extra_range = 0;
    std::int32_t extra_entertainment = 0;
    bool fully_powered = false;
    bool pillaged = false;
};

// Whole-food rows and effects for a single local building type.
struct BuildingFood {
    std::int32_t base = 0;
    std::span<const std::int32_t> powered_changes{};
    std::int32_t per_era = 0;
    std::int32_t era_created = 0;
    std::int32_t adjustment = 0;
    std::int32_t feature = 0;  // Zero for a missing plot or feature.
    std::int32_t modifier_percent = 0;
    std::int32_t city_states = 0;
};

struct GrowthBuilding {
    std::int32_t housing = 0;
    std::int32_t entertainment = 0;
    bool present = false;
    bool pillaged = false;
    std::int32_t power_bonus = 0;
    std::int32_t regional_range = 0;
    std::span<const RegionalBuilding> regional_copies{};
    BuildingFood food{};
};

struct ImprovementHousing {
    std::int32_t housing;
    std::int32_t tiles_required;
    bool working_city_matches;  // Both city ID and owner.
    bool pillaged = false;
};

struct AppealHousingChange {
    std::int32_t minimum;
    std::int32_t change;
};

struct DistrictHousing {
    std::int32_t housing;
    bool complete;
    bool pillaged;
    std::int32_t appeal = 0;
    std::span<const AppealHousingChange> changes{};
};

struct AdjacentDistrict {
    bool aqueduct = false;
    bool complete = false;
    bool pillaged = false;
};

struct HousingSources {
    bool has_plot = true;
    bool fresh_water = false;
    bool coastal_land = false;
    bool owner_fresh_water_bonus = false;
    bool no_fresh_water_housing = false;
    std::array<AdjacentDistrict, 6> adjacent{};
    std::span<const ImprovementHousing> improvements{};  // City plot order.
    std::span<const DistrictHousing> districts{};  // Per instance.
    std::int32_t housing_per_district = 0;
    std::int32_t district_count = 0;  // GetNumDistricts(true, true, false, true, true)
    std::int32_t water_adjustment = 0;
    std::int32_t building_adjustment = 0;
    std::int32_t improvement_adjustment = 0;
    std::int32_t district_adjustment = 0;
    std::int32_t civics = 0;
    std::int32_t great_people = 0;
    std::int32_t starting_era = 0;
    std::int32_t great_works = 0;
};

struct DistrictEntertainment {
    std::int32_t entertainment;
    std::int32_t extra;
    bool present;  // HasDistrict(type, true, false)
    bool all_pillaged;
};

struct AmenitySources {
    std::int32_t assigned_luxuries = 0;
    bool add_per_adjacent_luxury = false;
    std::int32_t adjacent_luxury_plots = 0;
    std::int32_t extra_per_local_luxury = 0;
    std::span<const std::int32_t> local_luxury_counts{};  // Per luxury type.
    bool fully_powered = false;
    std::span<const DistrictEntertainment> district_entertainment{};  // Per type.
    std::int32_t active_project = 0;
    std::int32_t entertainment_adjustment = 0;
    std::int32_t civics = 0;
    std::int32_t great_people = 0;
    std::int32_t city_states = 0;
    std::int32_t religion = 0;
    std::int32_t per_qualifying_religion = 0;
    std::int32_t minimum_followers = 0;
    std::span<const std::int32_t> followers{};  // Per religion.
    std::int32_t national_parks = 0;
    std::int32_t starting_era = 0;
    std::int32_t improvements = 0;
    std::int32_t governors = 0;
    std::int32_t districts = 0;
    std::int32_t natural_wonders = 0;
    std::int32_t traits = 0;
    std::int32_t war_weariness = 0;
    std::int32_t bankruptcy = 0;
};

struct PlotWorkers {
    std::int32_t ordinary = 0;
    std::int32_t forced = 0;
};

struct CityCitizens {
    std::vector<PlotWorkers> plots{};  // City index order, center first.
    std::int32_t unassigned = 0;
    std::int32_t assigned = 0;

    [[nodiscard]] std::int32_t GetPlotIndexWorkers(std::int32_t index) const noexcept;
    // Supply an already selected plot and its current worker capacity.
    void AssignCitizenToWorkPlot(std::int32_t index, std::int32_t capacity,
        bool use_unassigned = true) noexcept;
};

struct FoodSources {
    std::span<const std::int32_t> plot_food{};  // Whole food by city index, missing plots zero.
    std::int32_t current_era = 0;
    std::int32_t powered_row_bonus = 0;
    std::int32_t extra_per_population_q8 = 0;
    std::int32_t other_base_q8 = 0;  // Districts, trade and remaining base steps.
    std::int32_t modifier_percent_q8 = 0;  // +10% is 2560.
};

struct GrowthSources {
    std::span<const GrowthBuilding> buildings{};
    HousingSources housing{};
    AmenitySources amenities{};
    FoodSources food{};
};

// Resolved for this growth step, after production and before population changes.
struct GrowthInputs {
    std::int32_t food_yield_q8;
    std::int32_t housing;
    std::int32_t amenities;
    std::int32_t loyalty_q8 = 100 * 256;
    std::int32_t city_modifier_q8 = 0;  // Additive fraction from active effects.
    std::int32_t start_era_growth_percent = 0;
};

struct CityGrowth {
    std::int32_t food_q8 = 0;

    [[nodiscard]] std::int32_t GetFood() const noexcept;
    [[nodiscard]] static GrowthInputs ResolveInputs(
        const City& city, const GrowthSources& sources, const CityCitizens& citizens,
        const Economic& economic);
    [[nodiscard]] static std::int32_t GetFoodSurplus(
        const City& city, std::int32_t yield_q8, const Economic& economic);
    [[nodiscard]] static bool HasAqueduct(const HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromWater(const HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromBuildings(const GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromImprovements(const HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t AdjustHousingForAppeal(const DistrictHousing& district) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromDistricts(const HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousing(const GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesFromLuxuries(const AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesFromEntertainment(const GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesFromReligion(const AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenities(
        const GrowthSources& sources, const Economic& economic) noexcept;
    [[nodiscard]] static Happiness GetHappiness(
        const City& city, std::int32_t amenities, const Economic& economic);
    [[nodiscard]] static std::int32_t GetHappinessGrowthModifier(
        const City& city, std::int32_t amenities, const Economic& economic);
    // These modifiers are Q8 fractions. An overall multiplier of 256 means full growth.
    [[nodiscard]] static std::int32_t GetHousingGrowthModifier(
        const City& city, std::int32_t housing, const Economic& economic);
    [[nodiscard]] static std::int32_t GetLoyaltyGrowthModifier(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetOtherGrowthModifier(const GrowthInputs& inputs);
    [[nodiscard]] static std::int32_t GetOverallGrowthModifier(
        const City& city, const GrowthInputs& inputs, const Economic& economic);
    // Forecasts return -1 if the current food change cannot cause the event.
    [[nodiscard]] static std::int32_t GetTurnsUntilGrowth(
        const City& city, const GrowthInputs& inputs, const Economic& economic);
    [[nodiscard]] static std::int32_t GetTurnsUntilStarvation(
        const City& city, std::int32_t yield_q8, const Economic& economic);
    // Updates stored food and population. Citizen and religion callbacks are outside this step.
    static void DoCityGrowth(City& city, const GrowthInputs& inputs, const Economic& economic);
    static void AddGrowth(City& city, std::int32_t delta_q8, const Economic& economic);
};

struct City {
    constexpr City(std::int32_t population, std::int32_t food_q8) noexcept
        : population(population), growth{food_q8} {}

    std::int32_t population;
    CityGrowth growth;

    // Food-specific paths of the city yield queries. Results are signed Q8.
    [[nodiscard]] static std::int32_t GetFoodFromTiles(
        const FoodSources& food, const CityCitizens& citizens) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildingType(
        const BuildingFood& food, bool fully_powered, std::int32_t powered_row_bonus) noexcept;
    [[nodiscard]] static std::int32_t ApplyBuildingFoodModifiers(
        std::int32_t base_q8, const BuildingFood& food) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromOwnedBuilding(
        const GrowthBuilding& building, const GrowthSources& sources);
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildings(const GrowthSources& sources);
    [[nodiscard]] std::int32_t GetFoodFromPopulation(const FoodSources& food) const noexcept;
    [[nodiscard]] std::int32_t GetFoodYield(
        const GrowthSources& sources, const CityCitizens& citizens) const;
};

void growth_command(std::istream& input, std::ostream& output);

}  // namespace c6
