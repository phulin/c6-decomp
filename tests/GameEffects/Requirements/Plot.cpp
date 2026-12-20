#include "GameCore/Map/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "PlotRows.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "ResearchFixture.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "RequirementFixture.hpp"
#include "GameEffects/Requirements/Plot.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameEffects/Requirements/City.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Effects/Attachment.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Requirements;
using Plot = GameCore::Map::IInstance::Plot;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Simulation::Test::ConstructionFixture {
    GameCore::Game::Signals& signals = game.GetSignals();
    GameCore::Map::Instance live{map, world};
    GameCore::Map::Player::Visibility::Manager& sight = live.EditPlayerVisibility();
    GameCore::Map::Terrain::Builder& terrain = live.GetTerrainBuilder();
    Simulation::Harvest::World& harvest = terrain.world;
    GameCore::Tag::Repository tags{{"FOREST"}, {"WOODS"}, {{200,0}}, {{0,0}}};
    std::array<std::uint32_t, 3> hashes{10,20,30};
    PlotArguments args{};
    Parameters params{std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, std::make_shared<ModifierObject>(1)};
    Signal<> moved;
    bool mobile = false;
    const Plot* current = p;
    PlotConditions data{terrain, {
        [&](const Object&) { return current; },
        [&](const Object&) { return mobile ? &moved : nullptr; },
        [&](const Object&) { return current ? current->index : -1; }},
        hashes, &tags, [&](const Parameters&) { return args; }};
    GameCore::Player::Techs research{techs};
    Fixture() {
        game.map_instance = &live;
        game.players[0].id = 0;
        game.players[1].id = 1;
        techs.definitions.resize(3);
        Simulation::Test::SetResearchNodes(techs, {{0}, {1}, {2}});
        research.Reset(techs);
        yields.techs = &techs;
        viewer.techs = &research;
        for (auto& row : yields.plots) row.terrain = 0;
        defs.terrains[0].classes = {0, 2};
        defs.terrains[2].water = false;
        world.shallow_terrains.insert(1);
        cities.players.at(0).home_continent = 8;
    }
    template<class T>
    void factory(GameEffects::RequirementSystem& system, std::string_view name) {
        check(T::GetTypeName() == name && data.Register(system, 55, name), "register type");
        const auto leaf = system.leaf_types.at(55).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "create typed requirement");
    }
};

void capital_distance() {
    Fixture f;
    CitySignals signals;
    f.data.city_signals = &signals;
    auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    def->arguments = {{"MinDistance", "1.75"}, {"MaxDistance", "1"}};
    f.params.definition = def;
    GameEffects::Requirements::PlotNearCapital missing(f.data);
    check(!missing.Initialize(f.params), "capital check needs player interface");
    f.data.player = [&](const Object& o) { return o == f.params.subject ? 0 : -1; };
    f.game.players[0].city_order = {42};
    f.city.identity.owner = 0;
    f.city.identity.capital = false;
    {
        GameEffects::RequirementSystem system;
        f.factory<GameEffects::Requirements::PlotNearCapital>(system, "REQUIREMENT_PLOT_NEAR_CAPITAL");
        GameEffects::Requirements::PlotNearCapital leaf(f.data);
        check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.TestPlot(nullptr) == GameEffects::RequirementState::NotMet,
              "no capital or plot");
        f.city.identity.capital = true;
        auto foreign = f.city.identity;
        foreign.owner = 1;
        signals.capital_changed.Emit(CityView{1, foreign});
        check(!leaf.IsMet() && leaf.TestPlot(f.p) == GameEffects::RequirementState::Met, "ignore foreign change and include both endpoints");
        signals.capital_changed.Emit(CityView{42, f.city.identity});
        check(leaf.IsMet() && leaf.TestPlot(f.city.GetPlot(f.map)) == GameEffects::RequirementState::NotMet, "minimum excludes center");
        f.city.identity.location = {2, 6};
        signals.capital_changed.Emit(CityView{42, f.city.identity});
        check(!leaf.IsMet(), "capital moved beyond maximum");
        def->arguments.clear();
        check(leaf.Initialize(f.params) && leaf.IsMet(), "default full distance range");
        def->arguments = {{"MinDistance", "3"}, {"MaxDistance", "-1"}};
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "do not swap inverted bounds");
    }
    check(signals.capital_changed.Empty(), "disconnect capital subscription");
}

void adjacent_rules() {
    Fixture f;
    f.args.terrain = 2;
    f.args.tag = "WOODS";
    auto terrain = std::make_shared<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>(f.data);
    auto resource = std::make_shared<GameEffects::Requirements::PlotAnyAdjacentResource>(f.data);
    auto tag = std::make_shared<GameEffects::Requirements::PlotImprovementTagMatches>(f.data);
    check(terrain->Initialize(f.params) && tag->Initialize(f.params), "initial terrain and tag subscriptions");
    check(terrain->Initialize(f.params) && resource->Initialize(f.params) && tag->Initialize(f.params),
          "subscribe to plot changes");
    auto* next = f.neighbor(0);
    f.other(0).terrain = 2;
    f.signals.plot_annexed.Emit(0, &f.city, next, f.city.key);
    check(!terrain->IsMet() && terrain->TestAdjacentPlot(f.p, next) == GameEffects::RequirementState::Met, "ignore non-subject event");
    f.signals.plot_annexed.Emit(0, &f.city, f.p, f.city.key);
    check(terrain->IsMet(), "refresh terrain");
    f.plot.resource = 0;
    f.other(0).resource = 1;
    f.other(0).owner = -1;
    check(resource->TestAdjacentPlot(f.p, nullptr) == GameEffects::RequirementState::NotMet && resource->TestAdjacentPlot(f.p, next) == GameEffects::RequirementState::NotMet,
          "unowned resource excluded");
    f.other(0).owner = 0;
    f.defs.resources[0].tech = 2;
    f.signals.plot_annexed.Emit(0, &f.city, f.p, f.city.key);
    check(!resource->IsMet(), "visibility uses center resource");
    f.defs.resources[0].tech = -1;
    f.signals.plot_annexed.Emit(1, nullptr, next, f.city.key);
    f.signals.resource_harvested.Emit(f.map.EditPlotFromDelta(next->location, 0, 0), 1);
    f.signals.player_resources_plot_visibility_changed.Emit(nullptr, 1, next);
    check(!resource->IsMet(), "resource callbacks ignore neighboring plot events");
    f.signals.plot_annexed.Emit(1, nullptr, f.p, f.city.key);
    check(resource->IsMet(), "annexation uses the plot regardless of player and city");
    f.other(0).owner = -1;
    f.signals.plot_annexed.Emit(0, &f.city, f.p, f.city.key);
    check(!resource->IsMet(), "annexation recounts owners");
    f.other(0).owner = 0;
    f.signals.resource_harvested.Emit(f.map.EditPlotFromDelta(f.p->location, 0, 0), 0);
    check(resource->IsMet(), "neighbor belongs to a player who sees center resource");
    f.other(0).resource = -1;
    f.signals.player_resources_plot_visibility_changed.Emit(&f.game.players[0], f.plot.resource, f.p);
    check(!resource->IsMet(), "missing neighbor resource");
    check(resource->Initialize(f.params), "replace resource subscriptions");
    std::weak_ptr observer = resource;
    resource.reset();
    check(observer.expired() && f.signals.resource_harvested.Empty() &&
          f.signals.player_resources_plot_visibility_changed.Empty(), "release resource subscriptions");
    std::weak_ptr terrain_observer = terrain;
    terrain.reset();
    check(terrain_observer.expired(), "annexation does not retain its requirement");
    check(f.signals.plot_annexed.Empty(), "both annexation listeners detached");
    f.defs.improvements = {{200}};
    f.plot.improvement = 0;
    f.signals.improvement_constructed.Emit(f.p, GameCore::ImprovementInitializationParameters(0));
    check(tag->IsMet(), "improvement tag");
    f.plot.pillaged = true;
    f.signals.improvement_destroyed.Emit(next, 0, 0, false);
    check(tag->IsMet() && tag->TestPlot(f.p) == GameEffects::RequirementState::NotMet, "pillaged and unrelated event");
    f.signals.improvement_destroyed.Emit(f.p, 0, 0, false);
    check(!tag->IsMet(), "refresh subject on destruction");
    tag.reset();
    check(f.signals.improvement_constructed.Empty() && f.signals.improvement_destroyed.Empty(),
          "reinitialization and destruction release both improvement handles");
}

