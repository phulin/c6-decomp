#include "c6/terrain.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::terrain;
namespace init = c6::initialization;
namespace py = c6::plot_yield;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter {
    init::Configuration config;
    Processor processor;
    Random gameplay{true}, map_rng;
    Map map{32, 16, true, false};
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
    visibility::Manager sight{game};
    harvest::World harvest{build, sight};
    wonders::World land{build};
    Builder b{harvest, land};
    const Plot& p = *map.GetPlot(0, 6);
    py::Plot& tile = yields.plots.at(p.index);

    Fixture() {
        cities.plots.resize(map.GetPlotCount());
        defs.terrains.resize(17);
        defs.terrains[1].hash = 0x83e7c630;
        defs.terrains[15].water = defs.terrains[16].water = true;
        defs.features = {{5000}, {5001, true}, {5002, true}, {5003}};
        defs.districts = {{py::city_center}};
        b.features.resize(defs.features.size());
        for (auto& def : b.features) def.valid_terrains = {0};
        for (Id index = 0; index < Id(map.GetPlotCount()); ++index) terrain_at(index, 0);
        b.land_plots = map.GetPlotCount();
        config.slots[0] = init::Slot{3, 1, 2, init::major};
        game.allocation = {0};
        game.lists.alive = game.lists.ever_alive = {0};
        game.local_observer = 0;
        sight.Initialize(32, 16, true, false);
    }

    Id neighbor(Id d) const { return map.GetAdjacentPlot(p.location, d)->index; }
    void terrain_at(Id index, Id type) {
        auto& plot = yields.plots.at(index);
        plot.terrain = type;
        cities.plots.at(index).terrain = type;
        cities.plots.at(index).water = plot.IsWater(defs);
    }

    void Send(movement::Event) override {}
    void Run(init::Step, Id, Id) override {}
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
};

void placement() {
    Fixture f;
    auto& b = f.b;
    auto& def = b.features[0];
    const auto& p = f.p;
    const FeatureParam ordinary(0), directed(0, 4);
    check(ordinary.direction == -1 && directed.direction == 4 && directed.type == 0, "parameters");
    check(b.CanHaveFeature(p, 0) && !b.CanHaveFeature(p, 5000), "query takes indices only");
    f.tile.feature = 1;
    check(!b.CanHaveFeature(p, 0) && b.CanHaveFeature(p, directed, {true, true}), "existing feature");
    py::DistrictState district{0};
    f.tile.district = &district;
    check(b.CanHaveFeature(p, -1) && !b.CanHaveFeature(p, ordinary, {true, true}), "city and removal");
    f.tile.district = nullptr;
    f.tile.feature = -1;
    def.requires_river = true;
    check(!b.CanHaveFeature(p, 0), "river required");
    auto& e = b.edges[p.index];
    e.river_crossings = 1 << 4;
    check(e.IsRiverCrossing(4) && !e.IsRiverCrossing(-1) && e.IsRiverCrossing(36) &&
          b.IsRiverSide(p) && !b.IsRiverAdjacent(p) && b.CanHaveFeature(p, 0), "river side");
    def.no_river = true;
    check(b.CanHaveFeature(p, 0), "no river and requires river use different queries");
    const Id west = f.neighbor(4);
    auto& other = f.yields.plots[west];
    other.river = true;
    check(b.IsRiverAdjacent(p) && !b.CanHaveFeature(p, 0), "adjacent river");
    other.river = false;
    def.no_river = def.requires_river = false;
    def.coast = true;
    check(!b.CanHaveFeature(p, 0), "coast required");
    f.terrain_at(west, 15);
    f.cities.plots[west].landmass = 1;
    f.cities.landmass_sizes[1] = 10;
    check(b.CanHaveFeature(p, 0), "ocean");
    def.no_coast = true;
    check(!b.CanHaveFeature(p, 0), "no coast");
    def.no_coast = def.coast = false;
    f.cities.landmass_sizes[1] = 9;
    def.lake = true;
    check(!b.CanHaveFeature(p, 0) && b.CanHaveFeature(*f.map.GetPlot(west), 0), "lake exception");
    def.lake = false;
    def.valid_terrains.push_back(15);
    check(!b.CanHaveFeature(*f.map.GetPlot(west), 0), "cannot occupy lake");
    def.adjacent_terrains = {-1, 15};
    def.adjacent_features = {-1, 1};
    check(!b.CanHaveFeature(p, 0), "adjacent feature required");
    other.feature = 1;
    check(b.CanHaveFeature(p, 0), "both adjacency lists");
    def.not_adjacent_terrains = {15};
    check(!b.CanHaveFeature(p, 0), "excluded terrain");
    def.not_adjacent_terrains.clear();
    def.no_adjacent_features = true;
    check(!b.CanHaveFeature(p, 0), "no adjacent features");
    f.config.map_world_builder = true;
    check(b.CanHaveFeature(p, 0), "world builder skips adjacency");
    def.follow_rules_in_wb = true;
    check(!b.CanHaveFeature(p, 0), "world builder respects flag");
    def.follow_rules_in_wb = false;
    def.valid_terrains.clear();
    check(!b.CanHaveFeature(p, 0), "world builder still checks valid terrains");
    f.tile.terrain = -1;
    check(b.CanHaveFeature(p, 0), "missing terrain definition");
}

