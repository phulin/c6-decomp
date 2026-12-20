#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Definition/ResourceValidTerrainsPropertyBuilder.hpp"
#include "GameCore/Game/Religion.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::ResourceReveal;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : init::Effects, Simulation::Religion::Effects, Simulation::Religion::FaithEffects, Simulation::Movement::Reporter {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_rng;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::Map::Player::Visibility::Manager sight{game};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    py::Player viewer;
    GameCore::Map::Improvement::Builder build{cities, rules};
    Wonders::World land{build};
    GameCore::Map::Resource::Builder reveal{game, sight, rules};
    Resources resources{reveal, build, 0, viewer};
    GameCore::Player::Resources stock{Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(44)};

    Fixture() {
        game.local_observer = 0;
        game.allocation = game.lists.alive = game.lists.ever_alive = {0};
        processor.players[0].valid = processor.players[0].alive = true;
        sight.Initialize(44, 26, true, false);
        cities.plots.resize(map.GetPlotCount());
        defs.terrains = PlotRows::terrains({{GameCore::Utilities::MakeHash("TERRAIN_PLAINS")}, {GameCore::Utilities::MakeHash("TERRAIN_GRASS_HILLS")},
                         {3, true}});
        defs.features = PlotRows::features({{GameCore::Utilities::MakeHash("FEATURE_WOODS")}, {4}});
        defs.districts = {{py::city_center}, {5}};
        defs.resources.resize(44);
        defs.resources[0] = PlotRows::resource({123, 0xa9f06a65, "luxury"});
        defs.resources[0].name = "RESOURCE_A";
        defs.resources[0].valid_terrains = {0};
        techs.definitions.resize(10);
        for (Id i = 0; i < 10; ++i) techs.nodes.emplace_back(GameCore::TechTypes{i}, true, -1);
        culture.definitions.resize(2);
        Simulation::Test::SetResearchNodes(culture, {{0}, {1}});
        auto& state = grants.State(0);
        state.research_effects.player = state.culture.owner = 0;
        state.research_effects.resources = state.culture.resources = &resources;
        viewer.techs = &state.techs;
        viewer.culture = &state.culture;
        viewer.unlocked.resize(defs.resources.size());
        rules.players.slots[0] = {0, &viewer};
        rules.techs = &techs;
        rules.culture = &culture;
        build.players[0].stock = &stock;
        build.definitions.resize(1);
        gameplay.Initialize(321);
        map_rng.Initialize(914);
    }

    void discover(Id plot, Id count = 0) {
        sight.SetGroupRevealed(Visibility::combined, 0, plot, true);
        sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, plot, count);
    }
    void no_draws() const {
        check(gameplay.seed == 321 && map_rng.seed == 914 && !gameplay.calls && !map_rng.calls,
              "resource paths preserve both streams");
    }

    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::logic_error("setup"); }
    void Send(Simulation::Movement::Event) override {}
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
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
        return 0;
    }
};

