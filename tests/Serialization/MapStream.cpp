#include "Serialization/Bitfield.hpp"
#include "GameCore/Map/Feature/FeatureYields.hpp"
#include "MapStreamCatalog.hpp"

#include "GameCore/Map/Route/Builder.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "TerrainFixture.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"

#include <EASTL/vector.h>
#include <sstream>

namespace {
using Map::Stream;
using Map::PlotRecord;
namespace wire = MessageStream;

struct State : Fixture, Combat::HealthEffects {
    void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}

    UnitPillage::World pillage{build, *this};
    ResourceClimate climate;
    GameCore::Definition::Route road_definition;
    GameCore::Map::Route::Builder routes{pillage, climate};
    GameCore::Map::Instance& world = mapInstance;
    std::vector<Hash> sizes{0x11223344}, continents{0x88776655}, buildings{0x12345678};
    Stream stream{world, sizes, continents, {buildings}};

    State() {
        game.map_instance = &world;
        game.visibility = &sight;
        cities.BindPlotYields(yields);
        harvest.routes = &routes;
        road_definition.hash = 5000;
        road_definition.era = 0;
        road_definition.SetMovementCost(0.5f);
        routes.definitions = {&road_definition};
        defs.terrains[0].hash = 0x87654321;
        defs.features[0].hash = 0x3210abcd;
        defs.resources.resize(2);
        defs.resources[0].hash = 0x23456789;
        defs.resources[1].hash = 0xfedcba98;
        defs.improvements = {{0xaabbccdd}};
        build.definitions.resize(defs.improvements.size());
    }

    void prepare() {
        world.Initialize({2, 1, 60, -70, true, false, 0});
        auto* area = world.EditAreas().Add();
        area->Initialize(area->GetID(), false);
        auto* landmass = world.EditLandmasses().Add();
        auto* region = world.EditRegions().Add();
        for (Id index : {0, 1}) {
            build.tiles.at(index).area = area->GetID();
            cities.plots.at(index).landmass = landmass->GetID();
        }
        world.GetRegionBuilder().owners.at(0) = region;
        auto& live = yields.plots[0];
        live.terrain = live.feature = live.improvement = live.continent = 0;
        live.resource = 1;
        live.appeal = -32000;
        live.pillaged = live.impassable = live.feature_volatile = live.rough_feature = true;
        grants.layer_zero_counts[0] = 0xfe;
        build.tiles[0].resource_count = 0x8002;
        harvest.feature_plots[0] = {true, 0xfffe};
        game.starts.starting_plots.insert(0);
        b.edges[0] = {12, 2, 3, 0x37, 0x16, {5, -1, 2}, true, true};
        routes.map.routes[0].type = 0;
        routes.map.routes[0].movement.bridged = true;
        routes.route_era[0] = 4;
        auto& city = cities.EditCityAttributes(*map.GetPlot(0));
        city.improvement_owner = 9;
        city.Update({0x12340005, 0xff000001, 0xfabc0202, 7, 18, 7, 0}, live);
    }
};

template<class F>
void reject(F f) {
    try { f(); } catch (const std::runtime_error&) { return; }
    throw std::runtime_error("accepted truncated or malformed body");
}

std::string bytes(std::initializer_list<Hash> data) {
    std::string result;
    for (auto value : data) result.push_back(char(value));
    return result;
}

void definitions() {
    State f;
    auto& s = f.stream;
    std::stringstream data;
    s.WriteSize(data, 0);
    s.WriteTerrain(data, 0);
    s.WriteFeature(data, 0);
    s.WriteContinentType(data, 0);
    s.WriteFeature(data, 0x3210abcd);
    s.WriteTerrain(data, 99);
    check(data.str() == bytes({0x44,0x33,0x22,0x11, 0x21,0x43,0x65,0x87, 0xcd,0xab,0x10,0x32,
                               0x55,0x66,0x77,0x88, 0xcd,0xab,0x10,0x32, 255,255,255,255}), "enum bytes");
    std::swap(f.defs.features[0], f.defs.features[1]);
    check(s.ReadSize(data) == 0 && s.ReadTerrain(data) == 0 && s.ReadFeature(data) == 1 &&
          s.ReadContinentType(data) == 0 && s.ReadFeature(data) == 1 && s.ReadTerrain(data) == -1,
          "enum remapping");
    data.str({});
    GameCore::Map::Continent::Instance c;
    c.type = GameCore::ContinentTypes{0};
    c.id = -255;
    c.fertility = UINT32_MAX;
    c.plots = 400;
    GameCore::Map::Continent::Instance copy;
    copy.boundaries.north = 3;
    check(&s.WriteContinent(data, c) == &data && data.str().size() == 20 &&
          &s.ReadContinent(data, copy) == &data && copy.id == -255 && copy.type == GameCore::ContinentTypes{0} &&
          copy.plots == 400 && copy.fertility == UINT32_MAX && copy.boundaries.north == 3, "continent");
    data.str({});
    const TradeOperations::Resources table{f.defs};
    std::array<Id, 2> counts{-2, 7}, loaded{11, 33};
    check(Map::WriteResourceCounts(data, table, counts) && data.str().size() == 20, "resource counts");
    f.defs.resources[0].hash = 10000;
    std::swap(f.defs.resources[0], f.defs.resources[1]);
    data << '!';
    check(Map::ReadResourceCounts(data, table, loaded) && loaded == std::array<Id, 2>{7, 33} &&
          data.get() == '!', "missing resource consumes amount without clearing unrelated entry");
}

