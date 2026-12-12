#include "c6/growth.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {

constexpr std::int32_t food_unit = 256;
constexpr std::int32_t standard = 100;

void Check(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

template <typename Exception, typename Action>
void CheckThrows(Action action, const char* message) {
    try {
        action();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error(message);
}

void CheckThresholds() {
    constexpr std::array<std::int32_t, 10> standard_thresholds{
        15, 24, 33, 44, 55, 66, 77, 89, 101, 114,
    };
    c6::CityGrowth city;
    for (const auto threshold : standard_thresholds) {
        Check(city.GetGrowthThreshold(standard) == threshold, "Standard threshold");
        ++city.population;
    }

    city.population = 3;
    Check(city.GetGrowthThreshold(50) == 16, "Online threshold");
    Check(city.GetGrowthThreshold(67) == 22, "Quick threshold");
    Check(city.GetGrowthThreshold(150) == 50, "Epic threshold");
    Check(city.GetGrowthThreshold(300) == 101, "Marathon retains fractional food during scaling");

    using Limits = std::numeric_limits<std::int32_t>;
    Check(c6::CityGrowth::AdjustForGameSpeed(-3, 50) == -1, "speed truncates toward zero");
    Check(c6::CityGrowth::AdjustForGameSpeed(Limits::max(), 300) == Limits::max(),
        "speed saturates at the signed maximum");
    Check(c6::CityGrowth::AdjustForGameSpeed(Limits::min(), 300) == Limits::min(),
        "speed saturates at the signed minimum");
}

void CheckFoodAndHousing() {
    const c6::CityGrowth city{7, 1023};
    Check(city.GetFood() == 1023, "food preserves raw Q8");
    Check(city.GetFoodConsumption() == 14, "food consumption is two per citizen");
    Check(city.GetFoodSurplus(13 * food_unit + 1) == -food_unit + 1,
        "negative food surplus preserves fractions");

    Check(city.GetHousingGrowthMultiplier(2) == 0, "five over housing prevents growth");
    Check(city.GetHousingGrowthMultiplier(3) == 64, "four over housing quarters growth");
    Check(city.GetHousingGrowthMultiplier(7) == 64, "no free housing quarters growth");
    Check(city.GetHousingGrowthMultiplier(8) == 128, "one free housing halves growth");
    Check(city.GetHousingGrowthMultiplier(9) == 256, "two free housing gives full growth");
    Check(city.GetHousingGrowthMultiplier(std::numeric_limits<std::int32_t>::min()) == 0,
        "housing difference is computed in a wide signed type");
}

void CheckPopulationChanges() {
    c6::CityGrowth city{1, 3839};
    city.AddGrowth(768, standard);
    Check(city.population == 2 && city.food_q8 == 767, "growth preserves fractional carryover");
    city.AddGrowth(768, standard);
    Check(city.population == 2 && city.food_q8 == 1535, "growth accumulates food below threshold");

    city = c6::CityGrowth{1, 0};
    city.AddGrowth((15 + 24) * food_unit, standard);
    Check(city.population == 2 && city.food_q8 == 24 * food_unit,
        "carryover may equal the new threshold");
    city.AddGrowth(0, standard);
    Check(city.population == 3 && city.food_q8 == 0, "an exact threshold is enough to grow");

    city = c6::CityGrowth{1, 0};
    city.AddGrowth((15 + 24) * food_unit + 1, standard);
    Check(city.population == 2 && city.food_q8 == 23 * food_unit,
        "excess carryover becomes one whole food short of the new threshold");

    city = c6::CityGrowth{2, food_unit};
    city.AddGrowth(-2 * food_unit, standard);
    Check(city.population == 1 && city.food_q8 == 13 * food_unit,
        "starvation applies the original delta to the smaller city's threshold");
    city.AddGrowth(-14 * food_unit, standard);
    Check(city.population == 1 && city.food_q8 == 0, "starvation at population one clears food");

    city = c6::CityGrowth{5, 1};
    city.AddGrowth(-100 * food_unit, standard);
    Check(city.population == 4 && city.food_q8 == 0, "starvation removes at most one citizen");
}

void CheckInvalidInputs() {
    using Limits = std::numeric_limits<std::int32_t>;
    c6::CityGrowth city{2, 1};
    CheckThrows<std::invalid_argument>([&] { city.AddGrowth(0, 75); }, "unsupported game speed");
    CheckThrows<std::overflow_error>([&] { city.AddGrowth(Limits::max(), standard); },
        "overflow adding food");
    CheckThrows<std::overflow_error>([&] { static_cast<void>(city.GetFoodSurplus(Limits::min())); },
        "overflow calculating surplus");
    Check(city.population == 2 && city.food_q8 == 1, "failed updates preserve the city");

    city = c6::CityGrowth{1000, 0};
    const auto threshold = city.GetGrowthThreshold(standard) * food_unit;
    CheckThrows<std::invalid_argument>([&] { city.AddGrowth(threshold, standard); },
        "growth beyond the supported population");
    Check(city.population == 1000 && city.food_q8 == 0, "population limit preserves the city");
}

void CheckCommand() {
    std::istringstream input("1 3839 100 +768\n");
    std::ostringstream output;
    c6::growth_command(input, output);
    Check(output.str() == "2 767\n", "growth command result");

    for (const auto* text : {
        "0 0 100 1", "2 -1 100 1", "2 0 75 1", "1 0 100", "1 0 100 1 trailing",
        "1 0 100 1\ntrailing", "1+0 100 1", "1 0\n100 1", "1 0 100 2147483648",
    }) {
        std::istringstream invalid(text);
        std::ostringstream result;
        CheckThrows<std::invalid_argument>([&] { c6::growth_command(invalid, result); },
            "growth command rejects malformed or invalid input");
        Check(result.str().empty(), "invalid command writes no result");
    }
}

}  // namespace

int main() {
    try {
        CheckThresholds();
        CheckFoodAndHousing();
        CheckPopulationChanges();
        CheckInvalidInputs();
        CheckCommand();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