void visibility_updates() {
    Fixture f;
    const auto* p = f.map.GetPlot(0, 2);
    auto& tile = f.rules.plots[p->index];
    tile.resource = 0;
    f.defs.resources[0].tech = 1;
    const auto* neighbor = f.map.GetAdjacentPlot(p->location, 0);
    py::Adjacency row{"RESOURCE_BONUS", {0, 2}};
    row.resource = true;
    f.build.definitions[0].luxury = true;
    f.viewer.revealed.emplace(f.map.GetPlotCount(), 0xffff);
    const auto adjacent = [&] { return f.rules.GetPlayerYieldFrom(0, &row, 0, neighbor); };
    const auto can_build = [&] { return f.build.ValidAdjacentResource(*neighbor, 0, 0); };
    const auto memory = [&] { return f.sight.GetRevealedResourceType(0, p->index); };
    const auto update = [&](Id id) { return f.reveal.UpdateRevealedAt(p, id); };
    std::vector<std::pair<Id, Id>> signals;
    std::vector<std::pair<Id, Id>> live;
    auto unsubscribe = f.game.GetSignals().tile_resource_visibility_changed.Subscribe(
        [&](const GameCore::Player::Instance* player, Id raw) {
            check(player == &f.game.players[0], "live player pointer at tile visibility change");
            live.emplace_back(raw, memory());
        });
    std::vector<std::pair<Hash, std::optional<Id>>> reports;
    f.reveal.resource_revealed = [&](Id id, Id raw) {
        check(id == 0, "no signal for observer");
        signals.emplace_back(raw, memory());
    };
    f.reveal.report = [&](Hash event, PlotCoord pos, std::optional<Id> value) {
        check(pos == p->location, "reported location");
        reports.emplace_back(event, value);
    };
    check(!update(-1) && !update(65) && !update(0), "absent, invalid and unexplored");
    f.discover(p->index);
    f.processor.players[0].alive = false;
    check(!update(0) && signals.empty(), "dead even with stale alive list");
    f.processor.players[0].alive = true;
    check(!update(0) && signals == decltype(signals){{0, -1}} && !adjacent() && !can_build(),
          "unresearched resource signaled, filtered and unchanged");
    f.grants.State(0).techs.SetTech(f.techs, 1, true);
    check(update(0) && memory() == 0 && signals.back() == std::pair{0, 0} &&
          live == signals &&
          reports == decltype(reports){{0x195088c7, {}}, {0x9aea8529, 1}},
          "write before signal and local reports in fog");
    unsubscribe();
    check(adjacent() == 2 && can_build() && f.viewer.GetRevealedResourceType(p->index) == -1,
          "yield and improvement adjacency use the same live resource memory");
    tile.owner = tile.improvement = 0;
    Id boosts = 0;
    f.build.trigger_boost = [&](Id, const Builder::Boost&) { ++boosts; };
    f.build.OnImprovementConstructed(*p, 0, Builder::Boost{0xb, 0, 1, 0});
    check(boosts == 1, "construction sees the new resource without a snapshot refresh");
    check(!update(0) && signals.size() == 3 && reports.size() == 2, "unchanged still signals");
    tile.resource = -1;
    check(update(0) && memory() == -1 && reports.back() == decltype(reports)::value_type{0x265857f7, -1}
          && signals.back() == std::pair{-1, -1} && !adjacent(), "remove deposit");
    tile.resource = 0;
    f.game.visibility_disabled = true;
    check(!update(0) && memory() == 0 && reports.size() == 3, "suppressed local messages");
    f.game.visibility_disabled = false;
    f.game.local_observer = 1000;
    f.grants.State(0).techs.SetTech(f.techs, 1, false);
    check(!update(0) && memory() == -1 && signals.size() == 6, "nonlocal write");
    check(update(1000) && f.sight.GetRevealedResourceType(1000, p->index) == 0 &&
          signals.size() == 6 && reports.back().second == 2, "observer bypasses player visibility");
    f.no_draws();
}

