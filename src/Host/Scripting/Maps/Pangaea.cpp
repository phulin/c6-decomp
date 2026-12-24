#include "Host/Scripting/Maps/Pangaea.hpp"

#include "Host/Scripting/Maps/Features.hpp"
#include "Host/Scripting/Maps/NaturalWonders.hpp"
#include "Host/Scripting/Maps/Resources.hpp"
#include "Host/Scripting/Maps/StartingPlots.hpp"
#include "Host/Scripting/Maps/Terrain.hpp"
#include "Host/Scripting/Maps/Water.hpp"

#include <cwchar>

namespace Host::Scripting::Maps {

namespace {

std::unique_ptr<Fractal> CreateContinents(Script& script, int grain, int riftGrain) {
    Game& game = script.game;
    const int width = script.rules.width;
    const int height = script.rules.height;
    std::unique_ptr<Fractal> rifts;
    if (riftGrain > 0) rifts = game.CreateFractal(width, height, riftGrain, 0, nullptr, 6, 5);
    auto continents = game.CreateFractal(width, height, grain, FractalFlag::Polar, rifts.get(), 6, 5);
    // The script looks for the map size's PlateValue under the wrong key and
    // always falls back to 4.
    continents->BuildRidges(4, 0, 1, 2);
    return continents;
}

PlotTypes GeneratePlotTypes(Script& script, int worldAge) {
    Game& game = script.game;
    int waterPercent;
    switch (script.rules.configuration.seaLevel.value_or(0)) {
    case 1: waterPercent = 53; break;
    case 2: waterPercent = 58; break;
    case 3: waterPercent = 63; break;
    default: waterPercent = script.Random(63 - 53, "Random Sea Level - Lua") + 53 + 1; break;
    }

    // Try until one landmass has at least 84% of the land.
    PlotTypes plotTypes(std::size_t(script.PlotCount()) + 1, Undecided);
    for (bool done = false; !done;) {
        const int grain = script.Random(7, "Continental Grain roll - LUA Pangea") < 4 ? 1 : 2;
        const int riftGrain = script.Random(3, "Rift Grain roll - LUA Pangea");
        const auto continents = CreateContinents(script, grain, riftGrain);
        const int waterThreshold = continents->HeightFromPercent(waterPercent);

        int landPlots = 0;
        for (int x = 0; x < script.rules.width; ++x) {
            for (int y = 0; y < script.rules.height; ++y) {
                const int plot = script.Index(x, y);
                const bool ocean = continents->Height(x, y) <= waterThreshold;
                plotTypes[std::size_t(plot)] = ocean ? Ocean : Land;
                // Temporary terrain, to find the areas.
                game.SetTerrain(plot, ocean ? script.terrain.ocean : script.terrain.desert);
                if (!ocean) ++landPlots;
            }
        }
        game.RecalculateAreas();
        done = game.BiggestLandArea().plotCount >= landPlots * 0.84;
    }

    ApplyTectonics(script, plotTypes, worldAge, 4, 10, 1);

    // The script then means to move the land toward one pole. It compares an
    // area with an area ID, never finds the continent and moves nothing.
    script.Random(2, "Shift direction - LUA Pangaea");
    return plotTypes;
}

void GenerateMap(Script& script) {
    Game& game = script.game;
    const Rules& rules = script.rules;
    const auto& configuration = rules.configuration;

    std::optional<int> temperature = configuration.temperature;
    if (temperature == 4) temperature = 1 + script.Random(3, "Random Temperature- Lua");
    int worldAge;
    switch (configuration.worldAge.value_or(0)) {
    case 1: worldAge = 5; break;
    case 2: worldAge = 3; break;
    case 3: worldAge = 2; break;
    default: worldAge = 2 + script.Random(4, "Random World Age - Lua"); break;
    }

    PlotTypes plotTypes = GeneratePlotTypes(script, worldAge);
    TerrainTypes terrainTypes = GenerateTerrainTypes(script, plotTypes, temperature);
    ApplyBaseTerrain(script, plotTypes, terrainTypes);

    game.RecalculateAreas();
    game.AnalyzeChokepoints();
    game.StampContinents();
    AddTerrainFromContinents(script, plotTypes, terrainTypes, worldAge, ContinentBoundaryPlotCount(script));
    game.RecalculateAreas();

    if (rules.mapSize < 0 || std::size_t(rules.mapSize) >= rules.maps.size())
        throw ScriptError{"the map size has no Maps row"};
    const auto& size = rules.maps[std::size_t(rules.mapSize)];
    AddRivers(script);
    AddLakes(script, (size.continents * 3 + 1) / 2);

    std::optional<int> rainfall = configuration.rainfall;
    if (rainfall == 4) rainfall = 1 + script.Random(3, "Random Rainfall - Lua");
    FeatureGenerator features(script, rainfall);
    features.AddFeatures(true);
    game.AnalyzeChokepoints();
    AddCliffs(script, plotTypes);
    PlaceNaturalWonders(script, size.naturalWonders);
    features.AddFeaturesFromContinents();
    MarkCoastalLowlands(script);

    const int start = configuration.start.value_or(2);
    ResourceArguments resources;
    resources.waterLuxuries = 2;
    resources.resources = configuration.resources;
    resources.startConfiguration = start;
    PlaceResources(script, resources);

    StartArguments starts;
    starts.majorFertility = 300;
    starts.minorFertility = 50;
    starts.minY = 15;
    starts.maxY = 15;
    starts.startConfiguration = start;
    starts.land = true;
    AssignStartingPlots(script, starts);

    AddGoodies(script);
}

} // namespace

bool GeneratePangaea(Game& game, const Rules& rules) {
    try {
        Script script(game, rules);
        GenerateMap(script);
        return true;
    } catch (const ScriptError&) {
        return false;
    }
}

bool IsPangaea(const wchar_t* path) {
    if (!path) return false;
    const wchar_t* name = path;
    for (const wchar_t* c = path; *c; ++c)
        if (*c == L'/' || *c == L'\\') name = c + 1;
    return std::wcscmp(name, L"Pangaea.lua") == 0;
}

} // namespace Host::Scripting::Maps
