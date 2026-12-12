#include "c6/growth.hpp"

#include <array>
#include <cstdint>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {

constexpr std::int32_t food_unit = 256;
constexpr c6::Economic standard{100};
constexpr c6::Economic online{50};
constexpr c6::Economic quick{67};
constexpr c6::Economic epic{150};
constexpr c6::Economic marathon{300};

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
    std::int32_t population = 1;
    for (const auto threshold : standard_thresholds) {
        Check(standard.GetGrowthThreshold(population) == threshold, "Standard threshold");
        ++population;
    }

    Check(online.GetGrowthThreshold(3) == 16, "Online threshold");
    Check(quick.GetGrowthThreshold(3) == 22, "Quick threshold");
    Check(epic.GetGrowthThreshold(3) == 50, "Epic threshold");
    Check(marathon.GetGrowthThreshold(3) == 101, "Marathon retains fractional food during scaling");
    CheckThrows<std::invalid_argument>([] { (void)standard.GetGrowthThreshold(0); },
        "threshold validates population");
}

void CheckGameSpeedAdjustment() {
    using Limits = std::numeric_limits<std::int32_t>;
    Check(online.AdjustForGameSpeed(-3) == -1, "speed truncates toward zero");
    Check(quick.AdjustForGameSpeed(300) == 201, "Quick scales Q8 food by 67 percent");
    Check(marathon.AdjustForGameSpeed(Limits::max()) == Limits::max(),
        "speed saturates at the signed maximum");
    Check(marathon.AdjustForGameSpeed(Limits::min()) == Limits::min(),
        "speed saturates at the signed minimum");
    CheckThrows<std::invalid_argument>([] { (void)c6::Economic{75}.AdjustForGameSpeed(1); },
        "unsupported game speed");
}

void CheckFoodConsumption() {
    Check(standard.GetFoodConsumption(7) == 14, "food consumption is two per citizen");
    CheckThrows<std::invalid_argument>([] { (void)standard.GetFoodConsumption(1001); },
        "consumption validates population");
}

void CheckFood() {
    const c6::City city{7, 1023};
    Check(city.growth.GetFood() == 1023, "food preserves raw Q8");
}

void CheckFoodSurplus() {
    const c6::City city{7, 1023};
    Check(c6::CityGrowth::GetFoodSurplus(city, 13 * food_unit + 1, standard) == -food_unit + 1,
        "negative food surplus preserves fractions");
    Check(c6::CityGrowth::GetFoodSurplus(city, 14 * food_unit + 1, standard) == 1,
        "positive food surplus preserves fractions");
    constexpr auto minimum_yield = std::numeric_limits<std::int32_t>::min();
    CheckThrows<std::overflow_error>([&] {
        (void)c6::CityGrowth::GetFoodSurplus(city, minimum_yield, standard);
    }, "overflow calculating surplus");
}

void CheckHousingSurplusReduction() {
    Check(standard.GetHousingSurplusReduction(-5) == 0, "five over housing prevents growth");
    Check(standard.GetHousingSurplusReduction(-4) == 64, "four over housing quarters growth");
    Check(standard.GetHousingSurplusReduction(0) == 64, "no free housing quarters growth");
    Check(standard.GetHousingSurplusReduction(1) == 128, "one free housing halves growth");
    Check(standard.GetHousingSurplusReduction(2) == 256, "two free housing gives full growth");
}

void CheckPopulationChanges() {
    c6::City city{1, 3839};
    c6::CityGrowth::AddGrowth(city, 768, standard);
    Check(city.population == 2 && city.growth.GetFood() == 767, "growth preserves fractional carryover");
    c6::CityGrowth::AddGrowth(city, 768, standard);
    Check(city.population == 2 && city.growth.GetFood() == 1535, "growth accumulates food below threshold");

    city = c6::City{1, 0};
    c6::CityGrowth::AddGrowth(city, (15 + 24) * food_unit, standard);
    Check(city.population == 2 && city.growth.GetFood() == 24 * food_unit,
        "carryover may equal the new threshold");
    c6::CityGrowth::AddGrowth(city, 0, standard);
    Check(city.population == 3 && city.growth.GetFood() == 0, "an exact threshold is enough to grow");

    city = c6::City{1, 0};
    c6::CityGrowth::AddGrowth(city, (15 + 24) * food_unit + 1, standard);
    Check(city.population == 2 && city.growth.GetFood() == 23 * food_unit,
        "excess carryover becomes one whole food short of the new threshold");

    city = c6::City{2, food_unit};
    c6::CityGrowth::AddGrowth(city, -2 * food_unit, standard);
    Check(city.population == 1 && city.growth.GetFood() == 13 * food_unit,
        "starvation applies the original delta to the smaller city's threshold");
    c6::CityGrowth::AddGrowth(city, -14 * food_unit, standard);
    Check(city.population == 1 && city.growth.GetFood() == 0, "starvation at population one clears food");

    city = c6::City{5, 1};
    c6::CityGrowth::AddGrowth(city, -100 * food_unit, standard);
    Check(city.population == 4 && city.growth.GetFood() == 0, "starvation removes at most one citizen");
}

void CheckGrowthRollback() {
    c6::City city{2, 1};
    CheckThrows<std::invalid_argument>([&] { c6::CityGrowth::AddGrowth(city, 0, c6::Economic{75}); },
        "unsupported game speed");
    Check(city.population == 2 && city.growth.GetFood() == 1, "invalid speed preserves the city");

    constexpr auto maximum_delta = std::numeric_limits<std::int32_t>::max();
    CheckThrows<std::overflow_error>([&] { c6::CityGrowth::AddGrowth(city, maximum_delta, standard); },
        "overflow adding food");
    Check(city.population == 2 && city.growth.GetFood() == 1, "overflow preserves the city");

    city = c6::City{1000, 1};
    const auto threshold_q8 = standard.GetGrowthThreshold(city.population) * food_unit;
    CheckThrows<std::invalid_argument>([&] { c6::CityGrowth::AddGrowth(city, threshold_q8, standard); },
        "growth beyond the supported population");
    Check(city.population == 1000 && city.growth.GetFood() == 1, "population limit preserves the city");
}

void CheckCityCopies() {
    const c6::City original{1, 15 * food_unit - 1};
    auto copy = original;
    c6::CityGrowth::AddGrowth(copy, 1, standard);
    Check(copy.population == 2 && copy.growth.GetFood() == 0, "growth updates the city copy");
    Check(original.population == 1 && original.growth.GetFood() == 15 * food_unit - 1,
        "growth on a copy preserves the original city");
    Check(c6::CityGrowth::GetFoodSurplus(copy, 3 * food_unit, standard) == -food_unit,
        "copied growth reads the copied city's new population");
    Check(c6::CityGrowth::GetFoodSurplus(original, 3 * food_unit, standard) == food_unit,
        "original growth reads the original city's population");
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
        CheckGameSpeedAdjustment();
        CheckFoodConsumption();
        CheckFood();
        CheckFoodSurplus();
        CheckHousingSurplusReduction();
        CheckPopulationChanges();
        CheckGrowthRollback();
        CheckCityCopies();
        CheckCommand();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
