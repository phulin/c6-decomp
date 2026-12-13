#include "c6/rivers.hpp"

#include "c6/random_events.hpp"
#include "c6/world_turn.hpp"
#include "c6/terrain.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using map_turn::RiverManager;
using plot_yield::River;
using D = map_turn::RiverDirection;
using Ids = std::vector<int>;
using Edges = std::vector<PlotCoord>;
namespace re = random_events;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture {
    Map map{8, 6, true, false};
    plot_yield::Definitions defs{};
    plot_yield::Rules rules{map, defs};
    RiverManager manager{rules};
    ResourceClimate resources{};
    climate::Manager climate{resources, &rules};
    re::Manager events{climate};
    world::RandomEvents world{};
    map_turn::FloodSettings settings{world, events, 2};

    Fixture() {
        manager.Reset();
        events.rivers = &manager;
        world.game_end = 101;
        events.definitions = {{.type=1, .effect_operator=re::floodplain, .frequencies={{2, 5}}}};
    }
};

void river_slot() {
    Fixture f;
    components::Context context;
    components::XP2Game game{context, {}};
    check(!RiverManager::Get(game) && !RiverManager::Edit(game), "absent map");
    game.map = game.CreateMap();
    auto& map = *game.map;
    game.resolve_map = [&](std::string_view name) -> components::MapFactory {
        if (name == "River") return [&](auto&) { return std::make_unique<components::RiverComponent>(f.manager); };
        return [](auto&) { return std::make_unique<components::Component>(); };
    };
    map.RegisterComponents();
    check(map.route_index == 0 && map.feature_index == 1 && map.river_index == 2 &&
          !RiverManager::Get(game) && !RiverManager::Edit(game), "registration precedes creation");
    RiverManager::RegisterComponent(map, "River", [&](auto& owner) {
        check(&owner == &map, "river factory receives live owner");
        return std::make_unique<components::RiverComponent>(f.manager);
    });
    check(map.river_index == 2 && map.entries.size() == 6, "registration keeps the existing slot");
    map.CreateComponents();
    check(RiverManager::Get(game) == &f.manager && RiverManager::Edit(game) == &f.manager,
          "shared river manager");
    auto* row = RiverManager::Edit(game)->AppendRiver();
    check(RiverManager::Get(game)->GetRiverByIndex(0) == row, "changes visible through const lookup");
    map.river_index = map.feature_index;
    check(!RiverManager::Get(game) && !RiverManager::Edit(game), "foreign slot");
}

