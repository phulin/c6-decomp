#pragma once

// TerrainGenerator.lua, MountainsCliffs.lua and CoastalLowlands.lua.

#include "Host/Scripting/Maps/Utilities.hpp"

namespace Host::Scripting::Maps {

// Turns ocean and land into ocean, land, hills and mountains. The lists
// have one entry more than the map: these loops write each plot's type one
// index too high, and entry 0 keeps its earlier type.
void ApplyTectonics(Script& script, PlotTypes& plotTypes, int worldAge, int extraMountains,
                    int blendRidge, int blendFractal);
// Also turns mountains next to shallow water into hills.
TerrainTypes GenerateTerrainTypes(Script& script, PlotTypes& plotTypes, std::optional<int> temperature);
void ApplyBaseTerrain(Script& script, const PlotTypes& plotTypes, TerrainTypes& terrainTypes);
int ContinentBoundaryPlotCount(const Script& script);
// Volcanoes, mountains and hills along continent boundaries.
void AddTerrainFromContinents(Script& script, const PlotTypes& plotTypes,
                              const TerrainTypes& terrainTypes, int worldAge, int boundaryPlots);
void AddCliffs(Script& script, const PlotTypes& plotTypes);
void MarkCoastalLowlands(Script& script);

} // namespace Host::Scripting::Maps
