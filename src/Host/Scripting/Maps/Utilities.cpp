#include "Host/Scripting/Maps/Utilities.hpp"

namespace Host::Scripting::Maps {

namespace {

int FindTerrain(const Rules& rules, const char* type) {
    for (std::size_t i = 0; i < rules.terrains.size(); ++i)
        if (rules.terrains[i] == type) return int(i);
    return Missing;
}

int FindFeature(const Rules& rules, const char* type) {
    for (std::size_t i = 0; i < rules.features.size(); ++i)
        if (rules.features[i].type == type) return int(i);
    return Missing;
}

Terrains FindTerrains(const Rules& rules) {
    const auto find = [&rules](const char* type) { return FindTerrain(rules, type); };
    return {
        find("TERRAIN_GRASS"), find("TERRAIN_GRASS_HILLS"), find("TERRAIN_GRASS_MOUNTAIN"),
        find("TERRAIN_PLAINS"), find("TERRAIN_PLAINS_HILLS"), find("TERRAIN_PLAINS_MOUNTAIN"),
        find("TERRAIN_DESERT"), find("TERRAIN_DESERT_HILLS"), find("TERRAIN_DESERT_MOUNTAIN"),
        find("TERRAIN_TUNDRA"), find("TERRAIN_TUNDRA_HILLS"), find("TERRAIN_TUNDRA_MOUNTAIN"),
        find("TERRAIN_SNOW"), find("TERRAIN_SNOW_HILLS"), find("TERRAIN_SNOW_MOUNTAIN"),
        find("TERRAIN_COAST"), find("TERRAIN_OCEAN"),
    };
}

Features FindFeatures(const Rules& rules) {
    const auto find = [&rules](const char* type) { return FindFeature(rules, type); };
    return {
        find("FEATURE_FLOODPLAINS"), find("FEATURE_FLOODPLAINS_GRASSLAND"),
        find("FEATURE_FLOODPLAINS_PLAINS"),
        find("FEATURE_ICE"), find("FEATURE_JUNGLE"), find("FEATURE_FOREST"),
        find("FEATURE_OASIS"), find("FEATURE_MARSH"), find("FEATURE_REEF"),
        find("FEATURE_GEOTHERMAL_FISSURE"), find("FEATURE_VOLCANO"),
    };
}

template<class T>
std::vector<T> Shuffle(Game& game, std::vector<T> values) {
    std::vector<T> shuffled;
    shuffled.reserve(values.size());
    while (!values.empty()) {
        const int index = game.Random(int(values.size()), "Shuffling table entry - Lua");
        shuffled.push_back(values[std::size_t(index)]);
        values.erase(values.begin() + index);
    }
    return shuffled;
}

bool CanPlaceGoodyAt(const Script& script, const Rules::Improvement& row, int improvement, int plot) {
    const Game& game = script.game;
    if (game.Is(plot, Is::Water)) return false;
    if (!game.CanHaveImprovement(plot, improvement, None)) return false;
    if (game.Get(plot, Value::Improvement) != None) return false;
    if (game.Get(plot, Value::Resource) != None) return false;
    if (game.Is(plot, Is::Impassable) || game.Is(plot, Is::Mountain)) return false;

    if (!row.goodyRange) throw ScriptError{"GoodyRange is nil"};
    const int range = *row.goodyRange;
    const int x = script.X(plot);
    const int y = script.Y(plot);
    // The upper bounds exclude the range itself.
    for (int dx = -range; dx <= range - 1; ++dx) {
        for (int dy = -range; dy <= range - 1; ++dy) {
            const int other = game.PlotXYInRange(x, y, dx, dy, range);
            if (other != None && game.Get(other, Value::Improvement) == improvement) return false;
        }
    }
    for (int dx = -3; dx <= 3; ++dx) {
        for (int dy = -3; dy <= 3; ++dy) {
            const int other = game.PlotXYInRange(x, y, dx, dy, 4);
            if (other == None || !game.Is(other, Is::StartingPlot)) continue;
            for (int player = 0; player < game.EverAliveCount(); ++player)
                if (game.WasEverAlive(player) && game.StartingPlot(player) == other) return false;
        }
    }
    return true;
}

} // namespace

Script::Script(Game& game, const Rules& rules)
    : game(game), rules(rules), terrain(FindTerrains(rules)), feature(FindFeatures(rules)) {}

std::vector<int> Script::Shuffled(std::vector<int> values) { return Shuffle(game, std::move(values)); }

std::vector<double> Script::Shuffled(std::vector<double> values) { return Shuffle(game, std::move(values)); }

bool Script::IsAdjacentToIce(int plot) const {
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = Adjacent(plot, direction);
        if (adjacent != None && game.Get(adjacent, Value::Feature) == feature.ice) return true;
    }
    return false;
}

bool Script::AdjacentToSaltWater(int plot) const {
    if (game.Is(plot, Is::Water)) return false;
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = Adjacent(plot, direction);
        if (adjacent != None && game.Is(adjacent, Is::Water) && !game.Is(adjacent, Is::Lake)) return true;
    }
    return false;
}

bool Script::AdjacentToNaturalWonder(int plot) const {
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = Adjacent(plot, direction);
        if (adjacent != None && game.Is(adjacent, Is::NaturalWonder)) return true;
    }
    return false;
}

int Script::AdjacentVolcanoes(int plot) const {
    int count = 0;
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = Adjacent(plot, direction);
        if (adjacent != None && game.Get(adjacent, Value::Feature) == feature.volcano) ++count;
    }
    return count;
}

void Script::CliffWaterEdges(int plot) {
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = Adjacent(plot, direction);
        if (adjacent == None || !game.Is(adjacent, Is::Water)) continue;
        switch (direction) {
        case NorthEast: game.SetCliff(adjacent, Edge::NEOf); break;
        case East: game.SetCliff(plot, Edge::WOf); break;
        case SouthEast: game.SetCliff(plot, Edge::NWOf); break;
        case SouthWest: game.SetCliff(plot, Edge::NEOf); break;
        case West: game.SetCliff(adjacent, Edge::WOf); break;
        case NorthWest: game.SetCliff(adjacent, Edge::NWOf); break;
        }
    }
}

void Script::SortByScore(std::vector<ScoredPlot>& plots) {
    Sort(plots, [](const ScoredPlot& a, const ScoredPlot& b) { return a.score > b.score; });
}

void AddGoodies(Script& script) {
    Game& game = script.game;
    const Rules& rules = script.rules;
    if (rules.configuration.noGoodyHuts) return;

    int placed = 0;
    int tiles = 0;
    for (std::size_t improvement = 0; improvement < rules.improvements.size(); ++improvement) {
        const auto& row = rules.improvements[improvement];
        if (!row.goody || !row.tilesPerGoody) continue;
        for (int x = 0; x < rules.width; ++x) {
            for (int y = 0; y < rules.height; ++y) {
                const int plot = script.Index(x, y);
                if (CanPlaceGoodyAt(script, row, int(improvement), plot)
                    && (placed == 0 || *row.tilesPerGoody < double(tiles) / placed)
                    && script.Random(2, "Goody Hut - LUA Goody Hut") == 1) {
                    game.SetImprovement(plot, int(improvement), None);
                    ++placed;
                }
                ++tiles;
            }
        }
    }
}

} // namespace Host::Scripting::Maps