void model() {
    River blank;
    check(blank.GetPlots().empty() && blank.GetEdges().empty() && blank.GetFloodplains().empty() &&
          blank.GetCustomName().empty() && blank.floods.empty() && blank.periods_q8.empty() &&
          blank.chances_q8.empty(), "constructed river containers");
    map_turn::RiverDataModel fresh;
    check(!fresh.next_id && !fresh.GetNumRivers() && fresh.owned.empty() &&
          fresh.plot_river_ids.empty() && fresh.floodplain_river_ids.empty(), "fresh river model");
    Fixture f;
    auto& m = f.manager;
    RiverManager initial{f.rules};
    check(initial.GetParent() == &f.map && !initial.GetNumRivers() && initial.plot_river_ids.empty(),
          "river manager starts with an empty model and the supplied parent");
    check(initial.AppendRiver()->id == 0, "before reset the archived ID starts at zero");
    Map other{4, 3, false, false};
    m.Initialize(&other);
    m.Uninitialize();
    auto& model = m.EditRiverModel();
    check(&m.GetRiverModel() == &model && m.GetParent() == &other && !m.GetNumRivers(),
          "parent and model remain bound");
    m.InitializeModel();
    check(model.plot_river_ids.size() == 48 && model.floodplain_river_ids.size() == 48,
          "initialize sparse tables against the active map");
    model.plot_river_ids[2] = {8};
    m.InitializeModel();
    check(m.GetRiverIDs(2) == Ids{8}, "initialization is lazy");
    auto* first = m.AppendRiver();
    check(first->id == 1 && first->type == -1 && !first->discovering_civ && first->custom_name.empty(),
          "reset starts IDs at one and creates unnamed rows");
    first->SetType(12);
    first->SetDiscoveringCiv(0xdeadbeef);
    std::string name = "Water";
    first->SetCustomName(name);
    name.clear();
    check(first->GetType() == 12 && first->GetDiscoveringCiv() == 0xdeadbeef &&
          &first->GetCustomName() == &first->custom_name && first->GetCustomName() == "Water",
          "identity fields and copied custom name");
    auto* middle = m.AddRiver(8);
    middle->type = 12;
    middle->edges = {{2,3}};
    middle->plots = {2,3};
    middle->floodplains = {3};
    auto* last = m.AppendRiver();
    last->floodplains = {6};
    check(m.AddRiver(8) == middle && m.GetNumRivers() == 3 && model.GetNumRivers() == 3 &&
          m.next_id == 10 && last->id == 9 && model.owned.size() == 3, "explicit ID high water and reuse");
    check(model.GetRiverByIndex(0) == first && !model.GetRiverByIndex(3) &&
          m.GetRiverByIndex(2) == last && !m.GetRiverByIndex(-1) &&
          model.EditRiverByIndex(1) == middle && !model.EditRiverByIndex(9) &&
          m.EditRiverByID(8) == middle && !m.EditRiverByID(2) &&
          model.EditRiverByID(9) == last && !model.EditRiverByID(-1), "index and ID lookups");
    check(model.GetRiverIDAtIndex(1) == 8 && model.GetRiverIDAtIndex(-1) == -1 &&
          model.GetRiverTypeAtIndex(1) == 12 && model.GetRiverTypeAtIndex(3) == -1 &&
          model.GetRiverIndexByID(9) == 2 && model.GetRiverIndexByID(3) == -1, "unsigned index bounds");
    check(model.GetNumFloodableRivers() == 1 && m.GetNumFloodableRivers() == 1 &&
          middle->IsPlotFloodable(3) && !middle->IsPlotFloodable(2) && !last->IsPlotFloodable(6),
          "named instance with at least one floodplain");
    check(&middle->GetEdges() == &middle->edges && &middle->GetPlots() == &middle->plots &&
          &middle->GetFloodplains() == &middle->floodplains &&
          model.GetRiverEdges(12) == &middle->edges && !model.GetRiverEdges(11) &&
          model.GetFloodplainPlots(12) == &middle->floodplains && !model.GetFloodplainPlots(11),
          "typed list queries skip empty matches");
    check(model.GetRiverEdgesAtIndex(0) == &first->edges && !model.GetRiverEdgesAtIndex(3) &&
          model.GetRiverPlotsAtIndex(1) == &middle->plots && !model.GetRiverPlotsAtIndex(8) &&
          model.GetFloodplainPlotsAtIndex(0) == &first->floodplains && !model.GetFloodplainPlotsAtIndex(-1),
          "indexed queries preserve empty list identity");
    model.floodplain_river_ids[3] = {8};
    check(!m.RemoveRiver(2) && m.RemoveRiver(8) && !m.RemoveRiver(8) && m.GetRiverByIndex(1) == last &&
          m.GetRiverIDs(2).empty() && model.floodplain_river_ids[3] == Ids{8} &&
          m.owned.size() == 2 && model.next_id == 10, "removal preserves floodplain index and counter");
    model.ClearRivers();
    check(m.rivers.empty() && m.owned.empty() && model.next_id == 10 && model.IsPlotFloodable(3),
          "clear only releases the roster");
    model.Initialize();
    check(m.next_id == 1 && model.floodplain_river_ids.empty() && model.plot_river_ids.empty(),
          "initialize clears both tables");
    m.AddRiver(55);
    m.Reset();
    check(m.rivers.empty() && m.next_id == 1 && m.GetParent() == &other, "reset preserves parent");
}

