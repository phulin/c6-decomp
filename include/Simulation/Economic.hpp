#pragma once

#include <cstdint>

namespace Simulation {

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

[[nodiscard]] std::int32_t AdjustWholeForGameSpeed(const Economic& economic, std::int32_t cost);

} // namespace Simulation
