#pragma once

#include <cstdint>
#include <iosfwd>

namespace c6 {

struct CityGrowth {
    std::int32_t population = 1;
    std::int32_t food_q8 = 0;

    // Threshold and consumption count whole food. The other food values use Q8.
    [[nodiscard]] std::int32_t GetGrowthThreshold(std::int32_t speed_percent) const;
    [[nodiscard]] static std::int32_t AdjustForGameSpeed(
        std::int32_t value_q8, std::int32_t speed_percent);
    [[nodiscard]] std::int32_t GetFoodConsumption() const;
    [[nodiscard]] std::int32_t GetFood() const noexcept;
    [[nodiscard]] std::int32_t GetFoodSurplus(std::int32_t yield_q8) const;
    [[nodiscard]] std::int32_t GetHousingGrowthMultiplier(std::int32_t housing) const;
    void AddGrowth(std::int32_t delta_q8, std::int32_t speed_percent);
};

void growth_command(std::istream& input, std::ostream& output);

}  // namespace c6