void instance_edges() {
    Fixture f;
    auto& m = f.manager;
    auto& r = *m.AddRiver(31);
    check(r.AddPlot(5) && !r.AddPlot(5) && r.RemovePlot(5) && !r.RemovePlot(5), "unique plot list");
    r.edges = {{0,1}, {2,1}, {2,2}};
    r.RebuildPlotList();
    check(r.plots == Ids{0,1,2} && r.ValidatePlotInRiver(1) && !r.ValidatePlotInRiver(3) &&
          !r.IsPlotInRiver(1,m), "rebuild deduplicates in edge order without touching the global table");
    m.plot_river_ids[1] = {31};
    check(r.IsPlotInRiver(1,m) && !r.IsEdgeInRiver(1,2,m) && r.GetRiverEdgeIndex(2,1,m) == -1,
          "both endpoints require global membership");
    m.plot_river_ids[2] = {31};
    check(r.IsEdgeInRiver(1,2,m) && r.IsEdgeInRiver(1,D::east,m) &&
          r.GetRiverEdgeIndex(1,2,m) == 1 && r.GetRiverEdgeIndex(2,D::west,m) == 1 &&
          !r.InsertEdge(1,2,0,m), "order-independent edge and duplicate rejection");
    check(r.InsertEdge(3,D::east,1,m) && r.InsertEdge(6,7,20,m) &&
          r.edges == Edges{{0,1},{3,4},{2,1},{2,2},{6,7}} && r.plots == Ids{0,1,3,4,2,6,7},
          "insert before edge and append beyond end");
    check(!r.RemoveEdge(4,5) && r.RemoveEdge(4,3) && r.RemoveEdge(7,D::west,f.map) &&
          r.plots == Ids{0,1,2}, "remove in reverse order even without global membership");
}

void manager_edges() {
    Fixture f;
    auto& m = f.manager;
    auto* a = m.AddRiver(12);
    auto* b = m.AddRiver(19);
    auto& model = m.EditRiverModel();
    m.AddRiverEdge(0,1,54);
    m.AddRiverEdge(0,D::east,54);
    m.InsertRiverEdge(1,2,54,0);
    check(m.GetRiverIDs(0).empty() && m.GetRiverIDs(-1).empty() && m.GetRiverIDs(48).empty() &&
          &model.GetRiverIDs(-1) == &model.GetRiverIDs(99), "absent ID and shared invalid-index result");
    m.plot_river_ids[0] = {88};
    m.AddRiverEdge(0,D::west,19);
    m.AddRiverEdge(7,0,12);
    m.AddRiverEdge(0,7,12);
    m.AddRiverEdge({0,0}, {1,0}, 12);
    m.AddRiverEdge({1,0}, D::east, 12);
    m.InsertRiverEdge(6,7,12,1);
    m.InsertRiverEdge(5,D::east,12,1);
    m.InsertRiverEdge({4,0},{5,0},12,1);
    check(a->edges == Edges{{7,0},{4,5},{5,6},{6,7},{0,1},{1,2}} &&
          m.GetRiverIDs(0) == Ids{88,19,12} && &model.GetRiverIDs(0) == &m.plot_river_ids[0] &&
          m.IsPlotInRiverID(12,0) && !m.IsPlotInRiverID(0,12), "ordered nonduplicate endpoint membership");
    check(m.GetRiverIDAtEdge(0,D::west) == 19 && model.GetRiverIDAtEdge(7,D::east,m) == 19 &&
          m.GetRiverAtEdge(0,D::west) == b && model.GetRiverAtEdge(0,D::east,m) == a &&
          model.EditRiverAtEdge(0,D::west,m) == b, "first qualifying ID wins at cylindrical seam");
    check(m.GetRiverIDAtEdge(0,D::northeast) == -1 && !m.GetRiverAtEdge(0,D::northeast) &&
          !model.EditRiverAtEdge(0,D::northeast,m), "missing edge skips dangling IDs");
    m.RemoveRiverEdge(7,D::east,19);
    m.RemoveRiverEdge(0,7,19);
    m.RemoveRiverEdge({2,0},{1,0},12);
    m.RemoveRiverEdge(0,1,77);
    check(b->edges.empty() && m.GetRiverIDAtEdge(0,D::west) == 12 && m.GetRiverIDs(7) == Ids{12} &&
          m.GetRiverIDs(1) == Ids{12} && m.GetRiverIDs(2).empty(), "erase only orphaned endpoints");
    m.AddRiverEdge(2,-1,12);
    m.AddRiverEdge(2,-1,12);
    check(a->edges.size() == 7 && a->ValidatePlotInRiver(-1) && !a->IsPlotInRiver(-1,m) &&
          m.GetRiverIDs(2) == Ids{12}, "off-map endpoint bypasses duplicate detection");
    m.RemoveRiverEdge(2,-1,12);
    check(a->edges.size() == 6 && m.IsPlotInRiverID(12,2), "only the first matching pair erased");
}