void registered_plot_events() {
    Fixture f;
    Simulation::Test::DefinitionContext catalog(f.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto row = std::make_unique<GameCore::Definition::Terrain>();
    row->SetTerrainType("TERRAIN_DESERT");
    row->SetCollectionIndex(2);
    const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions()).push_back(std::move(row));
    f.defs.improvements = {{200}};
    f.tags.hash_types.push_back({400, 0});
    PlotConditions conditions{f.terrain, {}};
    conditions.tags = &f.tags;
    Simulation::Modifiers::EffectBindings bindings;
    bindings.plot_conditions = &conditions;
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects(pool, std::move(bindings));
    auto& system = effects.GetRequirementSystem();
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(1);
    auto subject = std::make_shared<GameEffects::Objects::PlotYields>(f.cities, f.p->index, &f.city, -1);
    auto create = [&](const char* name, GameEffects::ArgumentList args) {
        auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>(name, GameCore::Utilities::MakeHash(name));
        definition->arguments = std::move(args);
        system.AddRequirementDefinition(definition);
        return system.GetRequirement(owner, subject, name);
    };
    auto terrain = create("REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES", {{"TerrainType", "TERRAIN_DESERT"}});
    auto improvement = create("REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES", {{"Tag", "WOODS"}});
    check(terrain && improvement && !terrain->IsMet() && !improvement->IsMet(), "registered plot types start unmatched");
    f.other(0).terrain = 2;
    f.plot.improvement = 0;
    f.signals.plot_annexed.Emit(1, nullptr, f.neighbor(0), f.city.key);
    f.signals.improvement_constructed.Emit(f.neighbor(0), GameCore::ImprovementInitializationParameters(0));
    check(!terrain->IsMet() && !improvement->IsMet(), "typed subject rejects neighboring changes");
    f.signals.plot_annexed.Emit(1, nullptr, f.p, f.city.key);
    f.signals.improvement_constructed.Emit(f.p, GameCore::ImprovementInitializationParameters(0));
    check(terrain->IsMet() && improvement->IsMet(), "definition arguments and subject plot resolve through live interfaces");
    f.plot.resource = 0;
    auto resource = create("REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES", {{"Tag", "WOODS"}});
    check(resource && resource->IsMet(), "registered resource tag reads definition");
}

void registration() {
    Fixture f;
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects(pool);
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(1);
    auto target = std::make_shared<GameEffects::Objects::PlotYields>(f.cities, f.p->index, &f.city, -1);
    auto native = [&]<class T>(const char* name) {
        Simulation::Test::CheckFreshRequirement(T{});
        auto& system = effects.GetRequirementSystem();
        auto row = std::make_shared<GameEffects::SimpleRequirementDefinition>(name, GameCore::Utilities::MakeHash(name));
        check(f.data.Register(system, row->type, name), "native plot registration");
        system.AddRequirementDefinition(row);
        auto leaf = system.GetRequirement(owner, target, row->id);
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->GetSubject() == target &&
              system.GetRequirement(owner, target, row->id) == leaf, "native plot factory and cache");
    };
    GameEffects::RequirementSystem s;
    f.factory<GameEffects::Requirements::PlotAdjacentTerrainTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotAnyAdjacentResource>(s, "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE");
    f.factory<GameEffects::Requirements::PlotImprovementTagMatches>(s, "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES");
    f.factory<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotAdjacentToCoast>(s, "REQUIREMENT_PLOT_ADJACENT_TO_COAST");
    f.factory<GameEffects::Requirements::PlotAdjacentToLake>(s, "REQUIREMENT_PLOT_ADJACENT_TO_LAKE");
    f.factory<GameEffects::Requirements::PlotAdjacentToMountain>(s, "REQUIREMENT_PLOT_ADJACENT_TO_MOUNTAIN");
    f.factory<GameEffects::Requirements::PlotAdjacentToNaturalWonder>(s, "REQUIREMENT_PLOT_ADJACENT_TO_NATURAL_WONDER");
    f.factory<GameEffects::Requirements::PlotAdjacentToRiver>(s, "REQUIREMENT_PLOT_ADJACENT_TO_RIVER");
    f.factory<GameEffects::Requirements::PlotFeatureTagMatches>(s, "REQUIREMENT_PLOT_FEATURE_TAG_MATCHES");
    f.factory<GameEffects::Requirements::PlotFeatureTypeMatches>(s, "REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotIsCoast>(s, "REQUIREMENT_PLOT_IS_COAST");
    native.template operator()<GameEffects::Requirements::PlotIsCoastalLand>("REQUIREMENT_PLOT_IS_COASTAL_LAND");
    f.factory<GameEffects::Requirements::PlotIsFreshWater>(s, "REQUIREMENT_PLOT_IS_FRESH_WATER");
    f.factory<GameEffects::Requirements::PlotIsHills>(s, "REQUIREMENT_PLOT_IS_HILLS");
    native.template operator()<GameEffects::Requirements::PlotIsLake>("REQUIREMENT_PLOT_IS_LAKE");
    f.factory<GameEffects::Requirements::PlotIsOwnerCapitalContinent>(s, "REQUIREMENT_PLOT_IS_OWNER_CAPITAL_CONTINENT");
    f.factory<GameEffects::Requirements::PlotTerrainClassMatches>(s, "REQUIREMENT_PLOT_TERRAIN_CLASS_MATCHES");
    f.factory<GameEffects::Requirements::PlotTerrainTypeMatches>(s, "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotHasAnyFeature>(s, "REQUIREMENT_PLOT_HAS_ANY_FEATURE");
    f.factory<GameEffects::Requirements::PlotIsImpassable>(s, "REQUIREMENT_PLOT_IS_IMPASSABLE");
    f.factory<GameEffects::Requirements::PlotIsMountain>(s, "REQUIREMENT_PLOT_IS_MOUNTAIN");
    f.factory<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotHasAnyImprovement>(s, "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT");
    f.factory<GameEffects::Requirements::PlotImprovementTypeMatches>(s, "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotResourceClassTypeMatches>(s, "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotResourceTagMatches>(s, "REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES");
    f.factory<GameEffects::Requirements::PlotResourceTypeMatches>(s, "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotResourceVisible>(s, "REQUIREMENT_PLOT_RESOURCE_VISIBLE");
    f.factory<GameEffects::Requirements::PlotHasAnyResource>(s, "REQUIREMENT_PLOT_HAS_ANY_RESOURCE");
    f.factory<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches>(s, "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES");
    f.args.building = 0;
    f.args.district = 1;
    f.args.tag = "WOODS";
    f.factory<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_BUILDING_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotAdjacentToWonder>(s, "REQUIREMENT_PLOT_ADJACENT_TO_WONDER");
    native.template operator()<GameEffects::Requirements::PlotDistrictIsDefended>("REQUIREMENT_PLOT_DISTRICT_IS_DEFENDED");
    f.factory<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotDistrictIsFunctioning>(s, "REQUIREMENT_PLOT_DISTRICT_IS_FUNCTIONING");
    f.factory<GameEffects::Requirements::PlotDistrictTagMatches>(s, "REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES");
    f.factory<GameEffects::Requirements::PlotDistrictTypeMatches>(s, "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES");
    f.factory<GameEffects::Requirements::PlotHasAnyDistrict>(s, "REQUIREMENT_PLOT_HAS_ANY_DISTRICT");
    check(!f.data.Register(s, 55, "MISSING"), "unregistered name");
}

void mobile_lake() {
    Fixture f;
    f.game.player_to_index[0] = 0;
    f.processor.players[0].valid = true;
    auto& units = f.grants.State(0).units;
    auto& unit = units.try_emplace(4, 0, 0, 4).first->second;
    auto& other = units.try_emplace(5, 0, 0, 5).first->second;
    unit.operations.location = f.p->location;
    Simulation::Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    Simulation::Modifiers::EffectBindings bindings;
    bindings.plot_conditions = &f.data;
    GameEffects::Instance effects(objects.pool, std::move(bindings));
    auto subject = objects.MakeObject(&unit);
    GameEffects::RequirementParameters params{effects, std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, subject};
    GameEffects::Requirements::PlotIsLake lake;
    check(lake.Initialize(params) && !lake.IsFixedPlot() && !lake.IsMet(), "mobile subject on land");
    auto* water = f.neighbor(0);
    f.other(0).terrain = 1;
    f.cities.plots[water->index].landmass = 4;
    f.cities.landmass_sizes[4] = 9;
    unit.operations.location = water->location;
    f.signals.unit_moved.Emit(&other, f.p->location, water->location);
    check(!lake.IsMet(), "unrelated movement ignored");
    f.signals.unit_moved.Emit(&unit, f.p->location, water->location);
    check(lake.IsMet(), "matched component resolves new plot");
    params.Subject.reset();
    check(lake.Initialize(params) && lake.IsFixedPlot() && !lake.IsMet(), "unbind movement");
}

void physical() {
    Fixture f;
    GameEffects::Requirements::PlotIsCoast coast(f.data);
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects(pool);
    auto subject = std::make_shared<GameEffects::Objects::PlotYields>(f.cities, f.p->index, &f.city, -1);
    GameEffects::RequirementParameters params{effects, std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, subject};
    GameEffects::Requirements::PlotIsLake lake;
    GameEffects::Requirements::PlotIsCoastalLand land;
    check(lake.Initialize(params) && land.Initialize(params) && lake.IsFixedPlot(), "fixed yield plot");
    GameEffects::Requirements::PlotIsFreshWater fresh(f.data);
    GameEffects::Requirements::PlotIsHills hills(f.data);
    GameEffects::Requirements::PlotIsMountain mountain(f.data);
    GameEffects::Requirements::PlotIsImpassable impassable(f.data);
    GameEffects::Requirements::PlotIsOwnerCapitalContinent home(f.data);
    GameEffects::Requirements::PlotAdjacentToRiver river(f.data);
    check(coast.TestPlot(nullptr) == GameEffects::RequirementState::NotMet && lake.TestPlot(nullptr) == GameEffects::RequirementState::NotMet &&
          hills.TestPlot(nullptr) == GameEffects::RequirementState::NotMet && mountain.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet &&
          fresh.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet && impassable.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet,
          "different fixed and variable null states");
    check(mountain.TestPlot(f.p) == GameEffects::RequirementState::NeverMet && fresh.TestPlot(f.p) == GameEffects::RequirementState::NeverMet &&
          impassable.TestPlot(f.p) == GameEffects::RequirementState::NeverMet && hills.TestPlot(f.p) == GameEffects::RequirementState::NotMet &&
          river.TestPlot(f.p) == GameEffects::RequirementState::NeverMet, "empty land");
    f.terrain.edges[f.p->index].river_count = 1;
    f.defs.terrains[0].hills = true;
    check(fresh.TestPlot(f.p) == GameEffects::RequirementState::AlwaysMet && river.TestPlot(f.p) == GameEffects::RequirementState::AlwaysMet &&
          hills.TestPlot(f.p) == GameEffects::RequirementState::Met, "live river edges and hill definition");
    f.plot.impassable = true;
    f.plot.terrain = 2;
    check(impassable.TestPlot(f.p) == GameEffects::RequirementState::AlwaysMet && mountain.TestPlot(f.p) == GameEffects::RequirementState::AlwaysMet &&
          fresh.TestPlot(f.p) == GameEffects::RequirementState::NeverMet, "mountain and impassable");
    f.plot.terrain = 1;
    f.cities.plots[f.p->index].landmass = 4;
    f.cities.landmass_sizes[4] = 9;
    check(lake.TestPlot(f.p) == GameEffects::RequirementState::Met && coast.TestPlot(f.p) == GameEffects::RequirementState::Met, "shallow lake");
    f.cities.landmass_sizes[4] = 10;
    f.world.shallow_terrains.clear();
    check(lake.TestPlot(f.p) == GameEffects::RequirementState::NotMet && coast.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "deep sea");
    f.plot.terrain = 0;
    auto& neighbor = f.cities.plots[f.neighbor(0)->index];
    neighbor.landmass = 4;
    neighbor.water = true;
    check(land.TestPlot(f.p) == GameEffects::RequirementState::Met, "default ocean minimum");
    f.cities.landmass_sizes[4] = 9;
    check(land.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "small water body");
    f.plot.continent = 2;
    f.city.identity.capital = false;
    check(home.TestPlot(f.p) == GameEffects::RequirementState::Met, "owner with no capital");
    f.city.identity.capital = true;
    check(home.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "capital elsewhere");
    f.plot.continent = 8;
    check(home.TestPlot(f.p) == GameEffects::RequirementState::Met, "home continent");
    f.plot.owner = -1;
    check(home.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "unowned plot");
}

void terrain_types() {
    Fixture f;
    GameEffects::Requirements::PlotTerrainClassMatches classes(f.data);
    GameEffects::Requirements::PlotTerrainTypeMatches type(f.data);
    f.args.terrain = 0;
    f.args.terrain_class = 30;
    check(classes.PlotRequirement_OnInitialize(f.params) && type.PlotRequirement_OnInitialize(f.params) &&
          classes.TestPlot(f.p) == GameEffects::RequirementState::AlwaysMet && type.TestPlot(f.p) == GameEffects::RequirementState::AlwaysMet,
          "terrain index and second class hash");
    f.plot.terrain = -1;
    check(classes.TestPlot(f.p) == GameEffects::RequirementState::NeverMet && type.TestPlot(f.p) == GameEffects::RequirementState::NeverMet &&
          type.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet && classes.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet, "missing terrain");
    f.args = {};
    check(type.Initialize(f.params) && type.Test() == GameEffects::RequirementState::AlwaysMet, "missing index matches sentinel");
    f.plot.terrain = 0;
    check(classes.Initialize(f.params) && classes.Test() == GameEffects::RequirementState::NeverMet, "zero hash never matches");
    f.mobile = true;
    f.args.terrain_class = 10;
    check(classes.Initialize(f.params) && classes.Test() == GameEffects::RequirementState::Met, "mobile fixed result converted");
    f.current = f.neighbor(2);
    f.other(2).terrain = 1;
    f.moved.Emit();
    check(!classes.IsMet(), "mobile terrain refresh");
}

struct Probe final : GameEffects::Requirements::AdjacentPlotRequirement {
    using GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement;
    std::vector<GameEffects::RequirementState> sequence{};
    int calls = 0;
    GameEffects::RequirementState TestAdjacentPlot(const Plot*, const Plot*) override {
        ++calls;
        return sequence.at((calls - 1) % sequence.size());
    }
    GameEffects::RequirementState run(const Plot* p, std::vector<GameEffects::RequirementState> states) {
        calls = 0;
        sequence = std::move(states);
        return TestPlot(p);
    }
};

void adjacent_lifetimes() {
    Fixture f;
    f.mobile = true;
    f.args.building = 0;
    f.args.feature = 0;
    auto& data = f.data;
    auto release = [&]<class T>(std::unique_ptr<T> derived, auto&... signals) {
        std::unique_ptr<GameEffects::Requirements::SimpleRequirement> leaf = std::move(derived);
        Simulation::Test::CheckFreshRequirement(*leaf);
        check(leaf->Initialize(f.params) && !f.moved.Empty() && (... && !signals.Empty()),
              "adjacent requirement binds movement and leaf events");
        leaf.reset();
        check(f.moved.Empty() && (... && signals.Empty()), "virtual delete disconnects all plot events");
    };
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentToCoast>(data));
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentToLake>(data));
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentToMountain>(data));
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentToNaturalWonder>(data));
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentFeatureTypeMatches>(data), f.signals.feature_placed, f.signals.feature_removed);
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentImprovementTypeMatches>(data),
            f.signals.improvement_constructed, f.signals.improvement_destroyed, f.signals.improvement_pillaged, f.signals.improvement_repaired);
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches>(data), f.signals.resource_harvested);
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>(data),
            f.signals.district_constructed, f.signals.district_destroyed);
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentBuildingTypeMatches>(data),
            f.signals.building_constructed, f.signals.building_destroyed, f.signals.building_pillage_changed);
    release(std::make_unique<GameEffects::Requirements::PlotAdjacentToWonder>(data),
            f.signals.building_constructed, f.signals.building_destroyed, f.signals.building_pillage_changed);

    GameEffects::RequirementSystem system;
    check(data.Register(system, 55, GameEffects::Requirements::PlotAdjacentToCoast::GetTypeName()), "register mobile coast check");
    auto coast = system.leaf_types.at(55).create();
    check(coast->Initialize(f.params) && !coast->IsMet(), "inland mobile subject");
    f.other(0).terrain = 1;
    f.moved.Emit();
    check(coast->IsMet(), "movement reevaluates adjacent water");
    coast.reset();
    check(f.moved.Empty(), "factory ownership releases movement callback");
}