void placement() {
    Fixture f;
    auto& resource = f.defs.resources[0];
    const auto* p = f.map.GetPlot(0, 0);
    auto& tile = f.rules.plots[p->index];
    const auto allowed = [&](bool replace = false) {
        return f.reveal.CanHaveResource(p, 0, replace, f.land);
    };
    check(f.reveal.CanHaveResource(nullptr, -1, false, f.land) &&
          !f.reveal.CanHaveResource(p, 44, false, f.land) && !allowed(), "clear, absent row and terrain");
    tile.terrain = 0;
    check(allowed() && !f.reveal.IsStartingPlot(*p), "valid terrain");
    tile.resource = 1;
    check(!allowed() && allowed(true), "replacement skips only occupancy");
    f.game.SetPlotStartPositionState(p->index, true);
    check(f.reveal.IsStartingPlot(*p) && !allowed(true), "reserved start");
    f.game.SetPlotStartPositionState(p->index, false);
    py::DistrictState district{0};
    tile.district = &district;
    check(!allowed(true), "city");
    district.type = 1;
    tile.resource = -1;
    check(allowed(), "non-city district");
    resource.no_river = tile.river = true;
    check(resource.IsNoRiver() && !resource.IsRequiresRiver() && !allowed(), "river forbidden");
    resource.no_river = tile.river = false;
    resource.requires_river = true;
    check(!resource.IsNoRiver() && resource.IsRequiresRiver() && !allowed(), "river required");
    tile.river = true;
    check(allowed(), "river present");
    tile.terrain = 2;
    f.cities.plots[p->index].landmass = 1;
    f.cities.landmass_sizes[1] = 9;
    GameCore::Definition::TerrainReferenceCollection links;
    links.push_back(&f.defs.terrains[2]);
    GameCore::Definition::ResourceValidTerrainsPropertyBuilder::AssignProperty(&resource, std::move(links));
    f.defs.terrains[2].SetCollectionIndex(2);
    check(!resource.IsLakeEligible() && !allowed(), "small water landmass");
    resource.lake_eligible = true;
    check(resource.IsLakeEligible() && !resource.IsAdjacentToLand() && allowed(), "lake allowed");
    f.defs.terrains[2].SetCollectionIndex(0);
    check(!allowed(), "resource placement follows the current linked terrain");
    f.defs.terrains[2].SetCollectionIndex(2);
    resource.adjacent_land = true;
    for (Id d = 0; d < 6; ++d) {
        if (const auto* q = f.map.GetAdjacentPlot(p->location, d)) f.rules.plots[q->index].terrain = 2;
    }
    check(resource.IsAdjacentToLand() && !allowed(), "map edge is not land");
    auto& across = f.rules.plots[f.map.GetPlot(43, 0)->index];
    across.terrain = 0;
    check(allowed(), "land across seam");
    across.feature = 1;
    f.defs.features[1].no_resource = true;
    check(f.defs.features[1].IsNoResource() && !allowed(), "adjacent feature veto");
    across.feature = -1;
    tile.feature = 0;
    check(!f.defs.features[0].IsNoResource() && !allowed(), "no terrain fallback on a feature");
    GameCore::Definition::Resource_ValidFeature lowercase, other_feature, row;
    lowercase.SetResourceType("resource_a");
    lowercase.SetFeatureType("FEATURE_WOODS");
    other_feature.SetResourceType("RESOURCE_A");
    other_feature.SetFeatureType("FEATURE_OTHER");
    f.defs.resource_features = {&lowercase, &other_feature};
    check(!allowed(), "case-sensitive resource name and feature hash");
    row.SetResourceType("RESOURCE_A");
    row.SetFeatureType("FEATURE_WOODS");
    f.defs.resource_features.push_back(&row);
    resource.valid_terrains.clear();
    check(std::string(row.GetResourceType()) == "RESOURCE_A" &&
          std::string(row.GetFeatureType()) == "FEATURE_WOODS" && allowed(),
          "feature row does not require valid terrain");
    f.no_draws();
}

using ResourceManager = GameCore::Map::Resource::Manager;

void visibility_and_territory() {
    Fixture f;
    f.defs.conditions = {py::Condition{123, true}};
    check(!ResourceManager::IsResourceVisible(f.rules, -1, -1) &&
          ResourceManager::IsResourceVisible(f.rules, -1, 999) &&
          !ResourceManager::IsResourceVisible(f.rules, f.viewer, 999),
          "no player tests only the resource sentinel");
    auto& player = f.cities.players[0];
    const auto has = [&](int type) {
        return ResourceManager::HasResourceInTerritory(f.build, player, type);
    };
    check(!has(-1) && !has(0), "empty territory");
    const GameCore::Player::Religion owner{0};
    auto& first = *player.Add(0, owner);
    auto& second = *player.Add(0, owner);
    first.identity.location = {10, 10};
    second.identity.location = {0, 4};
    f.rules.cities = {{first.key}, {second.key}};
    const auto index = f.map.GetPlot(43, 4)->index;
    f.rules.plots[index].resource = 0;
    auto& plot = f.cities.plots[index];
    plot.owner = 0;
    plot.SetWorkingCity(0, second.key.id);
    check(!ResourceManager::IsResourceVisible(f.rules, 0, 0) && !has(0),
          "hidden deposit in the second city");
    f.viewer.unlocked[0] = true;
    check(ResourceManager::IsResourceVisible(f.rules, f.viewer, 0) &&
          ResourceManager::IsResourceVisible(f.rules, 0, 0) && has(0) && !has(1),
          "unimproved visible deposit across the wrapping seam");
    plot.SetWorkingCity(0, first.key.id);
    check(!has(0), "working city out of range");
    f.no_draws();
}

