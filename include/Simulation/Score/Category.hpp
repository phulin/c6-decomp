#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace Simulation::Score {

using Int = std::int32_t;

// Independent definition flags. A line may have several flags set.
enum Source : std::uint32_t {
    buildings = 1, cities = 2, civics = 4, converted = 8,
    districts = 16, era_score = 32, gold_per_turn = 64, great_people = 128,
    pillage = 256, population = 512, religion = 1024,
    scale_by_cost = 2048, scenario1 = 4096, scenario2 = 8192, scenario3 = 16384,
    techs = 32768, trade = 65536, wonders = 131072
};

struct LineItem {
    std::uint32_t flags;
    float multiplier = 1;
    [[nodiscard]] bool IsBuildings() const;
    [[nodiscard]] bool IsCities() const;
    [[nodiscard]] bool IsCivics() const;
    [[nodiscard]] bool IsConverted() const;
    [[nodiscard]] bool IsDistricts() const;
    [[nodiscard]] bool IsEraScore() const;
    [[nodiscard]] bool IsGoldPerTurn() const;
    [[nodiscard]] bool IsGreatPeople() const;
    [[nodiscard]] float GetMultiplier() const;
    [[nodiscard]] bool IsPillage() const;
    [[nodiscard]] bool IsPopulation() const;
    [[nodiscard]] bool IsReligion() const;
    [[nodiscard]] bool IsScoringScenario1() const;
    [[nodiscard]] bool IsScoringScenario2() const;
    [[nodiscard]] bool IsScoringScenario3() const;
    [[nodiscard]] bool IsTechs() const;
    [[nodiscard]] bool IsTrade() const;
    [[nodiscard]] bool IsWonders() const;
};

struct Category {
    float multiplier;
    std::vector<LineItem> items{};
};

[[nodiscard]] std::span<const Category> StandardCategories();

struct Eras;

struct Player;

} // namespace Simulation::Score