void adjacency() {
    Fixture f;
    Probe probe(f.data);
    probe.run(f.p, {GameEffects::RequirementState::NotMet});
    check(probe.calls == 1, "zero range visits only the center before parameter processing");
    check(probe.AdjacentPlotRequirement_OnInitialize(f.params) &&
          probe.PlotRequirement_OnInitialize(f.params) && probe.TestPlot(nullptr) == GameEffects::RequirementState::NotMet, "range setup");
    check(probe.run(f.p, {GameEffects::RequirementState::AlwaysMet}) == GameEffects::RequirementState::AlwaysMet && probe.calls == 6 &&
          probe.run(f.p, {GameEffects::RequirementState::NeverMet}) == GameEffects::RequirementState::NeverMet && probe.calls == 6, "unanimous fixed states");
    check(probe.run(f.p, {GameEffects::RequirementState::AlwaysMet, GameEffects::RequirementState::NeverMet}) == GameEffects::RequirementState::Met && probe.calls == 2 &&
          probe.run(f.p, {GameEffects::RequirementState::NeverMet, GameEffects::RequirementState::NotMet}) == GameEffects::RequirementState::NotMet && probe.calls == 6 &&
          probe.run(f.p, {GameEffects::RequirementState::Met}) == GameEffects::RequirementState::Met && probe.calls == 1, "mixed states and early exit");
    f.args.min_range_q8 = (258 << 8) + 255;
    f.args.max_range_q8 = 2 << 8;
    check(probe.PlotRequirement_OnInitialize(f.params) &&
          probe.run(f.p, {GameEffects::RequirementState::NotMet}) == GameEffects::RequirementState::NotMet && probe.calls == 12, "Q8 floors and low byte range");
    f.args.min_range_q8 = -1;
    check(probe.PlotRequirement_OnInitialize(f.params) &&
          probe.run(f.p, {GameEffects::RequirementState::Met}) == GameEffects::RequirementState::NeverMet && probe.calls == 0, "empty annulus");
    f.args = {};
    GameEffects::Requirements::PlotAdjacentToCoast coast(f.data);
    GameEffects::Requirements::PlotAdjacentToLake lake(f.data);
    GameEffects::Requirements::PlotAdjacentToMountain mountain(f.data);
    GameEffects::Requirements::PlotAdjacentToNaturalWonder wonder(f.data);
    check(coast.Initialize(f.params) && wonder.Initialize(f.params), "initialize neighbor ranges");
    f.other(0).terrain = 1;
    f.cities.plots[f.neighbor(0)->index].landmass = 3;
    f.cities.landmass_sizes[3] = 2;
    f.other(1).terrain = 2;
    f.other(2).feature = 1;
    check(coast.TestAdjacentPlot(f.p, nullptr) == GameEffects::RequirementState::NeverMet &&
          coast.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::AlwaysMet &&
          lake.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::AlwaysMet &&
          mountain.TestAdjacentPlot(f.p, f.neighbor(1)) == GameEffects::RequirementState::AlwaysMet &&
          wonder.TestAdjacentPlot(f.p, f.neighbor(2)) == GameEffects::RequirementState::AlwaysMet &&
          wonder.TestPlot(f.p) == GameEffects::RequirementState::Met && coast.TestPlot(f.p) == GameEffects::RequirementState::Met, "neighbor predicates");
    f.mobile = true;
    check(coast.Initialize(f.params) && coast.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::Met &&
          coast.TestAdjacentPlot(f.p, f.neighbor(3)) == GameEffects::RequirementState::NotMet, "mobile predicate");
    check(probe.Initialize(f.params) && probe.run(f.p, {GameEffects::RequirementState::NotMet, GameEffects::RequirementState::AlwaysMet}) == GameEffects::RequirementState::Met &&
          probe.calls == 2 && probe.run(f.p, {GameEffects::RequirementState::NeverMet}) == GameEffects::RequirementState::NotMet && probe.calls == 6,
          "mobile scan stops on either met state");
}

