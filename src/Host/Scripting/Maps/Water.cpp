#include "Host/Scripting/Maps/Water.hpp"

#include <limits>
#include <map>

namespace Host::Scripting::Maps {

namespace {

constexpr int NoFlow = -1;

int Opposite(int flow) { return (flow + 3) % FlowCount; }
int TurnRight(int flow) { return (flow + 1) % FlowCount; }
int TurnLeft(int flow) { return (flow + 5) % FlowCount; }

int Elevation(const Game& game, int plot) {
    if (game.Is(plot, Is::Mountain)) return 4;
    if (game.Is(plot, Is::Hills)) return 3;
    return game.Is(plot, Is::Water) ? 1 : 2;
}

class Rivers {
public:
    explicit Rivers(Script& script) : script_(script), game_(script.game) {}

    void Start(int plot) { Flow(plot, NoFlow, NoFlow, nextRiver_++); }

private:
    // Adds the edge a river runs along from this corner, then picks the next.
    // The first call has no edge yet and only picks a direction.
    void Flow(int start, int flow, int originalFlow, int river) {
        const auto known = rivers_.find(start);
        if (known != rivers_.end() && known->second != river && originalFlow == NoFlow) return;

        const int plot = AddEdge(start, flow, river);
        if (plot == None || game_.Is(plot, Is::Water)) return;

        const int next = ChooseFlow(plot, flow, originalFlow);
        if (next != NoFlow) {
            Flow(plot, next, originalFlow == NoFlow ? next : originalFlow, river);
        } else if (originalFlow == FlowNorthEast) {
            game_.SetRiver(plot, Edge::NWOf, FlowNorthEast, river);
            game_.SetRiver(plot, Edge::WOf, FlowNorth, river);
        }
    }

    // Returns the plot whose corner the river has reached, or None if it ends.
    int AddEdge(int start, int flow, int river) {
        const auto is = [this](int plot, Is property) { return game_.Is(plot, property); };
        int plot = start;
        switch (flow) {
        case FlowNorth:
            Mark(plot, Edge::WOf, flow, river);
            plot = script_.Adjacent(plot, NorthEast);
            if (Ends(plot) || is(plot, Is::NEOfRiver) || is(plot, Is::NWOfRiver)) return None;
            return plot;
        case FlowNorthEast: {
            Mark(plot, Edge::NWOf, flow, river);
            const int adjacent = script_.Adjacent(plot, East);
            if (Ends(adjacent) || is(plot, Is::WOfRiver) || is(adjacent, Is::NEOfRiver)) return None;
            return plot;
        }
        case FlowSouthEast: {
            plot = script_.Adjacent(start, East);
            if (plot == None) return None;
            Mark(plot, Edge::NEOf, flow, river);
            if (Ends(script_.Adjacent(plot, SouthEast)) || is(plot, Is::NWOfRiver)) return None;
            const int adjacent = script_.Adjacent(plot, SouthWest);
            if (adjacent == None || is(adjacent, Is::WOfRiver)) return None;
            return plot;
        }
        case FlowSouth: {
            plot = script_.Adjacent(start, SouthWest);
            if (plot == None) return None;
            Mark(plot, Edge::WOf, flow, river);
            if (Ends(script_.Adjacent(plot, SouthEast)) || is(plot, Is::NWOfRiver)) return None;
            const int adjacent = script_.Adjacent(plot, East);
            if (adjacent == None || is(adjacent, Is::NEOfRiver)) return None;
            return plot;
        }
        case FlowSouthWest: {
            Mark(plot, Edge::NWOf, flow, river);
            const int adjacent = script_.Adjacent(plot, SouthWest);
            if (Ends(adjacent) || is(adjacent, Is::WOfRiver) || is(plot, Is::NEOfRiver)) return None;
            return plot;
        }
        case FlowNorthWest:
            Mark(plot, Edge::NEOf, flow, river);
            plot = script_.Adjacent(plot, West);
            if (Ends(plot) || is(plot, Is::NWOfRiver) || is(plot, Is::WOfRiver)) return None;
            return plot;
        default:
            return plot;
        }
    }

    bool Ends(int plot) const { return plot == None || game_.Is(plot, Is::Water); }

    void Mark(int plot, Edge edge, int flow, int river) {
        rivers_[plot] = river;
        game_.SetRiver(plot, edge, flow, river);
    }

