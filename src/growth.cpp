#include "c6/growth.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <istream>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

namespace c6 {
namespace {

constexpr std::int32_t q8_scale = 256;
constexpr std::int32_t maximum_population = 1000;
constexpr auto minimum_int = std::numeric_limits<std::int32_t>::min();
constexpr auto maximum_int = std::numeric_limits<std::int32_t>::max();

struct HappinessBand {
    Happiness level;
    std::int32_t maximum_surplus;
    std::int32_t growth_percent;
};

constexpr HappinessBand happiness_bands[] = {
    {Happiness::Revolt, -7, -100},
    {Happiness::Unrest, -5, -100},
    {Happiness::Unhappy, -3, -30},
    {Happiness::Displeased, -1, -15},
    {Happiness::Content, 2, 0},
    {Happiness::Happy, 4, 10},
    {Happiness::Ecstatic, maximum_int, 20},
};

void ValidatePopulation(std::int32_t population) {
    if (population < 1 || population > maximum_population) {
        throw std::invalid_argument("population must be between 1 and 1000");
    }
}

std::int32_t CheckedQ8(std::int64_t value_q8, const char* quantity = "food") {
    if (value_q8 < minimum_int || value_q8 > maximum_int) {
        throw std::overflow_error(std::string(quantity) + " exceeds the signed 32-bit Q8 range");
    }
    return static_cast<std::int32_t>(value_q8);
}

// Yield arithmetic stores the low 32 bits after each fixed-point operation.
std::int32_t WholeToQ8(std::int32_t value) noexcept {
    return static_cast<std::int32_t>(std::int64_t{value} * q8_scale);
}

std::int32_t MultiplyQ8(std::int32_t left, std::int32_t right) {
    return CheckedQ8((static_cast<std::int64_t>(left) * right) >> 8);
}

std::int32_t FoodChange(const City& city, const GrowthInputs& inputs, const Economic& economic) {
    const auto surplus = CityGrowth::GetFoodSurplus(city, inputs.food_yield_q8, economic);
    if (surplus <= 0) {
        return surplus;
    }
    return MultiplyQ8(surplus, CityGrowth::GetOverallGrowthModifier(city, inputs, economic));
}

// The forecast takes the ceiling after division has discarded sub-Q8 fractions.
std::int32_t Turns(std::int32_t food_q8, std::int32_t rate_q8) {
    const auto ratio_q8 = static_cast<std::int32_t>(
        static_cast<std::int64_t>(food_q8) * q8_scale / rate_q8);
    return (ratio_q8 >> 8) + ((ratio_q8 & 255) != 0);
}

std::int32_t ReadInteger(std::istream& input) {
    std::string token;
    if (!(input >> token)) {
        throw std::invalid_argument("growth requires population food_q8 speed_percent delta_q8");
    }

    std::string_view digits = token;
    if (digits.front() == '+') {
        digits.remove_prefix(1);
        if (digits.empty() || digits.front() < '0' || digits.front() > '9') {
            throw std::invalid_argument("growth arguments must be signed 32-bit integers");
        }
    }

    std::int32_t value = 0;
    const auto end = digits.data() + digits.size();
    const auto result = std::from_chars(digits.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("growth arguments must be signed 32-bit integers");
    }
    return value;
}

}  // namespace

std::int32_t Economic::GetGrowthThreshold(std::int32_t population) const {
    ValidatePopulation(population);
    const auto previous_population = population - 1;
    const float nonlinear = std::pow(static_cast<float>(previous_population), 1.5f);
    const float whole = std::floor(nonlinear);
    const auto nonlinear_q8 = static_cast<std::int32_t>(whole) * q8_scale
        + static_cast<std::int32_t>((nonlinear - whole) * q8_scale);
    const auto threshold_q8 = (15 + 8 * previous_population) * q8_scale + nonlinear_q8;
    return AdjustForGameSpeed(threshold_q8) >> 8;
}

std::int32_t Economic::AdjustForGameSpeed(std::int32_t value_q8) const {
    switch (speed_percent_) {
    case 50:
    case 67:
    case 100:
    case 150:
    case 300:
        break;
    default:
        throw std::invalid_argument("unsupported game speed percentage");
    }

    const auto scaled_q8 = static_cast<std::int64_t>(value_q8) * speed_percent_ / 100;
    return static_cast<std::int32_t>(
        std::clamp<std::int64_t>(scaled_q8, minimum_int, maximum_int));
}

std::int32_t Economic::GetFoodConsumption(std::int32_t population) const {
    ValidatePopulation(population);
    return 2 * population;
}

std::int32_t Economic::GetHousingSurplusReduction(std::int64_t housing_surplus) const {
    if (housing_surplus < -4) {
        return 0;
    }
    if (housing_surplus <= 0) {
        return q8_scale / 4;
    }
    if (housing_surplus == 1) {
        return q8_scale / 2;
    }
    return q8_scale;
}

std::int32_t Economic::GetAmenitiesNeeded(std::int32_t population) const {
    ValidatePopulation(population);
    return AmenitiesEnabled() ? (population + 1) / 2 : 0;
}

Happiness Economic::GetHappinessFromSurplusAmenities(std::int32_t surplus) const noexcept {
    for (const auto& band : happiness_bands) {
        if (surplus <= band.maximum_surplus) {
            return band.level;
        }
    }
    return Happiness::None;
}

std::int32_t Economic::GetHappinessGrowthModifier(Happiness happiness) const noexcept {
    for (const auto& band : happiness_bands) {
        if (happiness == band.level) {
            return band.growth_percent * q8_scale;
        }
    }
    return 0;
}

std::int32_t CityGrowth::GetFood() const noexcept {
    return food_q8;
}

// Linux XP2 RVA 0x286f480
std::int32_t CityCitizens::GetPlotIndexWorkers(std::int32_t index) const noexcept {
    if (index < 0 || static_cast<std::size_t>(index) >= plots.size()) {
        return 0;
    }
    const auto& plot = plots[index];
    return static_cast<std::int32_t>(std::int64_t{plot.ordinary} + plot.forced);
}

// Partial. Plot selection and capacity are inputs. Omits the worker-change signal.
// Linux XP2 RVA 0x286ec00
void CityCitizens::AssignCitizenToWorkPlot(
    std::int32_t index, std::int32_t capacity, bool use_unassigned) noexcept {
    if (index < 0 || static_cast<std::size_t>(index) >= plots.size()) {
        return;
    }
    auto& plot = plots[index];
    if (use_unassigned && plot.ordinary >= capacity) {
        return;
    }
    plot.ordinary = static_cast<std::int32_t>(std::int64_t{plot.ordinary} + 1);
    if (index != 0) {
        assigned = static_cast<std::int32_t>(std::int64_t{assigned} + 1);
        if (use_unassigned) {
            unassigned = static_cast<std::int32_t>(std::int64_t{unassigned} - 1);
        }
    }
}

// Partial. Supplied plot food only. Omits outside-territory improvements.
// Linux XP2 RVA 0x2895950
std::int32_t City::GetFoodFromTiles(
    const FoodSources& food, const CityCitizens& citizens) noexcept {
    std::int64_t total = 0;
    for (std::size_t index = 0; index < food.plot_food.size(); ++index) {
        const auto workers = citizens.GetPlotIndexWorkers(static_cast<std::int32_t>(index));
        if (workers > 0) {
            const auto amount = std::int64_t{workers} * food.plot_food[index];
            total += WholeToQ8(static_cast<std::int32_t>(amount));
        }
    }
    return static_cast<std::int32_t>(total);
}

// Partial. Assumes a valid definition and rows selected for food.
// Linux XP2 RVA 0x28969f0
std::int32_t City::CalculateFoodFromBuildingType(
    const BuildingFood& food, bool fully_powered, std::int32_t powered_row_bonus) noexcept {
    std::int64_t total = food.base;
    if (fully_powered) {
        for (const auto change : food.powered_changes) {
            total += std::int64_t{change} + powered_row_bonus;
        }
    }
    return WholeToQ8(static_cast<std::int32_t>(total));
}

// Partial. Food only. Feature and building effects are inputs.
// Linux XP2 RVA 0x2896bb0
std::int32_t City::ApplyBuildingFoodModifiers(
    std::int32_t base_q8, const BuildingFood& food) noexcept {
    auto value = static_cast<std::int32_t>(std::int64_t{base_q8} +
        WholeToQ8(food.adjustment) + WholeToQ8(food.feature));
    if (food.modifier_percent != 0) {
        const auto factor = static_cast<std::int32_t>(std::int64_t{100} + food.modifier_percent);
        const auto product = std::int64_t{value} * WholeToQ8(factor);
        value = static_cast<std::int32_t>(product >> 8) / 100;
    }
    return static_cast<std::int32_t>(std::int64_t{value} + WholeToQ8(food.city_states));
}

// Partial. Valid local buildings only. Omits regional district bonuses.
// Linux XP2 RVA 0x2897020
std::int32_t City::CalculateFoodFromOwnedBuilding(
    const GrowthBuilding& building, const GrowthSources& sources) {
    if (!building.present || building.pillaged) {
        return 0;
    }
    if (building.regional_range > 0) {
        throw std::invalid_argument("regional building food is unsupported");
    }
    const auto& food = building.food;
    const auto base = CalculateFoodFromBuildingType(
        food, sources.amenities.fully_powered, sources.food.powered_row_bonus);
    const auto age = static_cast<std::int32_t>(
        std::int64_t{sources.food.current_era} - food.era_created);
    const auto era_food = std::int64_t{std::max(0, age)} * food.per_era;
    const auto subtotal = std::int64_t{base} + WholeToQ8(static_cast<std::int32_t>(era_food));
    return ApplyBuildingFoodModifiers(static_cast<std::int32_t>(subtotal), food);
}

// Partial. Local food only. Omits regional selection and yield tracking.
// Linux XP2 RVA 0x2895b60
std::int32_t City::CalculateFoodFromBuildings(const GrowthSources& sources) {
    std::int64_t total = 0;
    for (const auto& building : sources.buildings) {
        if (building.regional_range > 0) {
            throw std::invalid_argument("regional building food is unsupported");
        }
        total += CalculateFoodFromOwnedBuilding(building, sources);
    }
    return static_cast<std::int32_t>(total);
}

// Partial. Food only. The extra yield per citizen is an input.
// Linux XP2 RVA 0x2895f50
std::int32_t City::GetFoodFromPopulation(const FoodSources& food) const noexcept {
    return static_cast<std::int32_t>(std::int64_t{food.extra_per_population_q8} * population);
}

// Partial. Uncached food only. Other base and modifier steps are aggregated inputs.
// Linux XP2 RVA 0x2894ee0
std::int32_t City::GetFoodYield(
    const GrowthSources& sources, const CityCitizens& citizens) const {
    const auto& food = sources.food;
    std::int64_t total = GetFoodFromTiles(food, citizens);
    total += CalculateFoodFromBuildings(sources);
    total += GetFoodFromPopulation(food);
    total += food.other_base_q8;
    const auto base = static_cast<std::int32_t>(total);
    const auto modifier = std::max(-100 * q8_scale, food.modifier_percent_q8);
    const auto change = std::int64_t{base} * modifier / (100 * q8_scale);
    return static_cast<std::int32_t>(base + change);
}

GrowthInputs CityGrowth::ResolveInputs(
    const City& city, const GrowthSources& sources, const CityCitizens& citizens,
    const Economic& economic) {
    return {city.GetFoodYield(sources, citizens), GetHousing(sources), GetAmenities(sources, economic)};
}

std::int32_t CityGrowth::GetFoodSurplus(
    const City& city, std::int32_t yield_q8, const Economic& economic) {
    const auto consumption_q8 = economic.GetFoodConsumption(city.population) * q8_scale;
    return CheckedQ8(static_cast<std::int64_t>(yield_q8) - consumption_q8);
}

bool CityGrowth::HasAqueduct(const HousingSources& sources) noexcept {
    return std::any_of(sources.adjacent.begin(), sources.adjacent.end(), [](const auto& district) {
        return district.complete && !district.pillaged && district.aqueduct;
    });
}

std::int32_t CityGrowth::GetHousingFromWater(const HousingSources& sources) noexcept {
    if (!sources.has_plot) {
        return 0;
    }

    std::int32_t housing = 2;
    if (!sources.no_fresh_water_housing) {
        if (sources.owner_fresh_water_bonus || sources.fresh_water) {
            housing = 5;
        } else if (sources.coastal_land) {
            housing = 3;
        }
    }
    if (HasAqueduct(sources)) {
        housing = std::max(6, housing + 2);
    }
    return static_cast<std::int32_t>(std::int64_t{housing} + sources.water_adjustment);
}

std::int32_t CityGrowth::GetHousingFromBuildings(const GrowthSources& sources) noexcept {
    std::int64_t total = 0;
    for (const auto& building : sources.buildings) {
        if (building.present && !building.pillaged) {
            total += std::max(0, building.housing);
        }
    }
    return static_cast<std::int32_t>(total + sources.housing.building_adjustment);
}

std::int32_t CityGrowth::GetHousingFromImprovements(const HousingSources& sources) noexcept {
    std::int64_t total = 0;
    std::int32_t divisor = 1;
    for (const auto& plot : sources.improvements) {
        if (plot.working_city_matches && !plot.pillaged && plot.housing > 0) {
            total += plot.housing;
            // The last qualifying plot supplies the divisor for the entire sum.
            divisor = std::max(1, plot.tiles_required);
        }
    }
    const auto housing = static_cast<std::int32_t>(total) / divisor;
    return static_cast<std::int32_t>(std::int64_t{housing} + sources.improvement_adjustment);
}

std::int32_t CityGrowth::AdjustHousingForAppeal(const DistrictHousing& district) noexcept {
    for (const auto& band : district.changes) {
        if (district.appeal >= band.minimum) {
            return static_cast<std::int32_t>(std::int64_t{district.housing} + band.change);
        }
    }
    return district.housing;
}

std::int32_t CityGrowth::GetHousingFromDistricts(const HousingSources& sources) noexcept {
    auto total = std::int64_t{sources.housing_per_district} * sources.district_count;
    for (const auto& district : sources.districts) {
        if (district.complete && !district.pillaged && district.housing != 0) {
            total += AdjustHousingForAppeal(district);
        }
    }
    return static_cast<std::int32_t>(total + sources.district_adjustment);
}

std::int32_t CityGrowth::GetHousing(const GrowthSources& sources) noexcept {
    const auto& housing = sources.housing;
    std::int64_t total = GetHousingFromWater(housing);
    total += GetHousingFromBuildings(sources);
    total += GetHousingFromImprovements(housing);
    total += GetHousingFromDistricts(housing);
    total += housing.civics;
    total += housing.great_people;
    total += housing.starting_era;
    total += housing.great_works;
    return std::max(0, static_cast<std::int32_t>(total));
}

std::int32_t CityGrowth::GetAmenitiesFromLuxuries(const AmenitySources& sources) noexcept {
    std::int64_t total = sources.assigned_luxuries;
    if (sources.add_per_adjacent_luxury) {
        total += sources.adjacent_luxury_plots;
    }
    if (sources.extra_per_local_luxury > 0) {
        for (const auto count : sources.local_luxury_counts) {
            if (count > 0) {
                total += sources.extra_per_local_luxury;
            }
        }
    }
    return static_cast<std::int32_t>(total);
}

std::int32_t CityGrowth::GetAmenitiesFromEntertainment(const GrowthSources& sources) noexcept {
    const auto& amenities = sources.amenities;
    std::int64_t total = 0;
    for (const auto& building : sources.buildings) {
        if (building.entertainment <= 0 && building.power_bonus <= 0) {
            continue;
        }
        if (building.regional_range <= 0) {
            if (building.present && !building.pillaged) {
                total += building.entertainment;
                if (amenities.fully_powered) {
                    total += building.power_bonus;
                }
            }
            continue;
        }

        std::int32_t best = 0;
        for (const auto& copy : building.regional_copies) {
            const auto range = std::int64_t{building.regional_range} + copy.extra_range;
            if (copy.pillaged || copy.distance > static_cast<std::int32_t>(range)) {
                continue;
            }
            auto value = std::int64_t{building.entertainment} + copy.extra_entertainment;
            if (copy.fully_powered) {
                value += building.power_bonus;
            }
            best = std::max(best, static_cast<std::int32_t>(value));
        }
        total += best;
    }
    for (const auto& district : amenities.district_entertainment) {
        if (district.present && !district.all_pillaged) {
            total += district.extra;
            total += std::max(0, district.entertainment);
        }
    }
    return static_cast<std::int32_t>(total + amenities.active_project);
}

std::int32_t CityGrowth::GetAmenitiesFromReligion(const AmenitySources& sources) noexcept {
    std::int64_t total = sources.religion;
    if (sources.per_qualifying_religion > 0 && sources.minimum_followers > 0) {
        for (const auto count : sources.followers) {
            if (count >= sources.minimum_followers) {
                total += sources.per_qualifying_religion;
            }
        }
    }
    return static_cast<std::int32_t>(total);
}

std::int32_t CityGrowth::GetAmenities(
    const GrowthSources& sources, const Economic& economic) noexcept {
    if (!economic.AmenitiesEnabled()) {
        return 0;
    }
    const auto& amenities = sources.amenities;
    std::int64_t total = GetAmenitiesFromLuxuries(amenities);
    total += GetAmenitiesFromEntertainment(sources);
    total += amenities.entertainment_adjustment;
    total += amenities.civics;
    total += amenities.great_people;
    total += amenities.city_states;
    total += GetAmenitiesFromReligion(amenities);
    total += amenities.national_parks;
    total += amenities.starting_era;
    total += amenities.improvements;
    total += amenities.governors;
    total += amenities.districts;
    total += amenities.natural_wonders;
    total += amenities.traits;
    total -= amenities.war_weariness;
    total -= amenities.bankruptcy;
    return static_cast<std::int32_t>(total);
}

Happiness CityGrowth::GetHappiness(
    const City& city, std::int32_t amenities, const Economic& economic) {
    const auto needed = economic.GetAmenitiesNeeded(city.population);
    const auto available = economic.AmenitiesEnabled() ? amenities : 0;
    const auto surplus = static_cast<std::int64_t>(available) - needed;
    return economic.GetHappinessFromSurplusAmenities(static_cast<std::int32_t>(surplus));
}

std::int32_t CityGrowth::GetHappinessGrowthModifier(
    const City& city, std::int32_t amenities, const Economic& economic) {
    return economic.GetHappinessGrowthModifier(GetHappiness(city, amenities, economic));
}

std::int32_t CityGrowth::GetHousingGrowthModifier(
    const City& city, std::int32_t housing, const Economic& economic) {
    ValidatePopulation(city.population);
    return economic.GetHousingSurplusReduction(std::max(housing, 0) - city.population);
}

std::int32_t CityGrowth::GetLoyaltyGrowthModifier(std::int32_t loyalty_q8) noexcept {
    const auto loyalty = loyalty_q8 >> 8;
    if (loyalty < 0 || loyalty > 75) {
        return q8_scale;  // Fully loyal or no matching level.
    }
    if (loyalty <= 25) {
        return 0;
    }
    return loyalty <= 50 ? q8_scale / 4 : 3 * q8_scale / 4;
}

std::int32_t CityGrowth::GetOtherGrowthModifier(const GrowthInputs& inputs) {
    const auto era_rate = static_cast<float>(inputs.start_era_growth_percent) * 0.01f;
    const auto era_q8 = CheckedQ8(
        static_cast<std::int64_t>(std::floor(era_rate * q8_scale)), "starting era growth");
    return CheckedQ8(static_cast<std::int64_t>(inputs.city_modifier_q8) + era_q8, "other growth");
}

std::int32_t CityGrowth::GetOverallGrowthModifier(
    const City& city, const GrowthInputs& inputs, const Economic& economic) {
    const auto happiness_percent_q8 = GetHappinessGrowthModifier(city, inputs.amenities, economic);
    const auto base = q8_scale + happiness_percent_q8 / 100;
    const auto additive = CheckedQ8(
        static_cast<std::int64_t>(base) + GetOtherGrowthModifier(inputs), "growth modifier");
    if (additive < 0) {
        return 0;
    }
    const auto housed = MultiplyQ8(additive, GetHousingGrowthModifier(city, inputs.housing, economic));
    return MultiplyQ8(housed, GetLoyaltyGrowthModifier(inputs.loyalty_q8));
}

std::int32_t CityGrowth::GetTurnsUntilGrowth(
    const City& city, const GrowthInputs& inputs, const Economic& economic) {
    const auto change = FoodChange(city, inputs, economic);
    if (change <= 0) {
        return -1;
    }
    const auto threshold_q8 = economic.GetGrowthThreshold(city.population) * q8_scale;
    const auto remaining = CheckedQ8(static_cast<std::int64_t>(threshold_q8) - city.growth.GetFood());
    return Turns(remaining, change);
}

std::int32_t CityGrowth::GetTurnsUntilStarvation(
    const City& city, std::int32_t yield_q8, const Economic& economic) {
    const auto surplus = GetFoodSurplus(city, yield_q8, economic);
    if (surplus >= 0 || city.population < 2) {
        return -1;
    }
    const auto food_q8 = city.growth.GetFood();
    const auto deficit = static_cast<std::int32_t>(-static_cast<std::int64_t>(surplus));
    return food_q8 == 0 ? 1 : Turns(food_q8, deficit);
}

void CityGrowth::DoCityGrowth(City& city, const GrowthInputs& inputs, const Economic& economic) {
    AddGrowth(city, FoodChange(city, inputs, economic), economic);
}

void CityGrowth::AddGrowth(City& city, std::int32_t delta_q8, const Economic& economic) {
    const auto old_threshold_q8 = economic.GetGrowthThreshold(city.population) * q8_scale;
    const auto food_q8 = city.growth.GetFood();
    if (food_q8 < 0) {
        throw std::invalid_argument("stored food must be nonnegative");
    }

    auto next_population = city.population;
    auto next_food_q8 = CheckedQ8(static_cast<std::int64_t>(food_q8) + delta_q8);
    if (next_food_q8 >= old_threshold_q8) {
        next_food_q8 -= old_threshold_q8;
        ++next_population;
        const auto new_threshold_q8 = economic.GetGrowthThreshold(next_population) * q8_scale;
        if (next_food_q8 > new_threshold_q8) {
            next_food_q8 = new_threshold_q8 - q8_scale;
        }
    } else if (next_food_q8 < 0) {
        next_food_q8 = 0;
        if (next_population > 1) {
            --next_population;
            const auto new_threshold_q8 = economic.GetGrowthThreshold(next_population) * q8_scale;
            next_food_q8 = std::max<std::int32_t>(0, new_threshold_q8 + delta_q8);
        }
    }
    city.population = next_population;
    city.growth.food_q8 = next_food_q8;
}

void growth_command(std::istream& input, std::ostream& output) {
    std::string line;
    if (!std::getline(input, line)) {
        throw std::invalid_argument("growth requires population food_q8 speed_percent delta_q8");
    }

    std::istringstream fields(line);
    City city{ReadInteger(fields), ReadInteger(fields)};
    const auto speed_percent = ReadInteger(fields);
    const auto delta_q8 = ReadInteger(fields);
    std::string trailing;
    if (fields >> trailing || input >> trailing) {
        throw std::invalid_argument("unexpected input after growth arguments");
    }

    const Economic economic{speed_percent};
    CityGrowth::AddGrowth(city, delta_q8, economic);
    output << city.population << ' ' << city.growth.GetFood() << '\n';
}

}  // namespace c6