void attributes() {
    State f;
    f.prepare();
    auto& s = f.stream;
    std::stringstream data;
    check(s.WriteAttributes(data, f.cities.plots[0], f.yields.plots[0]), "write city");
    check(data.str() == bytes({5,0,0x34,0x12, 1,0,0,255, 2,2,0xbc,0xfa, 7, 0x78,0x56,0x34,0x12}),
          "attribute order");
    auto& city = f.cities.plots[1];
    city.valid_domains = 11;
    city.yield_effect = 5;
    auto& live = f.yields.plots[1];
    check(s.ReadAttributes(data, city, live, 1) && city.valid_domains == 11 && city.yield_effect == 5 &&
          city.GetPlayer() == 7 && city.purchased == WorkerCityID{7, 0xff000001} &&
          city.working == WorkerCityID{7, 0x12340005} && city.district_id == 0xfabc0202 &&
          live.owner == 7 && live.city_id == 0xff000001 && live.wonder == 0, "attribute restore");
}

void packed_flags() {
    GameCore::AI::ValueManager definitions{};
    std::stringstream data;
    Serialization::OStream out{data, definitions, {}};
    Serialization::IStream in{data, definitions, {}};
    Serialization::Bitfield<24> flags;
    static_assert(sizeof(flags) == 8);
    flags.Add(true);
    flags.Clear();
    for (unsigned i = 1; i < 24; ++i) flags.Add((0x818102u >> i) & 1);
    flags.Write(out);
    check(data.str() == bytes({2, 129, 129}), "clear retains cursor, low bits first");
    data << "x!";
    flags.Read(in, 25);
    for (unsigned i = 0; i < 24; ++i)
        check(flags.GetNext() == bool((0x818102u >> i) & 1), "read packed flags");
    check(data.get() == '!', "discard excess packed bytes");
    data.str(bytes({255, 255, 42}));
    flags.Read(in, 9);
    flags.Add(false);
    check(data.get() == 42 && flags.GetNext(), "partial byte read resets cursor");
    data.str("");
    flags.Write(out);
    check(data.str() == bytes({254, 255, 0}), "retain unused bits and clear unused bytes");
    flags.Read(in, 0);
    check(!flags.GetNext(), "zero bit read resets storage");
}

void feature_yields() {
    using GameCore::Map::Feature::FeatureYields;
    GameCore::AI::ValueManager definitions{};
    std::stringstream data;
    for (int word : {7, 81, 2, 3, -1, -7, 5, 18, 32, 7, -1, 0}) wire::Write(data, word);
    Serialization::IStream in{data, definitions, {}};
    FeatureYields row;
    check(&(in >> row) == &in && row.m_iPlotIndex == 81 && row.m_aExtraYields.size() == 2,
          "feature plot and count");
    FeatureYields moved(std::move(row));
    row = std::move(moved);
    check(int(row.m_aExtraYields[0].m_eYield) == -1 && row.m_aExtraYields[0].m_iAmount == -7 &&
          int(row.m_aExtraYields[1].m_eYield) == 18 && row.m_aExtraYields[1].m_iAmount == 32,
          "signed feature ordinals and amounts survive moves");
    in >> row;
    check(row.m_iPlotIndex == -1 && row.m_aExtraYields.empty(), "replace with empty list");
    data.str(bytes({7,0,0,0, 1,0,0,0, 255,255,255,255}));
    reject([&] { in >> row; });
}