void subscription_lifetimes() {
    Fixture f;
    using namespace GameEffects::Requirements;
    f.args.resource_class = "bonus";
    f.args.resources = {0};
    f.builder.definitions.resize(1);
    f.builder.definitions[0].resources = {{0}};
    f.plot.improvement = 0;

    // Signal::Emit copies the stored callable before invoking it. Drop the
    // last external reference inside the plot query, before state evaluation.
    auto exercise = [&]<class T>(auto& signal, auto... args) {
        f.plot.resource = f.plot.feature = -1;
        std::shared_ptr<T> leaf;
        std::weak_ptr<T> observed;
        int queries = 0, changes = 0;
        f.data.subject.plot_index = [&](const Object&) {
            ++queries;
            leaf.reset();
            check(!observed.expired(), "callback owns its leaf through the subject query");
            return f.p->index;
        };
        leaf = std::make_shared<T>(f.data);
        observed = leaf;
        check(leaf->Initialize(f.params) && leaf->Initialize(f.params) && !leaf->IsMet() &&
              leaf.use_count() == 1 && !signal.Empty(), "rebinding retains only weak captures");
        leaf->GetOnStateChanged().Subscribe([&](const auto* source, auto, auto state) {
            check(source == observed.lock().get() && state == GameEffects::Met, "state change during callback");
            ++changes;
        });
        f.plot.resource = f.plot.feature = 0;
        signal.Emit(args...);
        check(queries == 1 && changes == 1 && observed.expired() && signal.Empty(),
              "last callback release disconnects the leaf");
        signal.Emit(args...);
        check(queries == 1 && changes == 1, "expired listener stays disconnected");
    };
    auto* plot = f.map.EditPlotFromDelta(f.p->location, 0, 0);
    exercise.operator()<PlotHasAnyFeature>(f.signals.feature_placed, plot, 0);
    exercise.operator()<PlotHasAnyFeature>(f.signals.feature_removed, plot, 0);
    exercise.operator()<PlotHasAnyResource>(f.signals.plot_annexed, 0, &f.city, plot, f.city.key);
    exercise.operator()<PlotHasAnyResource>(f.signals.resource_harvested, plot, 0);
    exercise.operator()<PlotHasAnyResource>(f.signals.player_resources_plot_visibility_changed, &f.game.players[0], 0, plot);
    exercise.operator()<PlotResourceTypeMatches>(f.signals.resource_harvested, plot, 0);
    exercise.operator()<PlotResourceClassTypeMatches>(f.signals.resource_harvested, plot, 0);
    exercise.operator()<PlotImprovedResourceClassTypeMatches>(f.signals.resource_harvested, plot, 0);
    check(f.signals.tile_resource_visibility_changed.Empty() && f.signals.improvement_constructed.Empty() && f.signals.improvement_destroyed.Empty() &&
          f.signals.improvement_pillaged.Empty() && f.signals.improvement_repaired.Empty(), "companion listeners released");
}

