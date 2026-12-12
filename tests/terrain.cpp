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

} // namespace

int main() {
    placement();
    distances();
    shapes();
}
