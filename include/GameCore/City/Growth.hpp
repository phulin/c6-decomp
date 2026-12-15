#pragma once

#include "GameCore/City/GrowthSources.hpp"
#include "Simulation/Economic.hpp"

#include <cstdint>
#include <iosfwd>
#include <vector>

class AutoVariableString;
namespace Simulation { struct City; struct BuildingFood; }
namespace GameCore::City { struct Citizens; }

namespace GameCore::City {

struct Growth {
    Instance* parent = nullptr;
    struct FeatureAppeal { std::int32_t feature, amount; };
    std::vector<FeatureAppeal> feature_appeal{};
    Simulation::GrowthSources sources{}; // Only the housing and amenity modifiers are Growth state.
    std::int32_t extra_appeal = 0;
    bool universal_fresh_water = false;
    std::int32_t food_q8 = 0;
    std::int32_t other_growth_q8 = 0;
    std::int32_t last_starving = INT32_MIN, last_food_focus = INT32_MIN;
    std::int32_t last_housing = INT32_MIN, last_low_amenities = INT32_MIN;

    // Linux XP2 RVA 0x288a180
    Growth() noexcept = default;
    ~Growth() noexcept;
    Growth(const Growth& other);
    Growth& operator=(const Growth& other);

    void Initialize(Instance&);
    [[nodiscard]] Instance& EditCity();
    void BroadcastPopulationChange() const;
    [[nodiscard]] const Instance& GetCity() const;
    void DoFoundCity();
    void ChangeHousingFromDistrictsModifer(std::int32_t delta) noexcept;
    void ChangeAmenitiesFromDistricts(std::int32_t delta) noexcept;
    void ChangeOtherGrowthModifier(std::int32_t delta_q8) noexcept;

    [[nodiscard]] std::int32_t GetExtraAppeal() const;
    void ChangeExtraAppeal(std::int32_t delta);
    [[nodiscard]] std::int32_t GetFeatureAppealModifier(std::int32_t feature) const;
    [[nodiscard]] std::vector<FeatureAppeal>::const_iterator FindFeatureAppealModifier(
        std::int32_t feature) const;
    [[nodiscard]] std::vector<FeatureAppeal>::iterator FindUpdateFeatureAppealModifier(
        std::int32_t feature);
    void ChangeFeatureAppealModifier(std::int32_t feature, std::int32_t delta);
    void RemoveFeatureAppealModifier(std::int32_t feature);

    [[nodiscard]] std::int32_t GetFood() const noexcept;
    [[nodiscard]] static Simulation::GrowthInputs ResolveInputs(
        const Simulation::City& city, const Simulation::GrowthSources& sources, const Citizens& citizens,
        const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetFoodSurplus(
        const Simulation::City& city, std::int32_t yield_q8, const Simulation::Economic& economic);
    [[nodiscard]] static bool HasAqueduct(const Simulation::HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromWater(const Simulation::HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromBuildings(const Simulation::GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromImprovements(const Simulation::HousingSources& sources);
    [[nodiscard]] static std::int32_t AdjustHousingForAppeal(const Simulation::DistrictHousing& district) noexcept;
    [[nodiscard]] static std::int32_t GetHousingFromDistricts(const Simulation::HousingSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetHousing(const Simulation::GrowthSources& sources);
    [[nodiscard]] static std::int32_t GetAmenitiesFromLuxuries(const Simulation::AmenitySources& sources);
    [[nodiscard]] static std::int32_t GetAmenitiesFromEntertainment(const Simulation::GrowthSources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesFromReligion(const Simulation::AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenitiesLostFromWarWeariness(
        const Simulation::AmenitySources& sources) noexcept;
    [[nodiscard]] static std::int32_t GetAmenities(
        const Simulation::GrowthSources& sources, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetAmenitiesNeeded(const Simulation::City& city, const Simulation::Economic& economic);
    [[nodiscard]] static Simulation::Happiness GetHappiness(
        const Simulation::City& city, std::int32_t amenities, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetHappinessGrowthModifier(
        const Simulation::City& city, std::int32_t amenities, const Simulation::Economic& economic);
    // These modifiers are Q8 fractions. An overall multiplier of 256 means full growth.
    [[nodiscard]] static std::int32_t GetHousingGrowthModifier(
        const Simulation::City& city, std::int32_t housing, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetLoyaltyLevel(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetLoyaltyGrowthModifier(std::int32_t loyalty_q8) noexcept;
    [[nodiscard]] static std::int32_t GetOccupationGrowthModifier(float multiplier = 0.0f) noexcept;
    [[nodiscard]] static std::int32_t GetOtherGrowthModifier(
        const Simulation::GrowthInputs& inputs, std::int32_t stored_q8 = 0);
    [[nodiscard]] static std::int32_t GetOverallGrowthModifier(
        const Simulation::City& city, const Simulation::GrowthInputs& inputs, const Simulation::Economic& economic);
    // Forecasts return -1 if the current food change cannot cause the event.
    [[nodiscard]] static std::int32_t GetTurnsUntilGrowth(
        const Simulation::City& city, const Simulation::GrowthInputs& inputs, const Simulation::Economic& economic);
    [[nodiscard]] static std::int32_t GetTurnsUntilStarvation(
        const Simulation::City& city, std::int32_t yield_q8, const Simulation::Economic& economic);
    // Omit effects for the isolated food/population calculation used by the CLI.
    static void DoCityGrowth(Simulation::City& city, const Simulation::GrowthInputs& inputs, const Simulation::Economic& economic,
        const Simulation::PopulationEffects* effects = nullptr, const Simulation::GrowthTurn& turn = {});
    static void AddGrowth(Simulation::City& city, std::int32_t delta_q8, const Simulation::Economic& economic,
        const Simulation::PopulationEffects* effects = nullptr);

public:
    // XP2 declaration 0x288c220
    void RestoreVisualState();
    // XP2 declaration 0x288c230
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation {

struct City {
    City(std::int32_t population, std::int32_t food_q8) noexcept;

    std::int32_t population;
    GameCore::City::Growth growth;
    // Flat production changes belong to the city before a yield view is bound.
    std::int32_t m_iProductionUnitChanges = 0;
    std::int32_t m_iProductionBuildingChanges = 0;
    std::int32_t m_iProductionDistrictChanges = 0;

    [[nodiscard]] std::int32_t GetPopulation() const noexcept;
    void ChangePopulation(std::int32_t delta, const PopulationEffects* effects = nullptr);

    // Food-specific paths of the city yield queries. Results are signed Q8.
    [[nodiscard]] static std::int32_t GetFoodFromTiles(
        const FoodSources& food, const GameCore::City::Citizens& citizens) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildingType(
        const BuildingFood& food, bool fully_powered, std::int32_t powered_row_bonus) noexcept;
    [[nodiscard]] static std::int32_t ApplyBuildingFoodModifiers(
        std::int32_t base_q8, const BuildingFood& food) noexcept;
    [[nodiscard]] static std::int32_t CalculateFoodFromOwnedBuilding(
        const GameCore::Definition::Building_XP2& building, const GrowthSources& sources);
    [[nodiscard]] static std::int32_t CalculateFoodFromBuildings(const GrowthSources& sources);
    [[nodiscard]] std::int32_t GetFoodFromPopulation(const FoodSources& food) const noexcept;
    [[nodiscard]] std::int32_t GetFoodYield(
        const GrowthSources& sources, const GameCore::City::Citizens& citizens) const;
};

void growth_command(std::istream& input, std::ostream& output);

}  // namespace Simulation