void discovery() {
    Fixture f;
    auto& m = f.manager;
    Random rng;
    rng.Initialize(3);
    check(map_turn::choose_river_at_random(Ids{20,30,40},rng) == 40 && rng.calls == 1 &&
          rng.seed == 0xc5531b80, "uniform index uses gameplay stream");
    rng.Initialize(3);
    auto* a = m.AddRiver(7);
    auto* b = m.AddRiver(21);
    m.names.links = {{5,20},{5,20},{5,std::nullopt},{std::nullopt,80},{5,30},{9,40}};
    m.names.definitions = {{20,{5},"A"}, {30,{5},"B"}, {40,{9},"C"}, {50,{5,9},"D"},
                           {60,{std::nullopt,5},"E"}, {70,{},"F"}};
    m.names.ever_alive_major_civs = {9,5};
    Random duplicate;
    duplicate.Initialize(2);
    check(m.ChooseRiverName(5,duplicate) == 20 && duplicate.seed == 0x838ccd13,
          "duplicate links retain weight and collection order");
    m.plot_river_ids[3] = {44,21,7};
    m.DiscoverRiver(3,5,rng);
    check(a->type == 20 && b->type == 30 && a->discovering_civ == 5 && b->discovering_civ == 5 &&
          rng.calls == 2 && rng.seed == 0x1bc3e5b9 && m.IsRiverInGame(20) &&
          m.GetRiverModel().IsRiverInGame(30) && !m.IsRiverInGame(60), "plot order and immediate reservation");
    m.DiscoverRiver(3,9,rng);
    check(a->type == 20 && b->type == 30 && rng.calls == 2, "already discovered rivers consume nothing");
    check(m.ChooseRiverName(5,rng) == 60 && rng.seed == 0x287d5dfe, "fallback skips other major names");
    a->discovering_civ = 0;
    b->type = -1;
    m.DiscoverRiver(3,5,rng);
    check(b->type == 30 && a->type == 70 && rng.calls == 5 && rng.seed == 0xd08e6fac,
          "unnamed or unknown discoverer permits a fresh choice with the old type reserved");
    m.names = {};
    check(m.ChooseRiverName(77,rng) == -1 && rng.calls == 5, "no names, no draw");
    a->type = -1;
    m.DiscoverRiver(3,77,rng);
    check(a->discovering_civ == 77 && a->type == -1 && rng.calls == 5,
          "failed assignment still updates discoverer");
}

void names() {
    Fixture f;
    auto& m = f.manager;
    auto& model = m.EditRiverModel();
    auto* a = m.AddRiver(1);
    auto* b = m.AddRiver(2);
    auto* c = m.AddRiver(3);
    m.AddRiver(4);
    a->type = 8;
    b->type = 9;
    c->type = 8;
    a->custom_name = "New";
    m.names.definitions = {{8,{},"One"}, {9,{},"Two"}};
    check(model.GetRiverName(8,m.names) == "One" && m.GetRiverName(9) == "Two" &&
          m.GetRiverName(10).empty(), "last successful assignment for a type");
    c->custom_name = "Three";
    check(m.GetRiverName(8) == "Three", "custom name precedence");
    m.plot_river_ids[1] = {9,1,4,2,3};
    const auto join = [](const auto& first, const auto& second) { return "(" + first + "+" + second + ")"; };
    check(model.GetRiverNameString(1,m.names,join) == "((New+Two)+Three)" &&
          model.GetRiverNameString(-1,m.names,join).empty(), "plot names combine in ID order");
    a->floodplains = {1};
    check(model.GetRiverNameString(1,m.names,join) == "One", "floodplain prefers definition name alone");
}

