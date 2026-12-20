#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Buildings.hpp"
#include "PlotRows.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Map/River/Manager.hpp"

#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using D = MapTurn::RiverDirection;
using Ids = std::vector<int>;
using Edges = eastl::vector<PlotCoord>;
namespace re = Simulation::RandomEvents;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{8, 6, true, false};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields rules{map, defs};
    GameCore::Map::River::Manager manager{rules};
    ResourceClimate resources{};
    GameCore::Game::Climate::Manager climate{resources, &rules};
    re::Manager events{climate};
    World::RandomEvents world{};
    MapTurn::FloodSettings settings{world, events, 2};

    Fixture() {
        manager.Reset();
        events.rivers = &manager;
        world.game_end = 101;
        events.definitions = {{.type=1, .effect_operator=re::floodplain, .frequencies={{2, 5}}}};
    }
};

void river_slot() {
    Components::Context context;
    GameCore::XP2::Game::Instance game{context, {}};
    check(!GameCore::Map::River::Manager::Get(game) && !GameCore::Map::River::Manager::Edit(game), "absent map");
    game.map = game.CreateMap();
    auto& map = *game.map;
    game.resolve_map = [&](std::string_view name) -> Components::MapFactory {
        return name == "Route" ? Test::MapFactory(name) : Components::MapFactory{};
    };
    map.RegisterComponents();
    check(map.route_index == 0 && map.feature_index == 1 && map.river_index == 2 &&
          !GameCore::Map::River::Manager::Get(game) && !GameCore::Map::River::Manager::Edit(game), "registration precedes creation");
    GameCore::Map::River::Manager::RegisterComponent(map, "River", [&](auto* owner) {
        check(owner == &map, "river factory receives live owner");
        return std::unique_ptr<GameCore::Map::River::Manager>(GameCore::Map::River::Manager::CreateComponent(owner));
    });
    check(map.river_index == 2 && map.m_kComponentRegistry.size() == 6, "registration keeps the existing slot");
    map.CreateComponents();
    auto& live = dynamic_cast<GameCore::Map::River::Manager&>(*map.EditComponentByIndex(2));
    const auto& fields = live.m_syncArchive.variables;
    check(fields.size() == 3 && fields[0].name == "m_NextRiverID" && fields[0].value == &live.next_id &&
          fields[1].value == &live.plot_river_ids && fields[2].value == &live.floodplain_river_ids,
          "river archive points to the active model");
    check(live.GetParent() == &map && live.active && !live.GetNumRivers(), "river manager parent and empty model");
    check(GameCore::Map::River::Manager::Get(game) == &live && GameCore::Map::River::Manager::Edit(game) == &live,
          "shared river manager");
    check(&GameCore::Map::River::Manager::Get(&map) == &live && &GameCore::Map::River::Manager::Edit(map) == &live,
          "map and game share the same river component");
    auto* row = GameCore::Map::River::Manager::Edit(&map).AppendRiver();
    check(GameCore::Map::River::Manager::Get(map).GetRiverByIndex(0) == row, "map lookup sees appended river");
    check(GameCore::Map::River::Manager::Get(game)->GetRiverByIndex(0) == row, "changes visible through const lookup");
    map.river_index = map.feature_index;
    check(!GameCore::Map::River::Manager::Get(game) && !GameCore::Map::River::Manager::Edit(game), "foreign slot");
}