void plots() {
    State f;
    f.prepare();
    auto& s = f.stream;
    const auto seed = f.gameplay.GetSeed();
    std::stringstream body;
    check(s.WritePlot(body, 0), "write plot");
    check(body.str().size() == 72 && body.str().substr(20, 35) == bytes({
        254,255, 0x55,0x66,0x77,0x88, 254, 0x98,0xba,0xdc,0xfe, 2,128, 0xdd,0xcc,0xbb,0xaa,
        9,0,4, 0,131, 5,255,2,3,0x37,0x16, 0xbd,0xfa,1, 0,0,0,0}), "fixed plot bytes");
    check(&(body << PlotRecord{s, 1}) == &body && body.str().size() == 127, "append bare plot");
    body << '!';
    std::swap(f.defs.resources[0], f.defs.resources[1]);
    f.defs.improvements.insert(f.defs.improvements.begin(), {0x99999999});
    check(s.ReadPlot(body, 1, 6) && body.tellg() == 72, "read first plot");
    const auto& city = f.cities.plots[1];
    const auto& live = f.yields.plots[1];
    const auto& edges = f.b.edges.at(1);
    check(city.attributes == 2 && city.GetPlayer() == 7 && !city.valid_domains && !city.yield_effect &&
          city.improvement_owner == 9 && city.purchased->id == live.city_id && live.wonder == 0 &&
          live.resource == 0 && live.improvement == 1 && city.improvement == 1 &&
          live.terrain == 0 && city.feature == 0 && f.build.tiles[1].resource_count == 0x8002 &&
          f.world.View(1).GetRegion() == f.world.View(0).GetRegion() &&
          f.grants.layer_zero_counts.at(1) == 254 && !f.world.View(1).IsUnit(), "restored live fields");
    check(live.appeal == -32000 && city.impassable && live.pillaged && live.river && live.rough_feature &&
          live.feature_volatile && f.harvest.feature_plots.at(1).added && f.game.starts.starting_plots.contains(1) &&
          edges.hills && edges.adjacent_to_land && edges.rivers == 12 && edges.cliffs == 2 &&
          edges.river_crossings == 0x37 && edges.cliff_crossings == 0x16 &&
          f.pillage.routes.at(1).movement.bridged && f.pillage.routes.at(1).movement.cost == 0.5f &&
          f.routes.route_era.at(1) == 4, "flags and route movement");
    check(&(body >> PlotRecord{s, 0}) == &body && body.get() == '!' &&
          !f.cities.plots[0].HasCityAttributes() && !f.world.View(0).GetRegion() &&
          f.cities.plots[0].GetPlayer() == -1 && f.yields.plots[0].owner == -1 &&
          f.cities.next_attribute == 3 && f.cities.free_attributes.empty() && f.gameplay.GetSeed() == seed,
          "second plot detaches without recycling or drawing");
    std::stringstream sequence;
    check(&s.WritePlots(sequence) == &sequence && sequence.str().size() == 135, "vector header");
    sequence << '?';
    check(&s.ReadPlots(sequence) == &sequence && sequence.get() == '?' &&
          f.cities.plots[1].attributes == 3, "vector continuation");
    const auto first = sequence.str().substr(8, 55);
    auto read_rows = [&](Hash count) {
        std::stringstream input;
        MessageStream::Write(input, 6);
        MessageStream::Write(input, count);
        for (Hash i = 0; i < count; ++i) input << first;
        input << '!';
        s.ReadPlots(input);
        check(input.get() == '!' && f.world.StoredPlotCount() == count &&
              f.map.GetPlotCount() == 2 && f.build.tiles.size() == count &&
              f.cities.plots.size() == count && f.yields.plots.size() == count &&
              f.world.GetRegionBuilder().owners.size() == count && f.pillage.routes.size() == count,
              "serialized vector size is independent of map dimensions");
        std::ostringstream output;
        s.WritePlots(output);
        check(output.str() == input.str().substr(0, input.str().size() - 1), "resized vector round trip");
    };
    read_rows(1);
    check(!f.map.GetPlot(1) && !f.game.starts.starting_plots.contains(1) &&
          !f.b.edges.contains(1) && !f.harvest.feature_plots.contains(1) &&
          !f.routes.route_era.contains(1), "removed plot storage and sparse fields");
    read_rows(3);
    check(f.map.GetPlotUnchecked(2)->location.x == -9999 && f.map.GetPlot(0)->location.x == 0,
          "new rows use the default plot constructor and existing coordinates survive");
    read_rows(0);
    std::istringstream bad(bytes({6,0,0,0, 1,0,0,0}));
    reject([&] { s.ReadPlots(bad); });
    check(f.world.StoredPlotCount() == 1, "vector resized before truncated first record");
    f.world.Initialize({2, 1, 60, -70, true, false, 0});
    check(f.world.StoredPlotCount() == 2 && f.map.GetPlot(1)->location.x == 1,
          "normal map initialization restores the shape");
}

void versions() {
    State f;
    f.prepare();
    std::ostringstream out;
    f.stream.WritePlot(out, 0);
    for (Id version : {1, 2, 3, 4, 5, 6}) {
        auto body = out.str();
        if (version < 5) {
            if (version >= 3) body[50] = 0;
            else body.erase(50, 1);
        }
        if (version < 4) body.erase(40, 2);
        if (version < 2) body.erase(20, 2);
        std::istringstream in(body + "#");
        auto& live = f.yields.plots[1];
        live.appeal = 77;
        live.feature_volatile = true;
        f.harvest.feature_plots[1].layout = 7;
        check(f.stream.ReadPlot(in, 1, version) && in.get() == '#' &&
              live.feature_volatile == (version >= 6) && live.appeal == (version >= 4 ? -32000 : 0) &&
              f.harvest.feature_plots[1].added == (version != 3 && version != 4) &&
              f.harvest.feature_plots[1].layout == (version >= 2 ? 0xfffe : 0), "versioned plot layout");
    }
}

void properties() {
    State f;
    f.prepare();
    auto& live = f.yields.plots[0];
    live.EditDynamicProperties()[7] = {20, 0xfedcba9876543210ULL, 0x80000000};
    auto source = f.world.View(0);
    source.EditRoute().EditProperties().CreateVariant(0x4aacad17).Set(std::uint64_t{0xabcd123456789abcULL});
    const auto destination = f.world.View(1);
    const auto road = destination.GetRoute();
    f.harvest.feature_plots[0].SetDirection(4);
    auto& properties = source.EditImprovement().EditProperties();
    properties.SetVariant(PlotYield::directions, 0x45u);
    properties.SetVariant(0xd4c291d2, 3);
    const auto improvement = destination.GetImprovement();
    std::ostringstream out;
    out << PlotRecord{f.stream, 0};
    const auto bytes = out.str();
    check(live.properties->size() == 3 && bytes.at(51) == 4, "projection leaves source unchanged");
    auto& restored = f.yields.plots[1];
    auto& city = f.cities.EditCityAttributes(*f.map.GetPlot(1));
    const auto old = city.attributes;
    for (std::size_t n = 0; n < bytes.size(); ++n) {
        std::istringstream in(bytes.substr(0, n));
        reject([&] { in >> PlotRecord{f.stream, 1}; });
        if (n < bytes.size() - 17) check(city.attributes == old, "early handle replacement");
        if (n == bytes.size() - 17)
            check(city.attributes != old && city.owner == -1 && !city.working, "handle before attributes");
        if (n == bytes.size() - 13)
            check(city.working && city.working->id == 0x12340005 && !city.purchased, "working ID before owning");
        if (n == bytes.size() - 4)
            check(city.owner == 7 && city.working->owner == 7 && restored.wonder == -1, "owner before wonder");
    }
    std::istringstream in(bytes + "!");
    in >> PlotRecord{f.stream, 1};
    check(in.get() == '!' && restored.GetDynamicProperties().at(7).bits == 0xfedcba9876543210ULL &&
          f.world.View(1).GetFeature().GetDirection() == 4 && improvement.GetDirections() == 0x45 &&
          restored.IsForcedWorkedState() && improvement.GetProperties().FindVariant(0xd4c291d2)->AsInt() == 3, "property views");
    const auto connections = road.GetExplicitConnections();
    check(int(destination.GetRouteEra()) == 4 && Hash(connections.GetHighBits()) == 0xabcd1234 &&
          Hash(connections.GetLowBits()) == 0x56789abc, "loaded route state through the existing plot view");
    std::ostringstream again;
    again << PlotRecord{f.stream, 1};
    check(again.str() == bytes, "nested property bytes");
}