void distances() {
    Fixture f;
    auto& b = f.b;
    auto& def = b.features[0];
    const auto& p = f.p;
    const Id west2 = f.map.GetPlot(30, 6)->index;
    f.yields.plots[west2].feature = 1;
    def.min_distance_wonder = 2;
    check(!b.NaturalWonderDistanceCheck(p, 0) && !b.CanHaveFeature(p, 0), "wonder inclusive across seam");
    def.min_distance_wonder = 1;
    check(b.NaturalWonderDistanceCheck(p, 0), "outside wonder range");
    def.not_near_features = {-1, 1};
    check(b.IsNearFeature(p, 1) && !b.CanHaveFeature(p, 0), "512 plots times Q8 1");
    b.avoid_feature_max_threshold = 1;
    check(!b.IsNearFeature(p, 1) && b.CanHaveFeature(p, 0), "avoidance capped");
    b.avoid_feature_max_threshold = 24;
    b.avoid_feature_max_multiplier = 0.0039f;
    check(!b.IsNearFeature(p, 1), "multiplier quantizes to zero");
    f.tile.feature = 3;
    b.avoid_feature_max_multiplier = 0.004f;
    check(!b.IsNearFeature(p, 3), "exclude self");
    f.tile.feature = -1;
    def.not_near_features.clear();
    def.valid_terrains = {15};
    f.terrain_at(p.index, 15);
    for (Id d = 0; d < 6; ++d) f.terrain_at(f.neighbor(d), 15);
    def.max_distance_land = 1;
    check(!b.CanHaveFeature(p, 0), "no land within one");
    def.min_distance_land = def.max_distance_land = 2;
    check(b.CanHaveFeature(p, 0), "minimum equality permits land");
    f.terrain_at(f.neighbor(0), 0);
    check(!b.CanHaveFeature(p, 0), "land inside minimum");
    def.min_distance_land = 1;
    check(b.CanHaveFeature(p, 0), "minimum one is skipped");
}

void shapes() {
    Fixture f;
    auto& b = f.b;
    auto& def = b.features[2];
    const auto& p = f.p;
    const auto location = p.location;
    const FeatureParam param(2, 1);
    const FeatureCheckOptions single{false, false};
    const Id east = f.neighbor(1), right = f.neighbor(2), left = f.neighbor(0);
    const Id twice = f.map.GetAdjacentPlot(f.map.GetPlotXY(east), 1)->index;
    const Id corner = f.map.GetAdjacentPlot(f.map.GetPlotXY(right), 1)->index;
    std::vector<Id> out;
    def.tiles = 2;
    check(b.TwoAdjacent(location, param, single, out) && out == std::vector{east}, "pair");
    out.clear();
    check(b.ThreeAdjacent(location, param, single, out) && out == std::vector{east, twice}, "line");
    out.clear();
    check(b.ThreeTriangle(location, param, single, out) && out == std::vector{east, right}, "triangle");
    out.clear();
    check(b.FourL(location, param, single, out) && out == std::vector{east, twice, left}, "L");
    out.clear();
    check(b.FourParallelogram(location, param, single, out) && out == std::vector{east, right, corner},
          "parallelogram");
    def.tiles = 4;
    def.custom_placement = "PLACEMENT_RORAIMA";
    check(b.GetMultiTileFeaturePlotList(p, param, {}, out) && out == std::vector{p.index, east, twice, left},
          "layout dispatch");
    f.yields.plots[twice].feature = 1;
    check(!b.GetMultiTileFeaturePlotList(p, param, {}, out) && out == std::vector{p.index} &&
          !b.CanHaveMultiTiled(p, param, {}) && !b.CanHaveFeature(p, param, {}), "failed layout");
    check(b.CanHaveMultiTiled(p, param, {true, true}), "ignore existing on every part");
    def.tiles = 3;
    def.custom_placement = "PLACEMENT_ZHANGYE_DANXIA";
    f.config.map_world_builder = true;
    b.custom_placement = [&](const Plot&, Id, const std::string&, auto& selected) {
        selected.push_back(right);
        return 1;
    };
    check(b.GetMultiTileFeaturePlotList(p, FeatureParam(2), {}, out) &&
          out == std::vector{p.index, right}, "custom placement");
    check(!b.GetMultiTileFeaturePlotList(p, param, {}, out), "specified direction bypasses custom");
    f.config.map_world_builder = false;
    def.tiles = 2;
    f.yields.plots[left].feature = 0;
    check(b.GetMultiTileFeaturePlotList(p, FeatureParam(2), {}, out) &&
          out == std::vector{p.index, east}, "first accepted direction");
    f.terrain_at(right, 15);
    f.cities.plots[right].landmass = 1;
    f.cities.landmass_sizes[1] = 5;
    check(b.HasAdjacentLake(out) && !b.HasAdjacentLake({right}), "lake outside members");
}

