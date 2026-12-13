#include "c6/map_turn.hpp"

#include "c6/plot_yield.hpp"
#include "c6/random_events.hpp"
#include "c6/volcano.hpp"
#include "c6/world_turn.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {

using namespace c6;
using map_turn::Report;
using plot_yield::Flood;
using plot_yield::River;
using world::Eruption;

void check(bool success, const char* message) {
    if (!success) throw std::runtime_error(message);
}

struct Fixture {
    Map grid{5, 4, true, false};
    plot_yield::Definitions defs{};
    plot_yield::Rules rules{grid, defs};
    map_turn::FeatureManager features{rules};
    map_turn::RiverManager rivers{rules};
    world::Volcanoes volcanoes{};
    std::vector<Report> reports;

    Fixture() {
        rules.local_observer = 3;
        features.reports.revealed_state = [](int owner, int plot) {
            return 100 * owner + plot;
        };
        features.reports.send = [this](const Report& report) { reports.push_back(report); };
        rivers.reports = features.reports;
    }
};

void feature_slot() {
    using map_turn::FeatureManager;
    Fixture f;
    check(&f.features.rules == &f.rules && f.features.susceptible.empty() &&
          !f.features.generating && FeatureManager::natural_wonder_flag == 0x80000000u,
          "feature manager borrows the plot rules and starts without affected tiles");
    components::Context context;
    components::XP2Game game{context, [](auto, auto) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    }};
    check(!FeatureManager::Get(game) && !FeatureManager::Edit(game), "missing game map");
    game.map = game.CreateMap();
    auto& map = *game.map;
    map.RegisterComponent("first", [](auto&) { return std::make_unique<components::MapComponent>(); });
    map.RegisterComponent("null", [](auto&) { return std::unique_ptr<components::Component>{}; });
    FeatureManager::RegisterComponent(map, "test feature", [&](auto& owner) {
        check(&owner == &map, "feature factory receives the live map");
        return std::make_unique<components::FeatureComponent>(f.features);
    });
    check(map.feature_index == 2 && !map.GetComponentByIndex(2) &&
          !FeatureManager::Get(game) && !FeatureManager::Edit(game), "uncreated feature slot");
    map.CreateComponents();
    auto* base = dynamic_cast<components::MapComponent*>(map.EditComponentByIndex(0));
    check(base != nullptr, "map component factory");
    base->Update();
    check(map.GetComponentByIndex(0) == base && map.GetComponentCount() == 3,
          "default update leaves the map component table intact");
    components::Map::ComponentEntry copy{map.entries[2]};
    check(copy.hash == map.entries[2].hash && copy.name == "test feature" &&
          !copy.instance && map.entries[2].instance, "copy registration without live component");
    copy.name.clear();
    auto fresh = copy.create(map);
    check(map.entries[2].name == "test feature" && fresh.get() != map.entries[2].instance.get() &&
          &dynamic_cast<components::FeatureComponent&>(*fresh).manager == &f.features,
          "independent name and callable create another binding to the same manager");
    check(map.GetComponentByIndex(0) == map.entries[0].instance.get() &&
          !map.GetComponentByIndex(1) && !map.GetComponentByIndex(3) &&
          !map.GetComponentByIndex(UINT32_MAX), "map component const lookup bounds");
    check(FeatureManager::Get(game) == &f.features && FeatureManager::Edit(game) == &f.features,
          "registered slot resolves the shared feature manager");
    FeatureManager::Edit(game)->susceptible = {3, 7, 3};
    check(FeatureManager::Get(game)->susceptible == std::vector<int>{3, 7, 3},
          "read sees latest map edits");
    map.feature_index = 0;
    check(!FeatureManager::Get(game) && !FeatureManager::Edit(game), "wrong component type");
}