void missing_links() {
    State f;
    f.prepare();
    auto& source = f.pillage.routes[1];
    source.movement.pillaged = true;
    std::ostringstream out;
    out << PlotRecord{f.stream, 1};
    auto data = out.str();
    check(data.size() == 55 && data[48] == 2, "bare record with route pillage flag");
    // Missing area, present landmass with a different generation, absent region.
    data[0] = 5;
    data[6] = 7;
    data[50] = char(0xfe);
    auto& live = f.yields.plots[0];
    live.EditDynamicProperties()[1].Set(17);
    std::istringstream in(data);
    in >> PlotRecord{f.stream, 0};
    check(f.build.tiles[0].area == -1 && f.cities.plots[0].landmass == 65536 &&
          !f.world.View(0).GetRegion() && live.GetDynamicProperties().at(1).AsInt() == 17 &&
          !live.feature_volatile && f.pillage.routes[0].movement.pillaged, "absent links and zero property count");
    try {
        out << PlotRecord{f.stream, 0};
        throw std::runtime_error("missing area accepted");
    } catch (const std::logic_error&) {}
}

void geography() {
    State f;
    f.defs.yields = {{0x11117777}, {0x8888aaaa}};
    f.prepare();
    auto& areas = f.world.EditAreas();
    auto& lands = f.world.EditLandmasses();
    auto& regions = f.world.EditRegions();
    auto& layouts = f.harvest.layouts;
    using Features = GameCore::Map::FeaturePlots;
    auto& a = *areas.Get(0);
    a.plots = 11;
    a.coastal_rough = 7;
    a.player_units[63] = -8;
    a.player_yields[32][1] = 57;
    a.ChangeResourceCount(1, 4);
    a.ChangeRiverEdgeCount(6);
    a.ChangeNaturalWonderCount(1);
    f.build.areas.at(a.id).counts.at(0) = 22;
    a.boundaries.east = 12;
    a.mountains = true;
    auto& land = *lands.Get(0);
    land.plots = 5;
    land.sum = {-47, 32};
    land.centroid = {7, 9};
    auto& r = *regions.Get(0);
    r.continent = 8;
    r.SetArea(a.id);
    r.ChangePlotCount(19);
    r.chokepoint = true;
    auto* p = regions.AddChokepoint();
    p->Initialize(p->id, {1, 1}, {4, 1});
    p->JoinRegion(r.id);
    r.JoinTo(p->id);
    for (int i = 1; i <= 3; ++i) regions.Add();
    regions.Remove(1);
    regions.Remove(3);
    const auto index = Features::AllocateLayout(layouts);
    auto* layout = layouts.GetAtIndex(index);
    layout->Add(0xfffe);
    layout->Add(0);
    f.harvest.feature_plots[0].layout = index;
    std::stringstream data;
    data << f.stream;
    data >> f.stream;
    const auto view = f.world.View(0);
    auto* loaded = areas.Get(view.GetAreaID());
    check(loaded && loaded->id == 0x10000 && loaded->plots == 11 && loaded->player_units[63] == -8 &&
          loaded->player_yields[32][1] == 57 && loaded->GetResourceCount(1) == 4 &&
          loaded->GetRiverEdgeCount() == 6 && loaded->GetTotalNaturalWonders() == 1 &&
          loaded->GetImprovementCount(0) == 22 && loaded->boundaries.east == 12 &&
          f.world.GetRegionBuilder().areas.at(0).mountains, "live area and gameplay counts");
    check(view.GetLandmass() == lands.Get(0) && lands.Get(0)->sum == PlotCoord{-47, 32} &&
          lands.Get(0)->centroid == PlotCoord{-1, -1} && f.cities.landmass_sizes.at(0x10000) == 5,
          "landmass delta, omitted centroid and size");
    const auto* region = view.GetRegion();
    const auto* point = regions.GetChokepoint(0);
    check(region && region == regions.Get(0) && region->GetArea() == 0x10000 &&
          region->continent == -1 && region->GetPlotCount() == 19 && point && point->initialized &&
          region->GetLink(0) == point->GetID() && point->GetFront() == region->GetID() &&
          point->GetStart() == PlotCoord{1, 1} && point->Contains({2, 1}), "region and chokepoint links");
    const auto* feature = view.GetFeatureLayout();
    check(feature && feature == layouts.GetAtIndex(index) && feature->GetLowestPlotIndex() == 0 &&
          feature->GetPlots().front() == 0xfffe && layouts.Generation() == 0x10000, "live feature layout");
    std::ostringstream copy;
    copy << f.stream;
    check(copy.str() == data.str(), "map geography round trip");
    loaded->ChangeResourceCount(1, -1);
    check(f.harvest.area_resources.at(loaded->id)[1] == 3, "area update after load");
    check(regions.Add()->id == 0x50003 && regions.Add()->id == 0x60001, "restored generation and free order");

    std::ostringstream raw;
    Serialization::OStream writer{raw, f.defs, {}};
    check(&(writer << *loaded) == &writer, "area insertion");
    auto bytes = raw.str();
    bytes[0] = 1;
    bytes.erase(16, 4); // No coastal rough count before v2.
    bytes[44] = 65;
    bytes.insert(48 + 64 * 4, 4, 'x');
    std::istringstream old(bytes + "!");
    f.defs.yields[0].hash = f.defs.yields[1].hash;
    f.defs.yields[1].hash = 0xabcdef12;
    Serialization::IStream reader{old, f.defs, {}};
    GameCore::Map::Area::Instance local;
    check(&(reader >> local) == &reader && old.get() == '!' && local.coastal_rough == 0 &&
          local.player_units[63] == -8 && local.player_yields[32][0] == 57 &&
          local.player_yields[32][1] == 0 && local.GetResourceCount(1) == 3, "area version, array tail and hashes");
}