void periods() {
    Fixture f;
    auto& model = f.manager.EditRiverModel();
    auto* a = f.manager.AddRiver(11);
    auto* b = f.manager.AddRiver(12);
    f.events.definitions = {
        {.type=7, .effect_operator=re::storm, .severity=6},
        {.type=4, .effect_operator=re::floodplain, .severity=2, .frequencies={{1,9},{2,3.37f}}},
        {.type=5, .effect_operator=re::floodplain, .severity=0, .frequencies={{2,7}}},
        {.type=9, .effect_operator=re::floodplain, .severity=0, .frequencies={{2,2}}},
        {.type=6, .effect_operator=re::floodplain, .severity=3, .frequencies={{2,-1}}}
    };
    a->StoreRiverFloodingData(f.settings);
    check(&a->GetFloodPeriods() == &a->periods_q8 && a->periods_q8 == Ids{12800,-256,7602,-256} &&
          a->chances_q8 == Ids{512,0,862,0}, "Q8 fractions, holes, last positive setting, non-flood skip");
    f.settings.realism = 3;
    a->StoreRiverFloodingData(f.settings);
    check(a->periods_q8 == Ids{12800,-256,7602,-256} && a->chances_q8[2] == 862,
          "a subsequent missing frequency preserves the prior period and chance");
    a->type = 1;
    b->type = 2;
    a->floodplains = b->floodplains = {8};
    a->periods_q8.resize(3);
    b->periods_q8 = {12800,5120};
    b->chances_q8 = {512,1280};
    model.floodplain_river_ids[8] = {99,11,12};
    check(model.IsPlotFloodable(8) && !model.IsPlotFloodable(-1) && !model.IsPlotFloodable(48) &&
          !model.IsPlotFloodable(2) && model.GetFloodPeriod(-1,0) == -256 &&
          model.GetFloodPeriod(8,0) == -256 && model.GetFloodPeriod(8,2) == 7602 &&
          model.GetFloodPeriod(8,3) == -256, "aggregate recalculates even negative periods");
    a->periods_q8[1] = 5120;
    b->floodplains.clear();
    check(model.GetFloodPeriod(8,1) == 3059, "combine severities at or above cutoff, skipping stale claims");
    f.settings.realism = 2;
    f.events.definitions[1].frequencies[1].occurrences = 0.001f;
    bool caught = false;
    try { b->StoreRiverFloodingData(f.settings); }
    catch (const std::domain_error&) { caught = true; }
    check(caught, "trap zero divisor after Q8 conversion");
}

void generation() {
    test::ConstructionFixture f;
    visibility::Manager sight{f.game};
    harvest::World harvest{f.builder,sight};
    terrain::Builder builder{harvest,f.world};
    builder.features.resize(3);
    builder.features[0].valid_terrains = {0};
    builder.features[2].valid_terrains = {0};
    RiverManager m{f.yields};
    m.Reset();
    m.floodplain_features = {202,200};
    auto* a = m.AddRiver(4);
    auto* b = m.AddRiver(5);
    a->plots = {1,2,3,4,5,6,7,8};
    a->type = 8;
    b->plots = {2,6};
    for (auto& tile : f.yields.plots) tile.terrain = 0;
    f.yields.plots[2].feature = f.yields.plots[6].feature = 1;
    f.yields.plots[4].feature = 2;
    check(m.GetValidFloodplain(-1,builder) == -1 && m.GetValidFloodplain(2,builder) == -1 &&
          m.GetValidFloodplain(3,builder) == 0 && m.GetValidFloodplain(4,builder) == 2,
          "feature definition order, occupancy and existing floodplain");
    check(m.GenerateOneFloodplain(*a,false,2,6,builder) == Ids{3,4,5} &&
          m.GenerateOneFloodplain(*a,true,2,6,builder) == Ids{8,7} &&
          m.GenerateOneFloodplain(*a,false,5,1,builder) == Ids{1} &&
          m.GenerateOneFloodplain(*a,false,5,6,builder).empty(),
          "first qualifying run, reversed scan, maximum before minimum, short tail");
    Fixture settings;
    Ids output{99};
    Ids changes;
    harvest.feature_changed = [&](const auto& p, int) { changes.push_back(p.index); };
    m.GenerateFloodplains(false,2,6,&output,builder,settings.settings);
    check(output == Ids{3,4,5} && a->floodplains == output && b->floodplains.empty() &&
          m.floodplain_river_ids[4] == Ids{4} && m.GetRiverForFloodplain(4) == 8 &&
          f.yields.plots[3].feature == 0 && f.yields.plots[4].feature == 2 && changes == Ids{3,5} &&
          b->periods_q8 == Ids{5120} && a->periods_q8 == b->periods_q8,
          "apply terrain in order, clear output, store periods on empty rivers too");
    m.GenerateFloodplains(false,2,6,nullptr,builder,settings.settings);
    check(a->floodplains == Ids{3,4,5,3,4,5} && m.floodplain_river_ids[4] == Ids{4,4},
          "repeat generation appends claims and accepts null output");
}

