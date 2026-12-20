#include "GameCore/Player/Religion.hpp"
#include "GameCore/Definition/FeatureValidTerrainsPropertyBuilder.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "PlotRows.hpp"
#include "TerrainFixture.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "Serialization/MapStream.hpp"
#include "Serialization/SaveLabel.hpp"
#include "GameCore/Game/RandomEvents.hpp"

#include <sstream>

namespace {
void manager_access() {
    Fixture f;
    auto& world = f.mapInstance;
    f.game.map_instance = &world;
    check(&GameCore::Map::Territory::Container::Get(f.game) == &world.EditTerritories(), "current map territory container");
    ResourceClimate resources;
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    GameCore::Map::Terrain::Manager manager{&f.map};
    climate.BindTerrain(manager);
    check(manager.GetParent() == &f.map && &manager == &climate.GetTerrain() &&
          &manager.GetCoastalLowlands().GetParent() == &f.map &&
          manager.Deserts().empty() && manager.MountainRanges().empty() && manager.NamedLakes().empty() &&
          manager.NamedOceans().empty() && manager.NamedSeas().empty(), "construct empty terrain on live map");
    world.terrain_manager = &manager;
    check(&GameCore::Map::Terrain::Manager::Get(world) == &manager && &GameCore::Map::Terrain::Manager::Edit(&world) == &manager &&
          &GameCore::Map::Terrain::Manager::Get(&world) == &manager && &GameCore::Map::Terrain::Manager::Edit(world) == &manager,
          "terrain access resolves the manager bound to this map");
    GameCore::Map::Terrain::Manager::Edit(f.game).Initialize(&f.map);
    check(&GameCore::Map::Terrain::Manager::Get(f.game) == &manager &&
          GameCore::Map::Terrain::Manager::Get(f.game).GetParent() == &f.map, "live terrain component");
}

void register_terrain() {
    using Manager = GameCore::Map::Terrain::Manager;
    using Sites = GameCore::Map::Territory::Container;
    Fixture f;
    Components::Context context;
    GameCore::XP2::Game::Instance owner(context, {}, f.config, f.map_rng, f);
    owner.map = owner.CreateMap();
    auto& registry = *owner.map;
    Sites::RegisterComponent(registry, "Territories", [](auto* map) {
        return std::unique_ptr<Sites>(Sites::CreateComponent(map));
    });
    Manager::RegisterComponent(registry, "Terrain", [](auto* map) {
        return std::unique_ptr<Manager>(Manager::CreateComponent(map));
    });
    check(registry.terrain_index == 1 && registry.territories_index == 0 && !registry.GetComponentCount(),
          "registered indices follow caller order");
    owner.state->game.map = &f.map;
    registry.CreateComponents();
    auto& sites = dynamic_cast<Sites&>(*registry.EditComponentByIndex(0));
    auto& terrain = dynamic_cast<Manager&>(*registry.EditComponentByIndex(1));
    check(&sites.GetParent() == &registry && terrain.GetParent() == &registry &&
          sites.by_plot.empty() && !sites.GetCount(), "registry owns empty components on the same map");
    sites.Initialize();
    sites.SetAtPlot({3, 2}, sites.Add());
    check(sites.by_plot.size() == f.map.GetPlotCount() && sites.GetAtPlot(67) == sites.GetAtPlot({3, 2}) &&
          sites.GetAtPlot(67), "territory coordinates resolve against the host geometry");
}

void named_rows() {
    using namespace GameCore::Map::Terrain;
    auto exercise = []<class Row, class Key>(Key Row::*key) {
        Row original;
        check(!original.m_szCustomName.GetLength(), "empty custom name");
        original.*key = Key(17);
        original.m_iTerritory = -2;
        original.m_uiDiscoveringCivHash = 0xfedcba98;
        original.m_szCustomName = "Reef";
        Row copy(original);
        Row assigned;
        assigned = original;
        original.m_szCustomName = "Changed";
        Row moved(std::move(copy));
        Row replaced;
        replaced.m_szCustomName = "Prior";
        replaced = std::move(assigned);
        for (const auto* row : {&moved, &replaced})
            check(int(row->*key) == 17 && row->m_iTerritory == -2 &&
                  row->m_uiDiscoveringCivHash == 0xfedcba98 && row->m_szCustomName == "Reef",
                  "native name fields and independent string storage survive copy and move");
        check(!copy.m_szCustomName.GetLength() && assigned.m_szCustomName == "Prior",
              "move construction empties and move assignment exchanges the strings");
    };
    exercise(&Desert::m_eDesert);
    exercise(&MountainRange::m_eMountainRange);
    exercise(&NamedTerritory::m_eNamedTerritory);
}

void terrain_lifetime() {
    using Terrain = GameCore::Map::Terrain::Manager;
    using ClimateManager = GameCore::Game::Climate::Manager;
    struct Trace final : ArchiveSync {
        std::array<std::string_view, 6> released{};
        unsigned count = 0;
        bool detached = false;
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            if (count < released.size()) released[count] = field.name;
            ++count;
        }
        void Detach(FAutoArchive& archive) noexcept override { detached = archive.variables.empty(); }
    } trace;
    Fixture f;
    ResourceClimate fuel;
    ClimateManager first{fuel, &f.yields};
    std::unique_ptr<GameCore::Map::Component::IInstance> component{Terrain::CreateComponent(&f.map)};
    auto& terrain = static_cast<Terrain&>(*component);
    auto& archive = terrain.m_syncArchive;
    auto& fields = archive.variables;
    const auto& rows = terrain.GetCoastalLowlands().GetList();
    const std::array<const void*, 6> addresses{&rows, &terrain.Deserts(), &terrain.MountainRanges(),
                                              &terrain.NamedLakes(), &terrain.NamedOceans(), &terrain.NamedSeas()};
    check(archive.owner == &terrain && &archive.m_classInstance == &terrain &&
          archive.header.m_typeName == "Terrain::Manager" && fields.size() == addresses.size(),
          "terrain owns the complete archive");
    for (unsigned i = 0; i < fields.size(); ++i)
        check(fields[i].value == addresses[i] && !fields[i].dirty, "registration order and initial state");
    archive.sync = &trace;
    terrain.Reset();
    check(!fields.front().dirty && std::all_of(fields.begin() + 1, fields.end(),
          [](const auto& field) { return field.dirty; }), "only names are edited during reset");
    terrain.EditCoastalLowlands().EditList() = {{1, 7, true}};
    first.BindTerrain(terrain);
    first.Reset();
    check(fields[0].dirty && first.GetTerrain().IsFlooded(7), "generated lowlands survive climate setup");
    {
        ResourceClimate other;
        ClimateManager second{other, &f.yields};
        second.BindTerrain(terrain);
        terrain.Uninitialize();
        terrain.Initialize(&f.map);
        second.SetProtected(7, true);
        check(&terrain.GetClimate() == &second && rows.size() == 1 && rows.front().flooded &&
              rows.front().protected_from_flooding && fields[0].value == &rows,
              "new climate uses the same archived rows across terrain reinitialization");
    }
    first.BindTerrain(terrain);
    check(first.GetTerrain().GetCoastalLowlands().IsProtected(7), "restored binding sees previous edits");
    component.reset();
    check(trace.detached && trace.count == 6 && trace.released == std::array<std::string_view, 6>{
          "m_aNamedSeas", "m_aNamedOceans", "m_aNamedLakes", "m_aMountainRanges", "m_aDeserts", "m_aCoastalLowlands"},
          "deleting through the map component releases the named lists before lowlands and archive");
    Terrain next{&f.map};
    first.BindTerrain(next);
    check(!next.IsFlooded(7) && next.GetCoastalLowlands().GetList().empty(), "a fresh map owner starts empty");
}

