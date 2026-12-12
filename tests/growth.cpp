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

void CheckAmenities() {
    using c6::Happiness;
    Check(standard.GetAmenitiesNeeded(1) == 1, "first citizen needs an amenity");
    Check(standard.GetAmenitiesNeeded(2) == 1, "second citizen shares an amenity");
    Check(standard.GetAmenitiesNeeded(3) == 2, "odd population rounds up");
    CheckThrows<std::invalid_argument>([] { (void)standard.GetAmenitiesNeeded(0); },
        "amenity demand validates population");

    struct Band {
        std::int32_t first, last;
        Happiness level;
        std::int32_t percent;
    };
    constexpr Band cases[] = {
        {-100, -7, Happiness::Revolt, -100},
        {-6, -5, Happiness::Unrest, -100},
        {-4, -3, Happiness::Unhappy, -30},
        {-2, -1, Happiness::Displeased, -15},
        {0, 2, Happiness::Content, 0},
        {3, 4, Happiness::Happy, 10},
        {5, 100, Happiness::Ecstatic, 20},
    };
    for (const auto& band : cases) {
        Check(standard.GetHappinessFromSurplusAmenities(band.first) == band.level,
            "lower end of happiness band");
        Check(standard.GetHappinessFromSurplusAmenities(band.last) == band.level,
            "upper end of happiness band");
        Check(standard.GetHappinessGrowthModifier(band.level) == band.percent * 256,
            "happiness modifier counts Q8 percentage points");
    }
    Check(standard.GetHappinessGrowthModifier(Happiness::None) == 0, "missing happiness definition");
    const c6::City city{5, 0};
    Check(c6::CityGrowth::GetHappiness(city, -2, standard) == Happiness::Unrest,
        "net amenities can be negative");
    Check(c6::CityGrowth::GetHappinessGrowthModifier(city, 6, standard) == 2560,
        "surplus of three amenities is Happy");
}

void CheckGrowthModifiers() {
    using c6::CityGrowth;
    const c6::City city{2, 0};
    Check(CityGrowth::GetHousingGrowthModifier(city, -5, standard) == 64,
        "housing is clamped to zero before subtracting population");
    Check(CityGrowth::GetHousingGrowthModifier(city, 3, standard) == 128,
        "housing uses the current population");
    Check(CityGrowth::GetLoyaltyGrowthModifier(-1) == 256, "no loyalty level gives full growth");
    Check(CityGrowth::GetLoyaltyGrowthModifier(26 * 256 - 1) == 0, "25 fractional loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(26 * 256) == 64, "26 loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(51 * 256 - 1) == 64, "50 fractional loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(51 * 256) == 192, "51 loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(76 * 256 - 1) == 192, "75 fractional loyalty");
    Check(CityGrowth::GetLoyaltyGrowthModifier(76 * 256) == 256, "76 loyalty");

    c6::GrowthInputs inputs{0, 4, 0};
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 218,
        "minus 15 percent divides toward zero");
    inputs.amenities = -2;
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 180,
        "minus 30 percent divides toward zero");
    inputs.amenities = 6;
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 307,
        "plus 20 percent loses the fractional Q8 remainder");
    inputs.amenities = -4;
    inputs.city_modifier_q8 = 13;
    inputs.start_era_growth_percent = 10;
    Check(CityGrowth::GetOtherGrowthModifier(inputs) == 38, "city and starting era add separately");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 38,
        "other bonuses still apply at minus 100 percent happiness");
    inputs.start_era_growth_percent = -10;
    Check(CityGrowth::GetOtherGrowthModifier(inputs) == -13, "float conversion floors a negative rate");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 0,
        "negative total growth is clamped to zero");

    inputs = {1793, 2, 4, 75 * 256, 13};
    // A factor of 294 becomes 73 after housing, then 54 after loyalty.
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 54,
        "each multiplication discards its own low bits, housing first");
}