void stock_plot_yields() {
    using GameCore::Utilities::MakeHash;
    using GameEffects::Effects::AdjustPlotYield;
    using GameEffects::Objects::PlotYields;
    namespace mods = Simulation::Modifiers;
    Fixture f;
    Simulation::Test::DefinitionContext catalog(f.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& resources = const_cast<GameCore::Definition::ResourceCollection&>(GameCore::Definitions::GetResourceDefinitions());
    auto& improvements = const_cast<GameCore::Definition::ImprovementCollection&>(GameCore::Definitions::GetImprovementDefinitions());
    auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    f.defs.resources.clear();
    auto resource = [&](const char* name, const char* category) {
        auto row = PlotRows::resource({MakeHash(name), MakeHash(category), category});
        row.name = name;
        row.collection_index = resources.size();
        const int index = int(row.collection_index);
        resources.push_back(std::make_unique<GameCore::Definition::Resource>(std::move(row)));
        auto& local = f.defs.resources.emplace_back();
        local.SetResourceType(name);
        local.SetResourceClassType(category);
        local.SetCollectionIndex(index);
        return index;
    };
    const int rice = resource("RESOURCE_RICE", "RESOURCECLASS_BONUS");
    const int wheat = resource("RESOURCE_WHEAT", "RESOURCECLASS_BONUS");
    const int copper = resource("RESOURCE_COPPER", "RESOURCECLASS_BONUS");
    const int silver = resource("RESOURCE_SILVER", "RESOURCECLASS_LUXURY");
    const int iron = resource("RESOURCE_IRON", "RESOURCECLASS_STRATEGIC");
    f.viewer.unlocked.resize(resources.size(), true);
    auto mine = std::make_unique<GameCore::Definition::Improvement>();
    mine->SetImprovementType("IMPROVEMENT_MINE");
    improvements.push_back(std::move(mine));
    f.builder.definitions.resize(1);
    f.builder.definitions[0].resources = {{copper}, {silver}, {iron}};
    for (auto [name, index] : {std::pair{"YIELD_FOOD", 0}, {"YIELD_PRODUCTION", 1}, {"YIELD_FAITH", 5}}) {
        auto row = std::make_unique<GameCore::Definition::Yield>();
        row->SetYieldType(name);
        row->SetCollectionIndex(index);
        yields.push_back(std::move(row));
    }

    // The two stock dynamic modifier types share the effect and differ in collection.
    const auto city_type = MakeHash("MODIFIER_CITY_PLOT_YIELDS_ADJUST_PLOT_YIELD");
    const auto player_type = MakeHash("MODIFIER_PLAYER_ADJUST_PLOT_YIELD");
    const auto effect = MakeHash("EFFECT_ADJUST_PLOT_YIELD");
    mods::EffectBindings bindings;
    PlotConditions conditions{f.terrain, {}};
    bindings.plot_conditions = &conditions;
    bindings.modifiers.rows = {{MakeHash("COLLECTION_CITY_PLOT_YIELDS"), effect, city_type},
                               {MakeHash("COLLECTION_PLAYER_PLOT_YIELDS"), effect, player_type}};
    GameEffects::ObjectPool pool;
    GameEffects::Instance game(pool, std::move(bindings));
    auto& system = game.GetModifierSystem();
    auto& requirements = game.GetRequirementSystem();
    const auto all = MakeHash("REQUIREMENTSET_TEST_ALL");
    const auto* any = requirements.GetRequirementSetFactoryByType(MakeHash("REQUIREMENTSET_TEST_ANY"));
    check(any && std::dynamic_pointer_cast<GameEffects::RequirementSets::TestAny>((*any)()), "stock disjunction factory");
    auto leaf = [&](const char* id, const char* type, GameEffects::ArgumentList args = {}, bool inverse = false) {
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>(id, MakeHash(type));
        def->arguments = std::move(args);
        def->inverse = inverse;
        check(requirements.GetRequirementFactoryByType(def->type) ||
              requirements.library.GetRequirementFactoryByType(def->type), "registered stock plot requirement");
        requirements.AddRequirementDefinition(def);
    };
    auto set = [&](const char* id, std::vector<std::string> members) {
        requirements.AddRequirementSetDefinition(std::make_shared<GameEffects::SimpleRequirementSetDefinition>(
            std::move(members), id, all));
    };
    leaf("REQUIRES_RICE_IN_PLOT", "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES", {{"ResourceType", "RESOURCE_RICE"}});
    leaf("REQUIRES_WHEAT_IN_PLOT", "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES", {{"ResourceType", "RESOURCE_WHEAT"}});
    leaf("REQUIRES_PLOT_HAS_BONUS", "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES", {{"ResourceClassType", "RESOURCECLASS_BONUS"}});
    leaf("REQUIRES_PLOT_HAS_LUXURY", "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES", {{"ResourceClassType", "RESOURCECLASS_LUXURY"}});
    leaf("REQUIRES_PLOT_HAS_MINE", "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES", {{"ImprovementType", "IMPROVEMENT_MINE"}});
    leaf("REQUIRES_PLOT_HAS_IMPROVED_STRATEGIC", "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES",
         {{"ResourceClassType", "RESOURCECLASS_STRATEGIC"}});
    leaf("PLOT_HAS_ANY_FEATURE_REQUIREMENT", "REQUIREMENT_PLOT_HAS_ANY_FEATURE");
    leaf("PLOT_IS_PASSABLE", "REQUIREMENT_PLOT_IS_IMPASSABLE", {}, true);
    leaf("ADJACENT_TO_OWNER", "REQUIREMENT_PLOT_ADJACENT_TO_OWNER");
    leaf("PLOT_HAS_RESOURCE_REQUIREMENTS", "REQUIREMENT_PLOT_HAS_ANY_RESOURCE");
    set("RESOURCE_IS_RICE", {"REQUIRES_RICE_IN_PLOT"});
    set("RESOURCE_IS_WHEAT", {"REQUIRES_WHEAT_IN_PLOT"});
    set("PLOT_HAS_BONUS_MINE_REQUIREMENTS", {"REQUIRES_PLOT_HAS_BONUS", "REQUIRES_PLOT_HAS_MINE"});
    set("PLOT_HAS_LUXURY_MINE_REQUIREMENTS", {"REQUIRES_PLOT_HAS_LUXURY", "REQUIRES_PLOT_HAS_MINE"});
    set("PLOT_HAS_STRATEGIC_IMPROVED_REQUIREMENTS", {"REQUIRES_PLOT_HAS_IMPROVED_STRATEGIC"});
    set("PLOT_HAS_ANY_PASSABLE_FEATURE_REQUIREMENTS", {"PLOT_HAS_ANY_FEATURE_REQUIREMENT", "PLOT_IS_PASSABLE"});
    set("NAZCA_LINE_ADJACENCY_FAITH_RESOURCE_REQUIREMENTS", {"ADJACENT_TO_OWNER", "PLOT_HAS_RESOURCE_REQUIREMENTS"});

    f.cities.SetOwner(*f.p, 0, 42);
    f.cities.SetOwner(*f.neighbor(0), 0, 42);
    auto owner = std::make_shared<PlotYields>(f.cities, f.neighbor(0)->index, &f.city, -1);
    owner->SetInstanceId(100);
    const auto handle = f.cities.AddPlotYields(*f.p, f.city, -1);
    const auto* tile = f.cities.GetPlotYields(handle);
    auto bonus = [&](int index) { return tile->GetPlotYield(GameCore::YieldTypes(index)); };
    auto attach = [&](const char* id, const char* subject, const char* yield, const char* amount, bool player = false) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = id;
        def->type = player ? player_type : city_type;
        def->subject_set = subject;
        def->arguments = {{"YieldType", yield}, {"Amount", amount}};
        const auto result = system.AttachModifier(owner, def, true);
        check(result.modifier && result.modifier->IsActivated(), id);
        return result.modifier;
    };

    static_assert(sizeof(AdjustPlotYield) == 56);
    AdjustPlotYield fresh;
    check(fresh.m_Amounts.empty() && fresh.m_Yields.empty(), "empty plot effect vectors");
    auto invalid = std::make_shared<GameEffects::SimpleModifierDefinition>();
    invalid->arguments = {{"YieldType", "YIELD_FOOD"}, {"Amount", "1,2"}};
    GameEffects::Factories::EffectFactory<AdjustPlotYield> factory;
    check(!factory.Create({game, std::make_shared<mods::DefinitionRef>(invalid), owner}), "factory rejects unmatched amount list");

    f.game.allocation = f.game.lists.alive = f.game.lists.ever_alive = {0};
    f.processor.players[0].valid = f.processor.players[0].alive = true;
    f.game.local_observer = 0;
    f.sight.Initialize(16, 12, true, false);
    f.harvest.resource_count.resize(resources.size());
    f.harvest.land_resource_count.resize(resources.size());
    check(f.harvest.SetResourceType(*f.p, rice, 1), "place rice");
    auto rice_food = attach("WATERMILL_ADDRICEFOOD", "RESOURCE_IS_RICE", "YIELD_FOOD", "1");
    check(bonus(0) == 1, "rice food");
    check(f.harvest.SetResourceType(*f.neighbor(1), wheat, 1) &&
          f.harvest.SetResourceType(*f.neighbor(1), -1, 0) && bonus(0) == 1, "unrelated harvest");
    check(f.harvest.SetResourceType(*f.p, -1, 0), "harvest rice");
    check(!bonus(0) && rice_food->GetIgnoredObjects().size() == 1, "permanent miss after rice harvest");
    check(f.harvest.SetResourceType(*f.p, wheat, 1), "place wheat");
    attach("WATERMILL_ADDWHEATYIELD", "RESOURCE_IS_WHEAT", "YIELD_FOOD", "1");
    check(bonus(0) == 1, "wheat food");
    check(f.harvest.SetResourceType(*f.p, -1, 0) && !bonus(0), "wheat harvest removes food");
    check(f.signals.resource_harvested.Empty(), "permanent misses release both Water Mill listeners");

    check(f.harvest.SetResourceType(*f.p, copper, 1), "place copper");
    attach("RELIGIOUS_IDOLS_BONUS_MINE_FAITH_MODIFIER", "PLOT_HAS_BONUS_MINE_REQUIREMENTS", "YIELD_FAITH", "2");
    check(!bonus(5), "unimproved copper");
    f.plot.improvement = 0;
    f.signals.improvement_constructed.Emit(f.p, GameCore::ImprovementInitializationParameters(0));
    check(bonus(5) == 2, "Religious Idols on a bonus mine");
    check(f.harvest.SetResourceType(*f.p, -1, 0) && !bonus(5), "harvest copper");
    check(f.harvest.SetResourceType(*f.p, silver, 1), "place silver");
    attach("RELIGIOUS_IDOLS_LUXURY_MINE_FAITH_MODIFIER", "PLOT_HAS_LUXURY_MINE_REQUIREMENTS", "YIELD_FAITH", "2");
    check(bonus(5) == 2, "Religious Idols on a luxury mine");
    check(f.harvest.SetResourceType(*f.p, -1, 0) && !bonus(5), "remove silver");
    check(f.harvest.SetResourceType(*f.p, iron, 1) && !bonus(5), "strategic mine excludes Religious Idols");
    attach("GOD_OF_CRAFTSMEN_STRATEGIC_IMPROVED_PRODUCTION_MODIFIER", "PLOT_HAS_STRATEGIC_IMPROVED_REQUIREMENTS",
           "YIELD_PRODUCTION", "1");
    attach("GOD_OF_CRAFTSMEN_STRATEGIC_IMPROVED_FAITH_MODIFIER", "PLOT_HAS_STRATEGIC_IMPROVED_REQUIREMENTS",
           "YIELD_FAITH", "1");
    check(bonus(1) == 1 && bonus(5) == 1, "God of Craftsmen on an iron mine");
    f.plot.pillaged = true;
    f.signals.improvement_pillaged.Emit(f.p, 0);
    check(!bonus(1) && !bonus(5), "pillaging removes both strategic bonuses");
    f.plot.pillaged = false;
    f.signals.improvement_repaired.Emit(f.p, 0);
    check(bonus(1) == 1 && bonus(5) == 1, "repair restores both");
    check(f.harvest.SetResourceType(*f.p, -1, 0) && !bonus(1) && !bonus(5), "harvest refreshes shared strategic set");

    attach("MARAE_FAITH_FEATURES", "PLOT_HAS_ANY_PASSABLE_FEATURE_REQUIREMENTS", "YIELD_FAITH", "1");
    attach("NAZCA_LINE_ADJACENCY_FAITH_RESOURCE", "NAZCA_LINE_ADJACENCY_FAITH_RESOURCE_REQUIREMENTS", "YIELD_FAITH", "1", true);
    f.terrain.features.resize(1);
    check(f.terrain.SetFeatureType(*f.p, 0, 0) && bonus(5) == 1, "Marae adds faith for passable feature");
    check(f.harvest.SetResourceType(*f.p, iron, 1), "place iron");
    f.plot.improvement = -1;
    f.signals.plot_annexed.Emit(0, &f.city, f.p, f.city.key);
    check(bonus(5) == 2, "adjacent Nazca Line adds resource faith");
    check(f.terrain.SetFeatureType(*f.p, -1, 0) && bonus(5) == 1, "removing the feature preserves Nazca");
    f.defs.resources[iron].tech = 2;
    f.viewer.unlocked[iron] = false;
    f.signals.player_resources_plot_visibility_changed.Emit(&f.game.players[0], f.plot.resource, f.p);
    check(!bonus(5), "owner visibility removes the Nazca bonus");
    f.sight.SetGroupRevealed(Simulation::Visibility::combined, 0, f.p->index, true);
    Simulation::ResourceReveal::Resources visibility{f.harvest.reveal, f.builder, 0, f.viewer};
    visibility.SetFreeResourceVisibility(iron);
    check(bonus(5) == 1, "owner visibility restores Nazca");
    check(f.harvest.SetResourceType(*f.p, -1, 0) && !bonus(5), "harvest removes Nazca");
    system.ClearAllModifiers();
    check(f.signals.feature_placed.Empty() && f.signals.feature_removed.Empty() &&
          f.signals.player_resources_plot_visibility_changed.Empty() && f.signals.resource_harvested.Empty() &&
          f.signals.plot_annexed.Empty(), "removing modifiers disconnects their plot requirements");
}

