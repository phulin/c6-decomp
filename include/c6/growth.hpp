#pragma once

#include <cstdint>
#include <iosfwd>

namespace c6 {

enum class Happiness : std::int32_t {
    None = -1, Revolt, Unrest, Unhappy, Displeased, Content, Happy, Ecstatic
};

class Economic {
public:
    explicit constexpr Economic(std::int32_t speed_percent) noexcept
        : speed_percent_(speed_percent) {}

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
};

struct City;

// Resolved for this growth step, after production and before population changes.
struct GrowthInputs {
    std::int32_t food_yield_q8;
    std::int32_t housing;
    std::int32_t amenities;
    std::int32_t loyalty_q8 = 100 * 256;
    std::int32_t city_modifier_q8 = 0;  // Additive fraction from active effects.
    std::int32_t start_era_growth_percent = 0;
};

struct CityGrowth {
    std::int32_t food_q8 = 0;

    [[nodiscard]] std::int32_t GetFood() const noexcept;
    [[nodiscard]] static std::int32_t GetFoodSurplus(
        const City& city, std::int32_t yield_q8, const Economic& economic);
    [[nodiscard]] static Happiness GetHappiness(
        const City& city, std::int32_t amenities, const Economic& economic);
    [[nodiscard]] static std::int32_t GetHappinessGrowthModifier(
        const City& city, std::int32_t amenities, const Economic& economic);
    // These modifiers are Q8 fractions. An overall multiplier of 256 means full growth.
    [[nodiscard]] static std::int32_t GetHousingGrowthModifier(
        const City& city, std::int32_t housing, const Economic& economic);
    [[nodiscard]] static std::int32_t GetLoyaltyGrowthModifier(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetOtherGrowthModifier(const GrowthInputs& inputs);
    [[nodiscard]] static std::int32_t GetOverallGrowthModifier(
        const City& city, const GrowthInputs& inputs, const Economic& economic);
    // Forecasts return -1 if the current food change cannot cause the event.
    [[nodiscard]] static std::int32_t GetTurnsUntilGrowth(
        const City& city, const GrowthInputs& inputs, const Economic& economic);
    [[nodiscard]] static std::int32_t GetTurnsUntilStarvation(
        const City& city, std::int32_t yield_q8, const Economic& economic);
    // Updates stored food and population. Citizen and religion callbacks are outside this step.
    static void DoCityGrowth(City& city, const GrowthInputs& inputs, const Economic& economic);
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