void volcano_records() {
    world::Volcano empty;
    check(empty.custom_name.empty() && empty.affected_plots.empty() && empty.eruptions.empty() &&
          empty.periods_q8.empty() && empty.chances_q8.empty(), "normal volcano containers");
    world::Volcano source{4, 3, 7, {2, 2, 8}, {{3, 4, 5}}, 0xf0000001u, {-256, 2}, {0, 3}};
    source.custom_name = "An unusually long custom volcano name";
    world::Volcano copy{source};
    copy.affected_plots[0] = 9;
    copy.eruptions[0].start = 8;
    copy.periods_q8[0] = -12;
    copy.chances_q8[1] = 4;
    copy.custom_name[0] = 'B';
    check(source.affected_plots[0] == 2 && source.eruptions[0].start == 3 &&
          source.periods_q8[0] == -256 && source.chances_q8[1] == 3 && source.custom_name[0] == 'A',
          "volcano copy owns independent vectors and name");
    world::Volcano moved{std::move(copy)};
    check(moved.type == 4 && moved.plot == 3 && moved.active_since == 7 &&
          moved.discovering_civ == 0xf0000001u && moved.affected_plots == std::vector<int>{9, 2, 8} &&
          moved.eruptions == std::vector<Eruption>{{8, 4, 5}} && moved.periods_q8[0] == -12 &&
          moved.chances_q8[1] == 4 && moved.custom_name == "Bn unusually long custom volcano name",
          "volcano move retains site, discovery and risk");
    world::NaturalWonderVolcano wonder;
    check(wonder.plots.empty() && wonder.eruptions.empty(), "empty natural wonder volcano");
    wonder = {6, {3, 4}, {{5, 2, 1}}};
    world::NaturalWonderVolcano second{wonder};
    second.plots[0] = 5;
    second.eruptions[0].duration = 3;
    check(wonder.plots[0] == 3 && wonder.eruptions[0].duration == 2, "independent wonder copy");
    world::NaturalWonderVolcano last{std::move(second)};
    check(last.feature == 6 && last.plots == std::vector<int>{5, 4} &&
          last.eruptions == std::vector<Eruption>{{5, 3, 1}}, "wonder move retains footprint and history");
}

void volcano() {
    Fixture f;
    auto& manager = f.features;
    world::Volcano v{5, 8, -1, {10, 3, 10}};
    check(&v.GetAffectedPlots() == &v.affected_plots, "affected plot list belongs to the volcano");
    int severity = -2, remaining = -3;
    v.DoTurn(8, manager);
    check(!v.IsErupting(8, &severity, &remaining) && severity == -2 && remaining == -3 &&
          f.reports.empty(), "empty history leaves outputs alone");
    manager.generating = true;
    v.SetErupting({7, 2, 1}, manager);
    check(v.GetEruptions(1) == 1 && f.reports.empty(), "generation records a silent eruption");
    manager.generating = false;
    v.SetErupting({8, 3, 2}, manager);
    const auto eruption = Report::Type::eruption;
    std::vector<Report> expected{{eruption, {3, 1}, true, 308}, {eruption, {0, 2}, true, 310},
                                 {eruption, {3, 0}, true, 303}, {eruption, {0, 2}, true, 310}};
    check(f.reports == expected && v.GetEruptions(-2) == 2 && v.GetEruptions(0) == 0 &&
          v.GetEruptions(2) == 1, "start reports center then each affected plot in order");
    check(v.IsErupting(6) && v.IsErupting(9, &severity, &remaining) && severity == 2 &&
          remaining == 2 && v.IsErupting(10, nullptr, &remaining) && remaining == 1,
          "only the last end turn gates active status");
    check(!v.IsErupting(11, &severity, &remaining) && severity == 2 && remaining == 1,
          "expiry does not overwrite outputs");
    f.reports.clear();
    v.DoTurn(9, manager);
    v.DoTurn(12, manager);
    check(f.reports.empty(), "ignore earlier eruptions and missed expiry");
    for (auto& report : expected) report.active = false;
    v.DoTurn(11, manager);
    check(f.reports == expected && v.eruptions.size() == 2 && !v.IsActive(),
          "even an inactive volcano reports expiry and retains history");
    v.eruptions.push_back({std::numeric_limits<int>::max(), 1, 0});
    check(!v.IsErupting(0), "signed comparison uses wrapped end turn");
    f.reports.clear();
    v.DoTurn(std::numeric_limits<int>::min(), manager);
    check(f.reports == expected, "expiry addition wraps at 32 bits");
}