void CheckGrowthForecasts() {
    using c6::CityGrowth;
    const c6::City city{1, 0};
    c6::GrowthInputs inputs{4 * food_unit, 3, 1};
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == 8, "ceil 7.5 turns");
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, online) == 4, "forecast uses scaled threshold");
    inputs.housing = 2;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == 15, "forecast applies housing");
    inputs.food_yield_q8 = 2 * food_unit + 1;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == -1,
        "rounded zero change has no growth forecast");
    inputs.food_yield_q8 = 2 * food_unit;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == -1, "zero surplus");
    inputs.food_yield_q8 = 0;
    Check(CityGrowth::GetTurnsUntilGrowth(city, inputs, standard) == -1, "deficit");
    inputs = {4 * food_unit, 3, 1};
    Check(CityGrowth::GetTurnsUntilGrowth({1, 3839}, inputs, standard) == 0,
        "one Q8 tick over 512 rounds to zero before taking the ceiling");
    Check(CityGrowth::GetTurnsUntilGrowth({1, 3838}, inputs, standard) == 1,
        "two Q8 ticks over 512 retain a fractional turn");
    Check(city.population == 1 && city.growth.GetFood() == 0, "forecast preserves the city");

    Check(CityGrowth::GetTurnsUntilStarvation(city, 0, standard) == -1, "population one cannot starve");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 0}, 4 * food_unit, standard) == -1,
        "no starvation without a deficit");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 0}, 2 * food_unit, standard) == 1,
        "empty food store gives one turn");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 513}, 2 * food_unit, standard) == 1,
        "starvation also truncates a sub-Q8 remainder");
    Check(CityGrowth::GetTurnsUntilStarvation({2, 514}, 2 * food_unit, standard) == 2,
        "starvation rounds a Q8 remainder up");

    c6::City depleted{2, 512};
    Check(CityGrowth::GetTurnsUntilStarvation(depleted, 512, standard) == 1,
        "starvation estimate counts the turn that reaches zero food");
    CityGrowth::DoCityGrowth(depleted, {512, 4, 1}, standard);
    Check(depleted.population == 2 && depleted.growth.GetFood() == 0,
        "an exact deficit empties the food store without removing a citizen");
}

void CheckCityGrowth() {
    using c6::CityGrowth;
    // Neutral modifiers and query values from the archived city production batch.
    c6::City city{1, 0};
    c6::GrowthInputs inputs{1024, 6, 2};
    Check(CityGrowth::GetFoodSurplus(city, inputs.food_yield_q8, standard) == 512,
        "city batch surplus");
    Check(CityGrowth::GetHappiness(city, inputs.amenities, standard) == c6::Happiness::Content,
        "city batch happiness");
    Check(CityGrowth::GetHappinessGrowthModifier(city, inputs.amenities, standard) == 0 &&
            CityGrowth::GetHousingGrowthModifier(city, inputs.housing, standard) == 256 &&
            CityGrowth::GetLoyaltyGrowthModifier(inputs.loyalty_q8) == 256,
        "city batch component modifiers");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 256, "city batch factor");
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 1 && city.growth.GetFood() == 512, "city batch food and population");

    city = {2, 6100};
    inputs = {1793, 2, 4, 75 * 256, 13};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 3 && city.growth.GetFood() == 118,
        "769 surplus scaled by 54 gives 162 before threshold and carryover");
    Check(CityGrowth::GetOverallGrowthModifier(city, inputs, standard) == 50,
        "new citizen increases amenity demand for the next step");

    city = {2, 6144};
    inputs = {4 * food_unit, 0, 0, 0, std::numeric_limits<std::int32_t>::max()};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 3 && city.growth.GetFood() == 0,
        "zero surplus skips modifier calculation but still processes an exact threshold");
    inputs.food_yield_q8 = 5 * food_unit - 1;
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "deficit skips modifiers and applies the full fractional loss on starvation");

    inputs.food_yield_q8 = 5 * food_unit;
    CheckThrows<std::overflow_error>([&] { CityGrowth::DoCityGrowth(city, inputs, standard); },
        "positive surplus evaluates the overflowing modifier");
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "failed modifier calculation preserves city state");
    inputs = {5 * food_unit, 4, 1, 0};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 2 && city.growth.GetFood() == 5887,
        "low loyalty can prevent positive growth");

    city = {5, 7};
    inputs = {13 * food_unit, 0, 20};
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 5 && city.growth.GetFood() == 7,
        "a five-housing deficit prevents even ecstatic growth");
    inputs.food_yield_q8 = 9 * food_unit;
    CityGrowth::DoCityGrowth(city, inputs, standard);
    Check(city.population == 4 && city.growth.GetFood() == 43 * food_unit,
        "housing and amenities have no effect on a food deficit");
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
        CheckAmenities();
        CheckGrowthModifiers();
        CheckGrowthForecasts();
        CheckCityGrowth();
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
