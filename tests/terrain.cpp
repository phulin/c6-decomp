#include "terrain_fixture.hpp"
#include "c6/random_events.hpp"

namespace {
void flood_protection() {
    Fixture f;
    ResourceClimate resources;
    climate::Manager climate{resources, &f.yields};
    climate.effects.terrain = &f.b;
    const WorkerCityID id{0, 65539};
    Id type = 17, progress = 18;
    check(!climate.HasFloodProtection(id, &type, &progress) && type == 17 && progress == 18,
          "missing city leaves outputs untouched");
    religion::PlayerReligion religion{0};
    auto& city = f.cities.players[0].cities.try_emplace(id.id, id, religion).first->second;
    f.yields.cities.push_back(city.plot_state);
    check(!climate.HasFloodProtection(id, &type, &progress) && type == -1 && progress == 0,
          "empty protection list clears both outputs");
    std::array<BuildingDefinition, 4> definitions{};
    definitions[0].blocks_coastal_flooding = definitions[2].blocks_coastal_flooding = true;
    climate.InitializeCoastalLowlands(definitions);
    climate.InitializeCoastalLowlands(definitions);
    check(climate.flood_protection_buildings == std::vector{0, 2, 0, 2}, "append ordered XP2 building joins");
    climate.flood_protection_buildings = {2, 1, 0};
    city.buildings.entries.resize(3);
    city.queue.construction_plots = {-1, -1, 4};
    city.queue.buildings_q8 = {200 * 256, 127 * 256, -1};
    type = 9;
    check(!climate.HasFloodProtection(id, &type) && type == 9 &&
          climate.HasFloodProtection(id, &type, &progress) && type == 2 && progress == -1,
          "placed building needs progress output and first accepts negative whole progress");
    city.queue.construction_plots[1] = 2;
    check(climate.HasFloodProtection(id, nullptr, &progress) && progress == 127,
          "ignore unplaced entries and keep uncapped whole progress");
    city.queue.buildings_q8[2] = 127 * 256 + 255;
    check(climate.HasFloodProtection(id, &type, &progress) && type == 2 && progress == 127,
          "whole progress ties keep first definition");
    climate.lowlands = {{0, f.p.index}};
    f.tile.owner = id.owner;
    f.tile.city_id = id.id;
    climate.FloodCoast(0);
    check(climate.IsFlooded(f.p.index), "unfinished barriers do not prevent flooding");
    std::vector<Id> protected_plots{5};
    climate.GetProtectedPlots(protected_plots, id);
    check(protected_plots.empty() && !climate.IsProtected(f.p.index) && !climate.IsProtected(999),
          "unfinished barrier clears output and leaves flags unset");
    city.buildings.entries[1] = {4, -1, true};
    city.buildings.entries[0] = {7};
    check(climate.HasFloodProtection(id) && climate.HasFloodProtection(id, &type, &progress) &&
          type == 1 && progress == 100, "first complete building wins even if pillaged");
    check(climate.HasFloodProtectionAt(id, f.p.location), "own lowland with completed barrier");
    f.tile.city_id++;
    type = 77;
    check(!climate.HasFloodProtectionAt(id, f.p.location, &type) && type == 1,
          "building lookup precedes ownership check");
    f.tile.city_id = id.id;
    climate.lowlands.front().submerged = true;
    type = 77;
    check(!climate.HasFloodProtectionAt(id, f.p.location, &type) && type == 77 &&
          !climate.HasFloodProtectionAt(id, {1, 2}, &type) && type == 77,
          "missing and submerged lowlands bypass protection lookup");
    climate.GetProtectedPlots(protected_plots, id);
    check(protected_plots == std::vector{f.p.index}, "city protection includes submerged lowlands");
    climate.GetProtectedPlots(protected_plots, id, 1);
    check(protected_plots.empty(), "protected plots filter exact lowland types");
    climate.lowlands.front().submerged = false;
    definitions[1].blocks_coastal_flooding = true;
    BuildingProduction production{definitions};
    production.city = &city;
    production.climate = &climate;
    production.OnConstructionComplete(city.queue, 1, 4, false);
    check(climate.IsProtected(f.p.index), "live building completion protects the plot");
    check(!climate.IsFlooded(f.p.index), "live building completion drains the plot");
    std::string events;
    climate.effects.protected_city = [&](WorkerCityID city, Id) {
        check(city == id, "live protected city");
        events += 's';
    };
    climate.effects.report_protected = [&](WorkerCityID) { events += 'r'; };
    climate.FloodCoast(0);
    climate.SubmergeCoast(0);
    check(events == "sr" && !climate.IsFlooded(f.p.index) && !climate.IsSubmerged(f.p.index),
          "completed barrier prevents both changes and flood signal precedes report");
}

void ownership_protection() {
    Fixture f;
    ResourceClimate fuel;
    climate::Manager lowlands{fuel, &f.yields};
    lowlands.effects.terrain = &f.b;
    lowlands.lowlands = {{0, f.p.index}};
    lowlands.flood_protection_buildings = {1};
    lowlands.SetFlooded(f.p.index, true);
    lowlands.SetProtected(f.p.index, true);
    const WorkerCityID old{0, 14}, next{0, 15};
    auto& player = f.grants.State(0);
    auto& cities = f.cities.players[0].cities;
    auto& prior = cities.try_emplace(old.id, old, player.religion).first->second;
    auto& incoming = cities.try_emplace(next.id, next, player.religion).first->second;
    incoming.buildings.entries = {{}, {8, -1, true}};
    f.cities.BindPlotYields(f.yields);
    f.cities.SetOwner(f.p, old.owner, old.id);
    f.cities.lowlands = &lowlands;
    std::string order;
    WorkerCityID expected = old;
    lowlands.effects.report_coastal = [&](BuildingEvent event, WorkerCityID id, Id building,
                                          PlotCoord site, PlotCoord tile, Id percent) {
        check(tile == f.p.location, "ownership report tile");
        if (event == BuildingEvent::coastal_removed) {
            check(id == expected && building == -1 && site == tile && !percent &&
                  lowlands.IsProtected(f.p.index), "prior protection reported before any changes");
            order += 'r';
        } else {
            check(event == BuildingEvent::coastal_started && id == next && building == 1 &&
                  site == f.map.GetPlotXY(8) && percent == 100 && !lowlands.IsFlooded(f.p.index) &&
                  lowlands.IsProtected(f.p.index), "new barrier and location reported after draining");
            order += 'b';
        }
    };
    lowlands.effects.report_change = [&](Id plot, bool submerged, bool flooded) {
        check(plot == f.p.index && !submerged && !flooded, "drain lowland");
        order += 'd';
    };
    lowlands.effects.report_protection = [&](Id, bool value) { order += value ? '+' : '-'; };
    lowlands.OnPlotCityOwnershipChanged(f.p.location, {-1, next.id}, old);
    lowlands.OnPlotCityOwnershipChanged(f.p.location, {0, UINT32_MAX}, old);
    lowlands.OnPlotCityOwnershipChanged(f.p.location, {0, 16}, old);
    lowlands.OnPlotCityOwnershipChanged({0, -1}, next, old);
    check(order.empty() && lowlands.IsProtected(f.p.index), "invalid keys, missing city and negative plot");
    f.cities.SetOwner(f.p, next.owner, next.id);
    check(f.tile.city_id == next.id && order == "rdb" && !lowlands.GetTilesFlooded(),
          "owner and yield map updated before listener, existing protection retained");
    order.clear();
    expected = next;
    prior.queue.construction_plots = {-1, 5};
    prior.queue.buildings_q8 = {0, 75 * 256};
    f.cities.SetOwner(f.p, old.owner, old.id);
    check(order == "r-" && !lowlands.IsProtected(f.p.index), "unfinished barrier cannot protect");
    order.clear();
    f.cities.SetOwner(f.p, next.owner, next.id);
    check(order == "+b", "new coverage without previous protection");
    order.clear();
    lowlands.lowlands.front().submerged = true;
    lowlands.OnPlotCityOwnershipChanged(f.p.location, next, next);
    check(order == "r-" && !lowlands.IsProtected(f.p.index), "submerged tiles lose protection");
}

void lowland_rivers() {
    Fixture f;
    ResourceClimate resources;
    climate::Manager c{resources, &f.yields};
    c.effects.terrain = &f.b;
    c.coastal_types = {{0, 42, 43}, {1, 44, 45}};
    f.terrain_at(f.p.index, 1);
    auto& edges = f.b.edges[f.p.index];
    edges.rivers = 0x06;
    edges.flow = {3, 4, -1};
    edges.river_count = 3;
    edges.river_crossings = 0x16;
    for (Id d = 1; d <= 3; ++d) {
        auto& other = f.b.edges[f.neighbor((d + 3) % 6)];
        other.rivers = 1 << d;
        other.flow[d - 1] = d;
    }
    c.AddCoastalLowland(f.p.index, 0);
    f.terrain_at(f.p.index, 0);
    f.b.edges.clear();
    c.AddCoastalLowland(f.p.index, 1);
    const auto& row = c.lowlands.front();
    const auto& r = row.original_rivers;
    check(row.original_terrain == 1 && r.count == 6 && r.crossings == 0x37 &&
          r.edges == std::array{true, true, false, true, true, true} &&
          r.flow == std::array<std::int8_t, 6>{3, 4, -1, 1, 2, 3},
          "snapshot preserves local rivers and adds reverse edges including repeated crossing bits");
    c.AddCoastalLowland(511, 0);
    check(c.lowlands.back().original_rivers.count == 0 && c.lowlands.back().original_rivers.flow[5] == -1,
          "no opposite edges beyond the map");
}

void flood_notices() {
    Fixture f;
    ResourceClimate resources;
    climate::Manager c{resources, &f.yields};
    c.effects.terrain = &f.b;
    f.game.lists.majors = {0};
    c.lowlands = {{0, 1}, {0, 2}, {0, 3}};
    auto& sight = f.sight.EditVisibility(0);
    sight.SetGroupVisibilityCount(visibility::combined, 2, 1);
    std::string events;
    PlotCoord received{};
    c.effects.flood_notification = [&](Id owner, PlotCoord location, Id type, Id event) {
        check(owner == 0 && type == 0 && event == 41, "flood notice passes identifiers");
        received = location;
        events += 'n';
    };
    c.effects.report_flood = [&](Id owner) { check(owner == 0, "flood report player"); events += 'r'; };
    c.FloodCoast(0, 41);
    check(events.empty(), "visible foreign and unknown plots do not qualify");
    sight.SetGroupRevealed(visibility::combined, 1, true);
    c.FloodCoast(0, 41);
    check(events == "nr" && !received.IsValid(), "revealed-only notice hides coordinates");
    f.yields.plots[2].owner = f.yields.plots[3].owner = 0;
    sight.SetGroupVisibilityCount(visibility::combined, 3, 1);
    c.FloodCoast(0, 41);
    check(!f.gameplay.calls && !f.map_rng.calls, "flood notices use no random draws");
    check(events == "nrnr" && received == f.map.GetPlotXY(2), "first visible owned plot wins");
}

void combined_terrain() {
    Fixture f;
    std::vector<Id> order;
    f.harvest.terrain_report = [&](Hash event, PlotCoord location, Id terrain) {
        check(event == 0x13ae3a55 && location == f.p.location && terrain == 1 &&
              f.tile.continent == 6 && f.cities.plots[f.p.index].continent == 6, "continent before report");
        order.push_back(1);
    };
    f.harvest.update_appeal = [&](const Plot&) { order.push_back(2); };
    f.b.SetTerrainType(0, 6, 1, 6);
    f.b.SetTerrainType(&f.p, 1, 9);
    f.b.SetTerrainType(nullptr, 1, 8);
    check(f.tile.continent == 6 && order == std::vector<Id>{1, 2}, "unchanged terrain skips continent");
    f.game.visibility_disabled = true;
    f.b.SetTerrainType(&f.p, 15, 9);
    check(f.tile.continent == -1 && !f.b.GetContinentInUse(9) && order.size() == 2,
          "use new water terrain before visibility gate");
}

void feature_lists() {
    Fixture f;
    auto& b = f.b;
    std::vector<Id> out{7};
    check(!b.GetFeaturePlotList(f.p, out) && out.empty(), "empty plot clears output");
    f.tile.feature = 0;
    check(b.GetFeaturePlotList(32, 6, out) && out == std::vector{f.p.index}, "single feature");
    check(!b.GetFeaturePlacementPlotList(f.p, FeatureParam(-1), {}, out) && out.empty() &&
          !b.GetFeaturePlacementPlotList(f.p, FeatureParam(7000), {}, out), "unset and unknown definition");
    check(b.GetFeaturePlacementPlotList(32, 6, FeatureParam(5000), {}, out) &&
          out == std::vector{f.p.index}, "single placement skips legality");
    b.features[2].tiles = 2;
    check(!b.GetFeaturePlacementPlotList(f.p, {2, 1}, {}, out) && out.empty() &&
          b.GetFeaturePlacementPlotList(f.p, {2, 1}, {true, true}, out) &&
          out == std::vector{f.p.index, f.neighbor(1)}, "shape placement checks origin");
    const auto targets = out;
    check(b.SetMultiTiledFeatureType(targets, {2, 1}) &&
          b.GetFeaturePlotList(*f.map.GetPlot(f.neighbor(1)), out) && out == targets, "live layout order");
    auto& layout = f.harvest.layouts.at(f.harvest.feature_plots.at(f.p.index).layout);
    layout = {65535, 0, 65535};
    check(b.GetFeaturePlotList(f.p, out) && out == std::vector<Id>{65535, 0, 65535},
          "zero extend layout indices and keep duplicates");
    layout.clear();
    check(b.GetFeaturePlotList(f.p, out) && out.empty(), "present empty layout");
}

void territories() {
    Fixture f;
    Territories sites{f.map};
    sites.by_plot.resize(f.map.GetPlotCount(), -1);
    auto& t = sites.entries.emplace(19, Territory{19, TerrainClass::water, 8, true, false}).first->second;
    check(&sites.GetParent() == &f.map && t.GetID() == 19 && t.GetPlotCount() == 8 &&
          t.GetPrimaryTerrainClass() == TerrainClass::water && t.IsLake() && !t.IsSea(), "territory data");
    t.SetName("Basin");
    check(t.GetName() == "Basin" && !sites.EditAtPlot(f.p.index) && !sites.EditAtPlot(-1),
          "name and empty index");
    sites.SetAtPlot(f.p.location, t);
    sites.SetAtPlot(0, t);
    sites.SetAtPlot(-1, t);
    check(sites.EditAtPlot(f.p.location) == &t && sites.EditAtPlot(0) == &t &&
          !sites.EditAtPlot(512), "territory indices");
    sites.by_plot[0] = 0x10013;
    check(sites.Find(19) == &t && sites.Find(0x20013) == &t && !sites.Find(-1) &&
          !sites.Find(40) && sites.EditAtPlot(0) == &t, "lookup ignores recycled ID high word");
    sites.by_plot[0] = 20;
    check(!sites.EditAtPlot(0), "missing territory");
}

void territory_names() {
    Fixture f;
    ResourceClimate resources;
    climate::Manager climate{resources, &f.yields};
    terrain::Manager m{climate};
    auto& rng = f.gameplay;
    climate.lowlands = {{0, 1}};
    m.deserts.push_back({0, 15, 1});
    m.Initialize(&f.map);
    check(m.GetParent() == &f.map && m.deserts.empty() && climate.lowlands.size() == 1,
          "reset names on initialization without clearing lowlands");
    m.ever_alive_major_civs = {1, 2};
    m.desert_names.links = {{std::nullopt, 9}, {1, std::nullopt}, {2, 4}, {1, 3}, {1, 3}, {1, 4}};
    m.desert_names.definitions = {{3, "Sand"}, {4, "Dunes"}, {5, "Reserved", {2}},
                                  {6, "Salt", {std::nullopt, 1, 3}}};
    check(!IsNameUsable(m.desert_names.definitions[2].civilizations, m.ever_alive_major_civs, 1) &&
          IsNameUsable(m.desert_names.definitions[3].civilizations, m.ever_alive_major_civs, 1),
          "only another ever-alive major reserves a name");
    rng.Initialize(2);
    check(m.ChooseDesertName(1, rng) == 3 && rng.calls == 1, "duplicate preferred names retain weight");
    m.deserts = {{3, 9, 1}, {4, 7, 2}};
    check(m.ChooseDesertName(1, rng) == 6 && rng.calls == 2, "fallback excludes used and reserved");
    m.deserts.push_back({6, 8, 1});
    check(m.ChooseDesertName(1, rng) == -1 && rng.calls == 2 &&
          !IsNamedTerritoryInList(m.deserts, 8) && IsNamedTerritoryInList(m.deserts, 4),
          "type lookup and no draw for exhaustion");
    m.mountain_names.definitions = {{3, "Range"}};
    m.lake_names.definitions = {{3, "Basin"}};
    m.sea_names.definitions = {{3, "Sound"}};
    m.ocean_names.definitions = {{3, "Ocean"}};
    check(m.IsDesertInGame(3) && !m.IsLakeInGame(3) && m.ChooseMountainName(1, rng) == 3 &&
          m.ChooseLakeName(1, rng) == 3 && m.ChooseSeaName(1, rng) == 3 &&
          m.ChooseOceanName(1, rng) == 3 && rng.calls == 6, "independent name pools");
    m.Reset();
    Territory site{14, TerrainClass::desert, 3};
    m.DiscoverTerritory(site, 1, 1, rng);
    m.thresholds = LabelThresholds{4, 3, 2, 5, 8};
    site.plots = 2;
    m.DiscoverTerritory(site, 1, 1, rng);
    site.primary = TerrainClass::other;
    site.plots = 9;
    m.DiscoverTerritory(site, 1, 1, rng);
    check(site.name.empty() && rng.calls == 6, "missing map, too small or wrong terrain");
    site = {14, TerrainClass::desert, 3};
    m.DiscoverTerritory(site, 1, 1, rng);
    check(!site.name.empty() && m.deserts.size() == 1 && m.deserts[0].territory == 14 &&
          m.deserts[0].civilization == 1 && m.deserts[0].custom_name.empty(), "name at threshold");
    site = {15, TerrainClass::mountain, 4};
    m.DiscoverTerritory(site, 1, 1, rng);
    check(m.IsMountainInGame(3) && site.name == "Range", "mountain assignment");
    site = {16, TerrainClass::water, 2, true, true};
    m.DiscoverTerritory(site, 1, 1, rng);
    check(m.IsLakeInGame(3) && site.name == "Basin", "lake precedes sea");
    site = {17, TerrainClass::water, 5, false, true};
    m.DiscoverTerritory(site, 1, 1, rng);
    check(m.IsSeaInGame(3) && site.name == "Sound", "sea assignment");
    site = {18, TerrainClass::water, 8};
    m.DiscoverTerritory(site, 1, 1, rng);
    m.DiscoverTerritory(site, 1, 1, rng);
    m.Uninitialize();
    check(m.GetParent() == &f.map && m.IsOceanInGame(3) && site.name == "Ocean" &&
          rng.calls == 11 && !f.map_rng.calls, "ocean assignment, exhaustion and empty uninitialize");
    m.Reset();
    check(!m.IsOceanInGame(3) && !m.IsSeaInGame(3) && !m.IsLakeInGame(3) &&
          !m.IsMountainInGame(3) && m.deserts.empty(), "all five cleared");
}

void discovery() {
    Fixture f;
    f.processor.players[0].valid = f.processor.players[1].valid = true;
    f.config.slots[1] = init::Slot{3, 2, 2, init::barbarian};
    f.grants.types = {{.hash = 0x3000}};
    f.grants.State(0);
    auto& scout = *f.grants.Create(0, 0x3000);
    const NotificationTarget source{0, 1, scout.id};
    ResourceClimate resources;
    climate::Manager climate{resources, &f.yields};
    terrain::Manager m{climate};
    m.Initialize(&f.map);
    m.thresholds = LabelThresholds{1, 1, 1, 1, 1};
    m.ever_alive_major_civs = {1, 2};
    m.mountain_names.definitions = {{8, "Peak"}, {9, "Range"}};
    Territories sites{f.map};
    sites.by_plot.resize(f.map.GetPlotCount(), -1);
    auto& site = sites.entries.emplace(17, Territory{17, TerrainClass::mountain, 4}).first->second;
    sites.SetAtPlot(f.p.index, site);
    map_turn::RiverManager rivers{f.yields};
    rivers.names.definitions = {{2, {}, "Brook"}, {3, {}, "Creek"}};
    RiverEdits{f.b, rivers}.SetWOfRiver(f.p, true, 4, 3);
    auto* river = rivers.EditRiverByID(3);
    Discovery listener{f.b, m, rivers, sites};
    world::Volcanoes volcanoes;
    f.b.volcanoes = &volcanoes;
    f.b.store_volcano_data = [](auto&) {};
    f.b.AddVolcano(f.p.index);
    f.b.AddNaturalWonderVolcano({4, 5}, 1);
    check(std::get<const world::Volcano*>(f.b.GetVolcanoAt(f.p.index)) == &volcanoes.normal.front() &&
          std::get<const world::NaturalWonderVolcano*>(f.b.GetVolcanoAt(5)) == &volcanoes.wonders.front() &&
          f.b.IsVolcano(4) && !f.b.IsVolcano(6), "volcano lookup by list and index");
    listener.volcano_names.definitions = {{0, "Reserved", {2}}, {1, "Cone", {1}}};
    check(listener.ChooseVolcanoName(1) == 1 && f.gameplay.calls == 1, "volcano fallback");
    listener.volcano_names.links = {{1, 0}};
    f.gameplay.Initialize(0);
    auto& volcano = volcanoes.normal.front();
    f.defs.features[0].hash = init::MakeHash("FEATURE_FLOODPLAINS_PLAINS");
    f.tile.feature = 0;
    std::vector<Hash> order;
    listener.unit_volcano = [&](init::StartingUnit& unit, Id plot) {
        check(&unit == &scout && plot == f.p.index && f.b.IsVolcanoInGame(0) && !river->discovering_civ,
              "volcano assigned before unit signal and river");
        order.push_back(1);
    };
    listener.report = [&](Hash event, PlotCoord location, Id player) {
        check(location == f.p.location && player == 0, "discovery report context");
        order.push_back(event);
    };
    listener.OnPlotVisibilityChanged(f.p, -1, source, 0, false);
    listener.OnPlotVisibilityChanged(f.p, 1, source, 0, false);
    check(!volcano.discovering_civ && !f.gameplay.calls && order.empty(), "missing player and non-major");
    listener.OnPlotVisibilityChanged(f.p, 0, source, -1, false);
    check(order == std::vector<Hash>{1, 0x7d35ca0c, 0xee846031} &&
          volcano.discovering_civ == 1 && river->discovering_civ == 1 && river->type == 3 &&
          site.name == "Range" && f.gameplay.calls == 3 && f.gameplay.seed == 0xa70427df &&
          !f.map_rng.calls, "ordered discoveries");
    listener.DiscoverVolcano(f.p.index, 2);
    f.defs.features[0].hash = init::MakeHash("FEATURE_GEOTHERMAL_FISSURE");
    listener.OnPlotVisibilityChanged(f.p, 0, {0, 0, scout.id}, 0, true);
    check(volcano.discovering_civ == 1 && order.size() == 5 && order.back() == 0x8bed8ec4 &&
          f.gameplay.calls == 3 && m.mountains.size() == 1, "repeat reports without renaming");
    f.b.AddVolcano(6);
    listener.volcano_names = {};
    listener.DiscoverVolcano(6, 1);
    listener.volcano_names.definitions = {{4, "New"}};
    listener.DiscoverVolcano(6, 2);
    check(volcanoes.normal.back().discovering_civ == 1 && volcanoes.normal.back().type == -1 &&
          !f.b.IsVolcanoInGame(4) && f.gameplay.calls == 3, "unnamed volcano is still discovered");
}

void corners() {
    Fixture f;
    auto& b = f.b;
    check(&b.GetRandom() == &f.map_rng && !f.map_rng.calls && b.GetFractalFlags() == 1,
          "map generator stream and horizontal cylinder");
    std::array<Id, 4> values{20, 21, 22, 23};
    ShuffleArray({}, f.map_rng);
    ShuffleArray(values, f.map_rng);
    check(values == std::array<Id, 4>{20, 23, 21, 22} && f.map_rng.calls == 4 &&
          f.map_rng.seed == 0xd6651c2c, "shuffle all positions including the last");
    f.map_rng.Initialize(1);
    MakeShuffledArray(values, f.map_rng);
    check(values == std::array<Id, 4>{1, 2, 0, 3} && f.map_rng.seed == 0xc46b9b3d,
          "initialize before shuffle");
    constexpr Id directions[]{-1, 0, 5, 4};
    for (Id seed = 0; seed < 4; ++seed) {
        f.map_rng.Initialize(seed);
        const auto* expected = seed == 0 ? &f.p : f.map.GetPlot(f.neighbor(directions[seed]));
        check(b.GetInlandCorner(f.p) == expected && f.map_rng.calls == 4, "shuffled first choice");
    }
    check(!b.HasCoastAtSECorner(*f.map.GetPlot(0, 0)), "missing neighbor is dry");
    for (Id index : {f.p.index, f.neighbor(1), f.neighbor(2)}) {
        f.terrain_at(index, 15);
        check(b.HasCoastAtSECorner(f.p), "three ways to touch water");
        f.terrain_at(index, 0);
    }
    f.terrain_at(f.neighbor(1), 15);
    f.map_rng.Initialize(0);
    check(b.GetInlandCorner(f.p) == f.map.GetPlot(f.neighbor(4)), "skip wet corner across seam");
    for (Id d = 0; d < 6; ++d) f.terrain_at(f.neighbor(d), 15);
    f.map_rng.Initialize(0);
    check(!b.GetInlandCorner(f.p) && f.map_rng.calls == 4 && !f.gameplay.calls, "no inland corner");
    b.SetTerrainType(32, 6, 1);
    b.SetTerrainType(0, 16, 0);
    check(f.tile.terrain == 1 && b.SetFeatureType(32, 6, 0, 4) && f.tile.feature == 0 &&
          f.harvest.feature_plots.at(f.p.index).direction == 4, "wrapped coordinate setters");
}

void continents() {
    Fixture f;
    auto& b = f.b;
    const std::vector<std::pair<Id, Id>> primary{{0, 4}, {1, 7}, {2, 6}, {3, 3}};
    check(b.FindClosestPrimaryContinent(f.p.location, primary) == -1, "missing centroids");
    b.landmass_centroids = {{1, {5, 6}}, {2, {31, 6}}, {3, {1, 6}}};
    check(b.FindClosestPrimaryContinent(f.p.location, primary) == 6, "first tied wrapped centroid");
    Boundaries unset;
    check(unset.north == -1 && unset.south == -1 && unset.east == -1 && unset.west == -1,
          "empty bounds");
    check(!b.AddContinentInUse(-1) && !b.GetContinentInUse(-1) && !b.GetContinentInUse(7),
          "missing continent");
    Continent local;
    local.SetContinentType(7);
    local.ChangePlotCount(INT32_MAX);
    local.ChangePlotCount(0);
    local.ChangePlotCount(1);
    local.ChangeFertility(UINT32_MAX);
    local.ChangeFertility(2);
    check(local.GetContinentType() == 7 && local.plots == INT32_MIN && local.fertility == 1,
          "signed counts and unsigned fertility wrap independently");
    local.ChangePlotCount(-1);
    local.SetContinentType(-1);
    check(local.GetContinentType() == -1 && local.plots == INT32_MAX, "type change keeps counters");
    auto* row = b.AddContinentInUse(7);
    check(row == b.AddContinentInUse(7) && row == b.GetContinentInUse(7) &&
          row->GetBoundaries() == unset, "stable existing continent");
    unset.north = 4;
    row->SetBoundaries(unset);
    check(row->GetBoundaries() == unset, "replace boundaries");
    b.SetContinentType(f.p, 7);
    check(b.GetClosestContinentType(f.p.location) == -1, "ring search excludes center");
    const auto& west = *f.map.GetPlot(f.neighbor(4));
    f.terrain_at(west.index, 15);
    b.SetContinentType(west, 8);
    check(!b.GetContinentInUse(8) && f.yields.plots[west.index].continent == -1, "open sea");
    f.cities.landmass_sizes[4] = 1;
    f.cities.plots[west.index].landmass = 4;
    b.SetContinentType(west, 7);
    b.SetContinentType(*f.map.GetPlot(3, 3), 7);
    b.SetContinentType(*f.map.GetPlot(3, 9), 7);
    const auto bounds = row->GetBoundaries();
    check(bounds.west == 0 && bounds.east == 31 && bounds.south == 3 && bounds.north == 9 &&
          f.cities.plots[west.index].continent == 7 && b.GetClosestContinentType(f.p.location) == 7,
          "lake and raw extrema across wrap");
    b.SetContinentType(west, -1);
    check(row->GetBoundaries() == bounds && f.yields.plots[west.index].continent == -1,
          "removal does not shrink bounds");
    Id result = -1;
    b.VisitContinent(west, result);
    check(result == -1, "unset continent");
    b.VisitContinent(f.p, result);
    b.SetContinentType(*f.map.GetPlot(f.neighbor(0)), 5);
    b.VisitContinent(*f.map.GetPlot(f.neighbor(0)), result);
    check(result == 7 && b.GetClosestContinentType(f.p.location) == 5, "first match and nearer ring");
}

void water_search() {
    Fixture f;
    auto& b = f.b;
    using W = WaterSearch;
    const auto origin = f.p.location;
    const auto& lake = *f.map.GetPlot(f.neighbor(4));
    const auto& sea = *f.map.GetPlot(2, 6);
    f.land.shallow_terrains = {15};
    f.terrain_at(lake.index, 15);
    f.terrain_at(sea.index, 16);
    f.cities.landmass_sizes[2] = 1;
    f.cities.plots[lake.index].landmass = 2;
    constexpr Id all = W::sea | W::lake | W::shallow | W::deep;
    W result;
    b.VisitWater(f.p, all, result);
    b.VisitWater(lake, W::deep | W::lake, result);
    b.VisitWater(sea, W::shallow | W::sea, result);
    check(!result.first_lake && !result.first_sea, "depth filters");
    b.VisitWater(lake, all, result);
    b.VisitWater(sea, all, result);
    check(result.first_lake == &lake && result.first_sea == &sea, "first of each water kind");
    check(b.GetClosestWater(origin, W::sea | W::deep, 1) == PlotCoord::Default() &&
          b.GetClosestWater(origin, all, 2) == lake.location &&
          b.GetClosestWater(origin, all | W::defer_lake, 2) == sea.location &&
          b.GetClosestWater(origin, all | W::defer_lake, 1) == lake.location,
          "positive radius, coast preference and lake fallback");
    check(b.GetClosestWater(origin, W::sea | W::deep | W::skip_sea, 0) == PlotCoord::Default() &&
          b.GetClosestWater(origin, all | W::skip_sea | W::defer_lake, -1) == lake.location,
          "0x20 does not retain a sea fallback");
    f.terrain_at(f.neighbor(1), 16);
    const auto* near = f.map.GetPlot(f.neighbor(1));
    b.VisitWater(*near, all, result);
    check(result.first_sea == &sea && b.GetClosestWater(origin, all, 0) == near->location &&
          b.GetClosestWater(origin, all | W::skip_sea, 0) == lake.location, "tie and first match");
}

void stamping() {
    Fixture f;
    auto& b = f.b;
    check(Areas::LargerFirst(0, -1) && !Areas::LargerFirst(-1, 0) && !Areas::LargerFirst(9, 9),
          "strict signed descending order");
    b.areas.entries = {{60, false}, {10, false}, {400, true}, {35, false}};
    check(b.areas.GetCountOfSize(35, true) == 2 && b.areas.GetCountOfSize(35, false) == 3 &&
          b.areas.GetSizeNthSmallest(1, true) == 60 && b.areas.GetSizeNthSmallest(2, false) == 60 &&
          b.areas.GetSizeNthSmallest(4, true) == -1 && b.areas.GetSizeNthSmallest(5, false) == -1,
          "inclusive area cutoff and descending ranks");
    Id calls = 0;
    b.recalculate_regions = [&] { ++calls; };
    b.AnalyzeChokepoints();
    check(calls == 1, "recalculate regions");
    std::array<Id, 4> definitions{20, 21, 22, 23};
    auto expected = definitions;
    ShuffleContinents(expected, f.map_rng);
    check(expected == std::array<Id, 4>{20, 23, 21, 22} && f.map_rng.calls == 4,
          "continent shuffle draws for every entry");
    std::vector<std::pair<Id, Id>> requests;
    b.build_continents = [&](Id count, Id minimum, std::span<Id> types) {
        check(std::ranges::equal(types, expected), "shuffled definition indices");
        requests.emplace_back(count, minimum);
    };
    b.StampContinentsByArea(3, 42, expected);
    f.map_rng.Initialize(0);
    b.StampContinents(2, definitions);
    b.land_plots = 105;
    f.map_rng.Initialize(0);
    b.StampContinents(0, definitions);
    b.land_plots = 512;
    b.areas.entries.clear();
    b.StampContinents(2, definitions);
    check(requests == std::vector<std::pair<Id, Id>>{{3, 42}, {2, 35}, {1, 35}} &&
          f.map_rng.calls == 8 && !f.gameplay.calls && definitions[1] == 21,
          "rank fallback, clamped count and failed stamp still consumes map RNG");
}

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
    const FeatureCheckOptions defaults, ignore{true, true}, no_recursion{false};
    check(defaults.check_multi_tiled && !defaults.ignore_existing &&
          !no_recursion.check_multi_tiled && !no_recursion.ignore_existing &&
          ignore.check_multi_tiled && ignore.ignore_existing, "feature checking flags");
    const Id east = f.neighbor(1), right = f.neighbor(2), left = f.neighbor(0);
    const Id twice = f.map.GetAdjacentPlot(f.map.GetPlotXY(east), 1)->index;
    const Id corner = f.map.GetAdjacentPlot(f.map.GetPlotXY(right), 1)->index;
    std::vector<Id> out;
    def.tiles = 2;
    check(b.TryTwoAdjacent(location, param, single, out) &&
          out == std::vector{east}, "fixed TwoAdjacent");
    out.clear();
    check(b.TryThreeAdjacent(location, param, single, out) &&
          out == std::vector{east, twice}, "fixed ThreeAdjacent");
    out.clear();
    check(b.TryThreeTriangle(location, param, single, out) &&
          out == std::vector{east, right}, "fixed ThreeTriangle");
    out.clear();
    check(b.TryFourL(location, param, single, out) &&
          out == std::vector{east, twice, left}, "fixed FourL");
    out.clear();
    check(b.TryFourParallelogram(location, param, single, out) &&
          out == std::vector{east, right, corner}, "fixed FourParallelogram");
    out.clear();
    f.yields.plots[corner].feature = 1;
    check(!b.TryFourParallelogram(location, param, single, out) && out.empty(),
          "reject before appending any member");
    f.yields.plots[corner].feature = -1;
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
    const std::array<Id, 4> indices{left, east, left, -1};
    check(ContainsIndex(-1, indices) && ContainsIndex(left, indices) && !ContainsIndex(right, indices) &&
          !ContainsIndex(0, {}), "literal signed plot membership");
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

void river_changes() {
    Fixture f;
    auto& b = f.b;
    const auto& p = f.p;
    auto& state = b.edges[p.index];
    f.build.tiles[p.index].area = 3;
    std::vector<Hash> events;
    std::vector<Id> directions, counts, flows;
    b.edge_report = [&](Hash event, PlotCoord from, Id d, PlotCoord to) {
        check(from == p.location && to == f.map.GetAdjacentPlotLocation(from, d), "river endpoints");
        events.push_back(event);
        directions.push_back(d);
        counts.push_back(b.area_river_edges.at(3));
        flows.push_back(state.flow[d - 1]);
    };
    b.area_river_edges[3] = 0;
    b.SendRiverChangedEvent(p, 1, true);
    b.SetNEOfRiver(p, true, 5);
    b.SetNEOfRiver(p, true, 5);
    b.SetNEOfRiver(p, true, 255);
    check(state.flow[2] == -1 && events.size() == 2, "signed flow only edit");
    b.SetWOfRiver(p, true, 2);
    b.SetNWOfRiver(p, true, 4);
    check(state.rivers == 14 && state.river_count == 3 && state.river_crossings == 14 &&
          f.tile.river && state.flow == std::array<std::int8_t, 3>{2, 4, -1}, "local flags and flows");
    for (Id d = 1; d <= 3; ++d)
        check(b.edges[f.neighbor(d)].IsRiverCrossing((d + 3) % 6) &&
              f.yields.plots[f.neighbor(d)].river, "crossing on other bank");
    b.SetWOfRiver(p, false, 1);
    check(events == std::vector<Hash>{0x2d1591e5, 0x2d1591e5, 0x2d1591e5, 0x2d1591e5, 0x932ee748} &&
          directions == std::vector<Id>{1, 3, 1, 2, 1} && counts == std::vector<Id>{0, 1, 2, 3, 2} &&
          flows.back() == 2 && state.flow[0] == 1, "report after area update and before flow write");
    f.game.visibility_disabled = true;
    b.SetNEOfRiver(p, false, -1);
    b.SetNWOfRiver(p, false, -1);
    b.SendRiverChangedEvent(p, 2, false);
    check(!f.tile.river && !state.rivers && !b.area_river_edges[3] && events.size() == 5,
          "suppression only affects reports");
}

void river_membership() {
    Fixture f;
    map_turn::RiverManager rivers{f.yields};
    RiverEdits edit{f.b, rivers};
    const auto& p = f.p;
    using D = map_turn::RiverDirection;
    edit.SetNEOfRiver(p, true, 0);
    check(f.tile.river && !rivers.GetNumRivers(), "edge without ID");
    edit.SetNEOfRiver(p, true, 0, 6);
    edit.SetNWOfRiver(p, true, 3, 6);
    edit.SetWOfRiver(p, true, 4, 7);
    check(rivers.GetNumRivers() == 2 && rivers.GetRiverIDAtEdge(p.index, D::southwest) == 6 &&
          rivers.GetRiverIDAtEdge(p.index, D::southeast) == 6 &&
          rivers.GetRiverIDAtEdge(p.index, D::east) == 7, "ID binds even when flags are unchanged");
    f.b.edge_report = [&](Hash, PlotCoord, Id d, PlotCoord) {
        check(rivers.GetRiverIDAtEdge(p.index, D(d)) != -1, "report before removing membership");
    };
    edit.SetWOfRiver(p, false, -1, 6);
    edit.SetNEOfRiver(p, false, -1);
    edit.SetNWOfRiver(p, false, -1);
    edit.SetNWOfRiver(p, false, -1);
    check(!f.tile.river && rivers.GetRiverIDs(p.index).empty() && rivers.GetNumRivers() == 2 &&
          !f.gameplay.calls && !f.map_rng.calls, "removal looks up actual ID and keeps river instances");
}

void cliff_changes() {
    Fixture f;
    auto& b = f.b;
    const auto& p = f.p;
    for (Id d = 0; d < 6; ++d) f.terrain_at(f.neighbor(d), 15);
    std::vector<std::pair<Id, Id>> edits;
    b.edge_report = [&](Hash event, PlotCoord from, Id d, PlotCoord to) {
        check(to == f.map.GetAdjacentPlotLocation(from, d), "cliff endpoints");
        check(event == 0x1ee4173a || event == 0xbad6985f, "cliff event");
        edits.emplace_back(f.map.GetPlotIndex(from), event == 0x1ee4173a ? d : -d);
    };
    b.SendCliffChangedEvent(p, 1, true);
    b.SetWOfCliff(p, true);
    b.SetNEOfCliff(p, true);
    b.SetNWOfCliff(p, true);
    b.SetNWOfCliff(p, true);
    check(b.edges[p.index].cliff_crossings == 14 && b.edges[f.neighbor(2)].cliff_crossings == 32 &&
          edits.size() == 4, "refresh both banks once");
    edits.clear();
    b.SetCliffOnEdge(nullptr, 1, true);
    b.SetCliffOnEdge(&p, -1, true);
    b.SetCliffOnEdge(f.map.GetPlot(0, 15), 3, true);
    for (Id d = 0; d < 6; ++d) b.SetCliffOnEdge(&p, d, !(d >= 1 && d <= 3));
    check(edits == std::vector<std::pair<Id, Id>>{{f.neighbor(3), 3}, {p.index, -1}, {p.index, -2},
          {p.index, -3}, {f.neighbor(1), 1}, {f.neighbor(2), 2}}, "opposite neighbor gate and dispatch");
    f.game.visibility_disabled = true;
    b.SetWOfCliff(p, true);
    b.SendCliffChangedEvent(p, 2, false);
    check(edits.size() == 6 && b.edges[p.index].cliffs == 2, "suppressed cliff reports");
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

void eruption_cities() {
    Fixture f;
    ResourceClimate resources;
    climate::Manager climate{resources, &f.yields};
    climate.effects.terrain = &f.b;
    map_turn::FeatureManager features{f.yields};
    random_events::Manager events{climate};
    events.features = &features;
    events.definitions = {{0, random_events::volcano}};
    auto& event = events.history.emplace_back();
    event.type = 0;
    event.start_turn = 15;
    event.current_plot = f.p.index;
    world::Volcanoes sites;
    f.b.volcanoes = &sites;
    check(events.GetCurrentAffectedCities(15, sites).empty(), "missing volcano has no affected cities");
    f.b.store_volcano_data = [&](auto& site) { site.affected_plots = {f.neighbor(1), f.neighbor(1)}; };
    f.b.AddVolcano(f.p.index);
    auto& tile = f.yields.plots.at(f.neighbor(1));
    tile.owner = 2;
    tile.city_id = 9;
    check(events.GetCurrentAffectedCities(15, sites) == std::vector<WorkerCityID>{{2, 9}},
          "normal volcano uses stored affected plots");
    event.current_plot = f.neighbor(3);
    event.feature = 1;
    f.b.AddNaturalWonderVolcano({event.current_plot}, 1);
    f.tile.owner = 6;
    f.tile.city_id = 17;
    f.tile.feature = 2;
    check(events.GetCurrentAffectedCities(15, sites) == std::vector<WorkerCityID>{{6, 17}} &&
          f.gameplay.calls == 0, "volcanic wonder uses the feature footprint without a definition join");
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
    discovery();
    flood_protection();
    ownership_protection();
    lowland_rivers();
    flood_notices();
    combined_terrain();
    feature_lists();
    territories();
    territory_names();
    continents();
    water_search();
    stamping();
    corners();
    placement();
    distances();
    shapes();
    terrain_changes();
    river_changes();
    river_membership();
    cliff_changes();
    crossings();
    features();
    layouts();
    eruption_cities();
    volcano_sites();
}

#if 0 // XP2 scaffold
// GameCore::Map::Continent::Instance
// XP2 test 0x2d01810
void test_0x2d01810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d01810";
}
// XP2 test 0x2d01830
void test_0x2d01830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d01830";
}
// XP2 test 0x2d01840
void test_0x2d01840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d01840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled
// XP2 test 0x2cce6d0
void test_0x2cce6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cce6d0";
}
// XP2 test 0x2d19c90
void test_0x2d19c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d19c90";
}
// XP2 test 0x2cce670
void test_0x2cce670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cce670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature
// XP2 test 0x2cce6e0
void test_0x2cce6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cce6e0";
}
// XP2 test 0x2d19bb0
void test_0x2d19bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d19bb0";
}
// XP2 test 0x2cce660
void test_0x2cce660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2cce660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureParam
// XP2 test 0x2d45630
void test_0x2d45630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d45630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Manager
// XP2 test 0x2df3290
void test_0x2df3290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2df3290";
}
// XP2 test 0x2df3300
void test_0x2df3300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2df3300";
}
// XP2 test 0x2deda20
void test_0x2deda20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2deda20";
}
// XP2 test 0x2deda40
void test_0x2deda40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2deda40";
}
// XP2 test 0x2deda60
void test_0x2deda60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2deda60";
}
// XP2 test 0x2deda80
void test_0x2deda80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2deda80";
}
// XP2 test 0x2dedaa0
void test_0x2dedaa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dedaa0";
}
// XP2 test 0x2dedac0
void test_0x2dedac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dedac0";
}
// XP2 test 0x2dedae0
void test_0x2dedae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dedae0";
}
// XP2 test 0x2dedb50
void test_0x2dedb50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dedb50";
}
// XP2 test 0x2defea0
void test_0x2defea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2defea0";
}
// XP2 test 0x2df0190
void test_0x2df0190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2df0190";
}
// XP2 test 0x2df02b0
void test_0x2df02b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2df02b0";
}
// XP2 test 0x2bd7ac0
void test_0x2bd7ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bd7ac0";
}
// XP2 test 0x2ccea80
void test_0x2ccea80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ccea80";
}
// XP2 test 0x2df1450
void test_0x2df1450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2df1450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Container
// XP2 test 0x2d1e1d0
void test_0x2d1e1d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e1d0";
}
// XP2 test 0x2d1e1f0
void test_0x2d1e1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e1f0";
}
// XP2 test 0x2d1e210
void test_0x2d1e210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e210";
}
// XP2 test 0x2d1e250
void test_0x2d1e250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e250";
}
// XP2 test 0x2d1e270
void test_0x2d1e270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e270";
}
// XP2 test 0x2d1e290
void test_0x2d1e290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e290";
}
// XP2 test 0x2d1e300
void test_0x2d1e300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e300";
}
// XP2 test 0x2d1e380
void test_0x2d1e380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e380";
}
// XP2 test 0x2d1e3e0
void test_0x2d1e3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e3e0";
}
// XP2 test 0x2d1e410
void test_0x2d1e410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e410";
}
// XP2 test 0x2d1e9d0
void test_0x2d1e9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e9d0";
}
// XP2 test 0x2d1ea10
void test_0x2d1ea10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1ea10";
}
// XP2 test 0x2ccef60
void test_0x2ccef60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ccef60";
}
// XP2 test 0x2d1e430
void test_0x2d1e430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e430";
}
// XP2 test 0x2d1e4e0
void test_0x2d1e4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e4e0";
}
// XP2 test 0x2d1e5c0
void test_0x2d1e5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e5c0";
}
// XP2 test 0x2d1e5d0
void test_0x2d1e5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e5d0";
}
// XP2 test 0x2d1e5e0
void test_0x2d1e5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e5e0";
}
// XP2 test 0x2d1e610
void test_0x2d1e610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e610";
}
// XP2 test 0x2d1ea50
void test_0x2d1ea50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1ea50";
}
// XP2 test 0x2d1eaa0
void test_0x2d1eaa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1eaa0";
}
// XP2 test 0x2d1e620
void test_0x2d1e620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e620";
}
// XP2 test 0x2d1e640
void test_0x2d1e640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e640";
}
// XP2 test 0x2d1e660
void test_0x2d1e660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e660";
}
// XP2 test 0x2d1e680
void test_0x2d1e680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e680";
}
// XP2 test 0x2d1e6a0
void test_0x2d1e6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e6a0";
}
// XP2 test 0x2d1e770
void test_0x2d1e770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1e770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Instance
// XP2 test 0x2d1f470
void test_0x2d1f470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d1f470";
}
// XP2 test 0x2d04130
void test_0x2d04130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04130";
}
// XP2 test 0x2d04190
void test_0x2d04190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04190";
}
// XP2 test 0x2d041b0
void test_0x2d041b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d041b0";
}
// XP2 test 0x2d04280
void test_0x2d04280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04280";
}
// XP2 test 0x2d04210
void test_0x2d04210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04210";
}
// XP2 test 0x2d04290
void test_0x2d04290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04290";
}
// XP2 test 0x2ccf780
void test_0x2ccf780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ccf780";
}
// XP2 test 0x2d042c0
void test_0x2d042c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d042c0";
}
// XP2 test 0x2d042f0
void test_0x2d042f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d042f0";
}
// XP2 test 0x2d04300
void test_0x2d04300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04300";
}
// XP2 test 0x2ccf720
void test_0x2ccf720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ccf720";
}
// XP2 test 0x2d04310
void test_0x2d04310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04310";
}
// XP2 test 0x2ccf730
void test_0x2ccf730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ccf730";
}
// XP2 test 0x2d04320
void test_0x2d04320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04320";
}
// XP2 test 0x2d04330
void test_0x2d04330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04330";
}
// XP2 test 0x2ccf760
void test_0x2ccf760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ccf760";
}
// XP2 test 0x2d04370
void test_0x2d04370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04370";
}
// XP2 test 0x2d043c0
void test_0x2d043c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d043c0";
}
// XP2 test 0x2d043e0
void test_0x2d043e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d043e0";
}
// XP2 test 0x2ccf770
void test_0x2ccf770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ccf770";
}
// XP2 test 0x2d04400
void test_0x2d04400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04400";
}
// XP2 test 0x2d04410
void test_0x2d04410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04410";
}
// XP2 test 0x2d044f0
void test_0x2d044f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d044f0";
}
// XP2 test 0x2d04510
void test_0x2d04510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d04510";
}
// XP2 test 0x2d03fc0
void test_0x2d03fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d03fc0";
}
// XP2 test 0x2d03e90
void test_0x2d03e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d03e90";
}
#endif // XP2 scaffold
