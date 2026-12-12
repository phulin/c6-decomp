#pragma once

#include <cstdint>
#include <iosfwd>

namespace c6 {

class Economic {
public:
    explicit constexpr Economic(std::int32_t speed_percent) noexcept
        : speed_percent_(speed_percent) {}

    // Threshold and consumption count whole food.
    [[nodiscard]] std::int32_t GetGrowthThreshold(std::int32_t population) const;
    [[nodiscard]] std::int32_t AdjustForGameSpeed(std::int32_t value_q8) const;
    [[nodiscard]] std::int32_t GetFoodConsumption(std::int32_t population) const;
    [[nodiscard]] std::int32_t GetHousingSurplusReduction(std::int64_t housing_surplus) const;

private:
    std::int32_t speed_percent_;
};

struct City;

struct CityGrowth {
    std::int32_t food_q8 = 0;

    [[nodiscard]] std::int32_t GetFood() const noexcept;
    [[nodiscard]] static std::int32_t GetFoodSurplus(
        const City& city, std::int32_t yield_q8, const Economic& economic);
    static void AddGrowth(City& city, std::int32_t delta_q8, const Economic& economic);
};

struct City {
    constexpr City(std::int32_t population, std::int32_t food_q8) noexcept
        : population(population), growth{food_q8} {}

    std::int32_t population;
    CityGrowth growth;
};

void growth_command(std::istream& input, std::ostream& output);

}  // namespace c6
