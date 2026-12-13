#include "c6/yield_monitor.hpp"
#include "c6/plot_yield.hpp"
#include "c6/turn.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::yield_monitor;
namespace py = c6::plot_yield;
using Key = Instance::TradeYieldsKey;
constexpr CityID home{0, 9}, foreign{1, 7}, other{1, 12};
constexpr Hash plot = 0x1f943311, all = 0x8fef0d8e, route = 0x14deda5a;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture {
    c6::Map map{4, 3, false, false};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules terrain{map, defs};
    c6::trade::Manager routes{map};
    c6::Processor turns;
    Context game{{terrain, routes, turns}};
    Instance& monitor = EditInstance(game);
    std::vector<Hash> reports;
    std::vector<c6::PlotCoord> locations;
    std::vector<Key> endpoints;

    Fixture() {
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        defs.terrains = {{123}};
        defs.terrain_changes = {{123, {py::food, 2}}, {123, {py::production, 3}}};
        terrain.plots[2].terrain = 0;
        for (int id : {0, 1}) routes.players[id].Initialize(id, true, {6, 0, 0});
        routes.cities = {{home, 0}, {foreign, 1}, {other, 2}};
        routes.players[0].rates[1].flat = 257;
        routes.cities[1].rates[2].receive_foreign = 33;
        monitor.report_plot = [this](Hash h, c6::PlotCoord location) {
            reports.push_back(h);
            locations.push_back(location);
        };
        monitor.report_all = [this](Hash h) { reports.push_back(h); };
        monitor.report_trade = [this](Hash h, CityID from, CityID to) {
            reports.push_back(h);
            endpoints.emplace_back(from, to);
        };
    }

    const c6::trade::Route& add(CityID to = foreign) {
        c6::trade::Route r;
        r.Initialize(10, 1, {0, 4}, home, to, 6);
        routes.graph.AddPath(home, to, {0, to == foreign ? 1 : 2});
        routes.graph.AddRoute(home, to, r);
        return *routes.GetRoute(home, to);
    }

    void change() {
        ++terrain.features.changes.try_emplace(2, 6, 0).first->second[0];
        ++routes.players[0].rates[1].flat;
        reports.clear();
    }
};

void setup() {
    Fixture f;
    auto& m = f.monitor;
    check(&EditInstance(f.game) == &f.game.monitor, "mutable per-game monitor");
    f.add();
    m.Initialize();
    check(m.plot_yields.size() == 12 && m.plot_yields[2][1] == 3 &&
          m.trade_yields.size() == 1 && m.bindings.size() == 4 && f.reports.empty(),
          "initialize both baselines without reporting");
    m.Uninitialize();
    check(m.plot_yields.empty() && m.trade_yields.size() == 1 && m.bindings.size() == 4,
          "only plot cache cleared");
}

void plots() {
    Fixture f;
    auto& m = f.monitor;
    py::Player player;
    player.unlocked = {false};
    f.terrain.players.slots[0] = {0, &player};
    f.defs.resources = {{456, 789, "bonus"}};
    f.defs.conditions = {py::Condition{456, true}};
    f.defs.resources[0].changes = {py::Change{1, 5}};
    f.terrain.plots[2].resource = 0;
    f.turns.local_observer = 0;
    m.plot_yields.resize(20, {99});
    m.InitializePlotYields();
    check(m.plot_yields.size() == 12 && m.plot_yields[2] == std::vector<int>{2, 3, 0, 0, 0, 0}
          && m.plot_yields[0] == std::vector<int>(6), "reset each row and query observing player");
    f.turns.local_observer = 1000;
    f.terrain.features.changes[2] = {-4};
    f.terrain.plots[8].terrain = 0;
    m.CheckForPlotYieldChanges();
    check(f.reports == std::vector<Hash>{plot, plot, all} &&
          f.locations == std::vector<c6::PlotCoord>{{2, 0}, {0, 2}} &&
          m.plot_yields[2][0] == -2 && m.plot_yields[2][1] == 8 && m.plot_yields[8][0] == 2,
          "one report per changed plot in index order then one summary");
    m.CheckForPlotYieldChanges();
    check(f.reports.size() == 3, "stable scan is silent");
}

void keys() {
    const Key a{foreign, home}, b{home, foreign}, c{home, other};
    check(a.origin == foreign && a.destination == home && a < b && !(b < a) && b < c &&
          !(b < b) && Key{{0, 7}, other} < a && c < Key{{0, 0x80000000u}, home},
          "unsigned packed component IDs compare origin then destination");
    check(a != b && b != c && !(b != Key{home, foreign}), "key inequality checks both cities");
}