void restoration() {
    Fixture f;
    auto& m = f.manager;
    f.defs.features = {{220},{221}};
    m.floodplain_features = {220};
    auto* river = m.AddRiver(4);
    river->plots = {0,1,2,3,4,5,6,7,8,9,10,11};
    for (int i : {0,1,4,6,7,10,11}) f.rules.plots[i].feature = 0;
    f.rules.plots[5].feature = 1;
    check(m.HasFloodplainFeature(0) == 0 && m.HasFloodplainFeature(5) == -1 &&
          m.HasFloodplainFeature(2) == -1 && m.HasFloodplainFeature(99) == -1, "feature hash membership");
    Ids out{55};
    check(m.FindFloodplain(*river,out) && out == Ids{7,6,4}, "discard short run, span one gap, stop at two");
    river->plots = {0,1,2,3};
    check(m.FindFloodplain(*river,out) && out == Ids{1,0}, "short final run survives");
    auto* empty = m.AddRiver(5);
    empty->floodplains = {1};
    check(!m.FindFloodplain(*empty,out) && out.empty(), "empty search clears old output");
    river->plots.clear();
    for (int i = 0; i < 39; ++i) {
        river->plots.push_back(i);
        f.rules.plots[i].feature = 0;
    }
    m.RestoreFloodplains(f.settings);
    check(river->floodplains.size() == 32 && river->floodplains.front() == 38 &&
          river->floodplains.back() == 7 && m.floodplain_river_ids[6].empty() &&
          m.floodplain_river_ids[8] == Ids{4} && empty->floodplains.empty() && empty->periods_q8 == Ids{5120},
          "cap restored lists and initialize all periods");
    m.OnPostWorldBuilderMapLoad(f.settings);
    check(river->floodplains.size() == 32 && m.floodplain_river_ids[8] == Ids{4,4},
          "post-load rebuild replaces local list and appends to reverse index");
}

