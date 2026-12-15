#pragma once

#include "GameCore/Map/Improvement/Housing.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/City/WarWeariness.hpp"
#include "GameCore/Map/IInstance.hpp"

#include <array>
#include <cstdint>
#include <functional>
#include <span>

namespace GameCore::City { struct BuildQueue; struct Buildings; }
namespace GameCore::Configuration::Game { struct Instance; }
namespace GameCore::Definition { struct StartEra; }

namespace GameCore::Player { class Resources; class Treasury; }

namespace GameCore::Map::Plot { struct CityAttributes; }
namespace GameCore::City { struct Instance; }

namespace Simulation::PlotYield { struct CityState; struct Plot; }
namespace GameCore::Definition { struct Resource; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::City { struct Religion; }

namespace GameCore::Definition { struct Building_XP2; struct Project; }

namespace Simulation {

struct DistrictWork;
struct PopulationEffects;

struct GrowthRates {
    const GameCore::Configuration::Game::Instance& configuration;
    std::span<const std::int32_t> rates; // GrowthRate in StartEras collection order.

    [[nodiscard]] const std::int32_t* FindStartEra(std::uint32_t key) const;
    [[nodiscard]] std::int32_t GetGrowthRate() const;
    [[nodiscard]] const GameCore::Definition::StartEra* At(std::uint32_t index) const noexcept;
    [[nodiscard]] std::uint32_t size() const noexcept;
    [[nodiscard]] std::uint32_t GetCount() const noexcept;

};

// Plot ownership comes from the city manager. Resources, improvements, pillage,
// cities and player visibility use the same map and layers as plot yields.
struct GrowthPlots {
    const GameCore::City::Instance& city;
    const GameCore::Map::Improvement::Yields& rules;
    std::span<const GameCore::Map::Plot::CityAttributes> plots;
    std::span<const ImprovementHousingRule> improvements{}; // By improvement type.

    [[nodiscard]] const GameCore::City::Instance& GetCity() const noexcept;
    [[nodiscard]] static WorkerCityID GetWorkingCity(const GameCore::Map::Plot::CityAttributes& plot) noexcept;
    [[nodiscard]] const PlotYield::CityState* GetWorkingCity(PlotCoord location) const;
    [[nodiscard]] static std::int32_t GetResourceType(const PlotYield::Plot& plot) noexcept;
    [[nodiscard]] static std::uint32_t GetResourceClassTypeHash(const GameCore::Definition::Resource& row) noexcept;
    [[nodiscard]] const GameCore::Definition::Resource* FindResource(std::uint32_t key) const noexcept;
    [[nodiscard]] std::int32_t CountLocalResourceTypes(std::int32_t type, bool improved) const;
    [[nodiscard]] const GameCore::Definition::Resource* At(std::uint32_t index) const noexcept;
    [[nodiscard]] std::int32_t FindIndex(std::uint32_t key) const noexcept;
    [[nodiscard]] std::uint32_t size() const noexcept;
    [[nodiscard]] std::uint32_t GetCount() const noexcept;

};

struct AdjacentLuxuryVisitor {
    std::int32_t& count;
    const GrowthPlots& area;
    void operator()(const GameCore::Map::IInstance::Plot* plot) const;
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

struct HousingModifiers {
    std::int32_t water_adjustment = 0;
    std::int32_t building_adjustment = 0;
    std::int32_t improvement_adjustment = 0;
    std::int32_t district_adjustment = 0;
    std::int32_t civics = 0;
    std::int32_t great_people = 0;
    std::int32_t starting_era = 0;
    std::int32_t great_works = 0;
    std::int32_t no_fresh_water_housing = 0;
    bool operator==(const HousingModifiers&) const = default;
};

struct HousingSources : HousingModifiers {
    bool has_plot = true;
    bool fresh_water = false;
    bool coastal_land = false;
    bool owner_fresh_water_bonus = false;
    std::array<AdjacentDistrict, 6> adjacent{};
    std::span<const ImprovementHousing> improvements{};  // City plot order.
    std::span<const DistrictHousing> districts{};  // Per instance.
    std::int32_t housing_per_district = 0;
    std::int32_t district_count = 0;  // GetNumDistricts(true, true, false, true, true)
    const GrowthPlots* area = nullptr; // Overrides resolved improvement rows.