void features() {
    Fixture f;
    f.args.feature = 0;
    f.args.tag = "WOODS";
    auto any = std::make_shared<GameEffects::Requirements::PlotHasAnyFeature>(f.data);
    GameEffects::Requirements::PlotFeatureTypeMatches type(f.data);
    GameEffects::Requirements::PlotFeatureTagMatches tag(f.data);
    GameEffects::Requirements::PlotAdjacentFeatureTypeMatches adjacent(f.data);
    check(any->Initialize(f.params) && any->PlotRequirement_OnInitialize(f.params) &&
          type.Initialize(f.params) && type.PlotRequirement_OnInitialize(f.params) &&
          tag.Initialize(f.params) && tag.PlotRequirement_OnInitialize(f.params) &&
          adjacent.Initialize(f.params) && adjacent.AdjacentPlotRequirement_OnInitialize(f.params),
          "feature subscriptions");
    check(any->TestPlot(nullptr) == GameEffects::RequirementState::NotMet && tag.TestPlot(f.p) == GameEffects::RequirementState::NotMet &&
          type.TestPlot(f.p) == GameEffects::RequirementState::NotMet && adjacent.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::NotMet,
          "mutable missing feature");
    f.plot.feature = 0;
    f.signals.feature_placed.Emit(f.neighbor(1), 2);
    check(!any->IsMet() && !type.IsMet() && tag.IsMet(), "tag rescans on every feature change");
    f.signals.feature_placed.Emit(f.p, 0);
    check(any->IsMet() && type.IsMet() && tag.IsMet() && !adjacent.IsMet(), "center match");
    f.other(1).feature = 0;
    f.signals.feature_placed.Emit(f.neighbor(1), 0);
    check(adjacent.IsMet(), "adjacent added");
    f.other(1).feature = -1;
    f.signals.feature_removed.Emit(f.neighbor(1), 0);
    check(!adjacent.IsMet(), "adjacent removed");
    f.plot.feature = -1;
    f.signals.feature_removed.Emit(f.p, 0);
    check(!any->IsMet() && !type.IsMet() && !tag.IsMet(), "center removed");
    f.plot.feature = 0;
    any->OnFeatureChanged(f.p, 0);
    type.OnFeaturePlacedOrRemoved(0);
    tag.OnFeaturePlacedOrRemoved();
    f.other(1).feature = 0;
    adjacent.OnFeaturePlacedOrRemoved(0);
    check(any->IsMet() && type.IsMet() && tag.IsMet() && adjacent.IsMet(), "direct refresh handlers");
    f.args.feature = 1;
    check(type.Initialize(f.params) && adjacent.Initialize(f.params) &&
          type.TestPlot(f.p) == GameEffects::RequirementState::NeverMet && adjacent.TestPlot(f.p) == GameEffects::RequirementState::NeverMet,
          "natural wonder missing");
    f.plot.feature = 1;
    f.other(2).feature = 1;
    check(type.TestPlot(f.p) == GameEffects::RequirementState::Met && adjacent.TestAdjacentPlot(f.p, f.neighbor(2)) == GameEffects::RequirementState::Met,
          "natural wonder match is mutable met");
    any.reset();
    f.signals.feature_removed.Emit(f.p, 1);
}

void resources() {
    Fixture f;
    f.game.allocation = {0};
    f.game.lists.ever_alive = {0};
    f.sight.Initialize(16, 12, true, false);
    f.args.resources = {1, 0, 1};
    f.args.resource_class = "bonus";
    f.args.tag = "WOODS";
    f.tags.hash_types.push_back({400, 0});
    f.params.context = std::make_shared<ModifierObject>(2);
    f.data.player = [&](const Object& obj) { return obj == f.params.context ? 0 : -1; };
    auto type = std::make_shared<GameEffects::Requirements::PlotResourceTypeMatches>(f.data);
    auto cls = std::make_shared<GameEffects::Requirements::PlotResourceClassTypeMatches>(f.data);
    auto any = std::make_shared<GameEffects::Requirements::PlotHasAnyResource>(f.data);
    GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches adjacent(f.data);
    GameEffects::Requirements::PlotResourceVisible visible(f.data);
    GameEffects::Requirements::PlotResourceTagMatches tag(f.data);
    Simulation::Test::CheckFreshRequirement(tag);
    check(type->Initialize(f.params) && cls->Initialize(f.params) && any->Initialize(f.params) &&
          visible.Initialize(f.params) && tag.Initialize(f.params) && adjacent.Initialize(f.params),
          "resource subscriptions");
    check(type->TestPlot(nullptr) == GameEffects::RequirementState::NeverMet && type->GetState() == GameEffects::RequirementState::NeverMet &&
          cls->TestPlot(f.p) == GameEffects::RequirementState::NotMet && any->TestPlot(nullptr) == GameEffects::RequirementState::NotMet &&
          visible.TestPlot(f.p) == GameEffects::RequirementState::NotMet && tag.TestPlot(f.p) == GameEffects::RequirementState::NotMet &&
          adjacent.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::NotMet, "empty resource states");
    f.plot.resource = 0;
    f.other(0).resource = 0;
    f.defs.resources[0].tech = 2;
    f.signals.resource_harvested.Emit(f.map.EditAdjacentPlot(f.p->location, 0), 0);
    check(adjacent.IsMet() && !type->IsMet() && !cls->IsMet(), "only adjacency rescans distant harvest");
    f.signals.resource_harvested.Emit(f.map.EditPlotFromDelta(f.p->location, 0, 0), 0);
    check(type->IsMet() && cls->IsMet() && tag.TestPlot(f.p) == GameEffects::RequirementState::Met && !tag.IsMet() && !any->IsMet(),
          "raw resource tests ignore visibility and the tag test has no harvest subscription");
    f.plot.owner = -1;
    f.signals.plot_annexed.Emit(0, &f.city, f.p, f.city.key);
    check(any->IsMet(), "unowned plot exposes its resource");
    f.plot.owner = 0;
    any->OnResourceChanged(f.p);
    check(!any->IsMet(), "new owner lacks the resource technology");
    f.viewer.unlocked[0] = true;
    f.signals.player_resources_plot_visibility_changed.Emit(&f.game.players[0], f.plot.resource, f.neighbor(0));
    check(!any->IsMet(), "owner visibility filtered by subject index");
    f.signals.player_resources_plot_visibility_changed.Emit(&f.game.players[0], f.plot.resource, f.p);
    check(any->IsMet() && !visible.IsMet(), "owner sees resource but context has no recorded reveal");
    check(f.sight.SetRevealedResourceType(0, f.p->index, 1), "write live resource layer");
    f.signals.tile_resource_visibility_changed.Emit(&f.game.players[1], f.plot.resource);
    check(!visible.IsMet(), "other player's reveal ignored");
    f.signals.tile_resource_visibility_changed.Emit(&f.game.players[0], f.plot.resource);
    check(visible.IsMet(), "context sees a revealed resource even if it differs from the map");
    check(f.sight.SetRevealedResourceType(0, f.p->index, -1), "clear recorded resource");
    visible.OnTileResourceVisiblityChanged(0);
    check(!visible.IsMet(), "removed reveal");
    f.plot.resource = 1;
    f.other(0).resource = -1;
    adjacent.OnResourceHarvested();
    cls->OnResourceChangedConst(f.p);
    type->OnResourceChangedConst(f.p);
    check(!adjacent.IsMet() && !cls->IsMet() && type->IsMet() && tag.TestPlot(f.p) == GameEffects::RequirementState::NotMet,
          "all configured resource types and exact class names");
    f.plot.resource = -1;
    any->OnResourceChangedConst(f.p);
    f.signals.resource_harvested.Emit(f.map.EditPlotFromDelta(f.p->location, 0, 0), 0);
    check(!any->IsMet() && type->GetState() == GameEffects::RequirementState::NeverMet, "resource disappears");
    f.mobile = true;
    f.args.resources.clear();
    check(type->Initialize(f.params) && type->TestPlot(f.p) == GameEffects::RequirementState::NeverMet && type->Test() == GameEffects::RequirementState::NotMet,
          "mobile subject converts permanent miss");
    any.reset();
    check(f.signals.player_resources_plot_visibility_changed.Empty() && f.signals.plot_annexed.Empty(), "release weak callbacks");
}

