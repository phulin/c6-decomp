#pragma once

#include "GameCore/Map/Improvement/Builder.hpp"

namespace Simulation::PlotYield { struct Improvement; }
namespace Simulation::Builder {

// Visitors retain the result across the entire center-inclusive neighborhood.
struct AdjacentImprovement {
    const GameCore::Map::Improvement::Yields& rules;
    Id type;
    bool& found;
    void operator()(const Plot*) const;
};

struct AdjacentSpecialty {
    const GameCore::Map::Improvement::Builder& world;
    Id owner;
    bool& found;
    void operator()(const Plot*) const;
};

struct AdjacentResource {
    const GameCore::Map::Improvement::Yields& rules;
    Id row;
    bool& found;
    void operator()(const Plot*) const;
};

struct RevealedResource {
    const GameCore::Map::Improvement::Yields& rules;
    Id player;
    bool& found;

    void Sea(const Plot*) const;
    void BonusOrLuxury(const Plot*) const;
    void Luxury(const Plot*) const;
};

namespace ValidTerrain {
bool MatchesTerrain(const GameCore::Definition::Terrain&, Hash);
bool MatchesImprovement(const PlotYield::Improvement&, Hash);
bool MatchesCivic(const GameCore::Definition::Civic&, Hash);
bool MatchesTechnology(Hash technology, Hash key);
}

namespace ValidFeature {
bool MatchesFeature(const GameCore::Definition::Feature&, Hash);
bool MatchesImprovement(const PlotYield::Improvement&, Hash);
bool MatchesCivic(const GameCore::Definition::Civic&, Hash);
bool MatchesTechnology(Hash technology, Hash key);
}

// Prehashed name columns in Improvement_ValidTerrains and Improvement_ValidFeatures.
struct PlacementRow {
    Hash improvement, type;
    std::optional<Hash> civic{}, tech{};
};

// Load resolved rows into the same per-improvement lists used by placement.
// Technology hashes follow the collection order in StartingGrants::techs.
void LoadPlacementRows(GameCore::Map::Improvement::Builder&, std::span<const PlacementRow> terrains,
                       std::span<const PlacementRow> features, std::span<const Hash> technologies);

} // namespace Simulation::Builder
