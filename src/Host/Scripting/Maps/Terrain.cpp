#include "Host/Scripting/Maps/Terrain.hpp"

#include <cmath>

namespace Host::Scripting::Maps {

namespace {

int ConvertToMountain(const Terrains& t, int type) {
    if (type == t.snow || type == t.snowHills) return t.snowMountain;
    if (type == t.tundra || type == t.tundraHills) return t.tundraMountain;
    if (type == t.desert || type == t.desertHills) return t.desertMountain;
    if (type == t.grass || type == t.grassHills) return t.grassMountain;
    if (type == t.plains || type == t.plainsHills) return t.plainsMountain;
    return type;
}

int ConvertToHills(const Terrains& t, int type) {
    if (type == t.snow || type == t.snowMountain) return t.snowHills;
    if (type == t.tundra || type == t.tundraMountain) return t.tundraHills;
    if (type == t.desert || type == t.desertMountain) return t.desertHills;
    if (type == t.grass || type == t.grassMountain) return t.grassHills;
    if (type == t.plains || type == t.plainsMountain) return t.plainsHills;
    return type;
}

// 0 at the equator to 1 at the poles, varied by the fractal.
double LatitudeAtPlot(const Script& script, Fractal& variation, int x, int y) {
    const double half = script.rules.height / 2.0;
    double latitude = std::abs(half - y) / half;
    latitude = latitude + (128 - variation.Height(x, y)) / (255.0 * 5.0);
    return latitude < 0 ? 0 : latitude > 1 ? 1 : latitude;
}

template<class Predicate>
bool AnyAdjacent(const Script& script, int plot, Predicate predicate) {
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script.Adjacent(plot, direction);
        if (adjacent != None && predicate(adjacent)) return true;
    }
    return false;
}

bool IsAdjacentToShallowWater(const Script& script, const TerrainTypes& terrainTypes, int plot) {
    return AnyAdjacent(script, plot, [&](int adjacent) {
        return terrainTypes[std::size_t(adjacent)] == script.terrain.coast;
    });
}

void RemoveCoastalMountains(Script& script, PlotTypes& plotTypes, const TerrainTypes& terrainTypes) {
    for (int x = 0; x < script.rules.width; ++x) {
        for (int y = 0; y < script.rules.height; ++y) {
            const int plot = script.Index(x, y);
            int& type = plotTypes[std::size_t(plot)];
            if (type == Mountain && IsAdjacentToShallowWater(script, terrainTypes, plot)) type = Hills;
        }
    }
    script.game.RecalculateAreas();
}

int NearbyVolcanoes(const Script& script, int plot, int range, const std::vector<int>& volcanoes) {
    int count = 0;
    for (const int volcano : volcanoes)
        if (script.game.Distance(plot, volcano) <= range) ++count;
    return count;
}

int AdjacentMountains(const Script& script, int plot) {
    int count = 0;
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script.Adjacent(plot, direction);
        if (adjacent != None && script.game.Is(adjacent, Is::Mountain)) ++count;
    }
    return count;
}

int AdjacentLakes(const Script& script, int plot) {
    const Game& game = script.game;
    int count = 0;
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script.Adjacent(plot, direction);
        if (adjacent == None) continue;
        if (game.Is(adjacent, Is::Lake)) {
            ++count;
        } else if (game.Is(adjacent, Is::NaturalWonder)) {
            const int feature = game.Get(adjacent, Value::Feature);
            if (feature != None && script.rules.features[std::size_t(feature)].lake) ++count;
        }
    }
    return count;
}

int CoastalLowlandScore(const Script& script, int plot) {
    const Game& game = script.game;
    const Features& f = script.feature;
    const auto isFloodplains = [&f](int feature) {
        return feature == f.floodplains || feature == f.floodplainsGrassland || feature == f.floodplainsPlains;
    };
    const int feature = game.Get(plot, Value::Feature);
    if (script.AdjacentVolcanoes(plot) > 0) return 0;
    if (AdjacentLakes(script, plot) > 0) return 0;
    if (feature == f.marsh) return 1000;
    if (isFloodplains(feature)) return 0;

    int score = 500;
    if (game.Is(plot, Is::River)) score += 200;
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script.Adjacent(plot, direction);
        if (adjacent == None) continue;
        const int adjacentFeature = game.Get(adjacent, Value::Feature);
        if (adjacentFeature == f.marsh || isFloodplains(adjacentFeature)) score += 50;
        if (game.Is(adjacent, Is::Hills) || game.Is(adjacent, Is::Mountain)) score -= 50;
        if (game.Is(adjacent, Is::Water)) {
            if (game.Is(adjacent, Is::NaturalWonder)) return 0;
            score += 50;
        }
    }
    return score;
}

} // namespace

