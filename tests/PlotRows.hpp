#pragma once

#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"

namespace PlotRows {

// Small synthetic catalogs specify only the values under test. Construct each
// owning definition in its final vector slot before linking any borrowed rows.
struct Terrain {
    std::uint32_t hash{};
    bool water{};
    std::vector<int> classes{};
    int sight_modifier{}, sight_through_modifier{};
};

struct Feature {
    std::uint32_t hash{};
    bool natural_wonder{}, double_adjacent_terrain{};
    int sight_through_modifier{};
};

struct Resource {
    std::uint32_t hash{}, class_hash{};
    std::string class_name{};
    int tech = -1, civic = -1;
    std::string name{};
    int happiness{};
    bool present = true;
};

inline auto terrains(std::initializer_list<Terrain> specs) {
    std::vector<GameCore::Definition::Terrain> rows(specs.size());
    auto it = rows.begin();
    for (const auto& spec : specs) {
        auto& row = *it++;
        row.hash = spec.hash;
        row.water = spec.water;
        row.classes = spec.classes;
        row.sight_modifier = spec.sight_modifier;
        row.sight_through_modifier = spec.sight_through_modifier;
    }
    return rows;
}

inline auto features(std::initializer_list<Feature> specs) {
    std::vector<GameCore::Definition::Feature> rows(specs.size());
    auto it = rows.begin();
    for (const auto& spec : specs) {
        auto& row = *it++;
        row.hash = spec.hash;
        row.natural_wonder = spec.natural_wonder;
        row.double_adjacent_terrain = spec.double_adjacent_terrain;
        row.sight_through_modifier = spec.sight_through_modifier;
    }
    return rows;
}

inline GameCore::Definition::Resource resource(const Resource& spec) {
    GameCore::Definition::Resource row;
    row.hash = spec.hash;
    row.class_hash = spec.class_hash;
    row.class_name = spec.class_name;
    row.tech = spec.tech;
    row.civic = spec.civic;
    row.name = spec.name;
    row.happiness = spec.happiness;
    row.present = spec.present;
    return row;
}

inline auto resources(std::initializer_list<Resource> specs) {
    std::vector<GameCore::Definition::Resource> rows;
    rows.reserve(specs.size());
    for (const auto& spec : specs) rows.push_back(resource(spec));
    return rows;
}

} // namespace PlotRows