void malformed_geography() {
    State f;
    f.prepare();
    auto& lands = f.world.EditLandmasses();
    lands.Add();
    std::ostringstream data;
    Serialization::OStream writer{data, f.defs, {}};
    writer << lands;
    const auto bytes = data.str();
    const auto tail = 20 + 2 * (4 + 21);
    check(bytes.size() == tail + 16 + 14 * 4, "landmass wire width");
    auto load = [&](const std::string& body) {
        std::istringstream input(body);
        Serialization::IStream reader{input, f.defs, {}};
        reader >> lands;
    };
    for (const auto& [offset, value] : std::initializer_list<std::pair<int, int>>{
            {8, 8}, {12, 15}, {16, 17}, {20, 16}, {28, 1}, {45, 0},
            {tail, 1}, {tail + 4, 13}, {tail + 8, 4}, {tail + 12, 14},
            {tail + 20, 2}, {tail + 20, 0}}) {
        auto bad = bytes;
        bad[offset] = char(value);
        try {
            load(bad);
            throw std::runtime_error("accepted malformed geography pool");
        } catch (const std::invalid_argument&) {}
        lands.Clear();
    }
    reject([&] { load(bytes.substr(0, bytes.size() - 1)); });
    check(lands.Get(1) && lands.Get(1)->id == 0x20001, "records loaded before truncated free links");
    GameCore::Map::Region::Chokepoint point;
    point.Initialize(3, {1, 1}, {3, 1});
    std::istringstream empty;
    Serialization::IStream reader{empty, f.defs, {}};
    reject([&] { reader >> point; });
    check(!point.initialized && point.endpoints.empty(), "chokepoint reset precedes version");
}

void visibility_records() {
    using namespace GameCore::Map::Player::Visibility;
    State f;
    std::stringstream bytes;
    Serialization::OStream out{bytes, f.defs, {}};
    Serialization::IStream in{bytes, f.defs, {}};
    PlayerTypeCount row{GameCore::PlayerTypes{-1}, UINT32_MAX};
    check(&(out << row) == &out && bytes.str().size() == 12 && bytes.str()[0] == 6, "visibility record");
    PlayerTypeCount read{};
    check(&(in >> read) == &in && read.ePlayer == row.ePlayer && read.uCount == UINT32_MAX, "player/count widths");
    wire::Write(bytes, 4);
    wire::Write(bytes, 62);
    bytes.put('!');
    in >> read;
    check(read.ePlayer == GameCore::PlayerTypes{62} && read.uCount == 0 && bytes.get() == '!', "count version gate");

    Instance::Layer source{0x12345678, 17}, loaded;
    source.Initialize(2, 9);
    source.SetCount(0, INT16_MIN);
    source.SetCount(1, INT16_MAX);
    loaded.Initialize(1, 1);
    check(&(out << source) == &out && &(in >> loaded) == &in && loaded.id == source.id &&
          loaded.index == 17 && loaded.width == 9 && loaded.GetSize() == 2 &&
          loaded.GetCount(0) == INT16_MIN && loaded.GetCount(1) == INT16_MAX, "signed layer and replacement");
    loaded.Initialize(1, 1);
    check(source.WriteCountData(out) && loaded.ReadCountData(in) && loaded.GetCount(0) == INT16_MIN,
          "excess layer data consumed");
    source.Clear(13);
    check(loaded.WriteCountData(out) && source.ReadCountData(in) && source.GetCount(0) == INT16_MIN &&
          source.GetCount(1) == 13, "short counted array preserves suffix");
    Instance::Layer empty;
    out << empty;
    in >> loaded;
    check(!loaded.IsInitialized() && loaded.GetSize() == 0 && bytes.peek() == EOF, "empty layer releases counts");
}

