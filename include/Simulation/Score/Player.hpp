#pragma once

#include "Simulation/Score/Category.hpp"

#include <cstddef>
#include <span>

namespace GameCore::City { struct Buildings; }
namespace GameCore::Game { struct Culture; }
namespace GameCore::Player { struct Culture; struct Districts; struct Techs; struct Trade; class Treasury; }
namespace Simulation { struct City; struct TreasuryInputs; }
namespace Simulation::PlotYield { struct GreatPeople; }
namespace Simulation::Religion { struct ReligionStats; }

namespace Simulation::Score {

[[nodiscard]] Int GetNumPeopleReceived(const PlotYield::GreatPeople& people, Int player);

struct CityView {
    const City& city;
    const GameCore::City::Buildings& buildings;
};

struct BuildingDefinition {
    bool wonder;
};

struct DistrictDefinition {
    bool requires_population;
};

struct District {
    Int type;
    bool complete;
    bool pillaged;
};

// A player's persistent scenario values and the live inputs to its statistics.
// Definitions are indexed by collection index. Keep all views alive for a query.
// Culture, tech and treasury pointers are required for lines using those managers.
struct Player {
    Int id = -1;
    bool major = true;
    std::span<const Category> categories = StandardCategories();
    std::span<const CityView> cities{};
    std::span<const BuildingDefinition> building_definitions{};
    std::span<const DistrictDefinition> district_definitions{};
    std::span<const Int> build_districts{}; // Player replacement table, empty for identity.
    std::span<const District> districts{};
    const PlotYield::GreatPeople* great_people = nullptr;
    const Eras* eras = nullptr;
    const GameCore::Game::Culture* game_culture = nullptr;
    const GameCore::Player::Culture* culture = nullptr;
    const GameCore::Player::Techs* techs = nullptr;
    const GameCore::Player::Treasury* treasury = nullptr;
    const TreasuryInputs* gold = nullptr;
    const Simulation::Religion::ReligionStats* faith = nullptr;
    Int tiles_pillaged = 0;
    const GameCore::Player::Trade* routes = nullptr;
    Int scenario1 = 0, scenario2 = 0, scenario3 = 0;

    // When bound, use this player's definitions, replacements and occupied slots.
    const GameCore::Player::Districts* zoning = nullptr;
    [[nodiscard]] std::size_t DistrictDefinitionCount() const;
    [[nodiscard]] Int GetNumUniqueDistrictsAvailable(bool specialty) const;
    [[nodiscard]] Int GetAverageNumConstructableDistricts() const; // Q8
    [[nodiscard]] Int GetNumCities() const;
    [[nodiscard]] Int GetPopulation() const;
    [[nodiscard]] Int GetNumBuildings(Int type) const;
    [[nodiscard]] Int GetNumBuildingsCompleted() const;
    [[nodiscard]] Int GetNumWonders() const;
    [[nodiscard]] bool IsSpecialtyDistrict(Int type) const;
    [[nodiscard]] Int GetBuildDistrict(Int type) const;
    [[nodiscard]] Int GetNumDistrictsOfType(Int type, bool incomplete, bool replacements,
                                            bool pillaged) const;
    [[nodiscard]] Int GetNumDistrictsCompleted(bool specialty, bool replacements) const;
    [[nodiscard]] Int GetNumGreatPeopleEarned() const;
    [[nodiscard]] Int GetNumtTilesPillaged() const;
    [[nodiscard]] Int GetScoringScenario1() const;
    [[nodiscard]] Int GetScoringScenario2() const;
    [[nodiscard]] Int GetScoringScenario3() const;
    void ChangeScoringScenario1(Int delta);
    void ChangeScoringScenario2(Int delta);
    void ChangeScoringScenario3(Int delta);
};

} // namespace Simulation::Score