void ApplyTectonics(Script& script, PlotTypes& plotTypes, int worldAge, int extraMountains,
                    int blendRidge, int blendFractal) {
    Game& game = script.game;
    const int width = script.rules.width;
    const int height = script.rules.height;
    const int flags = game.FractalFlags();

    double plateScale = 2.0;
    if (worldAge < 3) plateScale *= 0.75;
    else if (worldAge > 3) plateScale *= 1.5;
    const int plates = int(9 * plateScale);
    const int grain = 3;

    const auto hills = game.CreateFractal(width, height, grain, flags, nullptr, -1, -1);
    const auto mountains = game.CreateFractal(width, height, grain, flags, nullptr, -1, -1);
    hills->BuildRidges(plates, flags, blendRidge, blendFractal);
    mountains->BuildRidges(plates, flags, blendRidge, blendFractal);

    const int nearMountains = 91 - worldAge * 2 - extraMountains;
    const int hillsBottom1 = hills->HeightFromPercent(28 - worldAge);
    const int hillsTop1 = hills->HeightFromPercent(28 + worldAge);
    const int hillsBottom2 = hills->HeightFromPercent(72 - worldAge);
    const int hillsTop2 = hills->HeightFromPercent(72 + worldAge);
    const int hillsNearMountains = mountains->HeightFromPercent(nearMountains);
    const int mountainThreshold = mountains->HeightFromPercent(97 - worldAge - extraMountains);
    const int passThreshold = hills->HeightFromPercent(nearMountains);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            int& type = plotTypes[std::size_t(script.Index(x, y) + 1)];
            if (type == Ocean) continue;
            const int mountain = mountains->Height(x, y);
            const int hill = hills->Height(x, y);
            if (mountain >= mountainThreshold) {
                type = hill >= passThreshold ? Hills : Mountain;
            } else if (mountain >= hillsNearMountains) {
                type = Hills;
            } else {
                const bool hilly = (hill >= hillsBottom1 && hill <= hillsTop1)
                    || (hill >= hillsBottom2 && hill <= hillsTop2);
                type = hilly ? Hills : Land;
            }
        }
    }

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            const int plot = script.Index(x, y);
            int& type = plotTypes[std::size_t(plot + 1)];
            // The neighbors are looked up without the extra 1.
            const bool nearWater = type == Mountain && AnyAdjacent(script, plot, [&](int adjacent) {
                return plotTypes[std::size_t(adjacent)] == Ocean;
            });
            if (nearWater && script.Random(10, "Coastal Mountain Removal") < 9) type = Hills;
        }
    }
}

TerrainTypes GenerateTerrainTypes(Script& script, PlotTypes& plotTypes, std::optional<int> temperatureSetting) {
    Game& game = script.game;
    const Terrains& t = script.terrain;
    const int width = script.rules.width;
    const int height = script.rules.height;
    const int temperature = temperatureSetting.value_or(2);

    const double shift = 0.1;
    int desertPercent = 25;
    int plainsPercent = 50;
    double snowLatitude = 0.8;
    double tundraLatitude = 0.65;
    double grassLatitude = 0.1;
    const double desertBottomLatitude = 0.2;
    double desertTopLatitude = 0.5;
    if (temperature > 2.5) {
        desertPercent -= 16;
        tundraLatitude -= shift * 1.5;
        plainsPercent += 6;
        desertTopLatitude -= shift;
        grassLatitude -= shift * 0.5;
    } else if (temperature < 1.5) {
        desertPercent += 16;
        snowLatitude += shift * 0.5;
        tundraLatitude += shift;
        desertTopLatitude += shift;
        grassLatitude -= shift * 0.5;
        plainsPercent += 6;
    }

    const int flags = game.FractalFlags();
    const auto create = [&] { return game.CreateFractal(width, height, 3, flags, nullptr, -1, -1); };
    const auto deserts = create();
    const int desertTop = deserts->HeightFromPercent(100);
    const int desertBottom = deserts->HeightFromPercent(100 - desertPercent);
    const auto plains = create();
    const int plainsTop = plains->HeightFromPercent(100);
    const int plainsBottom = plains->HeightFromPercent(100 - plainsPercent);
    const auto variation = create();

    TerrainTypes terrainTypes(plotTypes.size(), None);
    for (int plot = 0; plot < script.PlotCount(); ++plot) {
        if (plotTypes[std::size_t(plot)] != Ocean) continue;
        const bool coastal = AnyAdjacent(script, plot, [&](int adjacent) {
            return plotTypes[std::size_t(adjacent)] != Ocean;
        });
        terrainTypes[std::size_t(plot)] = coastal ? t.coast : t.ocean;
    }

    RemoveCoastalMountains(script, plotTypes, terrainTypes);

    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            const auto plot = std::size_t(script.Index(x, y));
            if (plotTypes[plot] == Ocean) continue;
            const bool mountain = plotTypes[plot] == Mountain;
            const double latitude = LatitudeAtPlot(script, *variation, x, y);
            int& terrain = terrainTypes[plot];
            terrain = mountain ? t.grassMountain : t.grass;
            if (latitude >= snowLatitude) {
                terrain = mountain ? t.snowMountain : t.snow;
            } else if (latitude >= tundraLatitude) {
                terrain = mountain ? t.tundraMountain : t.tundra;
            } else if (latitude >= grassLatitude) {
                const int desert = deserts->Height(x, y);
                const int plain = plains->Height(x, y);
                if (desert >= desertBottom && desert <= desertTop
                    && latitude >= desertBottomLatitude && latitude < desertTopLatitude) {
                    terrain = mountain ? t.desertMountain : t.desert;
                } else if (plain >= plainsBottom && plain <= plainsTop) {
                    terrain = mountain ? t.plainsMountain : t.plains;
                }
            }
        }
    }

    // Widen the coasts.
    for (int pass = 0; pass < 3; ++pass) {
        std::vector<int> shallows;
        for (int x = 0; x < width; ++x) {
            for (int y = 0; y < height; ++y) {
                const int plot = script.Index(x, y);
                if (terrainTypes[std::size_t(plot)] == t.ocean
                    && IsAdjacentToShallowWater(script, terrainTypes, plot)
                    && script.Random(4, "add shallows") == 0)
                    shallows.push_back(plot);
            }
        }
        for (const int plot : shallows) terrainTypes[std::size_t(plot)] = t.coast;
    }
    return terrainTypes;
}

