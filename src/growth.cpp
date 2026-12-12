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

void ValidatePopulation(std::int32_t population) {
    if (population < 1 || population > maximum_population) {
        throw std::invalid_argument("population must be between 1 and 1000");
    }
}

std::int32_t CheckedFood(std::int64_t value_q8) {
    if (value_q8 < minimum_int || value_q8 > maximum_int) {
        throw std::overflow_error("food exceeds the signed 32-bit Q8 range");
    }
    return static_cast<std::int32_t>(value_q8);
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

std::int32_t CityGrowth::GetFood() const noexcept {
    return food_q8;
}

std::int32_t CityGrowth::GetFoodSurplus(
    const City& city, std::int32_t yield_q8, const Economic& economic) {
    const auto consumption_q8 = economic.GetFoodConsumption(city.population) * q8_scale;
    return CheckedFood(static_cast<std::int64_t>(yield_q8) - consumption_q8);
}

void CityGrowth::AddGrowth(City& city, std::int32_t delta_q8, const Economic& economic) {
    const auto old_threshold_q8 = economic.GetGrowthThreshold(city.population) * q8_scale;
    const auto food_q8 = city.growth.GetFood();
    if (food_q8 < 0) {
        throw std::invalid_argument("stored food must be nonnegative");
    }

    auto next_population = city.population;
    auto next_food_q8 = CheckedFood(static_cast<std::int64_t>(food_q8) + delta_q8);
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