    [[nodiscard]] std::int32_t GetHousingFromCivics() const noexcept;
    [[nodiscard]] std::int32_t GetHousingFromGreatPeople() const noexcept;
    [[nodiscard]] std::int32_t GetHousingFromStartingEra() const noexcept;
    [[nodiscard]] std::int32_t GetHousingFromGreatWorks() const noexcept;
    [[nodiscard]] bool GetNoFreshWaterHousing() const noexcept;
    void ChangeHousingFromWaterModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromBuildingsModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromImprovementsModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromCivicsModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromGreatPeopleModifier(std::int32_t delta) noexcept;
    void ChangeHousingFromGreatWorksModifier(std::int32_t delta) noexcept;
    void ChangeNoFreshWaterHousing(std::int32_t delta) noexcept;
};

struct DistrictEntertainment {
    std::int32_t entertainment;
    std::int32_t extra;
    bool present;  // HasDistrict(type, true, false)
    bool all_pillaged;
    const DistrictWork* instance = nullptr;
    [[nodiscard]] std::int32_t GetExtraEntertainment() const noexcept;
};

struct AmenityModifiers {
    std::int32_t entertainment_adjustment = 0;
    std::int32_t civics = 0;
    std::int32_t great_people = 0;
    std::int32_t city_states = 0;
    std::int32_t religion = 0;
    std::int32_t national_parks = 0;
    std::int32_t starting_era = 0;
    std::int32_t improvements = 0;
    std::int32_t governors = 0;
    std::int32_t districts = 0;
    std::int32_t natural_wonders = 0;
    std::int32_t traits = 0;
    std::int32_t add_per_adjacent_luxury = 0;
    std::int32_t per_qualifying_religion = 0;
    std::int32_t minimum_followers = 0;
    bool operator==(const AmenityModifiers&) const = default;
};

struct AmenitySources : AmenityModifiers {
    std::int32_t assigned_luxuries = 0;
    std::int32_t adjacent_luxury_plots = 0;
    std::int32_t extra_per_local_luxury = 0;
    std::span<const std::int32_t> local_luxury_counts{};  // Per luxury type.
    bool fully_powered = false;
    std::span<const DistrictEntertainment> district_entertainment{};  // Per type.
    const GameCore::City::BuildQueue* queue = nullptr;
    std::span<const GameCore::Definition::Project> projects{}; // By project index.
    std::span<const std::int32_t> followers{};  // Per religion.
    std::int32_t war_weariness = 0;
    std::int32_t bankruptcy = 0;

    // Optional live bindings replace the corresponding resolved numbers.
    const GameCore::City::Buildings* buildings = nullptr;
    const GrowthPlots* area = nullptr;
    std::uint32_t city_id = UINT32_MAX; // Owner's resources and diplomacy use the full ID.
    const GameCore::Player::Resources* resources = nullptr;
    const CityWarWeariness* diplomacy = nullptr;
    const GameCore::Player::Treasury* treasury = nullptr;
    const GameCore::City::Religion* faith = nullptr;
    std::span<const std::int32_t> religion_types{}; // Definition order for faith.

    [[nodiscard]] std::int32_t GetAmenitiesFromEntertainmentModified() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromCivics() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromGreatPeople() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromCityStates() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromStartingEra() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromImprovements() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromNationalParks() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromGovernors() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromDistricts() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromNaturalWonders() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromTraits() const noexcept;
    [[nodiscard]] bool GetAddAmenityPerAdjacentLuxury() const noexcept;
    [[nodiscard]] std::int32_t GetExtraAmenityModifier() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromReligionAmenitiesFollowers() const noexcept;
    [[nodiscard]] std::int32_t GetAmenitiesFromReligionMinimumFollowers() const noexcept;
    void ChangeAmenitiesFromEntertainmentModified(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromCivics(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromGreatPeople(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromCityStates(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromReligion(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromNationalParks(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromImprovements(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromGovernors(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromNaturalWonders(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromTraits(std::int32_t delta) noexcept;
    void ChangeAddAmenityPerAdjacentLuxury(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromReligionAmenitiesFollowers(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromReligionMinimumFollowers(std::int32_t delta) noexcept;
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
    std::span<const GameCore::Definition::Building_XP2> buildings{};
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
    const GrowthRates* start_era_rates = nullptr; // Overrides the resolved rate.
};

enum class GrowthNotification : std::uint32_t {
    starving = 0xba4af0fb, food_focus = 0x9b27fd19,
    housing = 0x9efbc217, low_amenities = 0xffad0d16
};

// Post-population queries can observe effects of earlier notifications.
struct GrowthTurn {
    std::int32_t turn = 0;
    WorkerCityID city{};
    bool food_favored = false; // Fallback when the worker binding lacks a food row.
    std::function<void(WorkerCityID, GrowthNotification)> notify{};
    std::function<std::int32_t()> housing{}, amenities{};
};

}