void ApplyBaseTerrain(Script& script, const PlotTypes& plotTypes, TerrainTypes& terrainTypes) {
    for (int plot = 0; plot < script.PlotCount(); ++plot) {
        int& terrain = terrainTypes[std::size_t(plot)];
        if (plotTypes[std::size_t(plot)] == Hills) ++terrain;
        script.game.SetTerrain(plot, terrain);
    }
}

int ContinentBoundaryPlotCount(const Script& script) {
    int count = 0;
    for (int plot = 0; plot < script.PlotCount(); ++plot)
        if (script.game.FindSecondContinent(plot, 3)) ++count;
    return count;
}

void AddTerrainFromContinents(Script& script, const PlotTypes& plotTypes,
                              const TerrainTypes& terrainTypes, int worldAge, int boundaryPlots) {
    Game& game = script.game;
    const int width = script.rules.width;
    const int height = script.rules.height;
    // By distance from the boundary.
    const int mountainPercents[] = {42, 24, 6};
    const int hillPercents[] = {50, 40, 30};
    static const char* const volcanoRolls[] = {
        "Volcano on boundary", "Volcano 1 from boundary", "Volcano 2 from boundary"};

    // The mountains away from any boundary, by continent.
    IntegerKeys continents;
    std::vector<std::optional<std::vector<int>>> lonelyMountains;
    for (const int continent : game.ContinentsInUse()) {
        continents.Insert(continent);
        if (std::size_t(continent) >= lonelyMountains.size()) lonelyMountains.resize(std::size_t(continent) + 1);
        lonelyMountains[std::size_t(continent)].emplace();
    }
    std::vector<int> volcanoes;

    int landPlots = 0;
    for (int plot = 0; plot < script.PlotCount(); ++plot)
        if (plotTypes[std::size_t(plot)] != Ocean) ++landPlots;

    const int divisor = worldAge < 8 ? 8 - worldAge : 8;
    double desiredVolcanoes = double(landPlots) / (divisor * 50);
    const double desiredNearBoundaries = desiredVolcanoes * 2 / 3;
    if (desiredNearBoundaries > 0) {
        const double plotsPerVolcano = boundaryPlots / desiredNearBoundaries;
        const double volcanoOdds[] = {plotsPerVolcano * .7, plotsPerVolcano, plotsPerVolcano * 1.5};
        for (int x = 0; x < width; ++x) {
            for (int y = 0; y < height; ++y) {
                const int plot = script.Index(x, y);
                const int type = plotTypes[std::size_t(plot)];
                if (type == Ocean) continue;

                int distance = None;
                bool volcano = false;
                const int adjacentMountains = AdjacentMountains(script, plot);
                if (adjacentMountains != 6 && NearbyVolcanoes(script, plot, 3, volcanoes) == 0) {
                    for (int range = 1; range <= 3 && distance == None; ++range)
                        if (game.FindSecondContinent(plot, range)) distance = range;
                    if (distance != None) {
                        volcano = script.Random(volcanoOdds[distance - 1], volcanoRolls[distance - 1]) == 0;
                    } else if (type == Mountain
                               && (adjacentMountains == 0 || (adjacentMountains > 1 && adjacentMountains < 4))) {
                        const int continent = game.Get(plot, Value::Continent);
                        if (continent < 0 || std::size_t(continent) >= lonelyMountains.size()
                            || !lonelyMountains[std::size_t(continent)])
                            throw ScriptError{"a mountain is on no continent in use"};
                        lonelyMountains[std::size_t(continent)]->push_back(plot);
                    }
                }

                const int terrain = terrainTypes[std::size_t(plot)];
                if (volcano) {
                    game.SetTerrain(plot, ConvertToMountain(script.terrain, terrain));
                    game.SetFeature(plot, script.feature.volcano);
                    volcanoes.push_back(plot);
                } else if (distance != None) {
                    double mountainChance = mountainPercents[distance - 1];
                    if (script.AdjacentVolcanoes(plot) > 0) mountainChance = mountainChance / 2;
                    if (script.Random(100, "Mountain near boundary") < mountainChance)
                        game.SetTerrain(plot, ConvertToMountain(script.terrain, terrain));
                    else if (script.Random(100, "Hill near boundary") < hillPercents[distance - 1])
                        game.SetTerrain(plot, ConvertToHills(script.terrain, terrain));
                }
            }
        }
    }

    if (script.rules.megadisasters) desiredVolcanoes = desiredVolcanoes * 2 + 2;
    const double lonelyVolcanoes = desiredVolcanoes - double(volcanoes.size());
    const std::vector<int> order = continents.InOrder();
    double totalMountains = 0;
    for (const int continent : order) totalMountains += double(lonelyMountains[std::size_t(continent)]->size());
    if (totalMountains <= 0 || lonelyVolcanoes <= 0) return;

    for (const int continent : order) {
        const auto& mountains = *lonelyMountains[std::size_t(continent)];
        const double desired = lonelyVolcanoes * double(mountains.size()) / totalMountains;
        if (desired <= 0) continue;
        int placed = 0;
        for (const int plot : script.Shuffled(mountains)) {
            if (NearbyVolcanoes(script, plot, 4, volcanoes) != 0) continue;
            game.SetFeature(plot, script.feature.volcano);
            volcanoes.push_back(plot);
            if (++placed >= desired) break;
        }
    }
}