void visibility_manager() {
    State f;
    f.game.allocation = f.game.lists.ever_alive = {7, 2, 63};
    f.prepare();
    auto& manager = f.world.EditPlayerVisibility();
    auto& source = manager.EditVisibility(7);
    source.SetGroupRevealed(Visibility::own, 1, true);
    source.SetGroupVisibilityCount(Visibility::own, 1, 4);
    source.SetGroupVisibilityCount(Visibility::combined, 1, 23);
    source.EditLayer(Visibility::own, manager.GetHiddenVisibilityLayerID(0)).SetCount(1, 3);
    source.AddOutgoingVisibility(2);
    source.AddOutgoingVisibility(2);
    source.AddOutgoingVisibility(63);
    source.AddOutgoingVisibilityBlocker(63);
    source.AddOutgoingVisibilityBlocker(63);
    manager.SetRevealedResourceType(7, 0, 1);
    manager.SetRevealedImprovementType(7, 0, 19);
    manager.SetRevealedRouteType(7, 0, 6);
    std::ostringstream saved;
    Serialization::OStream out{saved, f.defs, {}};
    check(&(out << manager) == &out, "manager insertion");
    auto data = saved.str();
    check(data[0] == 1 && data[4] == 3 && data[8] == 7 && data[12] == 6 && data[16] == 7 &&
          data[20] == 0 && data[24] == 1 && data[25] == 2 && data[30] == 1, "cached stale count and revealed bytes");
    for (std::size_t n = 0; n < data.size(); ++n) {
        std::istringstream partial(data.substr(0, n));
        Serialization::IStream in{partial, f.defs, {}};
        reject([&] { in >> manager; });
    }
    std::istringstream input(data + "!");
    Serialization::IStream in{input, f.defs, {}};
    check(&(in >> manager) == &in && input.get() == '!', "manager extraction");
    auto& loaded = manager.EditVisibility(7);
    check(manager.GetPlayerCount() == 3 && &loaded.GetParent() == &manager &&
          &manager.GetVisibilityByIndex(0) == &loaded && loaded.GetPlayerID() == 7 &&
          manager.GetVisibility(1000).IsVisible(1) && !manager.GetVisibility(12).IsVisible(1),
          "allocation order and fallback views");
    check(loaded.IsRevealed(1) && loaded.GetNumRevealedHexes() == 1 &&
          loaded.GetGroupVisibilityCount(Visibility::own, 1) == 4 && !loaded.IsVisible(1) &&
          manager.GetRevealedResourceType(7, 0) == 1 && manager.GetRevealedImprovementType(7, 0) == -1 &&
          manager.GetRevealedRouteType(7, 0) == 6, "content validation and omitted combined state");
    check(loaded.GetOutgoingVisibility()[1].uCount == 2 && loaded.GetOutgoingVisibilityBlockers()[0].uCount == 2,
          "reference counts survive a load");
    manager.RecalculateOutgoingVisibility();
    const auto& recipient = f.world.GetPlayerVisibility(2);
    check(loaded.GetVisibilityCount(1) == 4 && recipient.GetVisibilityCount(1) == 4 &&
          recipient.GetVisibilityCount(1, manager.GetHiddenVisibilityLayerID(0)) == 3 &&
          !manager.GetVisibility(63).IsVisible(1), "rebuilt sight, stealth and blockers");
}

using ComponentID = GameCore::Player::ComponentID;

struct Registry {
    Components::Context context;
    GameCore::XP2::Game::Instance owner;
    State& state;

    explicit Registry(State& f) : owner(context, {}, f.config, f.map_rng, f), state(f) {
        owner.state->game.map = &f.map;
        owner.state->game.map_instance = &f.world;
        f.game.components = &owner;
        owner.map = owner.CreateMap();
        owner.map->RegisterComponents();
        owner.map->CreateComponents();
    }

    ~Registry() {
        state.world.UninitializeComponents();
        owner.map.reset();
        state.game.components = nullptr;
    }
};

void unit_layers() {
    State f;
    f.prepare();
    const ComponentID first{GameCore::PlayerTypes{-2}, 0xfedcba98, ComponentID::UNIT};
    auto& units = f.world.EditUnits();
    units.AddUnit(first, 1, 0, 3u);
    for (unsigned i = 1; i < 11; ++i)
        units.AddUnit({GameCore::PlayerTypes{3}, i, ComponentID::UNIT}, 1, 0, 3u);
    units.AddUnit(first, 0, 0, 1u);
    std::ostringstream data;
    Serialization::OStream out{data, f.defs, {}};
    check(&(out << units) == &out, "unit writer");
    auto bytes = data.str();
    check(bytes.size() == 16 + 3 * 16 + 2 * 8 + 12 * 8, "unit layer size");
    auto* layer = units.AddLayer(3);
    units.AddUnit(first, 0, 0, 3u);
    units.AddUnit(first, 0, 0, 2u);
    std::istringstream input(bytes + "!");
    Serialization::IStream in{input, f.defs, {}};
    check(&(in >> units) == &in && input.get() == '!', "unit continuation");
    check(layer == units.AddLayer(3) && layer->GetAllocationCount() == 1 &&
          units.GetLayerIndexID(1) == 3 && units.GetLayerIndexID(2) == 1 &&
          units.GetUnitCount(1, 0, 3u) == 11 && !units.IsUnitAt(first, 0, 0, 3u) &&
          units.GetUnitsByIndex(1, 0, 1).front().GetBits() == first.GetBits() &&
          f.grants.occupants.IsUnitAt(first, 0, 0, 2u), "reuse named layers and retain omitted layers");
    check(units.RemoveUnit(first, 1, 0, 3u) == 3 && units.GetUnitCount(1, 0, 3u) == 10,
          "remove restored occupant");
    auto malformed = [&](std::string bad) {
        std::istringstream buffer(bad);
        Serialization::IStream stream{buffer, f.defs, {}};
        GameCore::Map::UnitContainer target;
        reject([&] { stream >> target; });
    };
    malformed(bytes.substr(0, bytes.size() - 1));
    bytes[48] = 2; // First occupied cell lies outside the two-plot grid.
    malformed(bytes);
    bytes[44] = 3; // Grid maximum disagrees with the unit dimensions.
    malformed(bytes);
}

