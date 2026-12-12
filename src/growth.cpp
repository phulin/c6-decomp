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
    return (population + 1) / 2;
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

std::int32_t CityGrowth::GetFoodSurplus(
    const City& city, std::int32_t yield_q8, const Economic& economic) {
    const auto consumption_q8 = economic.GetFoodConsumption(city.population) * q8_scale;
    return CheckedQ8(static_cast<std::int64_t>(yield_q8) - consumption_q8);
}

Happiness CityGrowth::GetHappiness(
    const City& city, std::int32_t amenities, const Economic& economic) {
    const auto needed = economic.GetAmenitiesNeeded(city.population);
    const auto surplus = static_cast<std::int64_t>(amenities) - needed;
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