void flood_protection() {
    Fixture f;
    ResourceClimate resources;
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    GameCore::Map::Terrain::Manager owner{&f.map};
    climate.BindTerrain(owner);
    climate.effects.terrain = &f.b;
    const WorkerCityID id{0, 65539};
    Id type = 17, progress = 18;
    check(!climate.HasFloodProtection(id, &type, &progress) && type == 17 && progress == 18,
          "missing city leaves outputs untouched");
    GameCore::Player::Religion religion{0};
    auto& city = f.cities.players[0].cities.try_emplace(id.id, id, religion).first->second;
    f.yields.cities.push_back(city.plot_state);
    check(!climate.HasFloodProtection(id, &type, &progress) && type == -1 && progress == 0,
          "empty protection list clears both outputs");
    std::array<BuildingDefinition, 4> definitions{};
    definitions[0].blocks_coastal_flooding = definitions[2].blocks_coastal_flooding = true;
    using Model = GameCore::Map::Terrain::CoastalLowlandDataModel;
    using GameCore::BuildingTypes;
    const Model::BuildingTypesArray expected{BuildingTypes(0), BuildingTypes(2)};
    Model detached(&f.map, definitions);
    check(&detached.GetParent() == &f.map && detached.GetList().empty() &&
          detached.ProtectionBuildings() == expected, "unarchived model initializes protection buildings");

    FAutoArchive archive{&f.map, "terrain"};
    {
        GameCore::Map::Terrain::CoastalLowlandDataHandler handler(&f.map, archive, definitions);
        const Model& model = handler;
        check(&handler.GetParent() == &f.map && &handler.EditParent() == &f.map &&
              &model.GetParent() == &f.map && model.GetList().empty() && model.ProtectionBuildings() == expected,
              "initialize lowland ownership");
        check(archive.variables.size() == 1 && archive.variables[0].name == "m_aCoastalLowlands" &&
              archive.variables[0].value == &model.GetList() && !archive.variables[0].dirty,
              "archive borrows the live list without marking it dirty");
        handler.EditList().push_back({0, 3});
        handler.EditCoastalLowLand(3)->flooded = true;
        check(&handler.EditList() == &model.GetList() && model.IsFlooded(3) &&
              !detached.IsFlooded(3) && archive.variables[0].dirty, "model observes archived lowland edits");
        archive.Register("after", &f.map);
    }
    check(archive.variables.size() == 1 && archive.variables[0].name == "after",
          "model destruction releases its own registration");

    for (int i : {2, 1, 0}) {
        std::array<BuildingDefinition, 3> batch{};
        batch[i].blocks_coastal_flooding = true;
        owner.EditCoastalLowlands().Initialize(batch);
    }
    check(owner.GetCoastalLowlands().ProtectionBuildings() == Model::BuildingTypesArray{BuildingTypes(2), BuildingTypes(1), BuildingTypes(0)},
          "append protection definitions in scan order");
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
    owner.EditCoastalLowlands().EditList() = {{0, f.p.index}};
    f.tile.owner = id.owner;
    f.tile.city_id = id.id;
    climate.FloodCoast(0);
    check(owner.IsFlooded(f.p.index), "unfinished barriers do not prevent flooding");
    owner.ClearCoastalFlooding(nullptr);
    check(owner.IsFlooded(f.p.index), "missing city leaves flood intact");
    owner.ClearCoastalFlooding(&city);
    check(!owner.IsFlooded(f.p.index) && !climate.GetValues().GetTilesFlooded(),
          "terrain forwards city identity and drains its own lowland records");
    climate.SetFlooded(f.p.index, true);
    std::vector<Id> protected_plots{5};
    climate.GetProtectedPlots(protected_plots, id);
    check(protected_plots.empty() && !owner.GetCoastalLowlands().IsProtected(f.p.index) && !owner.GetCoastalLowlands().IsProtected(999),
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
    owner.EditCoastalLowlands().EditList().front().submerged = true;
    type = 77;
    check(!climate.HasFloodProtectionAt(id, f.p.location, &type) && type == 77 &&
          !climate.HasFloodProtectionAt(id, {1, 2}, &type) && type == 77,
          "missing and submerged lowlands bypass protection lookup");
    climate.GetProtectedPlots(protected_plots, id);
    check(protected_plots == std::vector{f.p.index}, "city protection includes submerged lowlands");
    climate.GetProtectedPlots(protected_plots, id, 1);
    check(protected_plots.empty(), "protected plots filter exact lowland types");
    owner.EditCoastalLowlands().EditList().front().submerged = false;
    definitions[1].blocks_coastal_flooding = true;
    BuildingProduction production{definitions};
    production.city = &city;
    production.climate = &climate;
    production.OnConstructionComplete(city.queue, 1, 4, false);
    check(owner.GetCoastalLowlands().IsProtected(f.p.index), "live building completion protects the plot");
    check(!owner.IsFlooded(f.p.index), "live building completion drains the plot");
    std::string events;
    climate.effects.protected_city = [&](WorkerCityID city, Id) {
        check(city == id, "live protected city");
        events += 's';
    };
    climate.effects.report_protected = [&](WorkerCityID) { events += 'r'; };
    climate.FloodCoast(0);
    climate.SubmergeCoast(0);
    check(events == "sr" && !owner.IsFlooded(f.p.index) && !owner.IsSubmerged(f.p.index),
          "completed barrier prevents both changes and flood signal precedes report");
}

void ownership_protection() {
    Fixture f;
    ResourceClimate fuel;
    GameCore::Game::Climate::Manager lowlands{fuel, &f.yields};
    GameCore::Map::Terrain::Manager owner{&f.map};
    lowlands.BindTerrain(owner);
    lowlands.effects.terrain = &f.b;
    owner.EditCoastalLowlands().EditList() = {{0, f.p.index}};
    std::array<BuildingDefinition, 2> barriers{};
    barriers[1].blocks_coastal_flooding = true;
    owner.EditCoastalLowlands().Initialize(barriers);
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
    f.land.climate = &lowlands;
    DistrictConstruction::World sites{f.land, {}};
    GameCore::Rules::Cities::Instance listener{sites};
    listener.Initialize();
    std::string order;
    WorkerCityID expected = old;
    lowlands.effects.report_coastal = [&](BuildingEvent event, WorkerCityID id, Id building,
                                          PlotCoord site, PlotCoord tile, Id percent) {
        check(tile == f.p.location, "ownership report tile");
        if (event == BuildingEvent::coastal_removed) {
            check(id == expected && building == -1 && site == tile && !percent &&
                  owner.GetCoastalLowlands().IsProtected(f.p.index), "prior protection reported before any changes");
            order += 'r';
        } else {
            check(event == BuildingEvent::coastal_started && id == next && building == 1 &&
                  site == f.map.GetPlotXY(8) && percent == 100 && !owner.IsFlooded(f.p.index) &&
                  owner.GetCoastalLowlands().IsProtected(f.p.index), "new barrier and location reported after draining");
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
    check(order.empty() && owner.GetCoastalLowlands().IsProtected(f.p.index), "invalid keys, missing city and negative plot");
    f.cities.SetOwner(f.p, next.owner, next.id);
    check(f.tile.city_id == next.id && order == "rdb" && !lowlands.GetValues().GetTilesFlooded(),
          "owner and yield map updated before listener, existing protection retained");
    order.clear();
    expected = next;
    prior.queue.construction_plots = {-1, 5};
    prior.queue.buildings_q8 = {0, 75 * 256};
    f.cities.SetOwner(f.p, old.owner, old.id);
    check(order == "r-" && !owner.GetCoastalLowlands().IsProtected(f.p.index), "unfinished barrier cannot protect");
    order.clear();
    f.cities.SetOwner(f.p, next.owner, next.id);
    check(order == "+b", "new coverage without previous protection");
    order.clear();
    owner.EditCoastalLowlands().EditList().front().submerged = true;
    lowlands.OnPlotCityOwnershipChanged(f.p.location, next, next);
    check(order == "r-" && !owner.GetCoastalLowlands().IsProtected(f.p.index), "submerged tiles lose protection");
    listener.UnsubscribeFromSignals();
    owner.EditCoastalLowlands().EditList().front().submerged = false;
    f.cities.SetOwner(f.p, old.owner, old.id);
    f.cities.SetOwner(f.p, next.owner, next.id);
    check(order == "r-" && !owner.GetCoastalLowlands().IsProtected(f.p.index), "detached rules leave protection alone");
}

void lowland_rivers() {
    Fixture f;
    ResourceClimate resources;
    GameCore::Game::Climate::Manager c{resources, &f.yields};
    GameCore::Map::Terrain::Manager terrain{&f.map};
    c.BindTerrain(terrain);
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
    const auto& row = terrain.GetCoastalLowlands().GetList().front();
    const auto& r = row.original_rivers;
    check(int(row.original_terrain) == 1 && r.count == 6 && r.crossings == 0x37 &&
          r.edges == std::array{true, true, false, true, true, true} &&
          r.flow == std::array<std::int8_t, 6>{3, 4, -1, 1, 2, 3},
          "snapshot preserves local rivers and adds reverse edges including repeated crossing bits");
    GameCore::Map::Reflection::CoastalLowLand1 cached{};
    terrain.EditCoastalLowlands().EditList().front().flooded = true;
    terrain.EditCoastalLowlands().EditList().front().protected_from_flooding = true;
    check(!terrain.FillCache(f.p.index, nullptr) && terrain.FillCache(f.p.index, &cached) &&
          int(cached.type) == 1 && cached.plot == f.p.index && int(cached.original_terrain) == 1 &&
          cached.original_rivers.flow == r.flow && cached.original_rivers.edges == r.edges &&
          cached.original_rivers.crossings == r.crossings && cached.original_rivers.count == r.count &&
          cached.flooded && !cached.submerged && cached.protected_from_flooding,
          "cache includes starting terrain, both river directions and current coastal flags");
    terrain.EditCoastalLowlands().EditList().front().submerged = true;
    check(!terrain.FillCache(-1, &cached) && cached.plot == f.p.index && !cached.submerged &&
          terrain.FillCache(f.p.index, &cached) && cached.submerged,
          "missing plots preserve the prior snapshot until a successful refresh");
    c.AddCoastalLowland(511, 0);
    check(terrain.GetCoastalLowlands().GetList().back().original_rivers.count == 0 && terrain.GetCoastalLowlands().GetList().back().original_rivers.flow[5] == -1,
          "no opposite edges beyond the map");
}

void flood_notices() {
    Fixture f;
    ResourceClimate resources;
    GameCore::Game::Climate::Manager c{resources, &f.yields};
    GameCore::Map::Terrain::Manager terrain{&f.map};
    c.BindTerrain(terrain);
    c.effects.terrain = &f.b;
    f.game.lists.majors = {0};
    terrain.EditCoastalLowlands().EditList() = {{0, 1}, {0, 2}, {0, 3}};
    auto& sight = f.sight.EditVisibility(0);
    sight.SetGroupVisibilityCount(Visibility::combined, 2, 1);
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
    sight.SetGroupRevealed(Visibility::combined, 1, true);
    c.FloodCoast(0, 41);
    check(events == "nr" && !received.IsValid(), "revealed-only notice hides coordinates");
    f.yields.plots[2].owner = f.yields.plots[3].owner = 0;
    sight.SetGroupVisibilityCount(Visibility::combined, 3, 1);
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
    check(f.tile.continent == -1 && !f.mapInstance.GetContinentInUse(GameCore::ContinentTypes{9}) && order.size() == 2,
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
    layout.Clear();
    for (unsigned index : {65535, 0, 65535}) layout.Add(index);
    check(b.GetFeaturePlotList(f.p, out) && out == std::vector<Id>{65535, 0, 65535},
          "zero extend layout indices and keep duplicates");
    layout.Clear();
    check(b.GetFeaturePlotList(f.p, out) && out.empty(), "present empty layout");
}

void territory_stream() {
    Fixture f;
    auto& defs = f.defs;
    defs.features = PlotRows::features({{0xabcdu}, {0xdeadbeefu}});
    const std::array<Hash, 4> classes{100, 200, 300, 0x74d79f02};
    const TerritoryStream stream{defs, classes};
    Simulation::Map::Stream map{f.mapInstance};
    map.terrain_classes = classes;
    check(stream.ClassHashToIndex(2) == 2 && stream.ClassHashToIndex(200) == 1 &&
          stream.ClassHashToIndex(123) == -1 && stream.ClassIndexToHash(3) == classes[3] &&
          stream.ClassIndexToHash(200) == 200 && stream.ClassIndexToHash(123) == UINT32_MAX,
          "terrain class lookup accepts indices and hashes and rejects missing keys");
    check(stream.FeatureHashToIndex(1) == 1 && !stream.FeatureHashToIndex(0xabcdu) &&
          stream.FeatureHashToIndex(123) == -1, "feature indices, hashes and missing keys");
    std::stringstream types;
    stream.WriteIndexToHash(types, 2);
    stream.WriteClass(types, TerrainClass::none);
    GameCore::TerrainClassTypes type;
    stream.ReadClass(types, type);
    check(type == TerrainClass::desert, "class hash written from index");
    stream.ReadClass(types, type);
    check(type == TerrainClass::none, "missing terrain class");

    const std::array<Id, 2> counts{7, -8};
    std::stringstream rows;
    check(stream.WriteFeatureCounts(rows, counts), "write feature rows");
    defs.features = PlotRows::features({{0xdeadbeefu}, {0x1234u}});
    std::array<Id, 2> values{12, 14};
    check(stream.ReadFeatureCounts(rows, values) && values[0] == -8 && values[1] == 14 &&
          rows.peek() == EOF, "consume unknown feature and update only matched rows");
    defs.features = PlotRows::features({{0xabcdu}, {0xdeadbeefu}});

    GameCore::Map::Territory::Instance source;
    source.definitions = &defs;
    source.Initialize(42, TerrainClass::water);
    source.plots = -3;
    source.coastal = 2;
    source.coastal_rough = 1;
    source.river_edges = 5;
    source.natural_wonders = 6;
    source.total_features = 17;
    source.SetIsLake(true);
    source.boundaries.east = 11;
    source.boundaries.north = 12;
    source.boundaries.south = 13;
    source.boundaries.west = 14;
    source.sum = {-20, 16};
    source.feature_counts = {7, -8};
    source.SetName(Localization::Lookup("Bay"));
    std::stringstream bytes;
    Serialization::OStream out{bytes, defs, {}, &map};
    check(source.Write(out), "write territory");
    std::string expected;
    const auto word = [&](Hash value) {
        for (unsigned shift = 0; shift < 32; shift += 8) expected += char(value >> shift);
    };
    for (Id value : {2, 42, 0x74d79f02, -3, 2, 1, 5, 6, 17}) word(value);
    expected += char(1);
    expected += char(0);
    for (Id value : {11, 12, 13, 14, -20, 16, 2, 0xabcd, 7}) word(value);
    word(0xdeadbeefu);
    word(-8);
    word(UINT32_MAX);
    expected += char(1);
    word(3);
    expected += "Bay";
    expected.append(2, char(0));
    check(bytes.str() == expected, "XP2 version 2 field order, feature hashes and localized name");

    defs.features = PlotRows::features({{0xdeadbeefu}, {0x1234u}, {0xabcdu}});
    GameCore::Map::Territory::Instance loaded;
    loaded.SetIsSea(true);
    bytes.put('!');
    Serialization::IStream in{bytes, defs, {}, nullptr, &map};
    check(loaded.Read(in) && bytes.get() == '!' && loaded.GetID() == 42 &&
          loaded.primary == TerrainClass::water && loaded.plots == -3 && loaded.coastal == 2 &&
          loaded.coastal_rough == 1 && loaded.river_edges == 5 && loaded.natural_wonders == 6 &&
          loaded.total_features == 17 && loaded.IsLake() && !loaded.IsSea() &&
          loaded.GetBoundaries() == source.GetBoundaries() && loaded.sum == source.sum &&
          loaded.GetCentroid() == PlotCoord{6, -5} && Serialization::SaveLabel(loaded.GetName()).key == "Bay" &&
          loaded.feature_counts == eastl::vector<Id>{-8, 0, 7},
          "read remaps features, preserves separate total and divides even by a negative plot count");
    loaded.plots = 0;
    loaded.name << 18;
    loaded.name.arguments.back().name = "size";
    std::stringstream named;
    Serialization::OStream namedOut{named, defs, {}, &map};
    Serialization::IStream namedIn{named, defs, {}, nullptr, &map};
    check(loaded.Write(namedOut) && source.Read(namedIn) &&
          source.GetCentroid() == PlotCoord{-1, -1} && source.name.arguments.size() == 1 &&
          source.name.arguments[0].name == "size" && source.name.arguments[0].integer == 18,
          "zero plots invalidate the centroid and name arguments survive");
    source.SetName(Localization::Lookup("New"));
    check(source.name.arguments.empty(), "plain name replacement discards old arguments");
    expected.front() = char(1);
    std::istringstream old(expected);
    bool rejected = false;
    try {
        Serialization::IStream oldIn{old, defs, {}, nullptr, &map};
        source.Read(oldIn);
    } catch (const std::runtime_error&) {
        rejected = true;
    }
    check(rejected && old.tellg() == 4 && Serialization::SaveLabel(source.GetName()).key.empty() &&
          source.GetPrimaryTerrainClass() == TerrainClass::none,
          "reject unsupported versions immediately after resetting the destination");
}

void territory_lifecycle() {
    GameCore::AI::ValueManager defs{};
    defs.features.resize(3);
    std::optional<GameCore::Map::Territory::Instance> storage(std::in_place);
    auto& t = *storage;
    t.definitions = &defs;
    check(t.feature_counts.empty() && Serialization::SaveLabel(t.GetName()).key.empty() && t.sum == PlotCoord::Default() &&
          t.GetCentroid() == PlotCoord::Default() && t.GetBoundaries() == GameCore::Map::Territory::Boundaries{},
          "construction initializes the owned members before reset");
    t.Initialize(0x80000007u, TerrainClass::desert);
    check(t.GetID() == Id(0x80000007u) && t.GetPrimaryTerrainClass() == TerrainClass::desert &&
          t.sum == PlotCoord{0, 0} && t.GetCentroid() == PlotCoord{-1, -1} &&
          t.feature_counts == eastl::vector<Id>(3), "initialize preserves ID bits and sizes feature rows");
    t.ChangePlotCount(2);
    t.ChangeCentroid({13, -9});
    t.ChangeCoastalPlotCount(4);
    t.ChangeCoastalHillMountainCount(3);
    t.ChangeRiverEdgeCount(5);
    t.ChangeNaturalWonderCount(6);
    t.ChangeFeatureCount(GameCore::FeatureTypes(1), 7);
    t.SetIsLake(true);
    t.SetIsSea(true);
    t.boundaries.north = 10;
    t.SetName(Localization::Lookup("A territory with an allocated name"));
    const GameCore::Map::Territory::Instance copy(t);
    defs.features.resize(1);
    t.Reset();
    check(t.GetID() == Id(0x80000007u) && t.GetPrimaryTerrainClass() == TerrainClass::none &&
          t.sum == PlotCoord{13, -9} && t.GetCentroid() == PlotCoord{6, -4},
          "reset preserves ID, centroid and sum");
    const auto& edges = t.GetBoundaries();
    check(!t.GetPlotCount() && !t.coastal && !t.coastal_rough && !t.GetRiverEdgeCount() &&
          !t.GetTotalNaturalWonders() && !t.GetTotalFeatures() && !t.IsLake() && !t.IsSea() &&
          Serialization::SaveLabel(t.GetName()).key.empty() && t.feature_counts == eastl::vector<Id>{0} &&
          !edges.north && !edges.south && !edges.east && !edges.west,
          "reset clears counts, flags, edges and name and resizes to current definitions");
    t.ChangeCentroid({-1, 4});
    check(t.sum == PlotCoord{12, -5} && t.GetCentroid() == PlotCoord{6, -4},
          "zero plots leave the previous centroid alone on coordinate change");
    t.ChangePlotCount(0);
    check(t.GetCentroid() == PlotCoord{-1, -1}, "zero plot delta still refreshes the centroid");
    t.Initialize(9, TerrainClass::water);
    check(t.sum == PlotCoord{0, 0} && t.GetCentroid() == PlotCoord{-1, -1},
          "initialize clears the previous coordinate sum");
    t.ChangeFeatureCount(GameCore::FeatureTypes(0), 1);
    t.SetName(Localization::Lookup("Basin"));
    defs.features.resize(2);
    t.Uninitialize();
    check(t.GetID() == 9 && t.GetPrimaryTerrainClass() == TerrainClass::none && Serialization::SaveLabel(t.GetName()).key.empty() &&
          t.feature_counts == eastl::vector<Id>(2) && !t.GetTotalFeatures(), "uninitialize delegates to reset");
    t.SetName(Localization::Lookup("Release the stored string and vector"));
    storage.reset();
    check(!storage && copy.GetID() == Id(0x80000007u) && copy.GetPrimaryTerrainClass() == TerrainClass::desert &&
          Serialization::SaveLabel(copy.GetName()).key == "A territory with an allocated name" && copy.GetPlotCount() == 2 &&
          copy.feature_counts == eastl::vector<Id>{0, 7, 0} && copy.GetTotalFeatures() == 7 &&
          copy.coastal == 4 && copy.coastal_rough == 3 && copy.GetRiverEdgeCount() == 5 &&
          copy.GetTotalNaturalWonders() == 6 && copy.IsLake() && copy.IsSea() &&
          copy.GetBoundaries().north == 10 && copy.sum == PlotCoord{13, -9} &&
          copy.GetCentroid() == PlotCoord{6, -4}, "copy owns its data after destruction of the original");
}

void territory_counts() {
    GameCore::AI::ValueManager defs{};
    defs.features = PlotRows::features({{0xabcdu}, {0xdeadbeefu}});
    GameCore::Map::Territory::Instance t;
    t.definitions = &defs;
    t.Initialize(2, TerrainClass::mountain);
    const auto& center = t.GetCentroid();
    t.ChangeCentroid({-7, 11});
    t.ChangePlotCount(3);
    check(center == PlotCoord{-2, 3}, "plot count uses accumulated coordinates with signed truncation");
    t.ChangeCentroid({2, -20});
    check(center == PlotCoord{-1, -3}, "coordinate change recomputes the stored centroid");
    t.ChangePlotCount(-4);
    t.ChangeCentroid({10, 2});
    check(t.GetPlotCount() == -1 && center == PlotCoord{-1, -1}, "negative plot counts invalidate the centroid");
    t.ChangePlotCount(3);
    check(center == PlotCoord{2, -3}, "nonpositive counts retain the accumulated sum");

    t.ChangePlotCount(INT32_MAX);
    check(t.GetPlotCount() == INT32_MIN + 1 && center == PlotCoord{0, 0},
          "positive signed overflow follows the ADD flags and divides by the wrapped count");
    t.ChangePlotCount(INT32_MIN);
    check(t.GetPlotCount() == 1 && center == PlotCoord{-1, -1},
          "negative overflow invalidates the centroid despite the positive wrapped count");
    t.ChangeCoastalPlotCount(5);
    t.ChangeCoastalPlotCount(-6);
    t.ChangeCoastalHillMountainCount(2);
    t.ChangeCoastalHillMountainCount(3);
    t.ChangeRiverEdgeCount(INT32_MAX);
    t.ChangeRiverEdgeCount(1);
    t.ChangeNaturalWonderCount(-4);
    t.ChangeNaturalWonderCount(1);
    check(t.coastal == -1 && t.coastal_rough == 5 && t.GetRiverEdgeCount() == INT32_MIN &&
          t.GetTotalNaturalWonders() == -3, "independent signed counters wrap without clamping");
    t.ChangeFeatureCount(GameCore::FeatureTypes(0), 4);
    t.ChangeFeatureCount(GameCore::FeatureTypes(1), -2);
    t.ChangeFeatureCount(GameCore::FeatureTypes(0), -1);
    for (Id invalid : {-1, -2, 2, INT32_MAX}) {
        t.ChangeFeatureCount(GameCore::FeatureTypes(invalid), 100);
        check(!t.GetFeatureCount(GameCore::FeatureTypes(invalid)), "missing feature index reads zero");
    }
    check(t.GetFeatureCount(GameCore::FeatureTypes(0)) == 3 && t.GetFeatureCount(GameCore::FeatureTypes(1)) == -2 && t.GetTotalFeatures() == 1,
          "only valid feature changes update both counts");
    t.ChangeFeatureCount(GameCore::FeatureTypes(0xdeadbeefu), 7);
    check(t.GetFeatureCount(GameCore::FeatureTypes(1)) == 5 &&
          t.GetFeatureCount(GameCore::FeatureTypes(0xabcdu)) == 3 && t.GetTotalFeatures() == 8,
          "feature hashes share rows and total with resolved feature indices");
    t.SetIsSea(true);
    t.SetIsLake(true);
    check(t.IsSea() && t.IsLake(), "lake and sea flags are independent even on mountains");
    t.SetIsSea(false);
    check(t.IsLake() && !t.IsSea(), "clearing sea preserves lake");
    t.SetIsLake(false);
    check(!t.IsLake() && !t.IsSea(), "clearing lake");
}

void territory_latitudes() {
    GameCore::Map::Territory::Boundaries box;
    check(box.north == -1 && box.south == -1 && box.east == -1 && box.west == -1,
          "territory edges start unset");
    GameCore::Map::Territory::Instance t;
    const auto& edges = t.GetBoundaries();
    box.north = 5;
    box.south = 0;
    box.east = 9;
    box.west = 3;
    t.SetBoundaries(box);
    box.north = 1;
    check(edges.north == 5 && edges.south == 0 && edges.east == 9 && edges.west == 3,
          "boundaries are copied and returned by reference");
    Simulation::Map::LiveCityMap horizontal(12, 6, true, false);
    Id top, bottom;
    t.geometry = &horizontal;
    t.GetTopAndBottomLatitudes(&top, &bottom);
    check(top == 59 && bottom == 90 && t.GetMaxLatitude() == 90 &&
          t.GetMinLatitude() == 59, "truncate percentage before converting to absolute latitude");
    Simulation::Map::LiveCityMap vertical(12, 6, false, true);
    t.geometry = &vertical;
    t.GetTopAndBottomLatitudes(&top, nullptr);
    t.GetTopAndBottomLatitudes(nullptr, &bottom);
    check(top == 180 && !bottom && t.GetMaxLatitude() == 180 && !t.GetMinLatitude(),
          "vertical wrapping uses east and west divided by height, with optional outputs");
    Simulation::Map::LiveCityMap both(12, 6, true, true);
    t.geometry = &both;
    t.GetTopAndBottomLatitudes(&top, &top);
    check(top == 90, "horizontal wrapping takes precedence and bottom output is written last");
    Simulation::Map::LiveCityMap flat(12, 6, false, false);
    t.geometry = &flat;
    t.GetTopAndBottomLatitudes(nullptr, nullptr);
    check(t.GetMinLatitude() == 59, "unwrapped map uses north and south");
}

void territories() {
    Fixture f;
    GameCore::Map::Territory::Container sites{&f.map};
    sites.by_plot.resize(f.map.GetPlotCount(), -1);
    auto& t = sites.entries.try_emplace(19).first->second;
    t.definitions = &f.defs;
    t.Initialize(19, TerrainClass::water);
    t.ChangePlotCount(8);
    t.SetIsLake(true);
    check(&sites.GetParent() == &f.map && t.GetID() == 19 && t.GetPlotCount() == 8 &&
          t.GetPrimaryTerrainClass() == TerrainClass::water && t.IsLake() && !t.IsSea(), "territory data");
    t.SetName(Localization::Lookup("Basin"));
    check(Serialization::SaveLabel(t.GetName()).key == "Basin" && !sites.EditAtPlot(f.p.index) && !sites.EditAtPlot(-1),
          "name and empty index");
    sites.SetAtPlot(f.p.location, &t);
    sites.SetAtPlot(0, &t);
    sites.SetAtPlot(-1, &t);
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
    GameCore::Map::Terrain::Manager m{&f.map};
    auto& rng = f.gameplay;
    m.EditCoastalLowlands().EditList() = {{0, 1}};
    auto desert = [](int type, int site, unsigned civ) {
        GameCore::Map::Terrain::Desert row;
        row.m_eDesert = GameCore::NamedDesertTypes(type);
        row.m_iTerritory = site;
        row.m_uiDiscoveringCivHash = civ;
        return row;
    };
    m.EditDeserts().push_back(desert(0, 15, 1));
    m.Initialize(&f.map);
    check(m.GetParent() == &f.map && m.Deserts().empty() && m.GetCoastalLowlands().GetList().size() == 1,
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
    m.EditDeserts() = {desert(3, 9, 1), desert(4, 7, 2)};
    check(m.ChooseDesertName(1, rng) == 6 && rng.calls == 2, "fallback excludes used and reserved");
    m.EditDeserts().push_back(desert(6, 8, 1));
    check(m.ChooseDesertName(1, rng) == -1 && rng.calls == 2 &&
          !m.IsDesertInGame(8) && m.IsDesertInGame(4),
          "type lookup and no draw for exhaustion");
    m.mountain_names.definitions = {{3, "Range"}};
    m.lake_names.definitions = {{3, "Basin"}};
    m.sea_names.definitions = {{3, "Sound"}};
    m.ocean_names.definitions = {{3, "Ocean"}};
    check(m.IsDesertInGame(3) && !m.IsLakeInGame(3) && m.ChooseMountainName(1, rng) == 3 &&
          m.ChooseLakeName(1, rng) == 3 && m.ChooseSeaName(1, rng) == 3 &&
          m.ChooseOceanName(1, rng) == 3 && rng.calls == 6, "independent name pools");
    m.Reset();
    GameCore::Map::Territory::Instance site;
    site.definitions = &f.defs;
    site.Initialize(14, TerrainClass::desert);
    site.ChangePlotCount(3);
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    m.thresholds = LabelThresholds{4, 3, 2, 5, 8};
    site.plots = 2;
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    site.primary = TerrainClass::other;
    site.plots = 9;
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    check(Serialization::SaveLabel(site.GetName()).key.empty() && rng.calls == 6, "missing map, too small or wrong terrain");
    site.Initialize(14, TerrainClass::desert);
    site.ChangePlotCount(3);
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    check(!Serialization::SaveLabel(site.GetName()).key.empty() && m.Deserts().size() == 1 && m.Deserts()[0].m_iTerritory == 14 &&
          m.Deserts()[0].m_uiDiscoveringCivHash == 1 && !m.Deserts()[0].m_szCustomName.GetLength(), "name at threshold");
    site.Initialize(15, TerrainClass::mountain);
    site.ChangePlotCount(4);
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    check(m.IsMountainInGame(3) && Serialization::SaveLabel(site.GetName()).key == "Range", "mountain assignment");
    site.Initialize(16, TerrainClass::water);
    site.ChangePlotCount(2);
    site.SetIsLake(true);
    site.SetIsSea(true);
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    check(m.IsLakeInGame(3) && Serialization::SaveLabel(site.GetName()).key == "Basin", "lake precedes sea");
    site.Initialize(17, TerrainClass::water);
    site.ChangePlotCount(5);
    site.SetIsSea(true);
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    check(m.IsSeaInGame(3) && Serialization::SaveLabel(site.GetName()).key == "Sound", "sea assignment");
    site.Initialize(18, TerrainClass::water);
    site.ChangePlotCount(8);
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    m.DiscoverTerritory(&site, 1, GameCore::CivilizationTypes(1), rng);
    m.Uninitialize();
    check(m.GetParent() == &f.map && m.IsOceanInGame(3) && Serialization::SaveLabel(site.GetName()).key == "Ocean" &&
          rng.calls == 11 && !f.map_rng.calls, "ocean assignment, exhaustion and empty uninitialize");
    m.Reset();
    check(!m.IsOceanInGame(3) && !m.IsSeaInGame(3) && !m.IsLakeInGame(3) &&
          !m.IsMountainInGame(3) && m.Deserts().empty(), "all five cleared");
}

void discovery() {
    Fixture f;
    f.processor.players[0].valid = f.processor.players[1].valid = true;
    f.config.slots[1] = GameCore::Configuration::Player::Instance{3, 2, 2, init::barbarian};
    f.grants.types = {{.hash = 0x3000}};
    f.grants.State(0);
    auto& scout = *f.grants.Create(0, 0x3000);
    const GameCore::Player::ComponentID source{GameCore::PlayerTypes(0), scout.id, GameCore::Player::ComponentID::UNIT};
    GameCore::Map::Terrain::Manager m{&f.map};
    m.Initialize(&f.map);
    m.thresholds = LabelThresholds{1, 1, 1, 1, 1};
    m.ever_alive_major_civs = {1, 2};
    m.mountain_names.definitions = {{8, "Peak"}, {9, "Range"}};
    GameCore::Map::Territory::Container sites{&f.map};
    sites.by_plot.resize(f.map.GetPlotCount(), -1);
    auto& site = sites.entries.try_emplace(17).first->second;
    site.definitions = &f.defs;
    site.Initialize(17, TerrainClass::mountain);
    site.ChangePlotCount(4);
    sites.SetAtPlot(f.p.index, &site);
    GameCore::Map::River::Manager rivers{f.yields};
    rivers.names.definitions = {{2, {}, "Brook"}, {3, {}, "Creek"}};
    RiverEdits{f.b, rivers}.SetWOfRiver(f.p, true, 4, 3);
    auto* river = rivers.EditRiverByID(3);
    Discovery listener{f.b, m, rivers, sites};
    World::Volcanoes volcanoes;
    f.b.volcanoes = &volcanoes;
    f.b.store_volcano_data = [](auto&) {};
    f.b.AddVolcano(f.p.index);
    f.b.AddNaturalWonderVolcano({4, 5}, 1);
    check(std::get<const GameCore::Map::Feature::Volcano*>(f.b.GetVolcanoAt(f.p.index)) == &volcanoes.normal.front() &&
          std::get<const GameCore::Map::Feature::NaturalWonderVolcano*>(f.b.GetVolcanoAt(5)) == &volcanoes.wonders.front() &&
          f.b.IsVolcano(4) && !f.b.IsVolcano(6), "volcano lookup by list and index");
    listener.volcano_names.definitions = {{0, "Reserved", {2}}, {1, "Cone", {1}}};
    check(listener.ChooseVolcanoName(1) == 1 && f.gameplay.calls == 1, "volcano fallback");
    listener.volcano_names.links = {{1, 0}};
    f.gameplay.Initialize(0);
    auto& volcano = volcanoes.normal.front();
    f.defs.features[0].hash = GameCore::Utilities::MakeHash("FEATURE_FLOODPLAINS_PLAINS");
    f.tile.feature = 0;
    std::vector<Hash> order;
    listener.unit_volcano = [&](GameCore::Unit::Instance& unit, Id plot) {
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
          volcano.discovering_civ == 1 && river->discovering_civ == 1 && river->GetType() == 3 &&
          Serialization::SaveLabel(site.GetName()).key == "Range" && f.gameplay.calls == 3 && f.gameplay.seed == 0xa70427df &&
          !f.map_rng.calls, "ordered discoveries");
    listener.DiscoverVolcano(f.p.index, 2);
    f.defs.features[0].hash = GameCore::Utilities::MakeHash("FEATURE_GEOTHERMAL_FISSURE");
    listener.OnPlotVisibilityChanged(f.p, 0, {GameCore::PlayerTypes(0), scout.id, GameCore::Player::ComponentID::UNDEFINED}, 0, true);
    check(volcano.discovering_civ == 1 && order.size() == 5 && order.back() == 0x8bed8ec4 &&
          f.gameplay.calls == 3 && m.MountainRanges().size() == 1, "repeat reports without renaming");
    f.b.AddVolcano(6);
    listener.volcano_names = {};
    listener.DiscoverVolcano(6, 1);
    listener.volcano_names.definitions = {{4, "New"}};
    listener.DiscoverVolcano(6, 2);
    check(volcanoes.normal.back().discovering_civ == 1 && int(volcanoes.normal.back().type) == -1 &&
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
    check(!f.mapInstance.AddContinentInUse(GameCore::ContinentTypes{-1}) && !f.mapInstance.GetContinentInUse(GameCore::ContinentTypes{-1}) && !f.mapInstance.GetContinentInUse(GameCore::ContinentTypes{7}),
          "missing continent");
    GameCore::Map::Continent::Instance local;
    static_assert(sizeof(local) == 32);
    check(local.GetContinentType() == GameCore::ContinentTypes{-1} && !local.plots &&
          !local.fertility && local.GetBoundaries() == unset, "empty continent record");
    local.SetContinentType(GameCore::ContinentTypes{7});
    local.ChangePlotCount(INT32_MAX);
    local.ChangePlotCount(0);
    local.ChangePlotCount(1);
    local.ChangeFertility(UINT32_MAX);
    local.ChangeFertility(2);
    check(local.GetContinentType() == GameCore::ContinentTypes{7} && local.plots == INT32_MIN && local.fertility == 1,
          "signed counts and unsigned fertility wrap independently");
    local.ChangePlotCount(-1);
    local.SetContinentType(GameCore::ContinentTypes{-1});
    check(local.GetContinentType() == GameCore::ContinentTypes{-1} && local.plots == INT32_MAX, "type change keeps counters");
    Boundaries kept;
    kept.west = 13;
    local.SetBoundaries(kept);
    for (bool water : {false, true}) {
        local.SetContinentType(GameCore::ContinentTypes{3});
        local.ChangePlotCount(8);
        local.ChangeFertility(42);
        const Id id = water ? INT32_MIN : INT32_MAX;
        local.Initialize(id, water);
        check(local.id == id && local.GetContinentType() == GameCore::ContinentTypes{-1} && !local.plots &&
              !local.fertility && local.GetBoundaries() == kept, "initialize preserves boundaries");
    }
    auto* row = f.mapInstance.AddContinentInUse(GameCore::ContinentTypes{7});
    check(row == f.mapInstance.AddContinentInUse(GameCore::ContinentTypes{7}) && row == f.mapInstance.GetContinentInUse(GameCore::ContinentTypes{7}) &&
          row->GetBoundaries() == unset, "stable existing continent");
    unset.north = 4;
    row->SetBoundaries(unset);
    check(row->GetBoundaries() == unset, "replace boundaries");
    b.SetContinentType(f.p, 7);
    check(b.GetClosestContinentType(f.p.location) == -1, "ring search excludes center");
    const auto& west = *f.map.GetPlot(f.neighbor(4));
    f.terrain_at(west.index, 15);
    b.SetContinentType(west, 8);
    check(!f.mapInstance.GetContinentInUse(GameCore::ContinentTypes{8}) && f.yields.plots[west.index].continent == -1, "open sea");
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
    GameCore::Definition::TerrainReferenceCollection links;
    links.push_back(&f.defs.terrains[0]);
    auto& row = f.defs.features[0];
    GameCore::Definition::FeatureValidTerrainsPropertyBuilder::AssignProperty(&row, std::move(links));
    f.defs.terrains[0].SetCollectionIndex(1);
    check(!b.CanHaveFeature(p, 0), "catalog link overrides synthetic terrain list");
    f.defs.terrains[0].SetCollectionIndex(0);
    check(b.CanHaveFeature(p, 0), "late terrain index is live");
    row.SetValidTerrains({});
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
    f.config.EditMapConfiguration().SetWorldBuilder(true);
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
    FeatureCheckOptions flags;
    check(flags.check_multi_tiled && !flags.ignore_existing &&
          &(flags.check_multi_tiled = false) == &flags.check_multi_tiled &&
          &(flags.ignore_existing = true) == &flags.ignore_existing &&
          !flags.check_multi_tiled && flags.ignore_existing, "feature flags assign independently by reference");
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
    f.config.EditMapConfiguration().SetWorldBuilder(true);
    b.custom_placement = [&](const Plot&, Id, const std::string&, auto& selected) {
        selected.push_back(right);
        return 1;
    };
    check(b.GetMultiTileFeaturePlotList(p, FeatureParam(2), {}, out) &&
          out == std::vector{p.index, right}, "custom placement");
    check(!b.GetMultiTileFeaturePlotList(p, param, {}, out), "specified direction bypasses custom");
    f.config.EditMapConfiguration().SetWorldBuilder(false);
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
    f.defs.resources = PlotRows::resources({{100, 101, "bonus"}});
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
    GameCore::Map::River::Manager rivers{f.yields};
    RiverEdits edit{f.b, rivers};
    const auto& p = f.p;
    using D = MapTurn::RiverDirection;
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
    World::Volcanoes volcanoes;
    b.volcanoes = &volcanoes;
    f.build.tiles[p.index].area = 7;
    f.build.tiles[east].area = 8;
    f.tile.feature = 0;
    f.terrain_at(east, 15);
    check(!b.SetMultiTiledFeatureType(p, {2, 1}) && f.tile.feature == 0 && w.layouts.empty(),
          "reject before clearing");
    f.terrain_at(east, 0);
    for (unsigned i = 0; i < 8; ++i) w.layouts.AddAt(i);
    check(b.SetFeatureType(p, 5002, 1) && w.layouts.at(8).GetPlots() == GameCore::Map::FeaturePlotArray{
              std::uint16_t(p.index), std::uint16_t(east)} &&
          w.natural_wonders == 1 && w.area_wonders[7] == 1 && !w.area_wonders.contains(8) &&
          w.feature_plots[east].direction == 1 && volcanoes.wonders.size() == 1 &&
          std::ranges::equal(volcanoes.wonders[0].plots, both), "multi-tile insertion and one volcano");
    check(w.ClearFeature(*f.map.GetPlot(east)) && f.tile.feature == -1 && !w.layouts.GetAtIndex(8) &&
          !w.natural_wonders && !w.area_wonders[7] && volcanoes.wonders.size() == 1,
          "clear through second member");
    b.features[2].lake = true;
    check(b.SetMultiTiledFeatureType(both, {2, 4}) && f.tile.terrain == 15 &&
          f.yields.plots[east].terrain == 15 && w.feature_plots[east].layout == 8,
          "lake changes all terrains");
    check(!b.SetMultiTiledFeatureType(both, FeatureParam(999)), "invalid multi-tile definition");
}

void eruption_cities() {
    Fixture f;
    ResourceClimate resources;
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    climate.effects.terrain = &f.b;
    GameCore::Map::Feature::Manager features{f.yields};
    Simulation::RandomEvents::Manager events{climate};
    events.features = &features;
    events.definitions = {{0, Simulation::RandomEvents::volcano}};
    auto& event = events.history.emplace_back();
    event.type = 0;
    event.start_turn = 15;
    event.current_plot = f.p.index;
    World::Volcanoes sites;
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
    World::Volcanoes sites;
    b.volcanoes = &sites;
    b.store_volcano_data = [&](auto& site) {
        check(int(site.type) == -1 && site.active_since == -1 && site.discovering_civ == 0 &&
              site.custom_name.IsEmpty() && b.volcano_by_plot.contains(site.plot),
              "index before storage");
        site.affected_plots = {site.plot, 42};
    };
    b.AddVolcano(4);
    b.AddNaturalWonderVolcano({7, 8}, 1);
    check(sites.normal.front().affected_plots == eastl::vector<Id>{4, 42} &&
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
          sites.wonders[1].plots == eastl::vector<Id>{11} &&
          b.volcano_by_plot.at(13) == std::pair{true, 2u}, "only complete volcanic sites register");
}

} // namespace

int main() {
    discovery();
    manager_access();
    register_terrain();
    named_rows();
    terrain_lifetime();
    flood_protection();
    ownership_protection();
    lowland_rivers();
    flood_notices();
    combined_terrain();
    feature_lists();
    territory_stream();
    territory_lifecycle();
    territory_counts();
    territory_latitudes();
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

// XP2 test 0x2d45630 FeatureParam::FeatureParam