void components() {
    State f;
    Registry registry(f);
    f.defs.yields = {{2001}, {2002}};
    f.prepare();
    const Hash names[]{1010, 2020};
    f.stream.volcanoes = f.stream.rivers = f.stream.deserts = names;
    auto& rivers = *GameCore::Map::River::Manager::Edit(registry.owner);
    auto& terrain = GameCore::Map::Terrain::Manager::Edit(f.world);
    auto& features = GameCore::Map::Feature::Manager::Edit(*registry.owner.map);
    auto* river = rivers.AddRiver(7);
    river->SetType(1);
    river->custom_name = "East";
    river->periods_q8 = {2.5f};
    river->chances_q8 = {40};
    river->plots = {1, 0};
    river->floodplains = {0};
    river->edges = {{1, 0}};
    river->floods = {{3, 4, 5, true}};
    rivers.plot_river_ids.resize(2);
    rivers.plot_river_ids[1] = {7};
    rivers.floodplain_river_ids.resize(2);
    rivers.floodplain_river_ids[0] = {7};
    rivers.next_id = 0;
    f.yields.features.changes[1] = {-13, 17};
    f.b.volcanoes->normal.emplace_back(1, 0, 5, std::vector<int>{1});
    auto& volcano = f.b.volcanoes->normal.back();
    volcano.custom_name = "West";
    volcano.eruptions = {{6, 3, 2}};
    volcano.periods_q8 = {5.5f};
    volcano.chances_q8 = {FixedPointT<8>::FromRaw(4654)};
    auto& desert = terrain.EditDeserts().emplace_back();
    desert.m_eDesert = GameCore::NamedDesertTypes{1};
    desert.m_szCustomName = "Sand";
    auto& sites = f.world.EditTerritories();
    auto* site = sites.Add();
    site->Initialize(site->GetID(), TerrainClass::none);
    site->ChangePlotCount(2);
    site->ChangeCentroid({5, 9});
    site->SetName(Localization::Lookup("Dunes"));
    sites.SetAtPlot(0, site);
    const auto id = site->id;
    std::ostringstream data;
    Serialization::OStream out{data, f.defs, {}, &f.stream};
    check(f.stream.WriteComponents(out), "component writer");
    rivers.Reset();
    terrain.Reset();
    features.Reset();
    sites.Reset();
    std::istringstream input(data.str() + "!");
    Serialization::IStream in{input, f.defs, {}, nullptr, &f.stream};
    check(f.stream.ReadComponents(in) && input.get() == '!', "framed component reader");
    check(rivers.GetNumRivers() == 1 && rivers.next_id == 8 && rivers.IsPlotInRiverID(7, 1) &&
          rivers.EditRiverByID(7)->floods.at(0).prevented && rivers.GetRiverForFloodplain(0) == 1,
          "river links, floods and next ID fallback");
    check(f.yields.features.GetPlotYield(1, 0) == -13 && f.b.IsVolcano(0) &&
          features.susceptible == std::vector<int>{1} && f.b.volcanoes->GetVolcano(1)->plot == 0,
          "restored extra yields and live volcano lookup");
    const auto* restored = f.b.volcanoes->GetVolcano(1);
    const auto* water = rivers.EditRiverByID(7);
    check(restored->custom_name == "West" && restored->GetEruptions(2) == 1 &&
          restored->periods_q8.at(0).GetRaw() == 1408 && restored->chances_q8.at(0).GetRaw() == 4654 &&
          water->GetCustomName() == "East" && water->periods_q8.at(0).GetRaw() == 640 &&
          water->chances_q8.at(0).GetRaw() == 10240, "restored history, names and fixed-point risk");
    check(terrain.IsDesertInGame(1) && std::string_view(terrain.Deserts()[0].m_szCustomName.c_str()) == "Sand" &&
          sites.GetAtPlot(0) && sites.GetAtPlot(0)->GetID() == id &&
          sites.GetAtPlot(0)->GetCentroid() == PlotCoord{2, 4} &&
          sites.GetAtPlot(0)->GetName().base.length == 5, "named desert and territory links");
    auto* loadedSite = sites.EditAtPlot(0);
    loadedSite->ChangePlotCount(1);
    loadedSite->ChangeCentroid({4, 3});
    check(loadedSite->GetCentroid() == PlotCoord{3, 4}, "loaded territory retains the coordinate sum");
    check(sites.Add()->id == 0x20001, "restored free list and generation");
    auto bad = data.str();
    bad[12] = '?';
    std::istringstream unknown(bad);
    Serialization::IStream invalid{unknown, f.defs, {}};
    check(f.stream.ReadComponents(invalid) && unknown.get() == EOF && rivers.GetNumRivers() == 2,
          "skip unknown route block and append river instances on direct reuse");
    bad[8] = 0;
    bad[9] = 1;
    std::istringstream oversized(bad);
    Serialization::IStream invalid_name{oversized, f.defs, {}};
    reject([&] { f.stream.ReadComponents(invalid_name); });
    bad = data.str();
    bad.pop_back();
    std::istringstream truncated(bad);
    Serialization::IStream short_input{truncated, f.defs, {}};
    reject([&] { f.stream.ReadComponents(short_input); });
}