void model() {
    GameCore::Map::River::Instance blank;
    check(blank.GetPlots().empty() && blank.GetEdges().empty() && blank.GetFloodplains().empty() &&
          blank.GetCustomName().IsEmpty() && blank.floods.empty() && blank.periods_q8.empty() &&
          blank.chances_q8.empty(), "constructed river containers");
    blank.EditPlots().push_back(19);
    check(&blank.EditPlots() == &blank.GetPlots() && blank.GetPlots() == eastl::vector<int>{19} &&
          blank.GetRiverFloodplains().empty(), "editing river plots leaves floodplain plots alone");
    using Interface = GameCore::Map::River::IRiverDataModel;
    static_assert(std::is_abstract_v<Interface>);
    auto owned = std::make_unique<GameCore::Map::River::RiverDataModel>();
    owned->rivers.push_back(&blank);
    owned->owned.push_back(std::make_unique<GameCore::Map::River::Instance>());
    owned->rivers.push_back(owned->owned.back().get());
    std::unique_ptr<Interface> erased = std::move(owned);
    erased.reset();
    check(blank.GetPlots() == eastl::vector<int>{19}, "virtual model deletion preserves borrowed river rows");
    GameCore::Map::River::RiverDataModel fresh;
    check(!fresh.next_id && !fresh.GetNumRivers() && fresh.owned.empty() &&
          fresh.plot_river_ids.empty() && fresh.floodplain_river_ids.empty(), "fresh river model");
    Fixture f;
    auto& m = f.manager;
    GameCore::Map::River::Manager initial{f.rules};
    check(initial.GetParent() == &f.map && !initial.GetNumRivers() && initial.plot_river_ids.empty(),
          "river manager starts with an empty model and the supplied parent");
    check(initial.AppendRiver()->id == 0, "before reset the archived ID starts at zero");
    Simulation::Map::LiveCityMap other{4, 3, false, false};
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
    check(first->id == 1 && first->GetType() == -1 && !first->discovering_civ && first->custom_name.IsEmpty(),
          "reset starts IDs at one and creates unnamed rows");
    first->SetType(12);
    first->SetDiscoveringCiv(0xdeadbeef);
    std::string name = "Water";
    first->SetCustomName(name.c_str());
    name.clear();
    check(first->GetType() == 12 && first->GetDiscoveringCiv() == 0xdeadbeef &&
          &first->GetCustomName() == &first->custom_name && first->GetCustomName() == "Water",
          "identity fields and copied custom name");
    auto* middle = m.AddRiver(8);
    middle->SetType(12);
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
    auto* reused = m.AddRiver(8);
    check(reused->GetType() == -1 && reused->GetCustomName().IsEmpty() && reused->plots.empty() &&
          reused->edges.empty() && reused->floodplains.empty(), "reused ID starts with fresh storage");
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
    check(r.plots == eastl::vector<int>{0,1,2} && r.ValidatePlotInRiver(1) && !r.ValidatePlotInRiver(3) &&
          !r.IsPlotInRiver(1,m), "rebuild deduplicates in edge order without touching the global table");
    m.plot_river_ids[1] = {31};
    check(r.IsPlotInRiver(1,m) && !r.IsEdgeInRiver(1,2,m) && r.GetRiverEdgeIndex(2,1,m) == -1,
          "both endpoints require global membership");
    m.plot_river_ids[2] = {31};
    check(r.IsEdgeInRiver(1,2,m) && r.IsEdgeInRiver(1,D::east,m) &&
          r.GetRiverEdgeIndex(1,2,m) == 1 && r.GetRiverEdgeIndex(2,D::west,m) == 1 &&
          !r.InsertEdge(1,2,0,m), "order-independent edge and duplicate rejection");
    check(r.InsertEdge(3,D::east,1,m) && r.InsertEdge(6,7,20,m) &&
          r.edges == Edges{{0,1},{3,4},{2,1},{2,2},{6,7}} && r.plots == eastl::vector<int>{0,1,3,4,2,6,7},
          "insert before edge and append beyond end");
    check(!r.RemoveEdge(4,5) && r.RemoveEdge(4,3) && r.RemoveEdge(7,D::west,f.map) &&
          r.plots == eastl::vector<int>{0,1,2}, "remove in reverse order even without global membership");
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
    check(m.EditRiverAtEdge(0,D::west) == b && !m.EditRiverAtEdge(0,D::northeast) &&
          a->GetEdgeCount() == 6 && b->GetEdgeCount() == 1, "live editable seam and missing edge");
    m.EditRiverAtEdge(0,D::west)->SetType(18);
    check(m.GetRiverAtEdge(7,D::east)->GetType() == 18, "reverse edge observes edit");
    m.RemoveRiverEdge(7,D::east,19);
    check(!b->GetEdgeCount() && m.EditRiverAtEdge(0,D::west) == a, "seam falls through after removal");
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
    GameCore::Random rng;
    rng.Initialize(3);
    check(MapTurn::choose_river_at_random(Ids{20,30,40},rng) == 40 && rng.calls == 1 &&
          rng.seed == 0xc5531b80, "uniform index uses gameplay stream");
    rng.Initialize(3);
    auto* a = m.AddRiver(7);
    auto* b = m.AddRiver(21);
    m.names.links = {{5,20},{5,20},{5,std::nullopt},{std::nullopt,80},{5,30},{9,40}};
    m.names.definitions = {{20,{5},"A"}, {30,{5},"B"}, {40,{9},"C"}, {50,{5,9},"D"},
                           {60,{std::nullopt,5},"E"}, {70,{},"F"}};
    m.names.ever_alive_major_civs = {9,5};
    GameCore::Random duplicate;
    duplicate.Initialize(2);
    check(m.ChooseRiverName(5,duplicate) == 20 && duplicate.seed == 0x838ccd13,
          "duplicate links retain weight and collection order");
    m.plot_river_ids[3] = {44,21,7};
    m.DiscoverRiver(3,5,rng);
    check(a->GetType() == 20 && b->GetType() == 30 && a->discovering_civ == 5 && b->discovering_civ == 5 &&
          rng.calls == 2 && rng.seed == 0x1bc3e5b9 && m.IsRiverInGame(20) &&
          m.GetRiverModel().IsRiverInGame(30) && !m.IsRiverInGame(60), "plot order and immediate reservation");
    m.DiscoverRiver(3,9,rng);
    check(a->GetType() == 20 && b->GetType() == 30 && rng.calls == 2, "already discovered rivers consume nothing");
    check(m.ChooseRiverName(5,rng) == 60 && rng.seed == 0x287d5dfe, "fallback skips other major names");
    a->discovering_civ = 0;
    b->SetType(-1);
    m.DiscoverRiver(3,5,rng);
    check(b->GetType() == 30 && a->GetType() == 70 && rng.calls == 5 && rng.seed == 0xd08e6fac,
          "unnamed or unknown discoverer permits a fresh choice with the old type reserved");
    m.names = {};
    check(m.ChooseRiverName(77,rng) == -1 && rng.calls == 5, "no names, no draw");
    a->SetType(-1);
    m.DiscoverRiver(3,77,rng);
    check(a->discovering_civ == 77 && a->GetType() == -1 && rng.calls == 5,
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
    a->SetType(8);
    b->SetType(9);
    c->SetType(8);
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
    check(&a->GetFloodPeriods() == &a->periods_q8 && a->periods_q8 == eastl::vector<FixedPointT<8>>{50, -1, FixedPointT<8>::FromRaw(7602), -1} &&
          a->chances_q8 == eastl::vector<FixedPointT<8>>{2, 0, FixedPointT<8>::FromRaw(862), 0}, "Q8 fractions, holes, last positive setting, non-flood skip");
    f.settings.realism = 3;
    a->StoreRiverFloodingData(f.settings);
    check(a->periods_q8 == eastl::vector<FixedPointT<8>>{50, -1, FixedPointT<8>::FromRaw(7602), -1} && a->chances_q8[2].GetRaw() == 862,
          "a subsequent missing frequency preserves the prior period and chance");
    a->SetType(1);
    b->SetType(2);
    a->floodplains = b->floodplains = {8};
    a->periods_q8.resize(3);
    b->periods_q8 = {50,20};
    b->chances_q8 = {2,5};
    model.floodplain_river_ids[8] = {99,11,12};
    check(model.IsPlotFloodable(8) && !model.IsPlotFloodable(-1) && !model.IsPlotFloodable(48) &&
          !model.IsPlotFloodable(2) && model.GetFloodPeriod(-1,0) == -256 &&
          model.GetFloodPeriod(8,0) == -256 && model.GetFloodPeriod(8,2) == 7602 &&
          model.GetFloodPeriod(8,3) == -256, "aggregate recalculates even negative periods");
    const auto& manager = f.manager;
    check(&a->GetRiverFloodplains() == &a->GetFloodplains() && a->GetRiverFloodplains() == eastl::vector<int>{8} &&
          manager.IsPlotFloodable(8) && manager.CanBeFlooded(8) && !manager.IsPlotFloodable(48) &&
          !manager.CanBeFlooded(2) && manager.GetFloodPeriod(-1,0).GetRaw() == -256 &&
          manager.GetFloodPeriod(8,2).GetRaw() == 7602, "manager preserves severity and signed raw period");
    model.floodplain_river_ids[3] = {99};
    check(manager.IsPlotFloodable(3) && !manager.CanBeFlooded(3) &&
          manager.GetFloodPeriod(3,0).GetRaw() == -256, "stale index has no named river or period");
    a->periods_q8[1] = 20;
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
    Test::ConstructionFixture f;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    Harvest::World harvest{f.builder,sight};
    GameCore::Map::Terrain::Builder builder{harvest,f.world};
    builder.features.resize(3);
    builder.features[0].valid_terrains = {0};
    builder.features[2].valid_terrains = {0};
    GameCore::Map::River::Manager m{f.yields};
    m.Reset();
    m.floodplain_features = {202,200};
    auto* a = m.AddRiver(4);
    auto* b = m.AddRiver(5);
    a->plots = {1,2,3,4,5,6,7,8};
    a->SetType(8);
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
    check(output == Ids{3,4,5} && std::ranges::equal(a->floodplains, output) && b->floodplains.empty() &&
          m.floodplain_river_ids[4] == Ids{4} && m.GetRiverForFloodplain(4) == 8 &&
          f.yields.plots[3].feature == 0 && f.yields.plots[4].feature == 2 && changes == Ids{3,5} &&
          b->periods_q8 == eastl::vector<FixedPointT<8>>{20} && a->periods_q8 == b->periods_q8,
          "apply terrain in order, clear output, store periods on empty rivers too");
    m.GenerateFloodplains(false,2,6,nullptr,builder,settings.settings);
    check(a->floodplains == eastl::vector<int>{3,4,5,3,4,5} && m.floodplain_river_ids[4] == Ids{4,4},
          "repeat generation appends claims and accepts null output");
}

void restoration() {
    Fixture f;
    auto& m = f.manager;
    f.defs.features = PlotRows::features({{220},{221}});
    m.floodplain_features = {220};
    auto* river = m.AddRiver(4);
    river->plots = {0,1,2,3,4,5,6,7,8,9,10,11};
    for (int i : {0,1,4,6,7,10,11}) f.rules.plots[i].feature = 0;
    f.rules.plots[5].feature = 1;
    check(m.HasFloodplainFeature(0) == 0 && m.HasFloodplainFeature(5) == -1 &&
          m.HasFloodplainFeature(2) == -1 && m.HasFloodplainFeature(99) == -1, "feature hash membership");
    eastl::vector<int> out{55};
    check(m.FindFloodplain(*river,out) && out == eastl::vector<int>{7,6,4}, "discard short run, span one gap, stop at two");
    river->plots = {0,1,2,3};
    check(m.FindFloodplain(*river,out) && out == eastl::vector<int>{1,0}, "short final run survives");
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
          m.floodplain_river_ids[8] == Ids{4} && empty->floodplains.empty() && empty->periods_q8 == eastl::vector<FixedPointT<8>>{20},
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
    river->SetType(6);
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
    GameCore::City::Buildings buildings{{{-1}}};
    f.rules.cities.push_back({{2,44},8,&buildings});
    PlotYield::DistrictState wonder{8,false,false,false,7};
    PlotYield::DistrictState dam{2,true,false,false,6};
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
    GameCore::Random gameplay;
    re::Damage damage;
    f.events.prevention_districts[6] = 55;
    check(f.events.FloodRiver(6,1,1,owner,damage,gameplay) && owner == 6 &&
          river->floods.back().prevented, "live qualifying district takes precedence");
    dam.pillaged = true;
    GameCore::Game::HistoricalEvent record;
    record.start_turn = 2;
    f.climate.EditValues().halt_flood_fertility = true;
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

// XP2 test 0x2dea3e0 Instance::toString