void terrain_changes() {
    Fixture f;
    auto& b = f.b;
    const auto& p = f.p;
    auto& w = f.harvest;
    std::vector<Hash> order;
    Id reported = -1;
    w.terrain_report = [&](Hash event, PlotCoord where, Id type) {
        check(where == p.location, "report location");
        order.push_back(event);
        reported = type;
    };
    w.update_appeal = [&](const Plot&) { order.push_back(1); };
    check(!b.ApplyTerrainType(nullptr, 0) && !b.ApplyTerrainType(&p, 0), "unchanged terrain");
    b.SetTerrainType(nullptr, 15);
    b.SetTerrainType(&p, 0);
    check(order.empty(), "no report for unchanged or missing plot");
    b.SetTerrainType(&p, 500);
    check(f.tile.terrain == 1 && f.cities.plots[p.index].terrain == 1 &&
          order == std::vector<Hash>{0x13ae3a55, 1} && reported == 500, "fallback, report requested key");
    order.clear();
    check(!b.ApplyTerrainType(&p, 500) && b.ApplyTerrainType(&p, Id(0x83e7c630)), "fallback vs hash alias");
    f.defs.terrains[1].hash = 0;
    check(b.ApplyTerrainType(&p, 500) && f.tile.terrain == 0, "fallback to first definition");
    w.impassable_terrain.insert(1);
    w.became_impassable = [&](const Plot& plot) {
        check(f.cities.plots[plot.index].impassable && f.tile.impassable, "blocking state before cleanup");
        order.push_back(2);
    };
    f.defs.resources = {{100, 101, "bonus"}};
    f.defs.resources[0].valid_terrains = {0};
    f.tile.resource = 0;
    f.build.tiles[p.index].resource_count = 4;
    w.resource_count = w.land_resource_count = {1};
    w.resource_removed = [&](const Plot&, Id old) {
        check(f.tile.terrain == 1 && f.tile.resource == -1 && old == 0, "resource revalidated on new terrain");
        order.push_back(3);
    };
    b.SetTerrainType(&p, 1);
    check(order == std::vector<Hash>{0x73d763a3, 2, 3, 0x13ae3a55, 1} &&
          !w.resource_count[0] && !w.land_resource_count[0] && !f.build.tiles[p.index].resource_count,
          "resource removal before report and appeal");
    f.game.visibility_disabled = true;
    order.clear();
    b.SetTerrainType(&p, 0);
    check(!f.tile.impassable && order.empty(), "visibility gate");
    f.tile.resource = 0;
    b.world_builder_active = true;
    b.SetTerrainType(&p, 15);
    check(f.tile.resource == 0 && b.land_plots == 511 && f.cities.plots[p.index].water,
          "editor skips resource check but updates land count");
    b.SetTerrainType(&p, -1);
    check(f.tile.terrain == -1 && b.land_plots == 512, "water to unset");
    b.SetTerrainType(&p, 0);
    check(b.land_plots == 513, "unset to land increments again");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "terrain no RNG");
}

