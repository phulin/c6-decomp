#include "Host/Scripting/Maps/NaturalWonders.hpp"

#include <algorithm>

namespace Host::Scripting::Maps {

namespace {

// Finds the plots of a wonder whose shape Lua decides. Both the placement
// search and the placement itself use this.
class CustomPlacement {
public:
    CustomPlacement(const Script& script, int feature)
        : script_(script), game_(script.game), feature_(feature),
          placement_(script.rules.features[std::size_t(feature)].customPlacement) {}

    // The plots from this anchor, or nothing if the wonder does not fit.
    std::vector<int> Plots(int plot) const {
        if (!CanHave(plot)) return {};
        if (placement_ == "PLACEMENT_TORRES_DEL_PAINE" || placement_ == "PLACEMENT_YOSEMITE") {
            const int east = script_.Adjacent(plot, East);
            if (CanHave(east)) return {plot, east};
        } else if (placement_ == "PLACEMENT_CLIFFS_DOVER") {
            return Dover(plot);
        } else if (placement_ == "PLACEMENT_GIANTS_CAUSEWAY") {
            return GiantsCauseway(plot);
        } else if (placement_ == "PLACEMENT_RORAIMA") {
            return Roraima(plot);
        } else if (placement_ == "PLACEMENT_ZHANGYE_DANXIA") {
            return ZhangyeDanxia(plot);
        } else if (placement_ == "PLACEMENT_PIOPIOTAHI") {
            return Piopiotahi(plot);
        } else if (placement_ == "PLACEMENT_PAITITI") {
            const int southEast = script_.Adjacent(plot, SouthEast);
            const int southWest = script_.Adjacent(plot, SouthWest);
            if (CanHave(southEast) && CanHave(southWest)) return {plot, southEast, southWest};
        }
        return {};
    }

private:
    bool CanHave(int plot) const { return plot != None && game_.CanHaveFeature(plot, feature_, false); }

    // Indexing a missing plot is a Lua error.
    bool IsWater(int plot) const {
        if (plot == None) throw ScriptError{"attempt to index a nil plot"};
        return game_.Is(plot, Is::Water);
    }
    bool IsSea(int plot) const { return IsWater(plot) && !game_.Is(plot, Is::Lake); }

    std::vector<int> Dover(int plot) const {
        const int west = script_.Adjacent(plot, West);
        const int southWest = script_.Adjacent(plot, SouthWest);
        const int southEast = script_.Adjacent(plot, SouthEast);
        const int east = script_.Adjacent(plot, East);
        int second;
        // The first case tests the west plot for a lake twice and never the southwest one.
        if (west != None && southWest != None && IsSea(west) && IsWater(southWest)) {
            second = southEast;
        } else if (southWest != None && southEast != None && IsSea(southWest) && IsSea(southEast)) {
            second = east;
        } else if (southWest != None && east != None && IsSea(southEast) && IsSea(east)) {
            second = script_.Adjacent(plot, NorthEast);
        } else {
            return {};
        }
        if (!CanHave(second)) return {};
        return {plot, second};
    }

    std::vector<int> GiantsCauseway(int plot) const {
        if (IsWater(plot) || game_.Is(plot, Is::Hills)) return {};
        for (const int direction : {SouthWest, SouthEast, West, East, NorthWest, NorthEast}) {
            const int adjacent = script_.Adjacent(plot, direction);
            if (adjacent != None && IsSea(adjacent)) return {plot, adjacent};
        }
        return {};
    }

    std::vector<int> Roraima(int plot) const {
        for (int direction = 0; direction < DirectionCount; ++direction) {
            const int first = script_.Adjacent(plot, direction);
            if (!CanHave(first)) continue;
            const int second = script_.Adjacent(first, direction);
            if (!CanHave(second)) continue;
            const int third = script_.Adjacent(plot, (direction + 5) % DirectionCount);
            if (CanHave(third)) return {plot, first, second, third};
        }
        return {};
    }

    std::vector<int> ZhangyeDanxia(int plot) const {
        for (int direction = 0; direction < DirectionCount; ++direction) {
            const int first = script_.Adjacent(plot, direction);
            if (!CanHave(first)) continue;
            const int second = script_.Adjacent(first, direction);
            if (CanHave(second)) return {plot, first, second};
        }
        return {};
    }