void AddCliffs(Script& script, const PlotTypes& plotTypes) {
    const Game& game = script.game;
    // IsAdjacentToRiver looks up its own plot through two undefined globals,
    // which reads the first plot of the map.
    const auto isAdjacentToRiver = [&](int plot) {
        return game.Is(0, Is::River)
            || AnyAdjacent(script, plot, [&](int adjacent) { return game.Is(adjacent, Is::River); });
    };
    for (int x = 0; x < script.rules.width; ++x) {
        for (int y = 0; y < script.rules.height; ++y) {
            const int plot = script.Index(x, y);
            if (plotTypes[std::size_t(plot)] != Hills || !script.AdjacentToSaltWater(plot)
                || script.IsAdjacentToIce(plot) || isAdjacentToRiver(plot))
                continue;
            const Area area = game.AreaOf(plot);
            if (area.plotCount > 1 && !area.hasNoFlatCoast) script.CliffWaterEdges(plot);
        }
    }
}

void MarkCoastalLowlands(Script& script) {
    const Game& game = script.game;
    std::vector<Script::ScoredPlot> tiles;
    for (int plot = 0; plot < script.PlotCount(); ++plot) {
        if (!game.Is(plot, Is::CoastalLand) || game.Is(plot, Is::Hills) || game.Is(plot, Is::Mountain)
            || game.Is(plot, Is::NaturalWonder))
            continue;
        const int score = CoastalLowlandScore(script, plot);
        if (score > 0) tiles.push_back({plot, double(score)});
    }

    const double toMark = std::floor(double(tiles.size()) * script.rules.parameters.coastalLowlandsPercent / 100);
    if (toMark <= 0) return;
    Script::SortByScore(tiles);
    if (toMark > double(tiles.size())) throw ScriptError{"more lowlands to mark than tiles"};
    for (int tile = 1; tile <= toMark; ++tile) {
        const int elevation = tile <= toMark / 3 ? 0 : tile <= toMark * 2 / 3 ? 1 : 2;
        script.game.AddCoastalLowland(tiles[std::size_t(tile - 1)].plot, elevation);
    }
}

} // namespace Host::Scripting::Maps