void hidden_move() {
    Fixture f;
    Harvest::World world{f.build, f.sight};
    world.resource_count.resize(1);
    world.land_resource_count.resize(1);
    for (auto& tile : f.rules.plots) tile.terrain = 0;
    const auto& origin = *f.map.GetPlot(0, 0);
    const auto at = [&](int i) {
        return FoundCity::CityHexspace::GetPlotFromCenterLocation(f.map, origin.location, i);
    };
    const auto score = [&](int i) {
        return ResourceManager::ScorePlotForResourceMove(world, f.land, origin, *at(i), i);
    };
    const auto& target = *at(6);
    f.discover(origin.index);
    f.discover(target.index);
    world.SetResourceType(origin, 0, 7);
    check(!at(4) && score(5) == 1155 && score(6) == 1156 && score(7) == 757 &&
          score(19) == 369, "distance and original indices survive clipping and wrap");
    auto& source = f.rules.plots[origin.index];
    source.feature = 0;
    source.owner = 0;
    source.terrain = 1;
    check(score(6) == 806, "all three mismatches");
    source.terrain = 0;
    check(score(6) == 1006, "matching terrain");
    source.feature = -1;
    check(score(6) == 1106, "matching absent feature");
    source.owner = -1;
    auto& destination = f.rules.plots[target.index];
    destination.resource = 1;
    check(!score(6), "no replacement");
    destination.resource = -1;
    bool moved_first = false;
    world.resource_removed = [&](const Plot& p, Id old) {
        moved_first = p.index == origin.index && old == 0 && destination.resource == 0 &&
            f.build.tiles.at(target.index).GetResourceCount() == 7;
    };
    check(ResourceManager::MoveHiddenResource(world, f.land, origin) && moved_first &&
          source.resource == -1 && !f.build.tiles.at(origin.index).GetResourceCount() &&
          world.resource_count[0] == 1 && world.land_resource_count[0] == 1 &&
          f.sight.GetRevealedResourceType(0, target.index) == 0 &&
          f.sight.GetRevealedResourceType(0, origin.index) == -1,
          "best score receives the deposit before removal and visibility updates");
    world.resource_removed = {};
    f.defs.resources[0].valid_terrains.clear();
    check(!ResourceManager::MoveHiddenResource(world, f.land, target) &&
          destination.resource == -1 && !f.build.tiles.at(target.index).GetResourceCount() &&
          !world.resource_count[0] && !world.land_resource_count[0],
          "no eligible destination still removes the original");
    f.no_draws();
}

void production_access() {
    Fixture f;
    GameCore::Game::GlobalParameters parameters;
    GameCore::Definition::CivilizationLevel level;
    GameCore::City::BuildQueue queue;
    TrainingDefinition definitions[1]{};
    PlayerUnitProduction units;
    UnitTraining training{definitions, units, nullptr};
    training.resources = &f.stock;
    queue.effects.units = &training;
    ZoningDefinition zones[1]{};
    zones[0].military_domain = "DOMAIN_LAND";
    GameCore::Player::Districts catalog{zones, {50}};
    py::DistrictState state{0};
    DistrictWork district{state, 8};
    GameCore::City::Districts districts{catalog, f.rules, {&district}, 7};
    queue.effects.districts = &districts;
    ProductionDiagnostics results;
    const auto can = [&](int domain, int resource = 0) {
        return ResourceManager::CanAccessResourceForUnitProduction(
            queue, nullptr, parameters, domain, resource, &results);
    };
    check(!can(1) && !can(2, -1) && results.values.empty(), "missing diagnostic definitions");
    auto& stock = f.stock.Stock()[0];
    stock.amounts = {2, 0, 0};
    stock.reserved = 1;
    check(!can(2) && std::get<ProductionDiagnostics::Messages>(
              results.values.at(ProductionDiagnostics::failure)) == ProductionDiagnostics::Messages{
              {"LOC_UNIT_TRAIN_REQUIRES_RESOURCE_ACCESS", {0, 2, 1, 0}}},
          "reserved stock and incomplete military district");
    results = {};
    stock.amounts[1] = 1;
    check(can(1), "import reaches the anywhere threshold");
    stock.amounts[1] = 0;
    state.complete = state.pillaged = true;
    check(can(2) && !can(1), "completed district only grants its domain");
    f.stock.SetFullAccessOneStrategic(true);
    check(can(1), "one copy grants full access");
    stock.reserved = 2;
    check(!can(2), "full access still requires positive stock");
    level.SetIsIgnoresUnitStrategicResourceRequirements(true);
    queue.effects.units = nullptr;
    check(ResourceManager::CanAccessResourceForUnitProduction(queue, &level, parameters, 2, 0),
          "level exemption precedes resource reads");
    f.no_draws();
}

