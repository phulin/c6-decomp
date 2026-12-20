#pragma once

#include "Simulation/DistrictYields.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/Culture/TourismModifier.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <span>
#include <vector>

namespace Simulation::PlotYield { struct Plot; }
namespace GameCore::Game { struct NationalParks; }
namespace Simulation::Deals { struct Treaties; }
namespace GameCore::City {

struct Instance;

struct Placement;

} // namespace GameCore::City

namespace Simulation::Relics { struct Buildings; struct Culture; }

namespace Simulation::Tourism {

using Int = std::int32_t;
using Hash = std::uint32_t;

struct Improvement {
    Hash source;
    Int civic = -1, tech = -1;
};

struct Building {
    bool wonder = false;
    Int civic = -1, tech = -1;
    Int non_unique_person = 0; // First Building_GreatWorks row.
    Int non_unique_person_yield = 0;
};

struct Work {
    Int tourism;
    bool religious = false; // Property 0xb9bfa949.
    std::vector<PlotYield::Change> yields{};
};

struct Rules {
    const GameCore::City::Placement& world;
    Int holy_city = 8, wonder_base = 2;
    bool advanced_era_wonder = true;
    const GameCore::Game::NationalParks* parks = nullptr;
    std::map<Hash, Improvement> improvements{}; // By improvement type hash.
    std::vector<Building> buildings{};
    const Relics::Culture* great_works = nullptr;
    std::vector<Work> works{}; // Parallel to relics::Rules::definitions.
    Int artifact = -1, writing = -1, music = -1, hero = -1, product = -1;

    [[nodiscard]] bool IsGreatWorkReligious(Int type) const;
};

[[nodiscard]] Int NameToTourismSourceType(Hash name);
[[nodiscard]] Int GetGreatWorkObjectTourismModifier(const GameCore::Player::Culture&, Int object);
[[nodiscard]] bool GetGreatWorkObjectNoTourism(const GameCore::Player::Culture&, Int object);
[[nodiscard]] Int GetAllGreatWorksTourismReplacement(const GameCore::Player::Culture&);

struct District {
    const DistrictYields& yields;
    Int change = 0;
    std::vector<Int> adjacency_percent = std::vector<Int>(yields.changes.values.size());
    bool allows_holy_city = false;
    void ChangeTourismChange(Int delta);
    [[nodiscard]] Int GetTourismChange() const;
    void ChangeTourismAdjacencyYieldModifier(Int yield, Int delta);
    [[nodiscard]] Int GetTourismAdjacencyYieldModifier(Int yield) const;
    [[nodiscard]] Int GetAllCalculatedTourismAdjacencyYieldModifier() const;
    [[nodiscard]] Int CalculateTourismAdjacencyYieldModifier(Int yield) const;
};

// Bind to a live city and its ordered district lookups. City tourism is in whole units.
struct City {
    GameCore::City::Instance& record;
    const Rules& rules;
    const Relics::Buildings* buildings = nullptr;
    std::span<const District* const> districts{};
    // Views of one city's culture share the same modifier lists and rates.
    std::vector<Modifier>& modifiers;
    Int &improvement_percent, &park_percent, &per_feature;

    City(GameCore::City::Instance&, const Rules&, const Relics::Buildings* = nullptr,
         std::span<const District* const> = {});

    void ChangeImprovementTourismModifier(Int delta);
    void ChangeNationalParkTourismModifier(Int delta);
    void ChangeTourismPerFeature(Int delta);
    [[nodiscard]] Int GetImprovementTourismModifier() const;
    [[nodiscard]] Int GetImprovementTourismModifier(Int type) const;
    [[nodiscard]] Int GetGreatWorkTourismModifier(Int object) const;
    [[nodiscard]] Int GetWonderTourismModifier() const;
    [[nodiscard]] Int GetReligiousTourismModifier() const;
    [[nodiscard]] Int GetNationalParkTourismModifier() const;
    [[nodiscard]] Int GetTourismPerFeature() const;

    [[nodiscard]] static Int GetTourismFromImprovementOnPlot(Int source, const GameCore::Map::Improvement::Yields&,
        const GameCore::Map::IInstance::Plot&, Int modifier, const City* owning_city);
    [[nodiscard]] Int GetTourismFromFeatureOnPlot(const PlotYield::Plot&) const;
    [[nodiscard]] Int GetTourismFromImprovements() const;
    [[nodiscard]] Int GetTourismFromFeatures() const;
    [[nodiscard]] Int GetTourismFromDistricts() const;
    [[nodiscard]] Int GetTourismFromOneWonder(Int building) const;
    [[nodiscard]] Int GetTourismFromWonders() const;
    [[nodiscard]] Int GetBuildingTourismFromGreatWorks(bool religious, Int building) const;
    [[nodiscard]] Int GetTourismFromGreatWorks(bool religious) const;
    [[nodiscard]] Int GetBuildingYieldFromGreatWorks(Int yield, Int building) const;
    [[nodiscard]] Int GetYieldFromGreatWorks(Int yield) const;
    void RecordTourismFromDistricts() const;
    void RecordTourismFromImprovements() const;
    void RecordTourismFromFeatures() const;
    void RecordTourismFromGreatWorks() const;
    void RecordTourismFromWonders() const;
    void RecordTourism() const;
    [[nodiscard]] Int GetReligiousTourism() const;
    [[nodiscard]] Int GetNonreligiousTourism() const;
    [[nodiscard]] Int GetTourism() const;
};

// The player manager supplies valid players and city iteration order. All totals are Q8.
struct Player {
    Int id;
    std::span<const City> cities{};
    const Deals::Treaties* treaties = nullptr;
    std::function<const Player*(Int)> valid_player{};
    Int alliance_percent = 0;

    [[nodiscard]] bool HasSlotForGreatWork(Int work, WorkerCityID* city = nullptr,
                                          Int* building = nullptr) const;
    void GetGreatWorksInCity(Hash city, std::vector<Int>& output) const;
    void SetAllianceTourismMultiplier(Int percent);
    [[nodiscard]] Int GetTourismFromAlliances() const;
    [[nodiscard]] GameAttribute CalculateTourism(bool track) const;
    [[nodiscard]] Int GetTourism() const;
};

} // namespace Simulation::Tourism
