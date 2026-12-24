#pragma once

// MapEnums.lua and the parts of MapUtilities.lua used by several scripts.

#include "Host/Scripting/Maps/Game.hpp"
#include "Host/Scripting/Maps/HavokScript.hpp"

namespace Host::Scripting::Maps {

// The plot types the scripts keep before terrain exists. Undecided is nil.
enum PlotType { Undecided = -2, Mountain = 0, Hills = 1, Land = 2, Ocean = 3 };

using PlotTypes = std::vector<int>;
using TerrainTypes = std::vector<int>;

struct Terrains {
    int grass, grassHills, grassMountain;
    int plains, plainsHills, plainsMountain;
    int desert, desertHills, desertMountain;
    int tundra, tundraHills, tundraMountain;
    int snow, snowHills, snowMountain;
    int coast, ocean;
};

struct Features {
    int floodplains, floodplainsGrassland, floodplainsPlains;
    int ice, jungle, forest, oasis, marsh, reef;
    int geothermalFissure, volcano;
};

// The state shared by every script: the game, its rules and the named
// GameInfo indices.
struct Script {
    Script(Game& game, const Rules& rules);

    Game& game;
    const Rules& rules;
    const Terrains terrain;
    const Features feature;

    int PlotCount() const { return rules.width * rules.height; }
    int Index(int x, int y) const { return y * rules.width + x; }
    int X(int plot) const { return plot % rules.width; }
    int Y(int plot) const { return plot / rules.width; }
    int Adjacent(int plot, int direction) const { return game.Adjacent(X(plot), Y(plot), direction); }

    // GetRandomNumber truncates a fractional maximum.
    int Random(double maximum, const char* reason) { return game.Random(int(maximum), reason); }

    std::vector<int> Shuffled(std::vector<int> values);
    std::vector<double> Shuffled(std::vector<double> values);

    bool IsAdjacentToIce(int plot) const;
    // Whether a land plot touches water other than a lake.
    bool AdjacentToSaltWater(int plot) const;
    bool AdjacentToNaturalWonder(int plot) const;
    int AdjacentVolcanoes(int plot) const;
    // Puts cliffs on each edge of the plot that faces water.
    void CliffWaterEdges(int plot);
    // The highest score first.
    struct ScoredPlot {
        int plot;
        double score;
    };
    static void SortByScore(std::vector<ScoredPlot>& plots);
};

void AddGoodies(Script& script);

} // namespace Host::Scripting::Maps