void visible_tiles() {
    Fixture f;
    for (auto i : {1, 2, 3, 4}) {
        auto& tile = f.rules.plots[i];
        tile.resource = i == 2 ? 1 : 0;
        tile.owner = i == 4 ? -1 : 0;
        tile.improvement = 0;
        f.build.tiles[i].resource_count = 7;
        if (i != 3) f.discover(i);
    }
    f.build.definitions[0].resources = {{0}};
    std::string order;
    f.reveal.resource_revealed = [&](Id, Id raw) {
        check(raw == 0, "only matching deposits");
        order += 'R';
    };
    f.sight.effects.propagate = [&](Id player, Id index, Visibility::State state, Hash mask,
                                    bool first, Id origin, Id range, GameCore::Player::ComponentID) {
        check(!player && (index == 1 || index == 4) && state == Visibility::State::revealed &&
              mask == 4 && !first && origin == -1 && range == 1, "resource refresh arguments");
        order += 'P';
    };
    f.build.players[0].effects.amount_changed = [&](Id id, ResourceOwnership kind, Id amount) {
        check(id == 0 && kind == ResourceOwnership::Owned && amount == 7, "deposit quantity");
        order += 'A';
    };
    f.game.GetSignals().player_resources_plot_visibility_changed.Subscribe(
        [&](GameCore::Player::Instance* player, Id type, const Plot* plot) {
            check(player == &f.game.players[0] && type == 0 &&
                  (plot == f.map.GetPlot(1) || plot == f.map.GetPlot(4)), "live discovery payload");
            order += 'V';
        });
    f.resources.found = [&](Id, Id, const Plot& p) { order += char('0' + p.index); };
    f.resources.notify = [&](Id player, Hash hash, PlotCoord location, Id id) {
        check(!player && hash == 0x36460f2d && location == f.map.GetPlot(1)->location && !id,
              "notification for owned deposit");
        order += 'N';
    };
    f.resources.RevealResourceOnVisibleTiles(-1);
    check(order.empty(), "ignore empty plots");
    f.resources.RevealResourceOnVisibleTiles(0);
    check(order == "RPAV1NRPV4" && f.stock.GetResourceAmount(0, ResourceOwnership::Owned) == 7 &&
          f.sight.GetRevealedResourceType(0, 3) == -1, "fogged, unknown and foreign deposits");
    order.clear();
    f.rules.plots[1].pillaged = true;
    f.resources.RevealResourceOnVisibleTiles(0);
    check(order == "RPV1NRPV4", "unchanged reveals refresh and notify, pillaged mine cannot extract");
}