void prevention() {
    Fixture f;
    auto& m = f.manager;
    auto& model = m.EditRiverModel();
    check(m.GetFloodPreventionDistrict() == -1 && m.GetFloodPreventionBuilding() == -1, "empty definitions");
    m.districts = {{1,false},{-1,true},{2,true},{3,true}};
    m.buildings = {{-1,true},{2,false},{0,true},{1,true}};
    check(m.GetFloodPreventionDistrict() == 2 && m.GetFloodPreventionBuilding() == 0,
          "first valid prevention join in each definition collection");
    auto* river = m.AddRiver(4);
    river->type = 6;
    river->custom_name = "East";
    int owner = -9;
    check(!model.HasWonderOnFloodplain(f.rules,0,99,false,-1,owner) &&
          m.HasWonderOnFloodplain(0,6,true,-1,owner) && owner == -9,
          "missing and non-floodable cases preserve owner");
    river->floodplains = {3,4,5};
    Ids seen;
    check(m.IsFloodplainRevealed(6,1,[&](int p,int i) {
              seen.push_back(i);
              return p == 1 && i == 4;
          }) && seen == Ids{3,4} && !m.IsFloodplainRevealed(3,1,{}), "reveal short circuit");
    check(m.AvoidsRandomEvent(3,1,[](int plot,int event) { return plot == 3 && event == 1; }),
          "forward both arguments to damage model");
    auto& plot = f.rules.plots[4];
    plot.owner = 2;
    plot.city_id = 44;
    plot.wonder = 0;
    CityBuildings buildings{{{-1}}};
    f.rules.cities.push_back({{2,44},8,&buildings});
    plot_yield::DistrictState wonder{8,false,false,false,7};
    plot_yield::DistrictState dam{2,true,false,false,6};
    check(!m.HasWonderOnFloodplain(0,6,false,-1,owner), "wonder needs a district");
    plot.district = &wonder;
    check(!m.HasWonderOnFloodplain(0,6,false,-1,owner), "completion required even with flag off");
    buildings.entries[0].location = 4;
    wonder.pillaged = true;
    check(!m.HasWonderOnFloodplain(0,6,false,-1,owner) && owner == -9, "pillaged wonder rejected");
    wonder.pillaged = false;
    check(!m.HasWonderOnFloodplain(0,6,true,7,owner) &&
          model.HasWonderOnFloodplain(f.rules,0,6,false,2,owner) && owner == 7,
          "filter by plot owner, report district owner");
    f.rules.plots[5].district = &dam;
    Random gameplay;
    re::Damage damage;
    f.events.prevention_districts[6] = 55;
    check(f.events.FloodRiver(6,1,1,owner,damage,gameplay) && owner == 6 &&
          river->floods.back().prevented, "live qualifying district takes precedence");
    dam.pillaged = true;
    re::HistoricalEvent record;
    record.start_turn = 2;
    f.climate.halt_flood_fertility = true;
    int signal = -1;
    f.events.effects.prevention_signal = [&](int p,int,int) { signal = p; };
    f.events.TriggerRiverEvent({1,0,6},record,gameplay);
    check(signal == 7 && record.name == "East" && !gameplay.calls, "live wonder and river name reach history");
    wonder.pillaged = true;
    f.events.definitions.front().damage = {{1,0}};
    f.events.effects.avoids = [](int plot,int) { return plot == 4; };
    check(!f.events.FloodRiver(6,1,3,owner,damage,gameplay) && gameplay.calls == 2 &&
          !river->floods.back().prevented && river->floods.size() == 3,
          "losing both protections resumes damage rolls except at the avoided plot");
}
} // namespace

int main() {
    try {
        river_slot();
        model();
        instance_edges();
        manager_edges();
        discovery();
        names();
        periods();
        generation();
        restoration();
        prevention();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Map::River::Instance
// XP2 test 0x2de9b90
void test_0x2de9b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de9b90";
}
// XP2 test 0x2d72510
void test_0x2d72510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d72510";
}
// XP2 test 0x21d5a00
void test_0x21d5a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5a00";
}
// XP2 test 0x2d61460
void test_0x2d61460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d61460";
}
// XP2 test 0x2de3fa0
void test_0x2de3fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de3fa0";
}
// XP2 test 0x2de3ee0
void test_0x2de3ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de3ee0";
}
// XP2 test 0x2dea3e0
void test_0x2dea3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dea3e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::River::Manager
// XP2 test 0x2dea460
void test_0x2dea460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dea460";
}
// XP2 test 0x2dea490
void test_0x2dea490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dea490";
}
// XP2 test 0x2de61f0
void test_0x2de61f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de61f0";
}
// XP2 test 0x2de6210
void test_0x2de6210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de6210";
}
// XP2 test 0x2de6250
void test_0x2de6250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de6250";
}
// XP2 test 0x2de6270
void test_0x2de6270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de6270";
}
// XP2 test 0x2de6300
void test_0x2de6300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de6300";
}
// XP2 test 0x2de6450
void test_0x2de6450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de6450";
}
// XP2 test 0x2de66e0
void test_0x2de66e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de66e0";
}
// XP2 test 0x2de8600
void test_0x2de8600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de8600";
}
// XP2 test 0x2d61440
void test_0x2d61440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d61440";
}
// XP2 test 0x29efc10
void test_0x29efc10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29efc10";
}
// XP2 test 0x21d5730
void test_0x21d5730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5730";
}
// XP2 test 0x21d5750
void test_0x21d5750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::River::RiverDataModel
// XP2 test 0x2de4d20
void test_0x2de4d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de4d20";
}
// XP2 test 0x2de4dd0
void test_0x2de4dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2de4dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::NamedRiverTypes, 1>::WeightedElement
// XP2 test 0x2ded0a0
void test_0x2ded0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ded0a0";
}
// XP2 test 0x2ded220
void test_0x2ded220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ded220";
}
#endif // XP2 scaffold