    // A triangle of land, all of it surrounded by land, with sea behind the
    // side facing away from the anchor. The first pair of valid neighbors
    // decides, even if its water check fails.
    std::vector<int> Piopiotahi(int plot) const {
        int adjacent[DirectionCount];
        for (int direction = 0; direction < DirectionCount; ++direction) {
            adjacent[direction] = script_.Adjacent(plot, direction);
            if (adjacent[direction] == None) return {};
        }
        if (std::any_of(adjacent, adjacent + DirectionCount, [this](int other) { return IsWater(other); }))
            return {};

        struct Side {
            Direction first, second;
            // Each check is a direction from the first or the second plot.
            struct {
                bool fromSecond;
                Direction direction;
            } water[3];
        };
        static const Side sides[] = {
            {SouthEast, SouthWest, {{false, SouthEast}, {true, SouthEast}, {true, SouthWest}}},
            {East, SouthEast, {{false, East}, {true, East}, {true, SouthEast}}},
            {SouthWest, West, {{false, SouthWest}, {true, SouthWest}, {true, West}}},
            {West, NorthWest, {{false, West}, {true, West}, {true, NorthWest}}},
            {NorthEast, East, {{false, NorthEast}, {true, NorthEast}, {true, East}}},
            {NorthWest, NorthEast, {{false, NorthWest}, {true, NorthWest}, {true, NorthEast}}},
        };
        for (const Side& side : sides) {
            const int first = adjacent[side.first];
            const int second = adjacent[side.second];
            if (!CanHave(first) || !CanHave(second)) continue;
            int water[3];
            for (int i = 0; i < 3; ++i)
                water[i] = script_.Adjacent(side.water[i].fromSecond ? second : first, side.water[i].direction);
            // Only the first side indexes its last two plots without a check.
            const bool checked = &side != sides;
            if (water[0] == None || (checked && (water[1] == None || water[2] == None))) return {};
            if (!IsWater(water[0]) || !IsWater(water[1]) || !IsWater(water[2])) return {};
            return {plot, first, second};
        }
        return {};
    }

    const Script& script_;
    const Game& game_;
    const int feature_;
    const std::string& placement_;
};

// Flattens the hills or mountains under a wonder.
void ResetTerrain(Script& script, int plot) {
    const Terrains& t = script.terrain;
    const int terrain = script.game.Get(plot, Value::Terrain);
    const int groups[][3] = {
        {t.snow, t.snowHills, t.snowMountain},
        {t.desert, t.desertHills, t.desertMountain},
        {t.plains, t.plainsHills, t.plainsMountain},
        {t.grass, t.grassHills, t.grassMountain},
        {t.tundra, t.tundraHills, t.tundraMountain},
    };
    for (const auto& group : groups) {
        if (terrain == group[1] || terrain == group[2]) {
            script.game.SetTerrain(plot, group[0]);
            return;
        }
    }
}

void ScorePlots(Script& script, std::vector<Script::ScoredPlot>& plots, const std::vector<int>& placed) {
    for (auto& row : plots) {
        int closest = 1000000;
        for (const int wonder : placed) closest = std::min(closest, script.game.Distance(row.plot, wonder));
        const int distanceScore = closest <= 10 ? closest * 100 : 1000 + (closest - 10);
        row.score = distanceScore + script.Random(100, "Natural Wonder Placement Score Adjust");
    }
}

void Place(Script& script, int plot, int feature) {
    Game& game = script.game;
    if (script.rules.features[std::size_t(feature)].customPlacement.empty()) {
        game.SetFeature(plot, feature);
        ResetTerrain(script, plot);
        for (int dx = -2; dx <= 2; ++dx) {
            for (int dy = -2; dy <= 2; ++dy) {
                const int other = game.PlotXY(script.X(plot), script.Y(plot), dx, dy);
                if (other != None && game.Is(other, Is::NaturalWonder)) ResetTerrain(script, other);
            }
        }
        return;
    }
    const std::vector<int> plots = CustomPlacement(script, feature).Plots(plot);
    if (plots.empty()) return;
    game.SetMultiPlotFeature(plots, feature);
    for (const int part : plots) {
        script.CliffWaterEdges(part);
        ResetTerrain(script, part);
    }
}

} // namespace

void PlaceNaturalWonders(Script& script, int count) {
    Game& game = script.game;
    struct Wonder {
        int feature;
        std::vector<Script::ScoredPlot> plots;
    };
    std::vector<Wonder> wonders;
    const auto& excluded = script.rules.configuration.excludedNaturalWonders;
    for (std::size_t i = 0; i < script.rules.features.size(); ++i) {
        const auto& row = script.rules.features[i];
        if (row.naturalWonder && std::find(excluded.begin(), excluded.end(), row.type) == excluded.end())
            wonders.push_back({int(i), {}});
    }

    for (Wonder& wonder : wonders) {
        const bool custom = !script.rules.features[std::size_t(wonder.feature)].customPlacement.empty();
        const CustomPlacement placement(script, wonder.feature);
        for (int plot = 0; plot < script.PlotCount(); ++plot) {
            if (custom ? !placement.Plots(plot).empty() : game.CanHaveFeature(plot, wonder.feature, true))
                wonder.plots.push_back({plot, 1});
        }
    }

    struct Selection {
        Wonder* wonder;
        int score;
    };
    std::vector<Selection> selections;
    for (Wonder& wonder : wonders)
        if (!wonder.plots.empty())
            selections.push_back({&wonder, script.Random(100, "Natural Wonder Selection Roll")});
    Sort(selections, [](const Selection& a, const Selection& b) { return a.score > b.score; });

    std::vector<int> placed;
    for (const Selection& selection : selections) {
        if (int(placed.size()) >= count) break;
        Wonder& wonder = *selection.wonder;
        ScorePlots(script, wonder.plots, placed);
        Script::SortByScore(wonder.plots);
        const int plot = wonder.plots.front().plot;
        if (!game.CanHaveFeature(plot, wonder.feature, false)) continue;
        Place(script, plot, wonder.feature);
        placed.push_back(plot);
    }
}

} // namespace Host::Scripting::Maps