void crossings() {
    Fixture f;
    auto& b = f.b;
    const auto& p = f.p;
    auto& edges = b.edges[p.index];
    edges.rivers = 14;
    for (Id d : {0, 5, 4}) b.edges[f.neighbor(d)].rivers = 1 << ((d + 3) % 6);
    b.UpdateRiverCrossing(p, 3);
    b.UpdateRiverCrossing(p, 3);
    check(edges.river_count == 1 && f.tile.river, "directional increment once");
    b.UpdateRiverCrossing(p);
    check(edges.river_count == 6 && edges.river_crossings == 63, "all six river edges");
    f.build.tiles[p.index].area = 3;
    b.area_river_edges[3] = 8;
    edges.cliffs = 2;
    std::vector<Id> removed;
    b.edge_report = [&](Hash event, PlotCoord from, Id d, PlotCoord to) {
        auto expected = f.map.GetPlotXY(f.neighbor(d));
        if (event == 0x932ee748 && !d) expected.y = expected.x;
        check(from == p.location && to == expected, "edge report coordinates");
        removed.push_back(event == 0x932ee748 ? d : 10 + d);
    };
    b.SetTerrainType(&p, 15);
    check(removed == std::vector<Id>{3, 2, 1, 0, 5, 4, 11} && !f.tile.river && !edges.rivers &&
          !edges.river_crossings && !edges.river_count && b.area_river_edges[3] == 2,
          "river clears before cliffs");
    edges.cliffs = 14;
    b.edges[f.neighbor(4)].cliffs = 2;
    b.UpdateCliffCrossing(p, 4);
    check(edges.cliff_crossings == 16, "opposite cliff edge");
    b.UpdateCliffCrossing(p);
    check(edges.cliff_crossings == 30, "all cliff edges");
    removed.clear();
    b.SetTerrainType(&p, 0);
    check(removed == std::vector<Id>{13, 12, 11, 14} && !edges.cliff_crossings && !edges.cliffs &&
          !b.edges[f.neighbor(4)].cliffs && b.land_plots == 512, "water to land cliff clearance");
    b.world_builder_active = true;
    edges.cliffs = 2;
    b.SetTerrainType(&p, 15);
    check(edges.cliffs == 2, "active editor retains cliffs");
}

void features() {
    Fixture f;
    auto& b = f.b;
    const auto& p = f.p;
    auto& w = f.harvest;
    auto& detail = w.feature_plots[p.index];
    detail.SetDirection(3);
    check(detail.direction == 3, "direction");
    detail.SetDirection(-1);
    check(!detail.direction, "erase direction");
    detail.added = true;
    f.build.tiles[p.index].area = 9;
    std::vector<Hash> events;
    std::vector<Id> changed, removed;
    w.terrain_report = [&](Hash event, PlotCoord, Id) { events.push_back(event); };
    w.update_appeal = [&](const Plot&) { events.push_back(3); };
    w.feature_changed = [&](const Plot& plot, Id type) {
        check(type == f.tile.feature && type == f.cities.plots[plot.index].feature, "signal sees both views");
        events.push_back(1);
        changed.push_back(type);
    };
    w.feature_removed = [&](const Plot&, Id old) { events.push_back(2); removed.push_back(old); };
    check(!b.SetFeatureType(p, 4999, 3) && events.empty(), "bad feature key");
    check(b.SetFeatureType(p, 5001, 5) && f.tile.feature == 1 && w.natural_wonders == 1 &&
          w.area_wonders[9] == 1 && detail.direction == 5 && removed.back() == -1, "insert wonder by hash");
    check(events == std::vector<Hash>{1, 2, 0xb39c906a, 0xf7807ff9, 3}, "unseen insert");
    events.clear();
    check(b.ApplyFeatureType(p, {1, 2}, 0) && detail.direction == 5 && events.empty(),
          "same feature retains direction");
    f.game.local_observer = 1000;
    check(b.SetFeatureType(p.location.x, p.location.y, FeatureParam(0)), "coordinate setter");
    check(events == std::vector<Hash>{0xda20b653, 3, 1, 2, 0xb39c906a, 0xf7807ff9, 0x878cd252, 3} &&
          removed.back() == 1 && changed.back() == 0 && !detail.direction &&
          !w.natural_wonders && !w.area_wonders[9] && detail.added, "visible replacement");
    events.clear();
    check(b.ApplyFeatureType(p, FeatureParam(-1), 0) && events == std::vector<Hash>{0xda20b653, 3, 1, 2}
          && changed.back() == -1 && removed.back() == 0, "clear reports");
    check(b.SetFeatureType(p, FeatureParam(-1)), "parameter overload accepts unchanged plots");
    events.clear();
    f.game.visibility_disabled = true;
    b.features[0].lake = true;
    check(b.SetFeatureType(p, 0, 1) && f.tile.terrain == 15 && events == std::vector<Hash>{1, 2},
          "lake conversion and disabled updates");
    b.SetTerrainType(&p, 0);
    check(b.SetFeatureType(p, 0, 2) && f.tile.terrain == 15 && detail.direction == 1,
          "lake terrain before feature equality");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "feature no RNG");
}