void wonder() {
    Fixture f;
    auto& manager = f.features;
    world::NaturalWonderVolcano v{7};
    v.DoTurn(2, manager);
    check(!v.IsErupting(1), "empty wonder history");
    v.SetErupting({2, 1, 0}, manager);
    v.DoTurn(3, manager);
    check(f.reports.empty() && v.GetEruptions(0) == 1, "empty footprint keeps silent history");
    v.plots = {7, 1};
    manager.generating = true;
    v.SetErupting({3, 1, 1}, manager);
    check(f.reports.empty(), "no start report while generating");
    manager.generating = false;
    v.SetErupting({4, 2, 1}, manager);
    int severity = -1, remaining = -1;
    check(v.GetEruptions(-5) == 3 && v.GetEruptions(1) == 2 && v.GetEruptions(3) == 0 &&
          v.IsErupting(4, &severity) && severity == 1 && v.IsErupting(5, nullptr, &remaining) &&
          remaining == 1 && !v.IsErupting(6, &severity, &remaining) && remaining == 1,
          "wonder counts all events and reports the last duration");
    v.DoTurn(4, manager);
    f.rules.local_observer = 4;
    v.DoTurn(6, manager);
    v.DoTurn(7, manager);
    check(f.reports == std::vector<Report>{{Report::Type::eruption, {2, 1}, true, 307},
                                          {Report::Type::eruption, {2, 1}, false, 407}},
          "wonder reports only the first plot with current observer state");
}

void volcano_data() {
    Fixture f;
    ResourceClimate resources{};
    climate::Manager climate{resources, &f.rules};
    random_events::Manager events{climate};
    world::RandomEvents game;
    game.configured_realism = 4;
    game.realism = 3;
    game.speed_turns = {125, std::nullopt, 75};
    events.definitions = {{0, random_events::volcano, 0}, {1, random_events::floodplain, 4},
                          {2, random_events::volcano, 2}, {3, random_events::volcano, 1}};
    events.definitions[0].frequencies = {{3, 100}, {4, 2.501f}};
    events.definitions[2].frequencies = {{4, 4}};
    events.definitions[3].frequencies = {{4, 0}};
    world::Volcano site{-1, -1};
    site.StoreVolcanoData(f.grid, game, events);
    check(site.GetAffectedPlots().empty() && site.GetEruptionPeriods().empty(), "unset volcano");
    site.plot = 8;
    const auto* center = f.grid.GetPlot(site.plot);
    std::vector<int> order;
    const map_turn::StoreVolcanoPlot visit{order};
    visit(center);
    check(order == std::vector<int>{8}, "visitor appends plot index");
    for (int d : {0, 4, 2, 3, 1, 5})
        order.push_back(f.grid.GetAdjacentPlot(center->location, d)->index);
    site.StoreVolcanoData(f.grid, game, events);
    check(site.affected_plots == order && &site.GetEruptionPeriods() == &site.periods_q8 &&
          site.periods_q8 == std::vector<int>{80 * 256, -256, 50 * 256} &&
          site.chances_q8 == std::vector<int>{320, 0, 512},
          "configured realism, frequency truncation, severity gaps and expected turns");
    events.definitions[0].frequencies.clear();
    site.StoreVolcanoData(f.grid, game, events);
    const auto copy = order;
    order.insert(order.end(), copy.begin(), copy.end());
    check(site.affected_plots == order && site.periods_q8[0] == 80 * 256,
          "repeat appends neighbors and retains periods for disabled rows");
    auto& v = game.volcanoes;
    v.normal = {site, {5, 7}, {-1, 6, 1, {8}}, {8, 1}};
    v.wonders = {{1, {8, 9}}, {2, {10}}};
    check(!v.normal.front().IsNaturalWonder() && v.wonders.front().IsNaturalWonder(),
          "normal and natural wonder dispatch");
    check(v.GetNumVolcanoes() == 4 && v.GetNumNaturalWonderVolcanoes() == 2 &&
          v.GetTotalVolcanoes() == 6, "site counts include unnamed, inactive and multi-tile wonders");
    const map_turn::NamedVolcano match{5};
    check(!match(site) && match(v.normal[1]), "named site predicate");
    check(v.GetVolcano(-1) == &v.normal.front() && !v.GetVolcano(3), "first matching site");
    check(v.GetVolcanoTypeAtIndex(1) == 5 && v.GetVolcanoTypeAtIndex(4) == -1 &&
          v.GetVolcanoTypeAtIndex(UINT32_MAX) == -1, "normal vector index bounds");
    check(v.GetVolcanosEffecting(8) == std::vector<int>{-1, -1} && v.GetVolcanosEffecting(-1).empty(),
          "one type per normal site regardless of repeated plot hits");
    check(v.GetVolcanicPeriod(8, 2) == 25 * 256 && v.GetVolcanicPeriod(8, 3) == -256 &&
          v.GetVolcanicPeriod(8, 0) == -256, "repeated first unnamed site and negative gap periods");
    v.normal.front().periods_q8 = {50 * 256, 100 * 256};
    check(v.GetVolcanicPeriod(8, 0) == 4266 && v.GetVolcanicPeriod(-1, 0) == -256,
          "sum Q8 chances then truncate reciprocal");
}

