#include "GameCore/Trade/Manager.hpp"
#include "PlotRows.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/TradeGraphStream.hpp"

#include <sstream>
#include <stdexcept>

namespace Simulation::Test {

void trade_manager_stream() {
    using namespace Simulation::Trade;
    auto check = [](bool ok, const char* label) {
        if (!ok) throw std::runtime_error(label);
    };
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::AI::ValueManager defs;
    defs.resources = PlotRows::resources({{0x92345678u, 500, "bonus"}, {0x82345678u, 501, "strategic"}});
    const std::uint32_t yields[] = {101, 102, 103, 104, 105, 106};
    GameCore::Trade::Manager manager{map};
    constexpr CityID from{0, 7}, to{1, 9};
    constexpr UnitID trader{0, 12};
    auto& graph = manager.graph;
    manager.next_id = 47;
    graph.next_id = 19;
    auto& edge = *graph.AddEdge(from, to);
    edge.AddNewPath({1, 3, 5});
    GameCore::Trade::Route route;
    route.Initialize(45, 120, trader, from, to, 6);
    route.SetResourceAttached(1, 3);
    route.AdjustOriginYieldAmount(2, -130);
    route.AdjustDestinationYieldAmount(3, 55);
    edge.AddNewRoute(route);
    edge.AdvancePathToNextPlot();
    auto& reverse = *graph.AddEdge(to, from);
    reverse.AddNewPath({5, 3, 1});
    const GameCore::Trade::Vertex plot(PlotCoord{20, 18});
    auto* stale = graph.AddEdge(plot, GameCore::Trade::Vertex(trader));
    check(graph.RemoveEdgeByID(stale->id), "remove last edge but keep its origin row");
    manager.temporary.push_back(route);
    std::ostringstream bytes;
    Serialization::OStream out{bytes, defs, yields};
    out << manager;
    const auto raw = bytes.str();
    manager.Reset();
    check(manager.CountTempRoutes() == 1, "reset leaves temporary previews to DoTurn");
    manager.DoTurn();
    std::swap(defs.resources[0], defs.resources[1]);
    const std::uint32_t reordered[] = {101, 102, 104, 103, 105, 106};
    // The graph commits before the trailing manager counter.
    for (auto length : {raw.size() / 2, raw.size() - 1}) {
        manager.next_id = -8;
        std::istringstream short_read(raw.substr(0, length));
        Serialization::IStream partial{short_read, defs, reordered};
        try {
            partial >> manager;
            throw std::logic_error("truncated manager succeeded");
        } catch (const std::runtime_error&) {
            check(short_read.fail() && graph.Validate() && graph.next_id == 22 && manager.next_id == -8 &&
                  (length != raw.size() - 1 || graph.edges.size() == 2), "interrupted graph publication order");
        }
        manager.Reset();
    }
    std::istringstream full(raw + "!");
    Serialization::IStream input{full, defs, reordered};
    input >> manager;
    auto* restored = graph.EditEdge(19);
    check(full.get() == '!' && graph.Validate() && manager.next_id == 47 && graph.next_id == 22 &&
          graph.outgoing.size() == 3 && graph.outgoing.find(plot) != graph.outgoing.end() &&
          manager.m_syncArchive.GetID() == 0xbffff && manager.m_syncArchive.variables.front().value == &manager.next_id &&
          restored && restored == graph.GetEdge(from, to) && restored->graph == &graph &&
          restored->GetAutoArchive().GetID() == 0x13000dffffULL &&
          graph.EditEdge(20) == graph.GetEdge(to, from) && !graph.HasRoute(to, from) &&
          restored->route.resource == 0 && restored->route.resource_amount == 3 &&
          restored->route.GetOriginYieldBonus(3) == -130 && restored->route.GetDestinationYieldBonus(2) == 55 &&
          restored->AdvancePathToNextPlot() == 5, "live graph, counters, remapped route and independent keys");
    check(!manager.CountTempRoutes(), "loading never recreates transient route previews");
    restored->GetAutoArchive().NotifyDeltaDesync(8);
    check(graph.Validate() && graph.HasRoute(from, to, trader) &&
          graph.AddEdge(from, CityID{2, 12})->id == 22, "restored edge participates in desync and allocation");
    manager.Reset();
    full.clear();
    full.seekg(0);
    input >> manager;
    check(full.get() == '!' && graph.Validate() && !graph.EditEdge(22) && graph.next_id == 22 &&
          graph.EditEdge(19)->cursor == 1 && graph.edges.size() == 2, "reload removes subsequent allocations");

    // Colliding keys have identical hashes after sign extension of their second word.
    const GameCore::Trade::Vertex first(UnitID{5, 0x80000001}), second(UnitID{9, 0x80000001});
    const GameCore::Trade::Vertex origin(from);
    auto* first_edge = graph.AddEdge(origin, first);
    auto* second_edge = graph.AddEdge(origin, second);
    first_edge->AddNewRoute(route);
    second_edge->AddNewRoute(route);
    int visited = 0;
    graph.IterateOutgoingRoutes(from, [&](const auto&) { ++visited; });
    check(visited == 1 && first.GetHash() == second.GetHash() && graph.RemoveEdgeByID(first_edge->id) &&
          graph.GetEdge(origin, second) == second_edge && graph.Validate(),
          "city visitor skips unit vertices and erase preserves the displaced key");
}

} // namespace Simulation::Test

// XP2 test 0x2c055e0 Manager::InitializeLogging
// XP2 test 0x2c06420 Manager::LogRouteStarted
// XP2 test 0x2c0bf90 Manager::LogRouteEnded
// XP2 test 0x2c0c740 Manager::LogEvent