void map_body() {
    State f;
    f.prepare();
    f.sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::own, 1, 5);
    f.b.land_plots = 14;
    f.world.owned_plots = 3;
    f.harvest.natural_wonders = 5;
    f.harvest.resource_count = {1, 9};
    f.harvest.land_resource_count = {0, 4};
    f.world.EditContinents().emplace_back().type = GameCore::ContinentTypes{0};
    auto& s = f.stream;
    const ComponentID unit{GameCore::PlayerTypes{3}, 123, ComponentID::UNIT};
    f.world.EditUnits().AddUnit(unit, 0, 0, 0u);
    std::ostringstream out;
    check(s.Write(out), "map write");
    std::ostringstream copy;
    check(&(copy << s) == &copy && copy.str() == out.str(), "map insertion");
    const auto current = copy.str();
    std::ostringstream layouts;
    Serialization::OStream writer{layouts, f.defs, {}};
    writer << f.world.GetFeaturePlots();
    std::ostringstream tail;
    Serialization::OStream units{tail, f.defs, {}};
    units << f.world.GetUnits();
    const auto layout_start = current.size() - 135 - tail.str().size() - 8 - layouts.str().size();
    check(current.substr(layout_start, layouts.str().size()) == layouts.str(), "layouts immediately before plots");
    std::size_t initializations = 0;
    f.world.initialized = [&](auto& world) {
        ++initializations;
        check(world.grid.GetMapSize() == UINT32_MAX && world.GetLandPlotCount() == 0 &&
              world.grid.GetGridWidth() == 2 && world.grid.GetGridHeight() == 1 &&
              world.grid.GetTopLatitude() == 60 && world.grid.GetBottomLatitude() == -70 &&
              world.grid.IsWrapX() && !world.grid.IsWrapY(), "initialize before map size and counts");
    };
    for (Id version : {1, 2, 3, 4}) {
        auto bytes = current;
        bytes[0] = char(version);
        if (version < 4) bytes.resize(bytes.size() - 8);
        if (version < 3) bytes.erase(layout_start, layouts.str().size());
        if (version == 1) bytes.insert(22, 8, 'z');
        std::istringstream in(bytes + "#");
        check(s.Read(in) && in.get() == '#', "map version and return");
        const auto& world = f.world;
        check(world.GetUnits().IsUnitAt(unit, 0, 0, 0u) && f.grants.layer_zero_counts[0] == 0xfe,
              "plot count and actual units are separate fields");
        check(world.GetPlayerVisibility(0).GetGroupVisibilityCount(Visibility::own, 1) == 5 &&
                  world.grid.GetMapSize() == 0 && world.GetLandPlotCount() == 14 &&
                  world.GetOwnedPlotCount() == 3 && world.GetNaturalWonderCount() == 5 &&
                  world.GetResourceCount(1) == 9 && world.GetLandResourceCount(1) == 4, "header fields");
        check(world.GetContinents().at(0).type == GameCore::ContinentTypes{0} &&
                  world.build.game.plots.at(0).GetPlayer() == 7 && world.View(0).GetRegion(),
                  "plots before units");
    }
    std::istringstream in(current + "!");
    check(&(in >> s) == &in && in.get() == '!' && initializations == 5, "map extraction");
    std::istringstream short_header(current.substr(0, 23));
    reject([&] { s.Read(short_header); });
    check(initializations == 6 && f.map.GetMapSize() == UINT32_MAX, "truncation after initialization");
}

// Archive metadata supplies the live definition and player order.
void archive() {
    State f;
    Registry registry(f);
    Test::MapStreamCatalog rows;
    auto stream = rows.Read(std::cin, f.world, f.defs);
    f.game.allocation = rows.players;
    f.game.lists.ever_alive = rows.players;
    std::cin >> stream;
    check(std::cin.get() == '!' && std::cin.get() == EOF, "archive continuation");
    std::cout << stream;
    const auto& occupants = f.grants.occupants;
    const auto& water = *GameCore::Map::River::Manager::Get(registry.owner);
    for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) {
        const auto location = f.map.GetPlotXY(i);
        int count = 0;
        for (int j = 0; j < occupants.GetLayerCount(); ++j)
            count += occupants.GetUnitCountByIndex(location, j);
        wire::Write(std::cout, count);
        wire::Write(std::cout, f.b.IsVolcano(i));
        wire::Write(std::cout, unsigned(water.GetRiverIDs(i).size()));
        const auto* territory = f.world.Territories().GetAtPlot(i);
        wire::Write(std::cout, territory ? unsigned(territory->GetID()) : UINT32_MAX);
    }
    f.sight.RecalculateOutgoingVisibility();
    for (auto id : f.game.allocation) {
        const auto& view = f.world.GetPlayerVisibility(id);
        wire::Write(std::cout, view.GetPlayerID());
        for (unsigned i = 0; i < f.map.GetPlotCount(); ++i) {
            wire::Write(std::cout, view.IsRevealed(i));
            wire::Write(std::cout, view.GetVisibilityCount(i));
        }
    }
    for (const auto& city : f.cities.plots) {
        wire::Write(std::cout, std::int8_t(city.GetPlayer()));
        wire::Write(std::cout, city.purchased ? city.purchased->id : UINT32_MAX);
        wire::Write(std::cout, city.working ? city.working->id : UINT32_MAX);
    }
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") archive();
    else {
        definitions();
        attributes();
        packed_flags();
        feature_yields();
        plots();
        versions();
        properties();
        missing_links();
        geography();
        malformed_geography();
        visibility_records();
        visibility_manager();
        unit_layers();
        components();
        map_body();
    }
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