void acquisition() {
    Fixture f;
    auto& state = f.grants.State(0);
    auto& defs = f.defs;
    f.techs.definitions[1].collection_index = f.culture.definitions[1].collection_index = 1;
    defs.resources[0].SetPrereqTech("TECH_TEST");
    defs.resources[0].SetPrereqCivic("CIVIC_TEST");
    defs.resources[0].SetPrereqTechReference(&f.techs.definitions[1]);
    defs.resources[0].SetPrereqCivicReference(&f.culture.definitions[1]);
    defs.resources[1] = PlotRows::resource({456, 2, "bonus", 1});
    defs.resources[2] = PlotRows::resource({789, 2, "bonus", 1, 0});
    defs.resources[3] = PlotRows::resource({876, 2, "bonus", -1, 1});
    defs.conditions.push_back(py::Condition{456, true});
    f.rules.plots[12].resource = 1;
    f.discover(12);
    std::vector<Id> calls;
    f.resources.unlocked = [&](Id player, Id resource) {
        check(!player, "correct listener owner");
        calls.push_back(resource);
    };
    f.resources.OnPlayerTechResearched(-1, 1);
    f.resources.OnPlayerTechResearched(1, 1);
    f.resources.OnPlayerCivicCulturevated(-1, 1);
    f.resources.OnPlayerCivicCulturevated(1, 1);
    f.resources.OnPlayerTechResearched(0, -1);
    f.resources.OnPlayerCivicCulturevated(0, -1);
    check(calls.empty(), "foreign and absent acquisitions");
    state.culture.SetCivic(f.culture, 0, true);
    check(calls.empty(), "missing other prerequisite");
    state.techs.SetTech(f.techs, 1, true, state.research_effects);
    check(calls == std::vector<Id>{1, 2} && f.sight.GetRevealedResourceType(0, 12) == -1,
          "technology unlocks in definition order, effect requirement still filters memory");
    state.culture.SetCivic(f.culture, 1, true);
    check(calls == std::vector<Id>{1, 2, 0, 3}, "civic unlocks including completed tech");
    defs.resources[0].SetPrereqTech(nullptr);
    defs.resources[0].SetPrereqCivic(nullptr);
    defs.resources[4].SetPrereqTech("UNRESOLVED");
    defs.resources[4].SetPrereqCivic("UNRESOLVED");
    f.resources.OnPlayerTechResearched(0, 1);
    f.resources.OnPlayerCivicCulturevated(0, 1);
    check(calls == std::vector<Id>{1, 2, 0, 3, 1, 2, 3}, "both a name and reference required");
    calls.resize(4);
    defs.resources[0].SetPrereqTech("");
    defs.resources[0].SetPrereqCivic("");
    f.resources.OnPlayerTechResearched(0, 1);
    f.resources.OnPlayerCivicCulturevated(0, 1);
    check(calls == std::vector<Id>{1, 2, 0, 3, 0, 1, 2, 0, 3}, "present empty prerequisite names");
    calls.resize(4);
    f.resources.SetFreeResourceVisibility(-1);
    f.resources.SetFreeResourceVisibility(44);
    check(calls.size() == 4 && !f.viewer.unlocked[1], "free grant bounds");
    f.resources.SetFreeResourceVisibility(1);
    f.resources.SetFreeResourceVisibility(1);
    check(calls.size() == 5 && calls.back() == 1 && f.viewer.unlocked[1] &&
          f.sight.GetRevealedResourceType(0, 12) == 1, "single free visibility grant bypasses lock");
    f.game.game_attached = false;
    f.resources.SetFreeResourceVisibility(2);
    check(calls.size() == 5 && f.viewer.unlocked[2], "no game unlock signal");
    f.no_draws();
}

void previous_era() {
    Fixture f;
    f.config.eras = {{100, 0}, {101, 2}};
    f.techs.iteration = {GameCore::TechTypes{1}};
    f.culture.iteration = {GameCore::CivicTypes{1}};
    f.techs.definitions[1].era = f.culture.definitions[1].era = 0;
    f.defs.resources[0].tech = 1;
    f.defs.resources[1] = PlotRows::resource({456, 2, "bonus", 1, 1});
    f.rules.plots[4].resource = 0;
    f.rules.plots[5].resource = 1;
    f.discover(4);
    f.discover(5);
    f.grants.SetAllTechsByPreviousEra(0, 1);
    check(f.sight.GetRevealedResourceType(0, 4) == 0 && f.sight.GetRevealedResourceType(0, 5) == -1,
          "prior technology unlocks only resources with all prerequisites");
    f.grants.SetAllCivicsByPreviousEra(0, 1);
    check(f.sight.GetRevealedResourceType(0, 5) == 1, "prior civic fulfills the second prerequisite");
    f.no_draws();
}