void improvements() {
    Fixture f;
    f.args.improvement = 1;
    f.builder.definitions.resize(2);
    f.data.player = [&](const Object& obj) { return obj == f.params.subject ? 0 : -1; };
    GameEffects::Requirements::PlotHasAnyImprovement any(f.data);
    GameEffects::Requirements::PlotImprovementTypeMatches type(f.data);
    GameEffects::Requirements::PlotAdjacentImprovementTypeMatches adjacent(f.data);
    f.data.has_plot = [](const Object&) { return false; };
    check(!type.Initialize(f.params) && type.Test() == GameEffects::RequirementState::NeverMet, "no plot interface");
    f.data.has_plot = {};
    bool queried = false;
    f.data.fixed_location = [&](const Object&) { queried = true; return !f.mobile; };
    check(type.Initialize(f.params) && queried && any.Initialize(f.params) && adjacent.Initialize(f.params) &&
          any.TestPlot(nullptr) == GameEffects::RequirementState::NotMet && type.Test() == GameEffects::RequirementState::NotMet &&
          adjacent.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::NotMet, "improvement initialization");
    f.plot.improvement = 1;
    f.signals.improvement_constructed.Emit(f.neighbor(1), GameCore::ImprovementInitializationParameters(1));
    check(!type.IsMet() && !any.IsMet(), "unrelated construction");
    f.signals.improvement_constructed.Emit(f.p, GameCore::ImprovementInitializationParameters(1));
    check(type.IsMet() && any.IsMet() && !adjacent.IsMet(), "center excluded by default range");
    f.other(0).improvement = 1;
    f.signals.improvement_constructed.Emit(f.neighbor(0), GameCore::ImprovementInitializationParameters(1));
    check(adjacent.IsMet(), "matching nearby construction");
    f.other(0).pillaged = f.plot.pillaged = true;
    f.signals.improvement_pillaged.Emit(f.p, 1);
    check(!type.IsMet() && any.IsMet() && !adjacent.IsMet(), "pillaged improvement still exists");
    f.other(0).pillaged = f.plot.pillaged = false;
    f.signals.improvement_repaired.Emit(f.p, 1);
    check(type.IsMet() && any.IsMet() && adjacent.IsMet(), "repair dispatch");
    f.other(0).improvement = f.plot.improvement = -1;
    f.signals.improvement_destroyed.Emit(f.p, 0, 1, false);
    check(!type.IsMet() && !any.IsMet() && adjacent.IsMet(), "adjacent destroy filters on player argument");
    f.signals.improvement_destroyed.Emit(f.neighbor(0), 1, 0, false);
    check(!adjacent.IsMet(), "matching player argument invalidates adjacency");
    f.builder.definitions[1].trait = 12;
    check(type.Test() == GameEffects::RequirementState::NeverMet, "trait unavailable");
    GameEffects::Objects::PlotYields preview(f.cities, f.p->index, &f.city, 1);
    f.data.plot_yields = [&](const Object&) { return &preview; };
    check(int(preview.GetPlotYields().GetImprovementOverride()) == 1 && type.Test() == GameEffects::RequirementState::Met, "yield preview overrides missing type");
    GameEffects::Objects::PlotYields other_preview(f.cities, f.p->index, &f.city, 0);
    f.data.plot_yields = [&](const Object&) { return &other_preview; };
    f.plot.improvement = 1;
    type.OnImprovementConstructedOrDestroyed(f.p);
    any.OnImprovementConstructedOrDestroyed(f.p);
    f.other(0).improvement = 1;
    adjacent.OnImprovementConstructedOrDestroyed(1);
    check(type.IsMet() && any.IsMet() && adjacent.IsMet(), "other preview type falls back to live tile");
    f.current = nullptr;
    check(type.Test() == GameEffects::RequirementState::NotMet, "plot interface without a plot");
    f.mobile = true;
    check(type.Initialize(f.params), "bind unit moves");
    f.current = f.p;
    f.moved.Emit();
    check(type.IsMet(), "unit moved onto improvement");
}

void improved_resources() {
    Fixture f;
    f.args.resource_class = "bonus";
    f.params.context = std::make_shared<ModifierObject>(0);
    f.data.player = [&](const Object& obj) { return obj == f.params.context ? 0 : -1; };
    f.builder.definitions.resize(1);
    f.builder.definitions[0].resources = {{-1}, {1}};
    auto leaf = std::make_shared<GameEffects::Requirements::PlotImprovedResourceClassTypeMatches>(f.data);
    check(leaf->Initialize(f.params) && leaf->TestPlot(nullptr) == GameEffects::RequirementState::NotMet, "missing resource");
    f.plot.resource = f.plot.improvement = 0;
    check(leaf->TestPlot(f.p) == GameEffects::RequirementState::NotMet, "incompatible improvement");
    f.builder.definitions[0].resources.push_back({0});
    f.signals.improvement_constructed.Emit(f.p, GameCore::ImprovementInitializationParameters(0));
    check(leaf->IsMet(), "matching resource and improvement");
    f.plot.pillaged = true;
    f.signals.improvement_pillaged.Emit(f.p, 0);
    check(!leaf->IsMet(), "pillaged");
    f.plot.pillaged = false;
    f.signals.improvement_repaired.Emit(f.p, 0);
    check(leaf->IsMet(), "repaired");
    f.defs.resources[0].tech = 2;
    f.signals.tile_resource_visibility_changed.Emit(&f.game.players[1], f.plot.resource);
    check(leaf->IsMet(), "unrelated visibility change");
    f.signals.tile_resource_visibility_changed.Emit(&f.game.players[0], f.plot.resource);
    check(!leaf->IsMet(), "owner lacks resource visibility");
    f.viewer.unlocked[0] = true;
    leaf->OnTileResourceVisiblityChanged(0);
    check(leaf->IsMet(), "visibility restored");
    f.plot.owner = -1;
    leaf->OnResourceChangedConst(f.p);
    check(!leaf->IsMet(), "no owner");
    f.plot.owner = 0;
    leaf->OnImprovementConstructedOrDestroyed(f.p);
    check(leaf->IsMet(), "owner restored");
    f.plot.improvement = -1;
    f.signals.improvement_destroyed.Emit(f.p, 1, 0, false);
    check(!leaf->IsMet(), "improvement removed");
    f.plot.improvement = 0;
    f.plot.resource = 1;
    f.signals.resource_harvested.Emit(f.map.EditPlotFromDelta(f.p->location, 0, 0), 0);
    check(!leaf->IsMet(), "visible resource has another class");
}

void districts() {
    Fixture f;
    GameCore::Rules::Districts::Shared::Instance rules;
    rules.replaces[2] = {1};
    f.data.district_rules = &rules;
    f.tags.hash_types.push_back({302, 0});
    Simulation::DistrictConstruction::Placed placed(f.yields, *f.p, 0);
    auto& d = placed.work;
    d.SetLocation(f.map, 6, 6);
    d.SetType(2);
    placed.damage.garrison_max = 100;
    GameEffects::ObjectPool pool;
    GameEffects::Instance effects(pool);
    auto subject = std::make_shared<GameEffects::Objects::PlotYields>(f.cities, f.p->index, &f.city, -1);
    GameEffects::Requirements::PlotDistrictIsDefended defended;
    check(defended.Initialize({effects, std::make_shared<GameEffects::SimpleRequirementDefinition>(), {}, subject}),
          "district subject");
    GameEffects::Requirements::PlotDistrictTypeMatches type(f.data);
    GameEffects::Requirements::PlotDistrictTagMatches tag(f.data);
    GameEffects::Requirements::PlotDistrictIsFunctioning functioning(f.data);
    GameEffects::Requirements::PlotHasAnyDistrict any(f.data);
    check(!type.Initialize(f.params) && !tag.Initialize(f.params) &&
          defended.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "missing district arguments and no live district");
    f.args.district = 1;
    f.args.tag = "WOODS";
    check(type.Initialize(f.params) && tag.Initialize(f.params) && functioning.Initialize(f.params) &&
          any.Initialize(f.params) && !type.IsMet() && !any.IsMet(), "district registration");
    f.plot.district = &placed.state;
    check(type.TestPlot(f.p) == GameEffects::RequirementState::NotMet && functioning.TestPlot(f.p) == GameEffects::RequirementState::NotMet &&
          any.TestPlot(f.p) == GameEffects::RequirementState::NotMet && tag.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "incomplete district");
    placed.damage.city_center = true;
    check(defended.TestPlot(f.p) == GameEffects::RequirementState::Met, "city center defensibility");
    placed.damage.city_center = false;
    placed.state.complete = true;
    f.data.district_constructed.Emit(d);
    check(type.IsMet() && tag.IsMet() && any.IsMet() && functioning.IsMet() &&
          defended.TestPlot(f.p) == GameEffects::RequirementState::Met, "active replacement with garrison and matching tag");
    f.args.exact_match = true;
    GameEffects::Requirements::PlotDistrictTypeMatches exact(f.data);
    check(exact.Initialize(f.params) && !exact.IsMet(), "exact type excludes replacement");
    f.args.exact_match = false;
    f.args.must_be_functioning = false;
    GameEffects::Requirements::PlotHasAnyDistrict active(f.data);
    GameEffects::Requirements::PlotDistrictTypeMatches active_type(f.data);
    check(active.Initialize(f.params) && active_type.Initialize(f.params), "active-only arguments");
    placed.state.pillaged = true;
    f.data.district_pillaged.Emit(d);
    check(!type.IsMet() && tag.IsMet() && !any.IsMet() && !functioning.IsMet() &&
          active.IsMet() && active_type.IsMet() && defended.TestPlot(f.p) == GameEffects::RequirementState::NotMet,
          "pillaged district with and without functioning filter");
    f.data.district_tag_functioning = true;
    check(tag.Initialize(f.params) && !tag.IsMet(), "nonzero native tag flag");
    placed.state.pillaged = false;
    f.data.district_repaired.Emit(d);
    check(type.IsMet() && any.IsMet() && tag.IsMet() && functioning.IsMet(), "repair dispatch");
    f.defs.districts[2].internal_only = true;
    check(any.TestPlot(f.p) == GameEffects::RequirementState::NotMet && functioning.TestPlot(f.p) == GameEffects::RequirementState::NotMet &&
          type.TestPlot(f.p) == GameEffects::RequirementState::Met && tag.TestPlot(f.p) == GameEffects::RequirementState::Met, "internal-only filter is requirement-specific");
    f.defs.districts[2].internal_only = false;
    d.SetLocation(f.map, -10, 6);
    d.MarkForDelete();
    f.data.district_destroyed.Emit(d);
    check(!any.IsMet() && type.IsMet() && tag.IsMet() && functioning.IsMet(),
          "wrapped location matches the plot index but differs in raw coordinates");
    f.data.location = [&](const Object&) { return Simulation::PlotCoord{-10, 6}; };
    type.OnDistrictUpdated(d);
    tag.OnDistrictUpdated(d);
    functioning.OnDistrictUpdated(d);
    any.OnDistrictUpdated(d);
    check(!type.IsMet() && !tag.IsMet() && !functioning.IsMet() && !any.IsMet(),
          "marked district stays visible to subscribers but is inactive");
}