void volcano_history() {
    Fixture f;
    auto& v = f.volcanoes;
    v.normal = {{2, 4}, {1, 6}, {2, 9}};
    v.wonders = {{4}, {3, {2}}, {4, {3, 5}}, {4, {7}}};
    check(v.GetVolcanoLocation(2, f.grid) == PlotCoord{4, 0} &&
          !v.GetVolcanoLocation(8, f.grid).IsValid() &&
          &v.GetNaturalWonderVolcanoLocation(4) == &v.wonders[2].plots &&
          v.GetNaturalWonderVolcanoLocation(9).empty(), "first match, skipping empty wonders");
    check(v.GetDefaultEruptionDuration(-1) == 1 && v.GetDefaultEruptionDuration(0) == 1 &&
          v.GetDefaultEruptionDuration(1) == 2 && v.GetDefaultEruptionDuration(2) == 3 &&
          v.GetDefaultEruptionDuration(3) == 1, "only severities 1 and 2 extend duration");
    v.MarkErupted(8, 2, 98, f.features);
    v.MarkEruptedNaturalWonder(8, 2, 98, f.features);
    check(v.GetNumEruptions() == 0 && f.reports.empty(), "unknown type is a no-op");
    v.MarkErupted(2, 1, 8, f.features);
    v.MarkEruptedNaturalWonder(4, 2, 7, f.features);
    check(v.normal[0].eruptions == std::vector<Eruption>{{8, 2, 1}} &&
          v.normal[1].eruptions.empty() && v.normal[2].eruptions == v.normal[0].eruptions &&
          v.wonders[0].eruptions == std::vector<Eruption>{{7, 3, 2}} &&
          v.wonders[1].eruptions.empty() && v.GetNumNaturalWondersEruptions() == 3 &&
          v.GetNumEruptions() == 5, "mark every matching entry, including empty wonders");
    f.reports.clear();
    f.features.UpdateVolcanoes(10, v);
    const auto type = Report::Type::eruption;
    check(f.reports == std::vector<Report>{{type, {4, 0}, false, 304}, {type, {4, 1}, false, 309},
                                          {type, {3, 0}, false, 303}, {type, {2, 1}, false, 307}},
          "normal volcanoes update before wonders, in vector order");
}

void susceptible_tiles() {
    Fixture f;
    auto& v = f.volcanoes;
    auto& m = f.features;
    auto& plots = f.rules.plots;
    v.normal = {{0, 4, 1, {5, 2, 5, 3}}, {1, 6, 0, {1}}, {2, 9, 2, {8}}};
    v.wonders = {{10, {6, 9, 3}}};
    plots[2].impassable = true;
    plots[7].feature = 1;
    plots[12].feature = 0;
    plots[5].feature = 3;
    std::vector<int> affected{12, 12, 12, 12, 12, 12, 5, 5, 5, 5, 5, 5};
    check(m.GetAffectedNaturalWonderPlots(10, v) == affected &&
          m.GetAffectedNaturalWonderPlots(11, v).empty(),
          "outer ordinal selects direction six times, including wrap and map edge");
    plots[5].feature = -1;
    plots[12].impassable = true;
    check(m.GetAffectedNaturalWonderPlots(10, v).empty(),
          "missing feature or impassable neighbor is ineligible");
    m.susceptible = {17};
    m.CalculateSusceptibleTiles(v);
    check(m.susceptible == std::vector<int>{5, 2, 5, 3, 8},
          "clear stale tiles and append affected lists of active volcanoes unfiltered");
    std::vector<int> seen;
    std::vector<int> visible{7};
    m.GetEruptionSusceptibleTiles(9, visible, [&](int player, int plot) {
        check(player == 9, "viewer");
        seen.push_back(plot);
        return plot != 3;
    });
    check(seen == m.susceptible && visible == std::vector<int>{5, 5, 8},
          "visibility lookup precedes impassable filter and keeps duplicates");
    v.normal.front().eruptions = {{6, 1, 0}};
    m.reports.send = [&](const Report& report) {
        check(m.susceptible.size() == 5, "expiry reports precede cache refresh");
        f.reports.push_back(report);
        plots[12].impassable = false;
    };
    m.DoTurn(7, v);
    check(f.reports.size() == 5 &&
          m.susceptible == std::vector<int>{5, 2, 5, 3, 8, 12, 12, 12, 12, 12, 12},
          "rebuild reads the live plot after reports");
    v = {};
    m.DoTurn(8, v);
    check(m.susceptible.empty(), "no volcanoes clears susceptibility");
}