void routes() {
    Fixture f;
    auto& m = f.monitor;
    m.OnTradeRouteAdded(f.add(other));
    m.OnTradeRouteAdded(f.add());
    f.routes.players[0].rates[1].flat = 258;
    m.OnTradeRouteAdded(*f.routes.GetRoute(home, foreign));
    auto& rows = m.trade_yields;
    check(rows.size() == 3 && rows[0].origin_yields[1] == 257 && rows[1].origin_yields[1] == 258 &&
          rows[0].destination_yields[2] == 33 && rows[2].destination == other,
          "upper bound preserves duplicate insertion order and raw Q8");
    m.InitializeTradeYields();
    check(rows.size() == 2 && rows[0].destination == foreign && rows[1].destination == other &&
          rows[0].origin_yields[1] == 258, "trade initialization clears stale rows and sorts");
    f.routes.cities[1].rates[2].receive_foreign = 34;
    m.CheckForTradeYieldChanges();
    check(f.reports == std::vector<Hash>{route} && rows[0].destination_yields[2] == 34 &&
          !(f.endpoints.front() != Key{home, foreign}), "destination-only one-bit change");
    m.CheckForTradeYieldChanges();
    check(f.reports.size() == 1, "no repeat trade report");
    m.OnTradeRouteActivityChanged({0, home, foreign});
    check(rows.size() == 1 && rows.front().destination == other, "erase matching row even with live route");
    m.OnTradeRouteActivityChanged({0, foreign, other});
    check(rows.size() == 1, "ignore missing route");
    m.OnTradeRouteActivityChanged({0, home, foreign});
    check(rows.size() == 2 && rows.front().destination == foreign, "insert before a different key");
}

void unmatched() {
    Fixture f;
    auto& m = f.monitor;
    f.add();
    m.CheckForTradeYieldChanges();
    check(m.trade_yields.empty() && f.reports.empty(), "past end does not add routes");
    m.trade_yields.push_back({{home, other}, std::vector<int>(6), std::vector<int>(6)});
    m.CheckForTradeYieldChanges();
    const auto& row = m.trade_yields.front();
    check(row.destination == other && row.origin_yields[1] == 257 && row.destination_yields[2] == 33 &&
          f.reports == std::vector<Hash>{route} && f.endpoints.front().destination == foreign,
          "first greater cached key receives changes while the live endpoints are reported");
}

void events() {
    Fixture f;
    auto& m = f.monitor;
    f.add();
    m.InitializePlotYields();
    m.InitializeTradeYields();
    m.RegisterEvents();
    std::vector<Hash> hashes;
    for (auto binding : m.bindings) {
        hashes.push_back(binding.hash);
        binding.cache();
    }
    check(hashes == std::vector<Hash>{0x9ea4c222, 0x5d706996, 0x2b5a0873, 0xe869c8ff},
          "ordered registrations");
    const std::vector<Hash> both{plot, all, route};
    f.change();
    auto& player = f.turns.players[0];
    player.alive = player.active = true;
    m.OnMessagesProcessed({});
    check(f.reports.empty(), "active AI alone bypasses scans");
    player.human = true;
    m.OnMessagesProcessed({});
    check(f.reports == both, "human message checks plots before trade");
    player.active = false;
    f.change();
    m.OnTunerRequestUpdate({1});
    check(f.reports.empty(), "unrelated request rejected");
    m.OnTunerRequestUpdate({0xd9a34c75});
    check(f.reports == both, "specific update");
    f.change();
    m.OnTunerRequestUpdate({});
    check(f.reports == both, "wildcard update");
    f.change();
    m.OnRandomEventOccurred({});
    check(f.reports == both, "random event always scans");
    f.change();
    f.game.Send(0x9ea4c222);
    check(f.reports.empty(), "inactive human skipped");
    f.game.Send(0xe869c8ff);
    check(f.reports == both, "random event dispatch");
    f.game.Send(0x5d706996, {0, home, foreign});
    check(m.trade_yields.empty(), "activity dispatch");
    f.change();
    f.game.Send(0x2b5a0873);
    check(f.reports == std::vector<Hash>{plot, all}, "request dispatch with empty route cache");
}
} // namespace

int main() {
    try {
        setup();
        plots();
        keys();
        routes();
        unmatched();
        events();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance
// XP2 test 0x2c66bc0
void test_0x2c66bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c66bc0";
}
// XP2 test 0x2c66bd0
void test_0x2c66bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c66bd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYields
// XP2 test 0x2c66d80
void test_0x2c66d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c66d80";
}
// XP2 test 0x2c67030
void test_0x2c67030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67030";
}
// XP2 test 0x2c67770
void test_0x2c67770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67770";
}
// XP2 test 0x2c67980
void test_0x2c67980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67980";
}
// XP2 test 0x2c67a00
void test_0x2c67a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67a00";
}
// XP2 test 0x2c67a80
void test_0x2c67a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::YieldMonitor::Instance::TradeYieldsKey
// XP2 test 0x2c679d0
void test_0x2c679d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c679d0";
}
// XP2 test 0x2c67a50
void test_0x2c67a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67a50";
}
// XP2 test 0x2c67ac0
void test_0x2c67ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67ac0";
}
// XP2 test 0x2c67af0
void test_0x2c67af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c67af0";
}
// XP2 test 0x2c671b0
void test_0x2c671b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c671b0";
}
#endif // XP2 scaffold