void adjacent_districts() {
    Fixture f;
    f.args.district = 1;
    f.defs.districts[1].replaced_by = {2};
    GameEffects::Requirements::PlotAdjacentDistrictTypeMatches leaf(f.data);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "no district");
    Simulation::PlotYield::DistrictState state{2, true};
    Simulation::DistrictWork work{state, f.neighbor(0)->index};
    f.other(0).district = &state;
    f.signals.district_constructed.Emit(&work, true);
    check(!leaf.IsMet() && leaf.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::Met,
          "replacement matches adjacency but construction filters by exact type");
    state.type = 1;
    f.signals.district_constructed.Emit(&work, true);
    check(leaf.IsMet(), "exact event invalidates");
    state.pillaged = true;
    f.signals.district_pillaged.Emit(&work);
    check(leaf.IsMet() && leaf.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::NotMet,
          "pillaged district fails without a pillage subscription");
    state.pillaged = false;
    state.complete = false;
    f.signals.district_destroyed.Emit(&work);
    check(!leaf.IsMet(), "incomplete district on destruction");
}

void building_sites() {
    Fixture f;
    GameEffects::Requirements::PlotAdjacentBuildingTypeMatches building(f.data);
    GameEffects::Requirements::PlotAdjacentToWonder wonder(f.data);
    check(!building.Initialize(f.params), "missing building");
    f.args.building = 0;
    f.world.definitions[0] = {};
    f.data.city_owner = [](const Object&) { return 0; };
    check(building.Initialize(f.params) && wonder.Initialize(f.params) &&
          building.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::NotMet &&
          wonder.TestAdjacentPlot(f.p, nullptr) == GameEffects::RequirementState::NeverMet, "no building or wonder");
    auto& tile = f.other(0);
    tile.owner = 0;
    tile.city_id = 42;
    tile.wonder = 0;
    Simulation::PlotYield::DistrictState state{3, true};
    tile.district = &state;
    auto& record = f.city.buildings.entries.at(0);
    record.location = f.neighbor(0)->index;
    f.signals.building_constructed.Emit(&f.city, 1, 0, true);
    check(!building.IsMet() && !wonder.IsMet(), "unrelated building");
    GameCore::City::Instance foreign{{1, 77}, f.grants.State(1).religion};
    f.signals.building_constructed.Emit(&foreign, 0, 0, true);
    check(building.IsMet() && !wonder.IsMet(), "only wonder events require the same owner");
    wonder.OnBuildingConstructed(&f.city, GameCore::BuildingTypes(0));
    check(wonder.IsMet() && building.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::Met,
          "completed wonder at owned site");
    tile.owner = 1;
    check(wonder.TestAdjacentPlot(f.p, f.neighbor(0)) == GameEffects::RequirementState::NotMet, "neighbor owner differs");
    tile.owner = 0;
    record.pillaged = true;
    f.signals.building_pillage_changed.Emit(&f.city, 0, true);
    check(!building.IsMet() && wonder.IsMet(), "building pillage and district pillage are distinct");
    state.pillaged = true;
    wonder.OnBuildingPillageChanged(&f.city, GameCore::BuildingTypes(0));
    check(!wonder.IsMet(), "district pillaged");
    state.pillaged = record.pillaged = false;
    f.signals.building_constructed.Emit(&f.city, 0, 0, true);
    check(building.IsMet() && wonder.IsMet(), "restored building");
    record.location = f.p->index;
    building.OnBuildingChanged(0);
    check(!building.IsMet(), "building moved to center");
    record.location = -1;
    f.signals.building_destroyed.Emit(&f.city, 0, 0, false);
    wonder.OnBuildingDestroyed(&f.city, GameCore::BuildingTypes(0));
    check(!wonder.IsMet(), "destroyed wonder");
}

void wonder_era() {
    Fixture f;
    f.config.eras = {{100, 1}, {101, 0}, {102, 2}};
    f.args.earliest_era = 1; // Ancient
    f.args.latest_era = 0;   // Classical
    Simulation::BuildingDefinition buildings[2];
    f.data.buildings = buildings;
    f.world.definitions[1] = {};
    f.data.city_owner = [](const Object&) { return 3; };
    GameEffects::RequirementSystem system;
    f.factory<GameEffects::Requirements::PlotWonderEra>(system, "REQUIREMENT_PLOT_WONDER_IS_ERA");
    {
        GameEffects::Requirements::PlotWonderEra leaf(f.data);
        check(leaf.Initialize(f.params) && leaf.PlotRequirement_OnInitialize(f.params) &&
              leaf.TestPlot(nullptr) == GameEffects::RequirementState::NeverMet && leaf.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "no plot or wonder");
        f.plot.wonder = 9;
        check(leaf.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "unresolved building");
        f.plot.wonder = 1;
        auto& row = buildings[1];
        check(leaf.TestPlot(f.p) == GameEffects::RequirementState::NotMet, "no prerequisite era");
        row.tech_era = 1;
        f.data.building_constructed.Emit(2, 1);
        f.data.building_destroyed.Emit(3, 0);
        check(!leaf.IsMet(), "foreign wonder and ordinary building ignored");
        f.data.building_constructed.Emit(3, 1);
        check(leaf.IsMet(), "inclusive ancient technology");
        row.civic_era = 2;
        f.data.building_pillage.Emit(3, 1);
        check(!leaf.IsMet(), "later civic overrides technology");
        row.tech_era = 2;
        row.civic_era = 0;
        f.data.building_destroyed.Emit(3, 1);
        check(leaf.IsMet(), "inclusive classical civic overrides technology");
        row.civic_era = -1;
        leaf.OnBuildingConstructed(3, 1);
        check(!leaf.IsMet(), "direct construction");
        row.tech_era = 0;
        leaf.OnBuildingPillageChanged(3, 1);
        check(leaf.IsMet(), "direct pillage");
        f.plot.wonder = -1;
        leaf.OnBuildingDestroyed(3, 1);
        check(!leaf.IsMet(), "direct destruction");
        f.plot.wonder = 1;
        f.args.earliest_era = 2;
        f.args.latest_era = -1;
        check(leaf.Initialize(f.params) && !leaf.IsMet(), "below lower bound");
        row.tech_era = 2;
        check(leaf.TestPlot(f.p) == GameEffects::RequirementState::Met, "open upper bound");
        f.args.earliest_era = -1;
        auto def = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        def->inverse = true;
        f.params.definition = def;
        check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.TestPlot(f.p) == GameEffects::RequirementState::Met,
              "inverse applies outside plot test");
    }
    check(f.data.building_constructed.Empty() && f.data.building_destroyed.Empty() &&
          f.data.building_pillage.Empty(), "release building handlers");
}

void test_constructors() {
    Fixture f;
    using Simulation::Test::CheckFreshRequirement;
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentToRiver(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotIsCoast(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotIsFreshWater(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotIsHills(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotIsImpassable(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotIsMountain(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotIsOwnerCapitalContinent(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotTerrainClassMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotTerrainTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotImprovedResourceClassTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotDistrictTagMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotResourceTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotResourceClassTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotFeatureTagMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentBuildingTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentFeatureTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentImprovementTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentToWonder(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotFeatureTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotHasAnyImprovement(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotImprovementTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotResourceVisible(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotAdjacentDistrictTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotDistrictIsFunctioning(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotDistrictTypeMatches(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotHasAnyDistrict(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotHasAnyFeature(f.data));
    CheckFreshRequirement(GameEffects::Requirements::PlotHasAnyResource(f.data));
}

} // namespace

int main() try {
    wonder_era();
    test_constructors();
    capital_distance();
    adjacent_rules();
    registered_plot_events();
    registration();
    physical();
    mobile_lake();
    terrain_types();
    adjacency();
    adjacent_lifetimes();
    subscription_lifetimes();
    features();
    resources();
    improvements();
    improved_resources();
    districts();
    adjacent_districts();
    building_sites();
    stock_plot_yields();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