void archived_research(bool iron) {
    // Sparse inputs from before-map and setup-turn0. All other layer entries are -1.
    Fixture f;
    const Id tech = iron ? 9 : 1, resource = iron ? 43 : 42;
    const Id cost = iron ? 80 : 25, primary = iron ? 412 : 369, other = iron ? 500 : 456;
    f.techs.definitions[tech].cost = cost;
    f.game.visibility_disabled = true;
    std::vector<std::optional<GameCore::Definition::Resource_Consumption>> consumption(52);
    consumption[resource] = GameCore::Definition::Resource_Consumption{true, 0, 2, 50};
    f.stock = GameCore::Player::Resources{Economic{100}, consumption};
    auto& state = f.grants.State(0);
    auto& type = f.defs.resources[resource];
    type.hash = GameCore::Utilities::MakeHash(iron ? "RESOURCE_IRON" : "RESOURCE_HORSES");
    type.tech = tech;
    type.valid_terrains = {iron ? 1 : 0};
    auto& tile = f.rules.plots[primary];
    tile.terrain = iron ? 1 : 0;
    tile.owner = iron ? 0 : -1;
    check(f.reveal.CanHaveResource(f.map.GetPlot(primary), resource, false, f.land),
          "archived candidate allowed with supplied terrain rule");
    if (iron) {
        tile.improvement = 0;
        f.build.definitions[0].resources = {{resource}};
    }
    const auto deposits = iron ? std::vector<Id>{277, 412, 500, 646, 692, 898, 900}
                               : std::vector<Id>{369, 456, 641, 644, 774, 818, 819, 860};
    for (auto i : deposits) {
        f.rules.plots[i].resource = resource;
        f.build.tiles[i].resource_count = 1;
    }
    f.discover(primary, iron ? 3 : 0);
    f.discover(other, iron ? 3 : 0);
    std::map<Id, Id> expected{{372, 8}, {413, 18}, {459, 2}, {460, 1}, {499, 11}, {591, 11}, {634, 30}};
    if (iron) expected[411] = 2;
    for (auto [index, id] : expected) f.sight.SetRevealedResourceType(0, index, id);
    state.techs.SetResearchingTech(f.techs, tech, Research::InsertMode::Replace);
    check(!state.techs.SetResearchProgress(f.techs, tech, cost * 256 - 1, state.research_effects) &&
          f.sight.GetRevealedResourceType(0, primary) == -1, "archived pre-completion value");
    check(state.techs.ChangeCurrentResearchProgress(f.techs, 640, state.research_effects) &&
          state.techs.overflow_q8 == 639 && state.techs.queue.empty(),
          "research completes and carries the remainder");
    expected[primary] = expected[other] = resource;
    for (Id i = 0; i < 1144; ++i)
        check(f.sight.GetRevealedResourceType(0, i) == (expected.contains(i) ? expected.at(i) : -1),
              "all player-zero memory entries agree with archived after-map");
    check(f.stock.GetResourceAmount(resource, ResourceOwnership::Owned) == (iron ? 1 : 0),
          "only the owned Mine credits its deposit");
    std::vector<ResourcePlot> purchased;
    if (iron) purchased.push_back(f.build.StockpilePlot(0, *f.map.GetPlot(primary)));
    const ResourceCity city{purchased};
    f.stock.DoTurnActivate(std::span{&city, 1});
    check(f.stock.GetResourceAmount(resource, ResourceOwnership::Owned) == (iron ? 3 : 0) &&
          f.stock.GetResourceAccumulationPerTurn(resource) == (iron ? 512 : 0),
          "archived owned balance and accumulation after activation");
    f.no_draws();
}

} // namespace

int main() {
    try {
        visibility_updates();
        placement();
        visibility_and_territory();
        hidden_move();
        production_access();
        visible_tiles();
        acquisition();
        previous_era();
        archived_research(false);
        archived_research(true);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2d0c760 Builder::RestoreVisualState
// XP2 test 0x2d0c860 Builder::RestoreVisualState
