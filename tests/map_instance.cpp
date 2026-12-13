#include "c6/map_instance.hpp"
#include "c6/game_components.hpp"
#include "c6/builder_operations.hpp"
#include "c6/unit_activation.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace {
using namespace c6;
using namespace c6::map;
namespace init = c6::initialization;
namespace py = c6::plot_yield;

void check(bool passed, const char* message) {
    if (!passed) throw std::runtime_error(message);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, combat::HealthEffects,
                 movement::Reporter {
    void Kill(combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override {}
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override {}
    void Send(movement::Event) override {}
    void Run(init::Step step, Id, Id) override {
        if (step == init::Step::map_init_data)
            game.parameters.emplace(6, 3, 120, -150, false, false, 97);
        if (step == init::Step::initialize_map || step == init::Step::initialize_map_manager)
            throw std::runtime_error("unexpected fallback");
    }
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(religion::CityReligion&, Id, Id) override {}
    void ReportReligion(const religion::CityReligion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const religion::CityReligion&, const religion::CityReligion&, Id, bool) const override {
        return 0;
    }
    init::Configuration config;
    Processor processor;
    Random gameplay{true}, map_rng;
    Map map;
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules yields{map, defs};
    builder::World build{cities, yields};
    wonders::World land{build};
    visibility::Manager sight{game};
    harvest::World harvest{build, sight};
    terrain::Builder terrain{harvest, land};
    Instance world{map, terrain};

    Fixture(Id width = 5, Id height = 4, bool wrap = false) : map(width, height, wrap, false) {
        game.map_instance = &world;
        game.visibility = &sight;
        cities.plots.resize(map.GetPlotCount());
        cities.BindPlotYields(yields);
        defs.terrains.resize(4);
        defs.terrains[0].classes = {17, 13};
        defs.terrains[1].hills = true;
        defs.terrains[3].water = true;
        defs.features = {{71, true}, {72}};
        defs.resources.resize(2);
        defs.resources[1].hash = 0xabcd;
        defs.yields = {{11}, {12}};
        build.definitions.resize(3);
    }
};

void access() {
    Fixture f;
    auto& w = f.world;
    const auto& r = w;
    check(&w.GetAreaBuilder() == &r.GetAreaBuilder() && &w.area_builder.parent == &w &&
          &w.GetLandmassBuilder() == &r.GetLandmassBuilder() && &w.landmass_builder.parent == &w &&
          &w.GetRegionBuilder() == &r.GetRegionBuilder() && &r.GetRegionBuilder().map == &f.map &&
          &w.GetStartPositioner() == &r.GetStartPositioner() && &r.GetStartPositioner().game == &f.game,
          "builders belong to the same instance");
    check(&w.GetResourceBuilder() == &f.harvest && &r.GetResourceBuilder() == &f.harvest &&
          &w.GetTerrainBuilder() == &f.terrain && &r.GetTerrainBuilder() == &f.terrain &&
          &w.GetImprovementBuilder() == &f.build && &r.GetImprovementBuilder() == &f.build &&
          !w.GetRouteBuilder() && !r.GetRouteBuilder(), "borrowed builders");
    unit_pillage::World pillage{f.build, f};
    ResourceClimate climate;
    builder::Routes routes{pillage, climate};
    f.harvest.routes = &routes;
    check(w.GetRouteBuilder() == &routes && r.GetRouteBuilder() == &routes, "live route builder");
    check(&w.GetCityPlots() == &r.GetCityPlots() && &r.GetCityPlots().world == &f.cities &&
          &w.EditFeaturePlots() == &r.GetFeaturePlots() && &r.GetFeaturePlots().world == &f.harvest &&
          &w.EditCities() == &r.GetCities() && &w.EditCities() == &f.cities &&
          &w.EditUnits() == &r.GetUnits() && &w.EditUnits() == &f.grants.occupants,
          "shared plots, cities and units");
    check(&w.EditPlayerVisibility() == &f.sight && &w.GetPlayerVisibility() == &f.sight &&
          &r.GetPlayerVisibility() == &f.sight && &r.GetPlayerVisibility(-1) == &f.sight.GetVisibility(-1),
          "shared sight views");
    check(&w.EditAreas() == &r.GetAreas() && &w.areas.parent == &w &&
          &w.EditRegions() == &r.GetRegions() && &w.EditRegions() == &w.regions.container &&
          &w.EditLandmasses() == &r.GetLandmasses() && &w.landmasses.parent == &w &&
          &w.EditContinents() == &r.GetContinents() && &w.EditContinents() == &f.terrain.continents,
          "mutable and read-only containers");
}

struct Listener : components::Component {
    Id id;
    std::vector<Id>& log;
    Listener(Id i, std::vector<Id>& out) : id(i), log(out) {}
    void Initialize() override { log.push_back(id); }
    void Uninitialize() override { log.push_back(-id); }
};

void initialization_order() {
    Fixture f;
    auto& w = f.world;
    std::vector<Id> log;
    components::Context context;
    components::Game components(context, {});
    components.map = std::make_unique<components::Map>(components);
    for (Hash i : {1, 2})
        components.map->entries.push_back({i, "", {}, std::make_unique<Listener>(i, log)});
    f.game.components = &components;
    w.InitializeComponents();
    w.UninitializeComponents();
    check(log == std::vector<Id>{1, 2, -2, -1}, "reverse component teardown");
    log.clear();
    w.register_key = [&](std::string_view key) {
        check(key == "Feature", "property registration");
        log.push_back(3);
    };
    w.formation_movement = [&](Instance& owner) {
        check(owner.regions.initialized && owner.area_builder.finder, "builders before movement");
        log.push_back(4);
    };
    w.trade_movement = [&](Instance&) { log.push_back(5); };
    w.initialized = [&](Instance& owner) {
        check(owner.GetUnits().FindLayer(0) && owner.cities.initialized && owner.features.initialized,
              "signal after unit layer and plot managers");
        log.push_back(6);
    };
    f.game.allocation = {7};
    f.game.lists.ever_alive = {7};
    w.Initialize();
    check(log == std::vector<Id>{3, 4, 5, 1, 2, 6} &&
          w.GetPlayerVisibility(7).GetPlayerID() == 7, "default initialize");
    std::vector<Id> classes{9, 8, 7, 6, 5};
    InitializeUtilities(f.defs, classes);
    check(classes == std::vector<Id>{17, 8, 7, 6} && w.terrain_classes[0] == 17,
          "only first class copied, empty entries retain old value");
    auto* first = f.map.GetPlot(0);
    auto* finder = w.area_builder.GetPathfinder();
    f.sight.EditVisibility(7).SetGroupRevealed(visibility::own, 4, true);
    f.cities.EditCityAttributes(*first).SetPlayer(7);
    f.harvest.layouts[1] = {3};
    check(w.cities.Initialize() && w.features.Initialize() && f.harvest.layouts.contains(1) &&
          f.cities.plots.front().HasCityAttributes(), "idempotent plot manager setup");
    w.regions.container.Add();
    w.terrain.continents.push_back({});
    w.owned_plots = 8;
    f.harvest.resource_count[0] = 4;
    f.terrain.land_plots = 8;
    f.harvest.natural_wonders = 9;
    log.clear();
    w.Reset({5, 4, -111, 120, false, false, 21});
    check(!w.cities.initialized && !w.features.initialized && f.harvest.layouts.empty() &&
          !f.cities.plots[0].HasCityAttributes() && !w.GetRegions().GetCount() &&
          w.terrain.continents.empty() && w.GetOwnedPlotCount() == 0 && !w.GetResourceCount(0) &&
          !w.GetNaturalWonderCount() && !w.GetLandPlotCount(), "reset counts and old containers");
    check(f.map.GetPlot(0) == first && w.area_builder.GetPathfinder() == finder && finder->force_reset &&
          f.map.GetTopLatitude() == -90 && f.map.GetBottomLatitude() == 90 &&
          f.map.GetMapSize() == 21 && f.sight.GetPlayerCount() == 1, "same shape, independent clamp");
    w.InitPlots();
    check(w.cities.initialized && w.features.initialized && f.map.GetPlot(0) == first &&
          f.sight.GetVisibility(7).IsRevealedToGroup(visibility::own, 4), "retained visibility");
    w.cities.Uninitialize();
    w.features.Uninitialize();
    w.cities.Uninitialize();
    w.features.Uninitialize();
    check(!w.cities.initialized && !w.features.initialized, "repeat teardown");
    log.clear();
    w.Initialize({4, 3, 87, -88, true, false, 123});
    check(log == std::vector<Id>{4, 5, 1, 2, 6} && f.map.GetPlotCount() == 12 &&
          f.map.GetPlot(11)->location == PlotCoord{3, 2} && f.map.GetPlot(-1, 2)->index == 11 &&
          !f.map.GetPlot(12) && w.GetUnits().width == 4 && w.GetUnits().height == 3 &&
          f.build.tiles.size() == 12 && w.regions.owners.size() == 12 &&
          f.cities.plots.size() == 12 && f.yields.plots.size() == 12 &&
          !f.sight.GetVisibility(7).IsRevealedToGroup(visibility::own, 4), "new dimensions");
    f.sight.Destroy();
    f.sight.InitializePlayer(7);
    check(!f.sight.GetPlayerCount() && f.sight.GetVisibility(1000).GetPlayerID() == 1000,
          "destroy drops allocated players, cached all-visible instance remains");
    w.Reset({2, 6, 87, -88, false, true, 11});
    w.InitPlots();
    check(f.map.GetPlot(11)->location == PlotCoord{1, 5} && w.area_builder.finder->GetHeight() == 6,
          "same area reshaped");
    w.Reset({7, 2, 85, -85, false, false, 12});
    check(f.map.GetPlotCount() == 14 && !f.map.GetPlot(0) && !w.features.initialized,
          "new geometry precedes allocation");
    w.InitPlots();
    check(f.map.GetPlot(13)->location == PlotCoord{6, 1}, "row-major coordinates");
    f.defs.resources.clear();
    f.harvest.resource_count = {3};
    w.Reset({2, 6, 87, -88, true, false, 11});
    check(f.harvest.resource_count == std::vector<Id>{3}, "zero definitions skip map vector edits");
    check(!f.gameplay.calls && !f.map_rng.calls, "no RNG");
}

void generation() {
    Fixture f;
    f.config.world_builder = true;
    f.config.map_seed = 113;
    std::vector<Id> shapes;
    f.world.initialized = [&](Instance& w) { shapes.push_back(w.grid.GetPlotCount()); };
    check(f.game.InitializeNewGame() && shapes == std::vector<Id>{20, 18} &&
          f.map.GetMapSize() == 97 && f.map_rng.seed == 113 && !f.map_rng.calls &&
          !f.gameplay.calls && f.grants.occupants.GetLayerCount() == 1, "live generation sequence");
}

void counts() {
    Fixture f;
    auto& w = f.world;
    w.Initialize();
    w.ChangeLandPlotCount(3);
    w.ChangeOwnedPlots(-2);
    w.ChangeNaturalWonderCount(5);
    w.ChangeResourceCount(1, 9);
    w.ChangeLandResourceCount(1, -1);
    check(w.GetOwnedPlotCount() == -2 && w.GetLandPlotCount() == 3 && w.GetNaturalWonderCount() == 5 &&
          w.GetResourceCount(0xabcd) == 9 && w.GetResourceCount(1) == 9 && !w.GetResourceCount(72) &&
          w.GetLandResourceCount(0xabcd) == -1 && !w.GetLandResourceCount(UINT32_MAX),
          "signed counts, hash and index resolution");
    f.terrain.ApplyTerrainType(f.map.GetPlot(0), 0);
    f.harvest.SetResourceType(*f.map.GetPlot(0), 1, 3);
    check(w.GetLandPlotCount() == 4 && w.GetResourceCount(1) == 10 &&
          w.GetLandResourceCount(1) == 0, "live terrain and harvest mutations");
    f.harvest.layouts[2] = {13, 2};
    for (Id i : {2, 13, 17}) {
        f.yields.plots[i].feature = 0;
        if (i != 17) f.harvest.feature_plots[i].layout = 2;
    }
    check(GetLowestPlotIndex(f.harvest.layouts.at(2)) == 2 && w.GetFeatureCount(71) == 2 &&
          w.GetFeatureCount(0) == 2 && w.GetFeatureCount(72) == 0 && !w.GetFeatureCount(73),
          "one count per layout and standalone feature");
    f.yields.plots[2].feature = -1;
    check(w.GetFeatureCount(71) == 1, "unmatched lowest member");
}

void records() {
    Fixture f;
    auto& w = f.world;
    w.Initialize();
    Areas empty(w);
    check(&empty.parent == &w && !empty.GetCount(), "area container constructor");
    auto& pool = w.EditAreas();
    const auto& read = w.GetAreas();
    pool.Initialize();
    check(!pool.GetCount() && !pool.Get(-1) && !read.FindBiggestArea(false), "empty area pool");
    auto* a = pool.Add();
    auto* b = pool.Add();
    auto* c = pool.Add();
    a->Initialize(a->GetID(), false);
    b->Initialize(b->GetID(), true);
    c->Initialize(c->GetID(), false);
    check(a->GetID() == 0x10000 && read.Get(0) == a && pool.Get(0x20001) == b &&
          c->GetID() == 0x30002 && read.GetAreas().entries.size() == 3 &&
          read.GetCount() == 3 && read.GetLandCount() == 2 && b->IsWater() &&
          !read.FindBiggestArea(true), "generation and empty areas");
    a->ChangePlotCount(3);
    b->ChangePlotCount(8);
    c->ChangePlotCount(3);
    check(read.FindBiggestArea(false) == a && read.FindBiggestArea(true) == b &&
          a->GetPlotCount() == 3, "first maximum");
    a->ChangeCoastalPlotCount(2);
    a->ChangeCoastalHillMountainCount(1);
    a->SetMountains(true);
    a->SetCanyons(true);
    a->ChangeRiverEdgeCount(7);
    a->ChangeNaturalWonderCount(-1);
    check(a->GetCoastalPlotCount() == 2 && a->GetCoastalHillMountainCount() == 1 &&
          !a->HasNoFlatCoast() && a->IsMountains() && a->IsCanyons() &&
          a->GetRiverEdgeCount() == 7 && a->GetTotalNaturalWonders() == -1, "area counts");
    a->ChangeCoastalHillMountainCount(1);
    a->ChangeResourceCount(0, -2);
    a->ChangeResourceCount(-1, 13);
    a->ChangeResourceCount(1, 9);
    f.build.areas.at(a->id).ChangeImprovementCount(1, 3);
    f.build.areas.at(b->id).ChangeImprovementCount(1, 4);
    check(a->HasNoFlatCoast() && a->GetResourceCount(1) == 9 && a->GetTotalResources() == 7 &&
          a->GetImprovementCount(1) == 3 && a->GetTotalImprovements() == 3 &&
          read.GetImprovementCount(1) == 7, "shared area vectors");
    Boundaries box;
    box.north = 3;
    box.south = 0;
    a->SetBoundaries(box);
    Id top = 0;
    a->GetTopAndBottomLatitudes(&top, nullptr);
    check(top == 45 && a->GetBoundaries() == box && a->GetAreaMaxLatitude() == 90 &&
          a->GetAreaMinLatitude() == 45, "absolute latitude and null output");
    a->revealed[15] = 9;
    a->player_yields.at(42).at(1) = 8;
    a->Reset();
    check(a->GetID() == 0x10000 && !a->plots && !a->mountains && !a->canyons &&
          !a->GetRiverEdgeCount() && !a->GetTotalResources() && !a->GetTotalNaturalWonders() &&
          !a->GetTotalImprovements() && !a->GetBoundaries().east && !a->revealed[15] &&
          !a->player_yields.at(42).at(1), "complete area reset preserves ID");
    b->Uninitialize();
    check(!b->plots && !b->water && b->GetID() == 0x20001, "uninitialize");
    pool.Remove(1);
    Id index = -1;
    check(read.First(index) == a && index == 1 && read.Next(index) == c && index == 3 &&
          !read.Next(index) && pool.First(index, true) == c && index == 1 &&
          pool.Next(index, true) == a && index == -1 && !pool.Next(index, true) &&
          read.First(index, true) == c && read.Next(index, true) == a && pool.First(index) == a &&
          pool.Next(index) == c, "forward and reverse iteration skip holes");
    check(pool.GetCount() == 2 && !pool.Get(1) && pool.Add()->GetID() == 0x40001 &&
          pool.Get(0x20001) == pool.Get(1), "recycle by low word");
    pool.Clear();
    check(!pool.GetCount() && f.build.areas.empty() && f.harvest.area_resources.empty() &&
          pool.Add()->GetID() == 0x10000, "clear restarts generation");
    w.Initialize({8, 4, 90, -90, false, true, 1});
    a = pool.Add();
    a->Initialize(a->GetID(), false);
    box.east = 7;
    box.west = 2;
    a->SetBoundaries(box);
    check(a->GetAreaMaxLatitude() == 225 && !a->GetAreaMinLatitude(), "vertical uses height");
}

void landmasses() {
    Fixture f;
    Landmasses empty(f.world);
    check(&empty.parent == &f.world && empty.slots.entries.capacity() >= 16,
          "landmass container constructor");
    auto& pool = f.world.EditLandmasses();
    const auto& read = f.world.GetLandmasses();
    check(read.GetLandmasses().entries.capacity() >= 16, "landmass reserve");
    Landmass value;
    check(value.GetID() == -1 && !value.GetPlotCount() && value.IsWater() &&
          value.GetCentroid() == PlotCoord{-1, -1}, "landmass constructor");
    value.SetID(42);
    check(value.GetID() == 42, "landmass ID");
    auto* land = pool.Add();
    check(pool.Get(0) == land && read.Get(0x10000) == land && land->GetID() == 0x10000,
          "landmass slots");
    land->Initialize(land->GetID(), false);
    land->ChangeCentroid({-5, 7});
    land->ChangePlotCount(2);
    check(!land->IsWater() && land->GetCentroid() == PlotCoord{-2, 3}, "signed centroid");
    land->ChangeCentroid({2, 3});
    land->ChangePlotCount(0);
    check(land->GetCentroid() == PlotCoord{-1, 5}, "centroid after movement");
    land->ChangePlotCount(-3);
    check(land->GetPlotCount() == -1 && land->GetCentroid() == PlotCoord{-1, -1},
          "nonpositive size invalidates centroid");
    pool.Remove(0);
    check(!pool.Get(0) && pool.Add()->GetID() == 0x20000, "landmass removal");
    pool.Clear();
    check(!pool.Get(0) && pool.Add()->GetID() == 0x10000, "landmass clear");
}

void fill() {
    Fixture f(6, 5);
    auto& w = f.world;
    w.Initialize();
    AreaBuilder new_area(w);
    LandmassBuilder new_landmass(w);
    check(&new_area.parent == &w && !new_area.GetPathfinder() &&
          &new_landmass.parent == &w && !new_landmass.current, "fresh builders");
    auto& area = w.GetAreaBuilder();
    auto& land = w.GetLandmassBuilder();
    area.Initialize();
    land.Initialize();
    auto* finder = area.GetPathfinder();
    finder->path.destination = {-1, -1};
    check(finder && !finder->heuristic && finder->force_reset &&
          area.PathDest({-1, -1}) && !area.PathDest({1, -1}), "unreachable destination");
    for (Id i = 0; i < 30; ++i) f.terrain.ApplyTerrainType(f.map.GetPlot(i), i < 12 ? 3 : 0);
    f.terrain.ApplyTerrainType(f.map.GetPlot(12), 1);
    f.yields.plots[19].terrain = 2;
    f.cities.plots[19].impassable = f.yields.plots[19].impassable = true;
    f.terrain.edges[12].rivers = 7;
    f.build.tiles[12].SetResourceCount(4);
    f.yields.plots[12].resource = 1;
    f.yields.plots[12].improvement = 1;
    f.harvest.layouts[1] = {13, 12};
    for (Id i : {12, 13}) {
        f.harvest.feature_plots[i].layout = 1;
        f.yields.plots[i].feature = 0;
    }
    movement::PathNode sea{0, 1}, coast{0, 2}, peak{1, 3}, plain{1, 2};
    check(area.AreaValid(nullptr, sea) && !area.AreaValid(&sea, coast) &&
          !area.AreaValid(&coast, peak) && area.AreaValid(&coast, plain) &&
          land.LandmassValid(nullptr, sea) && !land.LandmassValid(&sea, coast) &&
          land.LandmassValid(&coast, peak), "impassability only splits areas");
    area.current = w.areas.Add();
    area.current->Initialize(area.current->id, false);
    check(area.JoinArea(coast, 2) && !area.current->plots && area.JoinArea(coast, 3) &&
          area.current->plots == 1 && area.current->GetResourceCount(1) == 8 &&
          !area.current->GetImprovementCount(1) && area.current->GetRiverEdgeCount() == 1 &&
          area.current->GetTotalNaturalWonders() == 1, "closed node resource and river quirks");
    land.current = w.landmasses.Add();
    land.current->Initialize(land.current->id, false);
    check(land.JoinLandmass(coast, 1) && !land.current->plots && land.JoinLandmass(coast, 3) &&
          land.JoinLandmass(coast, 3) && land.current->plots == 1, "landmass avoids duplicate seed");
    land.Recalculate();
    land.Calculate();
    check(w.landmasses.slots.entries.size() == 2 && w.landmasses.Get(1)->plots == 18 &&
          w.landmasses.Get(1)->centroid == PlotCoord{2, 3}, "one pass over assigned landmasses");
    area.Recalculate();
    area.Calculate();
    auto* middle = w.areas.Get(1);
    check(w.areas.GetCount() == 3 && w.areas.Get(0)->water && w.areas.Get(0)->plots == 12 &&
          middle->plots == 17 && middle->GetCoastalPlotCount() == 6 &&
          middle->GetCoastalHillMountainCount() == 1 && middle->GetTotalNaturalWonders() == 1 &&
          middle->GetRiverEdgeCount() == 1 && middle->GetResourceCount(1) == 8 &&
          w.areas.Get(2)->IsMountains() && w.areas.Get(2)->plots == 1, "area partition");
    check(w.View(12).GetAreaID() == middle->id && w.View(19).GetLandmass()->second == 18 &&
          w.View(19).GetLandmass() == w.View(12).GetLandmass() &&
          w.starts.landmasses.size() == 2 && f.terrain.landmass_centroids.at(0x20001) == PlotCoord{2, 3} &&
          w.regions.areas.size() == 3 && w.regions.areas[2].mountains &&
          f.terrain.areas.GetCountOfSize(2, true) == 1, "plot, start and terrain bindings");
    w.regions.analyze_whole_map = [](regions::Analysis&) {};
    f.terrain.AnalyzeChokepoints();
    check(w.View(12).GetRegion()->GetArea() == Hash(middle->id) && !w.View(19).GetRegion() &&
          !f.gameplay.calls && !f.map_rng.calls, "area into region pass without RNG");
}

void seam() {
    Fixture f(5, 3, true);
    auto& w = f.world;
    w.Initialize();
    for (Id i = 0; i < 15; ++i) f.terrain.ApplyTerrainType(f.map.GetPlot(i), i % 5 == 2 ? 3 : 0);
    w.area_builder.Recalculate();
    check(w.areas.GetCount() == 2 && w.landmasses.slots.entries.size() == 2 &&
          w.View(0).GetAreaID() == w.View(4).GetAreaID(), "horizontal seam");
    w.Initialize({5, 3, 90, -90, false, false, 1});
    for (Id i = 0; i < 15; ++i) f.terrain.ApplyTerrainType(f.map.GetPlot(i), i % 5 == 2 ? 3 : 0);
    w.area_builder.Recalculate();
    check(w.areas.GetCount() == 3 && w.landmasses.slots.entries.size() == 3 &&
          w.View(0).GetAreaID() != w.View(4).GetAreaID(), "reused finder changes wrap flags");
}

void archive(bool inferred) {
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);
    Fixture f(106, 66);
    auto& w = f.world;
    f.defs.terrains.assign(17, {});
    for (Id i = 1; i < 15; i += 3) f.defs.terrains[i].hills = true;
    f.defs.terrains[15].water = f.defs.terrains[16].water = true;
    w.Initialize();
    std::vector<Id> area(6996), land(6996);
    for (Id i = 0; i < 6996; ++i) {
        auto& plot = f.yields.plots[i];
        Id terrain;
        bool impassable;
        std::cin >> terrain >> impassable >> area[i] >> land[i];
        check(f.terrain.ApplyTerrainType(f.map.GetPlot(i), terrain), "archive terrain");
        // Restore the saved flag after the terrain setter resolves its own rules.
        f.cities.plots[i].impassable = plot.impassable = impassable;
    }
    w.area_builder.Recalculate();
    Id areas = 0, lands = 0, bounds = 0, sums = 0;
    for (Id i = 0; i < 6996; ++i) {
        areas += area[i] == f.build.tiles[i].area;
        lands += land[i] == f.cities.plots[i].landmass;
    }
    for (Id i = 0; i < 126; ++i) {
        Id id, size;
        Boundaries b;
        bool water, mountain, canyon;
        std::cin >> id >> size >> b.east >> b.north >> b.south >> b.west >> water >> mountain >> canyon;
        auto* a = w.areas.Get(id);
        bounds += a && a->id == id && a->plots == size && a->boundaries == b &&
                  a->water == water && a->mountains == mountain && a->canyons == canyon;
    }
    for (Id i = 0; i < 7; ++i) {
        Id id, size;
        bool water;
        PlotCoord sum;
        std::cin >> id >> size >> water >> sum.x >> sum.y;
        auto* a = w.landmasses.Get(id);
        sums += a && a->id == id && a->plots == size && a->sum == sum && a->water == water;
    }
    if (inferred) {
        check(w.GetLandPlotCount() == 5750 && w.areas.GetCount() == 126 &&
              w.landmasses.slots.entries.size() == 7 && areas == 6996 && lands == 6996 &&
              bounds == 126 && sums == 7, "inferred geography differs from save");
    } else {
        check(w.GetLandPlotCount() == 5749 && w.areas.GetCount() == 130 &&
              w.landmasses.slots.entries.size() == 8 && areas == 5361 && lands == 6995 &&
              bounds == 17 && sums == 6, "saved-input diagnostic changed");
    }
    check(!f.gameplay.calls && !f.map_rng.calls, "archived inputs consume no RNG");
    std::cout << (inferred ? "Inferred input. " : "Saved input. ") << w.GetLandPlotCount()
              << " land plots, " << w.areas.GetCount() << " areas and "
              << w.landmasses.slots.entries.size() << " landmasses. Saved plot links matched "
              << areas << "/6996 areas and " << lands << "/6996 landmasses. Matching records "
              << bounds << "/126 areas and " << sums << "/7 landmasses.\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2) {
        archive(std::string_view(argv[1]) == "--inferred");
        return 0;
    }
    access();
    initialization_order();
    generation();
    counts();
    records();
    landmasses();
    fill();
    seam();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