void river() {
    Fixture f;
    auto& m = f.rivers;
    River r{-1, {6, 15, 6}};
    check(!r.IsFloodable() && r.IsPlotInFloodplain(15) && !r.IsPlotInFloodplain(9),
          "floodplain membership is independent of the river name");
    r.type = 2;
    check(r.IsFloodable() && !River{2}.IsFloodable(), "name and footprint required");
    Flood out{99, 1, 4};
    r.DoTurn(5, m);
    check(!r.IsFlooded(5, &out) && out.start == 99 && f.reports.empty(), "empty river history");
    m.generating = true;
    r.SetFlooded({4, 1, 0}, m);
    check(f.reports.empty() && r.GetNumFloods() == 1, "generation retains flood history");
    m.generating = false;
    r.SetFlooded({5, 2, 2, true}, m);
    const auto type = Report::Type::flood;
    check(f.reports == std::vector<Report>{{type, {1, 1}, true, 306, true},
          {type, {0, 3}, true, 315, true}, {type, {1, 1}, true, 306, true}},
          "prevention is reported for each floodplain including duplicates");
    check(r.IsFlooded(3) && r.IsFlooded(6, &out) && out == Flood{5, 2, 2, true} &&
          !r.IsFlooded(7, &out) && out.prevented, "last entry copied only while active");
    f.reports.clear();
    r.DoTurn(5, m);
    r.DoTurn(8, m);
    check(f.reports.empty(), "no expiry for old history or skipped turn");
    r.DoTurn(7, m);
    check(f.reports == std::vector<Report>{{type, {1, 1}, false, 306},
          {type, {0, 3}, false, 315}, {type, {1, 1}, false, 306}} &&
          r.GetNumFloods() == 2 && r.GetFloods(2) == 1,
          "expiry omits prevention and retains the flood count used by yields");
}

void river_types() {
    Fixture f;
    River first{7}, second{8}, duplicate{9};
    first.id = 11;
    second.id = 4;
    duplicate.id = 11;
    auto& manager = f.rivers;
    manager.rivers = {&first, &second, &duplicate};
    manager.plot_river_ids = {{4, 22, 11, 4}, {}, {11}};
    map_turn::RiverDataModel model{manager.rivers, manager.plot_river_ids};
    check(first.GetID() == 11 && first.GetType() == 7 && model.GetRiverByID(11) == &first &&
          !model.GetRiverByID(7), "first matching instance ID, distinct from named river type");
    check(model.GetRiverTypes(0) == std::vector<int>{8, 7, 8} &&
          manager.GetRiverTypes(0) == model.GetRiverTypes(0) && manager.GetRiverTypes(1).empty() &&
          model.GetRiverTypes(2) == std::vector<int>{7} &&
          model.GetRiverTypes(-1).empty() && model.GetRiverTypes(3).empty(),
          "ordered plot IDs keep duplicates and skip missing instances");
}

