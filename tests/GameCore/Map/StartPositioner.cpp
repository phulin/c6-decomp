#include "GameCore/Game/Religion.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/Generator/Sort.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"

#include <EASTL/vector.h>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Initialization;
namespace py = Simulation::PlotYield;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, rng;
    GameCore::Map::IInstance map{10, 6, true, false};
    Initializer game{config, processor, gameplay, rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture civics;
    Policies::Rules policies;
    World::Religion faith;
    StartingGrants grants{game, techs, civics, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    GameCore::Map::Improvement::Builder build{cities, yields};
    Wonders::World land{build};
    GameCore::Map::Instance mapInstance{map, land};
    GameCore::Map::Player::Visibility::Manager& sight = mapInstance.EditPlayerVisibility();
    GameCore::Map::Terrain::Builder& terrain = mapInstance.GetTerrainBuilder();
    Harvest::World& harvest = terrain.world;
    GameCore::Map::StartPositioner& starts = mapInstance.GetStartPositioner();
    std::vector<Id> visited;
    Id fresh = -1;

    Fixture() {
        cities.plots.resize(map.GetPlotCount());
        defs.terrains.resize(17);
        defs.terrains[0].hash = 6000;
        defs.terrains[1].hash = 0x67ea840f;
        defs.terrains[2].hash = 0x48f29eab;
        defs.features = PlotRows::features({{0x5bec0394}, {6001, true}});
        defs.yields = {{py::food}, {py::production}, {py::gold}};
        defs.terrain_changes = {{6000, {py::food, 2}}, {0x48f29eab, {py::food, 2}}};
        yields.features.fallback = {0, 0, 2};
        for (auto& p : yields.plots) p.terrain = 0;
        starts.parameters = {4, 3, 4, 5, 12, 7, 8, 6, 9, -2, 10, 11, 1};
        starts.fresh_water = [&](const auto& plot) {
            visited.push_back(plot.index);
            return fresh == plot.index;
        };
        starts.major_distance = 6;
        starts.exclusion_zone = 4;
        config.eras = {{8000, 2}};
        config.start_era = 8000;
        check(starts.weights.tundra_modifier == -1 && starts.tundra[0] == -1 &&
              starts.majors.empty() && starts.ocean.empty(), "initial positioner state");
        starts.Initialize();
        gameplay.Initialize(123);
        rng.Initialize(456);
    }

    void stamp(Id index, Id continent = 3, Id mass = 10) {
        cities.plots.at(index).landmass = mass;
        terrain.SetContinentType(*map.GetPlot(index), continent);
    }

    void unchanged() const {
        check(!gameplay.calls && !rng.calls && gameplay.seed == 123 && rng.seed == 456, "unexpected draw");
    }

    void Send(Simulation::Movement::Event) override {}
    void Run(Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return -1; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const RandomAgenda&, Id) override {}
    Script ResolveScriptPath() override { return Script::lua; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(Error, Hash) override { throw std::runtime_error("initialization"); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
};

void records() {
    ContinentStartInfo a;
    check(a.continent == -1 && a.landmass == -1 && !a.fertility && !a.plots &&
          a.bounds == Terrain::Boundaries{}, "area defaults");
    GameCore::Map::StartRegion::Instance r;
    check(r.id == -1 && r.GetLandmassID() == -1 && r.GetContinentType() == -1 && !r.plots &&
          !r.GetFertility() && !r.GetNumDivisions() && !r.used && r.bounds == Terrain::Boundaries{},
          "region defaults");
    Terrain::Boundaries b;
    b.west = 3;
    r.SetBoundaries(b);
    r.ChangePlotCount(7);
    r.ChangePlotCount(-2);
    r.ChangePlotCount(0);
    r.SetLandmassID(70000);
    r.SetContinentType(22);
    r.SetFertility(0xffffffffu);
    r.SetNumDivisions(1);
    r.ChangeNumDivisions(4);
    r.SetUsed(true);
    r.SetChoppedNorthEdge(true);
    r.SetChoppedSouthEdge(true);
    r.SetChoppedEastEdge(true);
    r.SetChoppedWestEdge(true);
    check(&r.GetBoundaries() == &r.bounds && r.GetBoundaries() == b && r.plots == 5 &&
          r.GetLandmassID() == 70000 && r.GetContinentType() == 22 && r.GetFertility() == 0xffffffffu &&
          r.GetNumDivisions() == 5 && r.used && r.WasChoppedNorthEdge() && r.WasChoppedSouthEdge() &&
          r.WasChoppedEastEdge() && r.WasChoppedWestEdge(), "region updates");
    r.Initialize(33, true);
    check(r.id == 33 && r.GetLandmassID() == 33 && r.GetContinentType() == -1 && !r.plots &&
          !r.GetFertility() && !r.GetNumDivisions() && r.GetBoundaries() == b && !r.used &&
          !r.north && !r.south && !r.east && !r.west, "reuse preserves boundaries");
}

void lifetime() {
    Fixture f;
    auto alive = std::make_shared<int>(1);
    {
        GameCore::Map::StartPositioner local(f.terrain);
        local.fresh_water = [alive](const auto&) { return true; };
        local.majors.emplace_back();
        local.minors.emplace_back();
        local.areas.emplace_back();
        local.ocean.push_back(7);
        check(alive.use_count() == 2, "live positioner holds callback");
    }
    check(alive.use_count() == 1 && f.starts.majors.empty(), "teardown releases owned state only");
    auto& s = f.starts;
    check(&s.GetMajorStartRegions() == &s.majors && &s.GetMinorStartRegions() == &s.minors &&
          &s.map == &f.map && &s.game == &f.game, "manager refers to live map");
    f.game.SetStartPosition(4, GameCore::Map::StartPosInfo::RandomMajor());
    s.GetMajorStartRegions().emplace_back();
    s.GetMinorStartRegions().emplace_back();
    s.areas.emplace_back();
    s.ocean.push_back(5);
    s.requested = 3;
    s.MarkMajorRegionUsed(0);
    check(s.majors[0].used && !s.minors[0].used && s.GetOceanStartTile(0) == 5, "ordered lookups");
    s.Uninitialize();
    check(!s.requested && s.majors.empty() && s.minors.empty() && s.areas.empty() && s.ocean.empty() &&
          f.game.starts.positions.empty() && f.game.starts.starting_plots.contains(4) &&
          s.weights.gold_exchange == -1 && s.weights.tundra_modifier == -2 &&
          s.tundra[0] == 2 && s.snow[0] == -1 && s.ice == -1 && !s.yield_count, "reset exceptions");
    s.parameters.bonus = 21;
    f.game.SetStartPosition(8, GameCore::Map::StartPosInfo::RandomMinor());
    s.Initialize();
    s.parameters.bonus = 30;
    check(s.weights.bonus == 21 && f.game.starts.positions.empty() && s.ice == 0 &&
          s.snow[0] == 1 && s.yield_count == 3 && s.tundra[0] == 2, "cache parameters and definitions");
    f.unchanged();
}

void fertility() {
    Fixture f;
    auto& s = f.starts;
    const auto& p = *f.map.GetPlot(23);
    auto& tile = f.build.tiles.at(23);
    auto& data = f.yields.plots.at(23);
    const auto score = [&] { return s.GetPlotFertility(p, -1, false); };
    check(score() == 10, "natural yields scale all except gold");
    data.terrain = 2;
    check(score() == 8, "tundra");
    data.terrain = 1;
    tile.mountain = true;
    check(score() == 9, "snow before mountain");
    data.terrain = 0;
    check(score() == 0, "other mountain");
    tile.mountain = false;
    f.defs.resources = PlotRows::resources({{8001, 0xa3fcd07b, ""}, {8002, 0xa9f06a65, ""}, {8003, 0xc163880a, ""}});
    data.resource = 2;
    check(score() == 10, "zero count ignores class");
    tile.resource_count = 2;
    check(score() == 31, "strategic prerequisite floor and inclusive range");
    f.techs.definitions = {{10, 0}};
    f.techs.eras = {{3}};
    f.civics.definitions = {{10, 0}};
    f.civics.eras = {{4}};
    f.defs.resources[2].tech = f.defs.resources[2].civic = 0;
    check(score() == 20, "later civic outside range");
    f.civics.eras[0].chronology = 1;
    check(score() == 31, "technology on upper bound");
    f.config.start_era = 0;
    check(score() == 31, "starting era by collection index");
    f.config.start_era = none;
    check(score() == 20, "unknown starting era");
    data.resource = 1;
    check(score() == 22, "luxury");
    data.resource = 0;
    data.river = true;
    tile.coastal_land = true;
    f.fresh = 23;
    for (Id d : {0, 3}) {
        const auto other = f.map.GetAdjacentPlot(p.location, d)->index;
        f.yields.plots[other].feature = 1;
        f.build.tiles[other].mountain = true;
    }
    check(score() == 50, "two mountains, one wonder bonus and all water bonuses");
    f.yields.plots[f.map.GetAdjacentPlot(p.location, 5)->index].feature = 0;
    check(score() == 9, "ice overrides accumulated score");
    s.weights.snow_ice = -7;
    check(score() == 0, "negative ice score clamps");
    f.unchanged();
}

GameCore::Map::StartRegion::Instance rectangle(Id west, Id east, Id south, Id north, std::uint32_t score) {
    GameCore::Map::StartRegion::Instance r;
    r.bounds.west = west;
    r.bounds.east = east;
    r.bounds.south = south;
    r.bounds.north = north;
    r.landmass = 10;
    r.continent = 3;
    r.fertility = score;
    return r;
}

void penalties() {
    Fixture f;
    auto& s = f.starts;
    const auto& p = *f.map.GetPlot(25);
    s.majors.push_back(rectangle(1, 5, 0, 5, 40));
    auto& r = s.majors.front();
    r.east = true;
    check(!s.IsTooCloseToRegionEdge(p, 0, 3) && s.IsTooCloseToRegionEdge(p, 0, 4),
          "east compares Y using a strict limit");
    r.east = false;
    r.west = true;
    check(s.IsTooCloseToRegionEdge(p, 0, 2) && !s.IsTooCloseToRegionEdge(p, 0, 1) &&
          s.GetPlotFertility(p, 0, false) == 0 && f.visited.empty(), "west rejection before scoring");
    r.west = false;
    r.north = true;
    check(s.IsTooCloseToRegionEdge(p, 0, 4) && !s.IsTooCloseToRegionEdge(p, -1, 4), "north");
    r.north = false;
    r.south = true;
    check(s.IsTooCloseToRegionEdge(p, 0, 3) && !s.IsTooCloseToRegionEdge(p, 3, 3), "south");
    r.south = false;
    check(s.GetRegionEdgePenalty(p, 0) == 10 && s.GetRegionEdgePenalty(*f.map.GetPlot(1), 0) == 16 &&
          s.GetRegionEdgePenalty(p, -1) == 0 && s.GetPlotFertility(p, 0, true) == 9, "center penalties");
    r.bounds.east = 1;
    check(s.GetRegionEdgePenalty(p, 0) == 100, "degenerate region");
    r.bounds.east = 5;
    f.game.SetStartPosition(20, GameCore::Map::StartPosInfo::RandomMajor());
    check(s.GetTooCloseFertilityPenalty(p, 0) == 50, "exclusion + 1");
    f.game.SetStartPosition(23, GameCore::Map::StartPosInfo::RandomMinor());
    check(s.GetTooCloseFertilityPenalty(p, 0) == 100 &&
          s.GetTooCloseFertilityPenalty(p, -1) == 50 && s.GetPlotFertility(p, -1, true) == 5,
          "ordered repeated halving and full exclusion");
    f.game.ClearStartPosition(20);
    check(s.GetTooCloseFertilityPenalty(p, -1) == 75 && s.GetPlotFertility(p, -1, true) == 2,
          "penalty at radius truncates");
    s.exclusion_zone = 0;
    check(s.GetTooCloseFertilityPenalty(p, 0) == 25, "exclusion + 2");
    f.unchanged();
}

void areas() {
    Fixture f;
    auto& s = f.starts;
    f.stamp(1);
    f.stamp(12);
    f.stamp(13, 3, 20);
    f.stamp(14, 4, 10);
    s.AddAreaInfo(*f.map.GetPlot(1), 0xffffffffu);
    s.AddAreaInfo(*f.map.GetPlot(12), 2);
    const auto& a = s.areas.front();
    check(a.plots == 2 && a.fertility == 1 && a.bounds.west == 1 && a.bounds.east == 2 &&
          a.bounds.north == 0 && a.bounds.south == 0, "unsigned addition and one edge per visit");
    check(s.SameArea(a, 10, 3) && !s.SameArea(a, 20, 3) && !s.SameArea(a, 10, 4) &&
          s.MatchesContinent(f.mapInstance.GetContinents().front(), 3) &&
          !s.MatchesContinent(f.mapInstance.GetContinents().front(), 4), "key predicates");
    s.Initialize();
    s.ComputeTileFertilityValues();
    check(!f.mapInstance.GetContinents().front().plots && !f.mapInstance.GetContinents().front().fertility,
          "per-plot continent increments are discarded");
    check(f.visited == std::vector<Id>{1, 12, 13, 14} && s.areas.size() == 3 &&
          s.areas[0].fertility == 20 && s.areas[1].landmass == 20 && s.areas[2].continent == 4 &&
          s.MoreFertileArea(s.areas[0], s.areas[1]) && !s.MoreFertileArea(s.areas[2], s.areas[1]) &&
          s.GetTotalMapFertility() == 40 && f.mapInstance.GetContinents().front().boundaries.north == 1,
          "ordered scan skips unstamped tiles and leaves map continent bounds alone");
    s.landmasses = {{10, 0, false}, {20, 300, true}};
    check(s.FindLargestLandmass() == -1, "ignore zero and water");
    s.landmasses = {{30, 20, false}, {20, 300, true}, {10, 20, false}};
    check(s.FindLargestLandmass() == 30, "first tied largest landmass");
    s.CreateMajorRegions(10, 10, 10);
    check(s.majors.size() == 2 && s.minors.size() == 1 && s.minors[0].landmass == 20 &&
          s.majors[0].plots == 2 && s.GetTotalMajorRegionFertility() == 30, "inclusive thresholds");
    s.majors.clear();
    s.minors.clear();
    s.CreateMajorRegions(1, 11, -1);
    check(s.majors.size() == 1 && s.minors.empty(), "minor minimum filters first");
    f.unchanged();
}

void planning() {
    Fixture f;
    auto& s = f.starts;
    s.ComputeNumMajorDivisionsNeeded(10);
    s.ComputeNumMinorDivisionsNeeded(8);
    check(!s.GetNumDivisionsPlanned(true) && !s.GetNumDivisionsPlanned(false), "empty queues");
    auto a = rectangle(0, 3, 0, 2, 21), b = rectangle(4, 6, 0, 2, 10);
    a.divisions = 1;
    check(!s.MajorDivisionPriority(a, b) && !s.MinorDivisionPriority(b, a) &&
          s.MoreFertileMajor(a, b) && !s.MoreFertileMinor(b, a), "truncated division ties");
    a.divisions = 0;
    s.majors = s.minors = {b, a};
    s.ComputeNumMajorDivisionsNeeded(2);
    s.ComputeNumMinorDivisionsNeeded(3);
    check(s.GetNumDivisionsPlanned(true) == 2 && s.majors[0].fertility == 21 &&
          s.majors[0].divisions == 2 && s.majors[1].divisions == 0 &&
          s.GetNumDivisionsPlanned(false) == 3 && s.minors[0].fertility == 10 &&
          s.minors[0].divisions == 1 && s.minors[1].divisions == 2, "resort before every allocation");
    s.ComputeNumMajorDivisionsNeeded(-1);
    check(s.GetNumDivisionsPlanned(true) == 2, "planning never removes existing divisions");
    f.unchanged();
}

void chopping() {
    Fixture f;
    auto& s = f.starts;
    for (Id i = 0; i < 60; ++i) f.stamp(i);
    f.stamp(0, 3, 11);
    f.stamp(1, 4, 10);
    check(s.ComputeRowFertility(3, 10, -1, 2, -1, 0) == 20 &&
          f.visited == std::vector<Id>{9, 2}, "wrap x, clamp y, require matching area");
    check(s.ComputeRowFertility(3, 10, 1, 0, 0, 99) == 0 &&
          s.ComputeRowFertility(3, 10, 9, 9, 5, 10) == 10, "empty columns and top clamp");
    auto r = rectangle(2, 7, 1, 3, 180);
    r.plots = 18;
    r.north = true;
    GameCore::Map::StartRegion::Instance next, last;
    s.ChopIntoThreeRegions(false, r, next, last);
    check(r.bounds.east == 3 && next.bounds.west == 4 && next.bounds.east == 5 &&
          last.bounds.west == 6 && r.fertility == 60 && next.fertility == 60 && last.fertility == 60 &&
          r.plots == 18 && next.plots == 0 && last.continent == 3 && last.landmass == 10 &&
          r.east && next.east && next.west && last.west && r.north && !next.north, "33 then 50 percent");
    auto low = rectangle(3, 4, 1, 3, 5);
    GameCore::Map::StartRegion::Instance high;
    s.ChopIntoTwoRegions(true, low, high, 50);
    check(low.bounds.north == 1 && high.bounds.south == 2 && low.north && high.south &&
          low.fertility == 20 && high.fertility == 0xfffffff1u, "overshoot wraps remainder");
    auto empty = rectangle(3, 4, 1, 3, 1);
    s.ChopIntoTwoRegions(true, empty, high, 50);
    check(empty.bounds.north == 0 && high.bounds.south == 1 && !empty.fertility && high.fertility == 1,
          "zero target consumes no row");
    auto tall = rectangle(2, 3, 1, 2, 200);
    tall.divisions = 2;
    s.DivideContinentIntoRegions(tall, true);
    check(s.majors.size() == 2 && s.majors[0].north && s.majors[0].fertility == 20 &&
          s.majors[1].fertility == 180 && tall.divisions == 1, "equal spans cut horizontally, keep last row");
    constexpr Id output[] = {1, 1, 2, 3, 4, 6, 6, 8, 8, 9, 12, 12, 12, 16, 16, 16, 16,
                             18, 18, 24, 24, 24, 24, 24, 24, 0};
    for (Id count = 0; count <= 25; ++count) {
        s.minors.clear();
        auto region = rectangle(0, 9, 0, 5, 580);
        region.divisions = count;
        s.SubdivideRegion(region, false);
        check(Id(s.minors.size()) == output[count], "subdivision table and recursion");
    }
    s.DivideMajorRegions();
    s.minors = {rectangle(2, 7, 1, 3, 180)};
    s.minors[0].divisions = 3;
    s.DivideMinorRegions();
    check(s.majors.size() == 2 && s.minors.size() == 3 && s.minors.back().bounds.west == 6,
          "replace each list from a copy");
    f.unchanged();
}

void generation() {
    Fixture f;
    auto& s = f.starts;
    for (Id i = 0; i < 20; ++i) f.stamp(i, 3, i % 10 < 6 ? 10 : 11);
    s.landmasses = {{10, 12, false}, {11, 8, false}};
    s.DivideMapIntoMajorRegions(2, 70, 40, true);
    check(s.requested == 2 && s.majors.size() == 2 && s.minors.size() == 1 &&
          s.majors.front().fertility == 60 && s.majors.front().bounds.east == 2 &&
          s.majors.back().bounds.west == 3 && s.minors.front().fertility == 80, "major creation");
    s.MarkMajorRegionUsed(0);
    GameCore::Map::StartPositions{f.game}.SetStartPosition(0, 0);
    f.visited.clear();
    s.RecomputeRegionFertility();
    check(f.visited == std::vector<Id>{6, 7, 8, 9, 16, 17, 18, 19} &&
          s.minors.front().fertility < 80, "minor fertility rescans bounds with live starts");
    f.visited.clear();
    s.DivideMapIntoMinorRegions(1);
    check(s.minors.size() == 3 && s.majors[0].used && s.majors[0].divisions == 1 &&
          s.minors.back().bounds.west == 0 && !s.minors.back().used && !s.minors.back().divisions &&
          s.minors[0].fertility >= s.minors[1].fertility && s.minors[1].fertility >= s.minors[2].fertility &&
          f.visited == std::vector<Id>{6, 7, 8, 9, 16, 17, 18, 19, 0, 1, 2, 10, 11, 12, 3, 4, 5, 13, 14, 15},
          "minor copy, rescore and order with original majors preserved");
    s.DivideMapIntoMajorRegions(0, 70, 40, false);
    check(s.majors.size() == 2 && s.minors.empty() && f.game.starts.positions.empty() &&
          s.GetTotalMajorRegionFertility() == 200, "zero planned divisions retain both regions");
    f.unchanged();
}

void ocean_moves() {
    using Candidate = GameCore::Map::StartPositioner::OceanCandidate;
    for (auto move : {Candidate::MoveBackward, Candidate::MoveBackwardGeneric,
                      Candidate::MoveBackwardChooser, Candidate::MoveBackwardImpl}) {
        Candidate rows[]{{10, 7}, {20, -2}, {30, 4}, {40, 5}};
        check(move(rows, rows + 3, rows + 4) == rows + 1 && rows[1].plot == 10 &&
              rows[2].distance == -2 && rows[3].plot == 30 && move(rows, rows, rows + 2) == rows + 2,
              "shift candidates backward and preserve ties and signed distances");
    }
    Candidate rows[]{{10, 7}, {20, -2}};
    alignas(Candidate) std::byte storage[sizeof(rows)];
    auto* output = reinterpret_cast<Candidate*>(storage);
    check(Candidate::UninitializedMove(rows, rows + 2, output) == output + 2 &&
          output[0].plot == 10 && output[1].distance == -2, "construct ordered candidate range");
}

void ocean() {
    using Simulation::MapGeneration::median_row;
    using Positioner = GameCore::Map::StartPositioner;
    Positioner::OceanCandidate a{0, 7}, b{1, 7}, c{2, 7};
    check(&median_row(a, b, c, Positioner::MoreDistant) == &b, "equal distances select the middle argument");
    b.distance = -1;
    c.distance = 4;
    check(&median_row(a, b, c, Positioner::MoreDistant) == &c &&
          &median_row(c, a, b, Positioner::MoreDistant) == &c, "signed median preserves candidate identity");
    Fixture f;
    auto& s = f.starts;
    check(s.FindNearestCiv(0, {}, {}) == std::numeric_limits<Id>::max() &&
          s.FindNearestCiv(0, std::array<Id, 2>{4, 3}, std::array<Id, 1>{9}) == 1 &&
          s.MoreDistant({4, 5}, {3, 2}) && !s.MoreDistant({4, 5}, {2, 5}), "nearest over both lists");
    auto& plots = f.yields.plots;
    for (Id i = 8; i <= 14; ++i) plots[i].terrain = 16;
    check(s.GetTotalOceanStartCandidates(false) == 1 && s.GetTotalOceanStartCandidates(true) == 3,
          "ocean runs continue across row ends");
    plots[12].feature = 1;
    check(!s.GetTotalOceanStartCandidates(false) && !s.GetTotalOceanStartCandidates(true) &&
          s.PlaceOceanStartCivs(false, 1, {}) == 0 && s.ocean.empty(), "feature interrupts run");
    check(s.PlaceOceanStartCivs(true, 1, {}) == 1 && s.GetOceanStartTile(0) == 9,
          "reduced placement uses radius one, then zero");
    for (auto& p : plots) { p.terrain = 0; p.feature = -1; }
    for (Id i = 0; i <= 6; ++i) plots[i].terrain = 16;
    for (Id d = 0; d < 6; ++d) {
        const auto* plot = f.map.GetAdjacentPlot({3, 0}, d);
        if (plot) plots[plot->index].terrain = 16;
    }
    check(s.PlaceOceanStartCivs(false, 3, {}) == 0 && s.ocean.size() == 1 &&
          s.PlaceOceanStartCivs(false, 2, {}) == 2 && s.ocean == std::vector<Id>{9, 3, 3},
          "relaxed passes retain duplicates, append only a complete selection");
    for (auto& p : plots) p.terrain = 16;
    check(s.GetTotalOceanStartCandidates(false) == 54 && s.PlaceOceanStartCivs(false, 2, {}) == 2 &&
          s.ocean[3] == 56 && s.ocean[4] != 56, "partition changes tie order then reranks by distance");
    check(!s.PlaceOceanStartCivs(true, -1, {}) && s.ocean.size() == 5, "negative count");
    f.unchanged();
}

} // namespace

int main() {
    try {
        records();
        lifetime();
        fertility();
        penalties();
        areas();
        planning();
        chopping();
        generation();
        ocean_moves();
        ocean();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2d0f750 StartPositioner::RestoreVisualState