    // The lowest neighbor the river can turn toward without doubling back.
    int ChooseFlow(int plot, int flow, int originalFlow) {
        // Going north looks northwest, the same plot as going northwest.
        static const int directions[FlowCount] = {
            NorthWest, NorthEast, East, SouthWest, West, NorthWest};
        int best = NoFlow;
        double bestValue = std::numeric_limits<double>::infinity();
        for (int candidate = 0; candidate < FlowCount; ++candidate) {
            if (Opposite(candidate) == originalFlow) continue;
            if (flow != NoFlow && candidate != TurnRight(flow) && candidate != TurnLeft(flow)) continue;
            const int adjacent = script_.Adjacent(plot, directions[candidate]);
            if (adjacent == None) continue;
            double value = RiverValue(adjacent);
            if (candidate == originalFlow) value = value * 11 / 12;
            if (value < bestValue) {
                bestValue = value;
                best = candidate;
            }
        }
        return best;
    }

    int RiverValue(int plot) {
        if (game_.Is(plot, Is::NWOfCliff) || game_.Is(plot, Is::WOfCliff) || game_.Is(plot, Is::NEOfCliff))
            return -1;
        if (game_.Is(plot, Is::NaturalWonder) || script_.AdjacentToNaturalWonder(plot)) return -1;
        int sum = Elevation(game_, plot) * 20;
        for (int direction = 0; direction < DirectionCount; ++direction) {
            const int adjacent = script_.Adjacent(plot, direction);
            if (adjacent == None) {
                sum += 40;
                continue;
            }
            sum += Elevation(game_, adjacent);
            if (game_.Get(adjacent, Value::Terrain) == script_.terrain.desert) sum += 4;
        }
        return sum + script_.Random(10, "River Rand");
    }

    Script& script_;
    Game& game_;
    int nextRiver_ = 0;
    // The last river to run along each plot.
    std::map<int, int> rivers_;
};

// Whether a pass over the map starts a river at this land plot.
bool PassesCondition(Script& script, int pass, int plot) {
    const Game& game = script.game;
    const auto isHigh = [&] { return game.Is(plot, Is::Hills) || game.Is(plot, Is::Mountain); };
    const auto hasFewRivers = [&] {
        const Area area = game.AreaOf(plot);
        return area.riverEdgeCount < double(area.plotCount) / script.rules.parameters.riverPlotsPerEdge + 1;
    };
    switch (pass) {
    case 0: return isHigh();
    case 1: return !game.Is(plot, Is::CoastalLand) && script.Random(8, "MapGenerator AddRivers") == 0;
    case 2: return isHigh() && hasFewRivers();
    default: return hasFewRivers();
    }
}

bool CanBeLake(const Script& script, int plot) {
    const Game& game = script.game;
    return !game.Is(plot, Is::Water) && !game.Is(plot, Is::CoastalLand) && !game.Is(plot, Is::River)
        && !game.Is(plot, Is::RiverAdjacent) && game.Get(plot, Value::Feature) != script.feature.volcano
        && !script.AdjacentToNaturalWonder(plot);
}

// Spreads a lake to the plots around it. Returns whether it became large.
bool AddMoreLake(Script& script, int plot) {
    std::vector<int> lakes;
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script.Adjacent(plot, direction);
        if (adjacent != None && CanBeLake(script, adjacent)
            && script.Random(4 + double(lakes.size()), "MapGenerator AddLakes") < 3)
            lakes.push_back(adjacent);
    }
    for (const int lake : lakes) script.game.SetTerrain(lake, script.terrain.coast);
    return lakes.size() > 2;
}

} // namespace

void AddRivers(Script& script) {
    const Game& game = script.game;
    Rivers rivers(script);
    for (int pass = 0; pass < 4; ++pass) {
        // The later passes halve both ranges, and the calls truncate them.
        const int sourceRange = script.rules.parameters.riverSourceRange / (pass < 2 ? 1 : 2);
        const int seaRange = pass < 2 ? 3 : 1;
        for (int plot = 0; plot < script.PlotCount(); ++plot) {
            if (game.Is(plot, Is::Water) || !PassesCondition(script, pass, plot)
                || game.Is(plot, Is::NaturalWonder) || script.AdjacentToNaturalWonder(plot)
                || game.FindWater(plot, sourceRange, true) || game.FindWater(plot, seaRange, false))
                continue;
            const int corner = game.InlandCorner(plot);
            if (corner != None) rivers.Start(corner);
        }
    }
}

void AddLakes(Script& script, int largeLakes) {
    int lakes = 0;
    int largeLakesAdded = 0;
    for (int plot = 0; plot < script.PlotCount(); ++plot) {
        if (!CanBeLake(script, plot)
            || script.Random(script.rules.parameters.lakePlotRandom, "MapGenerator AddLakes") != 0)
            continue;
        ++lakes;
        if (largeLakes > largeLakesAdded && AddMoreLake(script, plot)) ++largeLakesAdded;
        script.game.SetTerrain(plot, script.terrain.coast);
    }
    if (lakes > 0) script.game.RecalculateAreas();
}

} // namespace Host::Scripting::Maps
