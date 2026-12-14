#pragma once

#include "GameCore/Map/Improvement/Builder.hpp"

namespace c6::builder {

// Visitors retain the result across the entire center-inclusive neighborhood.
struct AdjacentImprovement {
    const plot_yield::Rules& rules;
    Id type;
    bool& found;
    void operator()(const Plot*) const;
};

struct AdjacentSpecialty {
    const World& world;
    Id owner;
    bool& found;
    void operator()(const Plot*) const;
};

struct AdjacentResource {
    const plot_yield::Rules& rules;
    Id row;
    bool& found;
    void operator()(const Plot*) const;
};

struct RevealedResource {
    const plot_yield::Rules& rules;
    Id player;
    bool& found;

    void Sea(const Plot*) const;
    void BonusOrLuxury(const Plot*) const;
    void Luxury(const Plot*) const;
};

namespace valid_terrain {
bool MatchesTerrain(const plot_yield::Terrain&, Hash);
bool MatchesImprovement(const plot_yield::Improvement&, Hash);
bool MatchesCivic(const civics::Civic&, Hash);
bool MatchesTechnology(Hash technology, Hash key);
}

namespace valid_feature {
bool MatchesFeature(const plot_yield::Feature&, Hash);
bool MatchesImprovement(const plot_yield::Improvement&, Hash);
bool MatchesCivic(const civics::Civic&, Hash);
bool MatchesTechnology(Hash technology, Hash key);
}

// Prehashed name columns in Improvement_ValidTerrains and Improvement_ValidFeatures.
struct PlacementRow {
    Hash improvement, type;
    std::optional<Hash> civic{}, tech{};
};

// Load resolved rows into the same per-improvement lists used by placement.
// Technology hashes follow the collection order in StartingGrants::techs.
void LoadPlacementRows(World&, std::span<const PlacementRow> terrains,
                       std::span<const PlacementRow> features, std::span<const Hash> technologies);

} // namespace c6::builder