void layouts() {
    Fixture f;
    auto& b = f.b;
    auto& w = f.harvest;
    const auto& p = f.p;
    const auto east = f.neighbor(1);
    const std::vector<Id> both{p.index, east};
    b.features[2].tiles = 2;
    b.features[2].volcano = true;
    world::Volcanoes volcanoes;
    b.volcanoes = &volcanoes;
    f.build.tiles[p.index].area = 7;
    f.build.tiles[east].area = 8;
    f.tile.feature = 0;
    f.terrain_at(east, 15);
    check(!b.SetMultiTiledFeatureType(p, {2, 1}) && f.tile.feature == 0 && w.layouts.empty(),
          "reject before clearing");
    f.terrain_at(east, 0);
    b.allocate_layout = [] { return 8; };
    check(b.SetFeatureType(p, 5002, 1) && w.layouts.at(8) == std::vector<std::uint16_t>{
              std::uint16_t(p.index), std::uint16_t(east)} &&
          w.natural_wonders == 1 && w.area_wonders[7] == 1 && !w.area_wonders.contains(8) &&
          w.feature_plots[east].direction == 1 && volcanoes.wonders.size() == 1 &&
          volcanoes.wonders[0].plots == both, "multi-tile insertion and one volcano");
    check(w.ClearFeature(*f.map.GetPlot(east)) && f.tile.feature == -1 && w.layouts.empty() &&
          !w.natural_wonders && !w.area_wonders[7] && volcanoes.wonders.size() == 1,
          "clear through second member");
    b.features[2].lake = true;
    b.allocate_layout = {};
    check(b.SetMultiTiledFeatureType(both, {2, 4}) && f.tile.terrain == 15 &&
          f.yields.plots[east].terrain == 15 && w.feature_plots[east].layout == 1,
          "lake changes all terrains");
    check(!b.SetMultiTiledFeatureType(both, FeatureParam(999)), "invalid multi-tile definition");
}

void volcano_sites() {
    Fixture f;
    auto& b = f.b;
    world::Volcanoes sites;
    b.volcanoes = &sites;
    b.store_volcano_data = [&](auto& site) {
        check(site.type == -1 && site.active_since == -1 && b.volcano_by_plot.contains(site.plot),
              "index before storage");
        site.affected_plots = {site.plot, 42};
    };
    b.AddVolcano(4);
    b.AddNaturalWonderVolcano({7, 8}, 1);
    check(sites.normal.front().affected_plots == std::vector<Id>{4, 42} &&
          b.volcano_by_plot.at(4) == std::pair{false, 0u} &&
          b.volcano_by_plot.at(8) == std::pair{true, 0u}, "volcano index spaces");
    b.features[0].volcano = b.features[1].volcano = b.features[2].volcano = true;
    b.features[2].tiles = 2;
    b.OnFeatureChanged(10, 0, -1);
    b.OnFeatureChanged(11, 1, 0);
    b.OnFeatureChanged(12, 2, -1);
    b.OnFeatureChanged(13, -1, 1);
    b.OnFeatureChanged(std::vector<Id>{12, 13}, 2, -1);
    b.OnFeatureChanged(std::vector<Id>{14, 15}, 0, -1);
    check(sites.normal.size() == 2 && sites.wonders.size() == 3 &&
          sites.wonders[1].plots == std::vector<Id>{11} &&
          b.volcano_by_plot.at(13) == std::pair{true, 2u}, "only complete volcanic sites register");
}

} // namespace

int main() {
    placement();
    distances();
    shapes();
    terrain_changes();
    crossings();
    features();
    layouts();
    volcano_sites();
}