void river_manager() {
    Fixture f;
    auto& m = f.rivers;
    River empty{5}, first{5, {8}}, second{3, {8, 9}}, last{5, {2}};
    m.rivers = {&empty, &first, &second, &last};
    map_turn::RiverDataModel model{m.rivers};
    check(model.GetRiver(5) == &empty && m.GetRiver(5) == &empty &&
          !model.GetRiver(1) && !m.GetRiver(1), "first matching river even without floodplains");
    check(model.GetFloodplainLocation(5, f.grid) == PlotCoord{3, 1} &&
          m.GetFloodplainLocation(5) == PlotCoord{3, 1} &&
          !model.GetFloodplainLocation(1, f.grid).IsValid() &&
          !m.GetFloodplainLocation(1).IsValid(), "location uses first nonempty match");
    check(model.GetRiverInstanceForFloodplain(8) == &first &&
          !model.GetRiverInstanceForFloodplain(7), "first river claiming the floodplain");
    f.rules.plots[8].floodplain_river = model.GetRiverInstanceForFloodplain(8);
    check(m.GetDefaultFloodDuration(2) == 1 && m.GetDefaultFloodDuration(-1) == 1,
          "one turn for all severities");
    m.MarkFlooded(99, 1, 6, true);
    check(!m.GetNumFloods() && f.reports.empty(), "missing river");
    m.MarkFlooded(5, 2, 6, false);
    Flood out{};
    check(model.GetNumFloods() == 3 && m.GetNumFloods() == 3 &&
          f.rules.plots[8].floodplain_river->GetFloods(2) == 1 &&
          model.IsFlooded(8, 6, &out) && out == Flood{6, 1, 2, false} &&
          !model.IsFlooded(7, 6, &out) && !model.IsFlooded(8, 7),
          "every matching river marked, shared with plot yield");
    check(f.reports.size() == 2 && f.reports[0].prevented == false &&
          f.reports[1].prevented == false, "false prevention has a report field");
    f.reports.clear();
    const auto type = Report::Type::flood;
    const std::vector<Report> expected{{type, {3, 1}, false, 308}, {type, {2, 0}, false, 302}};
    m.UpdateFloods(7);
    check(f.reports == expected, "river model order");
    f.reports.clear();
    m.DoTurn(7);
    check(f.reports == expected && m.GetNumFloods() == 3,
          "running again on the same turn repeats reports without consuming history");
}

} // namespace

int main() {
    try {
        feature_slot();
        volcano_records();
        volcano();
        wonder();
        volcano_data();
        volcano_history();
        susceptible_tiles();
        river();
        river_types();
        river_manager();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Manager
// XP2 test 0x2dd9aa0
void test_0x2dd9aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd9aa0";
}
// XP2 test 0x2dd9b30
void test_0x2dd9b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd9b30";
}
// XP2 test 0x2dd2a70
void test_0x2dd2a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd2a70";
}
// XP2 test 0x2dd2a90
void test_0x2dd2a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd2a90";
}
// XP2 test 0x2dd2ad0
void test_0x2dd2ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd2ad0";
}
// XP2 test 0x2dd2af0
void test_0x2dd2af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd2af0";
}
// XP2 test 0x2dd2b80
void test_0x2dd2b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd2b80";
}
// XP2 test 0x2dd91a0
void test_0x2dd91a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd91a0";
}
// XP2 test 0x2dd2fd0
void test_0x2dd2fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd2fd0";
}
// XP2 test 0x2dd35a0
void test_0x2dd35a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd35a0";
}
// XP2 test 0x2dd54e0
void test_0x2dd54e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd54e0";
}
// XP2 test 0x2dd6060
void test_0x2dd6060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd6060";
}
// XP2 test 0x2dd61b0
void test_0x2dd61b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd61b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::NaturalWonderVolcano
// XP2 test 0x2dd9810
void test_0x2dd9810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd9810";
}
// XP2 test 0x2dd9a60
void test_0x2dd9a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd9a60";
}
// XP2 test 0x2dde7a0
void test_0x2dde7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dde7a0";
}
// XP2 test 0x2de22d0
void test_0x2de22d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de22d0";
}
// XP2 test 0x2dd99d0
void test_0x2dd99d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd99d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Volcano
// XP2 test 0x2dd9430
void test_0x2dd9430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd9430";
}
// XP2 test 0x2dd9a20
void test_0x2dd9a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd9a20";
}
// XP2 test 0x2ddd1c0
void test_0x2ddd1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ddd1c0";
}
// XP2 test 0x2de2e00
void test_0x2de2e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de2e00";
}
// XP2 test 0x2dd9940
void test_0x2dd9940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dd9940";
}
#endif // XP2 scaffold
