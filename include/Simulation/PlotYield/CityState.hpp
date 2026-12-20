#pragma once

#include "GameCore/City/DynamicAdjacencyBonus.hpp"
#include "GameCore/City/WorkerCityID.hpp"
#include "Simulation/PlotYield/TerrainModifier.hpp"
#include <vector>

namespace GameCore::AI { struct ValueManager; }
namespace GameCore::City { struct Buildings; }
namespace Simulation::PlotYield { struct DistrictState; }

namespace Simulation::PlotYield {

struct CityState {
    WorkerCityID key;
    Index center = -1;
    const GameCore::City::Buildings* buildings = nullptr;
    std::vector<const DistrictState*> districts{};
    std::vector<Index> plots{}; // Hexspace city order, missing entries -1.
    std::vector<Index> per_flood{};
    std::vector<TerrainModifier> terrain_modifiers{};
    std::vector<TerrainClassModifier> class_modifiers{};
    std::vector<GameCore::City::DynamicAdjacencyBonus> dynamic_adjacency{};
    Index per_flood_fallback = 0;
    struct ValidTerrain { Index terrain, improvement; };
    std::vector<ValidTerrain> valid_terrains{};
    std::vector<Index> allowed_improvements{};

    void AddCityTerrainModifier(Index terrain, Index improvement, Index yield, Index amount);
    void RemoveCityTerrainModifier(Index terrain, Index improvement, Index yield, Index amount);
    void AddYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount);
    void RemoveYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement, Index amount);
    void AddCityValidTerrainImprovement(Index improvement, Index terrain);
    void RemoveCityValidTerrainImprovement(Index improvement, Index terrain);
    [[nodiscard]] bool HasCityValidTerrainImprovement(Index improvement, Index terrain) const;

    [[nodiscard]] std::vector<GameCore::City::DynamicAdjacencyBonus> GetDynamicAdjacencyBonuses(
        const GameCore::AI::ValueManager& defs, Index district, Index yield) const;

    [[nodiscard]] bool HasDistrict(const GameCore::AI::ValueManager& defs, Index type, bool complete,
        bool replacements) const;
    [[nodiscard]] Index GetYieldPerFlood(Index yield) const;
    [[nodiscard]] bool HasCityTerrainAdjacentImprovementModifier(Index terrain, Index yield) const;
    [[nodiscard]] Index GetCityTerrainAdjacentImprovementModifier(
        Index terrain, Index improvement, Index yield) const; // Q8
    [[nodiscard]] Index GetYieldPerTerrainClassCitiesImprovement(Index yield, Index improvement) const;
};

} // namespace Simulation::PlotYield
