#include "c6/requirements/game_effects_requirements_plot_wonder_era.hpp"
#include "requirement_fixture.hpp"
#include "c6/plot_requirements.hpp"
#include "c6/requirements/game_effects_requirements_plot_near_capital.hpp"
#include "c6/requirements/game_effects_requirements_plot_improvement_tag_matches.hpp"
#include "c6/requirements/game_effects_requirements_plot_any_adjacent_resource.hpp"
#include "c6/requirements/game_effects_requirements_plot_adjacent_terrain_type_matches.hpp"
#include "c6/found_city_effects.hpp"
#include "c6/city_requirements.hpp"
#include "c6/district_placement.hpp"
#include "c6/requirement_system.hpp"
#include "c6/terrain.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::requirements;
using Plot = c6::Map::Plot;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : c6::test::ConstructionFixture {
    c6::visibility::Manager sight{game};
    c6::harvest::World harvest{builder, sight};
    c6::terrain::Builder terrain{harvest, world};
    c6::TagRepository tags{{"FOREST"}, {"WOODS"}, {{200,0}}, {{0,0}}};
    std::array<std::uint32_t, 3> hashes{10,20,30};
    PlotArguments args{};
    Parameters params{std::make_shared<Definition>(), {}, std::make_shared<ModifierObject>(1)};
    Signal<> moved;
    bool mobile = false;
    const Plot* current = p;
    PlotConditions data{terrain, {
        [&](const Object&) { return current; },
        [&](const Object&) { return mobile ? &moved : nullptr; },
        [&](const Object&) { return current ? current->index : -1; }},
        hashes, &tags, [&](const Parameters&) { return args; }};
    c6::research::PlayerTechs research{techs};
    Fixture() {
        techs.definitions.resize(3);
        techs.nodes = {{0}, {1}, {2}};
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
    void factory(c6::modifiers::RequirementSystem& system, std::string_view name) {
        check(T::GetTypeName() == name && data.Register(system, 55, name), "register type");
        const auto leaf = system.leaf_types.at(55).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "create typed requirement");
    }
};

void capital_distance() {
    Fixture f;
    CitySignals signals;
    f.data.city_signals = &signals;
    auto def = std::make_shared<Definition>();
    def->arguments = {{"MinDistance", "1.75"}, {"MaxDistance", "1"}};
    f.params.definition = def;
    PlotNearCapital missing(f.data);
    check(!missing.Initialize(f.params), "capital check needs player interface");
    f.data.player = [&](const Object& o) { return o == f.params.subject ? 0 : -1; };
    f.game.players[0].city_order = {42};
    f.city.identity.owner = 0;
    f.city.identity.capital = false;
    {
        c6::modifiers::RequirementSystem system;
        f.factory<PlotNearCapital>(system, "REQUIREMENT_PLOT_NEAR_CAPITAL");
        PlotNearCapital leaf(f.data);
        check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.TestPlot(nullptr) == NotMet,
              "no capital or plot");
        f.city.identity.capital = true;
        auto foreign = f.city.identity;
        foreign.owner = 1;
        signals.capital_changed.Emit(CityView{1, foreign});
        check(!leaf.IsMet() && leaf.TestPlot(f.p) == Met, "ignore foreign change and include both endpoints");
        signals.capital_changed.Emit(CityView{42, f.city.identity});
        check(leaf.IsMet() && leaf.TestPlot(f.city.GetPlot(f.map)) == NotMet, "minimum excludes center");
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
    auto terrain = std::make_shared<PlotAdjacentTerrainTypeMatches>(f.data);
    auto resource = std::make_shared<PlotAnyAdjacentResource>(f.data);
    auto tag = std::make_shared<PlotImprovementTagMatches>(f.data);
    check(terrain->Initialize(f.params) && resource->Initialize(f.params) && tag->Initialize(f.params),
          "subscribe to plot changes");
    auto* next = f.neighbor(0);
    f.other(0).terrain = 2;
    f.data.annexed.Emit(next);
    check(!terrain->IsMet() && terrain->TestAdjacentPlot(f.p, next) == Met, "ignore non-subject event");
    f.data.annexed.Emit(f.p);
    check(terrain->IsMet(), "refresh terrain");
    f.plot.resource = 0;
    f.other(0).resource = 1;
    f.other(0).owner = -1;
    check(resource->TestAdjacentPlot(f.p, nullptr) == NotMet && resource->TestAdjacentPlot(f.p, next) == NotMet,
          "unowned resource excluded");
    f.other(0).owner = 0;
    f.defs.resources[0].tech = 2;
    f.data.annexed.Emit(f.p);
    check(!resource->IsMet(), "visibility uses center resource");
    f.defs.resources[0].tech = -1;
    f.data.harvested.Emit(f.p);
    check(resource->IsMet(), "neighbor belongs to a player who sees center resource");
    f.other(0).resource = -1;
    f.data.owner_visibility.Emit(f.p);
    check(!resource->IsMet(), "missing neighbor resource");
    f.defs.improvements = {{200}};
    f.plot.improvement = 0;
    f.data.constructed.Emit(f.p, 0);
    check(tag->IsMet(), "improvement tag");
    f.plot.pillaged = true;
    f.data.destroyed.Emit(next, 0, 0);
    check(tag->IsMet() && tag->TestPlot(f.p) == NotMet, "pillaged and unrelated event");
    f.data.destroyed.Emit(f.p, 0, 0);
    check(!tag->IsMet(), "refresh subject on destruction");
}

void registration() {
    Fixture f;
    c6::modifiers::RequirementSystem s;
    f.factory<PlotAdjacentTerrainTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_TERRAIN_TYPE_MATCHES");
    f.factory<PlotAnyAdjacentResource>(s, "REQUIREMENT_PLOT_ANY_ADJACENT_RESOURCE");
    f.factory<PlotImprovementTagMatches>(s, "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES");
    f.factory<PlotAdjacentFeatureTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES");
    f.factory<PlotAdjacentToCoast>(s, "REQUIREMENT_PLOT_ADJACENT_TO_COAST");
    f.factory<PlotAdjacentToLake>(s, "REQUIREMENT_PLOT_ADJACENT_TO_LAKE");
    f.factory<PlotAdjacentToMountain>(s, "REQUIREMENT_PLOT_ADJACENT_TO_MOUNTAIN");
    f.factory<PlotAdjacentToNaturalWonder>(s, "REQUIREMENT_PLOT_ADJACENT_TO_NATURAL_WONDER");
    f.factory<PlotAdjacentToRiver>(s, "REQUIREMENT_PLOT_ADJACENT_TO_RIVER");
    f.factory<PlotFeatureTagMatches>(s, "REQUIREMENT_PLOT_FEATURE_TAG_MATCHES");
    f.factory<PlotFeatureTypeMatches>(s, "REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES");
    f.factory<PlotIsCoast>(s, "REQUIREMENT_PLOT_IS_COAST");
    f.factory<PlotIsCoastalLand>(s, "REQUIREMENT_PLOT_IS_COASTAL_LAND");
    f.factory<PlotIsFreshWater>(s, "REQUIREMENT_PLOT_IS_FRESH_WATER");
    f.factory<PlotIsHills>(s, "REQUIREMENT_PLOT_IS_HILLS");
    f.factory<PlotIsLake>(s, "REQUIREMENT_PLOT_IS_LAKE");
    f.factory<PlotIsOwnerCapitalContinent>(s, "REQUIREMENT_PLOT_IS_OWNER_CAPITAL_CONTINENT");
    f.factory<PlotTerrainClassMatches>(s, "REQUIREMENT_PLOT_TERRAIN_CLASS_MATCHES");
    f.factory<PlotTerrainTypeMatches>(s, "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES");
    f.factory<PlotHasAnyFeature>(s, "REQUIREMENT_PLOT_HAS_ANY_FEATURE");
    f.factory<PlotIsImpassable>(s, "REQUIREMENT_PLOT_IS_IMPASSABLE");
    f.factory<PlotIsMountain>(s, "REQUIREMENT_PLOT_IS_MOUNTAIN");
    f.factory<PlotAdjacentImprovementTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES");
    f.factory<PlotAdjacentResourceClassTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES");
    f.factory<PlotHasAnyImprovement>(s, "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT");
    f.factory<PlotImprovementTypeMatches>(s, "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES");
    f.factory<PlotResourceClassTypeMatches>(s, "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES");
    f.factory<PlotResourceTagMatches>(s, "REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES");
    f.factory<PlotResourceTypeMatches>(s, "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES");
    f.factory<PlotResourceVisible>(s, "REQUIREMENT_PLOT_RESOURCE_VISIBLE");
    f.factory<PlotHasAnyResource>(s, "REQUIREMENT_PLOT_HAS_ANY_RESOURCE");
    f.factory<PlotImprovedResourceClassTypeMatches>(s, "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES");
    f.args.building = 0;
    f.args.district = 1;
    f.args.tag = "WOODS";
    f.factory<PlotAdjacentBuildingTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_BUILDING_TYPE_MATCHES");
    f.factory<PlotAdjacentToWonder>(s, "REQUIREMENT_PLOT_ADJACENT_TO_WONDER");
    f.factory<PlotDistrictIsDefended>(s, "REQUIREMENT_PLOT_DISTRICT_IS_DEFENDED");
    f.factory<PlotAdjacentDistrictTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES");
    f.factory<PlotDistrictIsFunctioning>(s, "REQUIREMENT_PLOT_DISTRICT_IS_FUNCTIONING");
    f.factory<PlotDistrictTagMatches>(s, "REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES");
    f.factory<PlotDistrictTypeMatches>(s, "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES");
    f.factory<PlotHasAnyDistrict>(s, "REQUIREMENT_PLOT_HAS_ANY_DISTRICT");
    check(!f.data.Register(s, 55, "MISSING"), "unregistered name");
}

void physical() {
    Fixture f;
    PlotIsCoast coast(f.data);
    PlotIsLake lake(f.data);
    PlotIsCoastalLand land(f.data);
    PlotIsFreshWater fresh(f.data);
    PlotIsHills hills(f.data);
    PlotIsMountain mountain(f.data);
    PlotIsImpassable impassable(f.data);
    PlotIsOwnerCapitalContinent home(f.data);
    PlotAdjacentToRiver river(f.data);
    check(coast.TestPlot(nullptr) == NotMet && lake.TestPlot(nullptr) == NotMet &&
          hills.TestPlot(nullptr) == NotMet && mountain.TestPlot(nullptr) == NeverMet &&
          fresh.TestPlot(nullptr) == NeverMet && impassable.TestPlot(nullptr) == NeverMet,
          "different fixed and variable null states");
    check(mountain.TestPlot(f.p) == NeverMet && fresh.TestPlot(f.p) == NeverMet &&
          impassable.TestPlot(f.p) == NeverMet && hills.TestPlot(f.p) == NotMet &&
          river.TestPlot(f.p) == NeverMet, "empty land");
    f.terrain.edges[f.p->index].river_count = 1;
    f.defs.terrains[0].hills = true;
    check(fresh.TestPlot(f.p) == AlwaysMet && river.TestPlot(f.p) == AlwaysMet &&
          hills.TestPlot(f.p) == Met, "live river edges and hill definition");
    f.plot.impassable = true;
    f.plot.terrain = 2;
    check(impassable.TestPlot(f.p) == AlwaysMet && mountain.TestPlot(f.p) == AlwaysMet &&
          fresh.TestPlot(f.p) == NeverMet, "mountain and impassable");
    f.plot.terrain = 1;
    f.cities.plots[f.p->index].landmass = 4;
    f.cities.landmass_sizes[4] = 9;
    check(lake.TestPlot(f.p) == Met && coast.TestPlot(f.p) == Met, "shallow lake");
    f.cities.landmass_sizes[4] = 10;
    f.world.shallow_terrains.clear();
    check(lake.TestPlot(f.p) == NotMet && coast.TestPlot(f.p) == NotMet, "deep sea");
    f.plot.terrain = 0;
    auto& neighbor = f.cities.plots[f.neighbor(0)->index];
    neighbor.landmass = 4;
    neighbor.water = true;
    check(land.TestPlot(f.p) == Met, "default ocean minimum");
    f.cities.landmass_sizes[4] = 9;
    check(land.TestPlot(f.p) == NotMet, "small water body");
    f.plot.continent = 2;
    f.city.identity.capital = false;
    check(home.TestPlot(f.p) == Met, "owner with no capital");
    f.city.identity.capital = true;
    check(home.TestPlot(f.p) == NotMet, "capital elsewhere");
    f.plot.continent = 8;
    check(home.TestPlot(f.p) == Met, "home continent");
    f.plot.owner = -1;
    check(home.TestPlot(f.p) == NotMet, "unowned plot");
}

void terrain_types() {
    Fixture f;
    PlotTerrainClassMatches classes(f.data);
    PlotTerrainTypeMatches type(f.data);
    f.args.terrain = 0;
    f.args.terrain_class = 30;
    check(classes.PlotRequirement_OnInitialize(f.params) && type.PlotRequirement_OnInitialize(f.params) &&
          classes.TestPlot(f.p) == AlwaysMet && type.TestPlot(f.p) == AlwaysMet,
          "terrain index and second class hash");
    f.plot.terrain = -1;
    check(classes.TestPlot(f.p) == NeverMet && type.TestPlot(f.p) == NeverMet &&
          type.TestPlot(nullptr) == NeverMet && classes.TestPlot(nullptr) == NeverMet, "missing terrain");
    f.args = {};
    check(type.Initialize(f.params) && type.Test() == AlwaysMet, "missing index matches sentinel");
    f.plot.terrain = 0;
    check(classes.Initialize(f.params) && classes.Test() == NeverMet, "zero hash never matches");
    f.mobile = true;
    f.args.terrain_class = 10;
    check(classes.Initialize(f.params) && classes.Test() == Met, "mobile fixed result converted");
    f.current = f.neighbor(2);
    f.other(2).terrain = 1;
    f.moved.Emit();
    check(!classes.IsMet(), "mobile terrain refresh");
}

struct Probe final : AdjacentPlotRequirement {
    using AdjacentPlotRequirement::AdjacentPlotRequirement;
    std::vector<State> sequence{};
    int calls = 0;
    State TestAdjacentPlot(const Plot*, const Plot*) override {
        ++calls;
        return sequence.at((calls - 1) % sequence.size());
    }
    State run(const Plot* p, std::vector<State> states) {
        calls = 0;
        sequence = std::move(states);
        return TestPlot(p);
    }
};

void adjacency() {
    Fixture f;
    Probe probe(f.data);
    check(probe.AdjacentPlotRequirement_OnInitialize(f.params) &&
          probe.PlotRequirement_OnInitialize(f.params) && probe.TestPlot(nullptr) == NotMet, "range setup");
    check(probe.run(f.p, {AlwaysMet}) == AlwaysMet && probe.calls == 6 &&
          probe.run(f.p, {NeverMet}) == NeverMet && probe.calls == 6, "unanimous fixed states");
    check(probe.run(f.p, {AlwaysMet, NeverMet}) == Met && probe.calls == 2 &&
          probe.run(f.p, {NeverMet, NotMet}) == NotMet && probe.calls == 6 &&
          probe.run(f.p, {Met}) == Met && probe.calls == 1, "mixed states and early exit");
    f.args.min_range_q8 = (258 << 8) + 255;
    f.args.max_range_q8 = 2 << 8;
    check(probe.PlotRequirement_OnInitialize(f.params) &&
          probe.run(f.p, {NotMet}) == NotMet && probe.calls == 12, "Q8 floors and low byte range");
    f.args.min_range_q8 = -1;
    check(probe.PlotRequirement_OnInitialize(f.params) &&
          probe.run(f.p, {Met}) == NeverMet && probe.calls == 0, "empty annulus");
    f.args = {};
    PlotAdjacentToCoast coast(f.data);
    PlotAdjacentToLake lake(f.data);
    PlotAdjacentToMountain mountain(f.data);
    PlotAdjacentToNaturalWonder wonder(f.data);
    f.other(0).terrain = 1;
    f.cities.plots[f.neighbor(0)->index].landmass = 3;
    f.cities.landmass_sizes[3] = 2;
    f.other(1).terrain = 2;
    f.other(2).feature = 1;
    check(coast.TestAdjacentPlot(f.p, nullptr) == NeverMet &&
          coast.TestAdjacentPlot(f.p, f.neighbor(0)) == AlwaysMet &&
          lake.TestAdjacentPlot(f.p, f.neighbor(0)) == AlwaysMet &&
          mountain.TestAdjacentPlot(f.p, f.neighbor(1)) == AlwaysMet &&
          wonder.TestAdjacentPlot(f.p, f.neighbor(2)) == AlwaysMet &&
          wonder.TestPlot(f.p) == Met && coast.TestPlot(f.p) == Met, "neighbor predicates");
    f.mobile = true;
    check(coast.Initialize(f.params) && coast.TestAdjacentPlot(f.p, f.neighbor(0)) == Met &&
          coast.TestAdjacentPlot(f.p, f.neighbor(3)) == NotMet, "mobile predicate");
    check(probe.Initialize(f.params) && probe.run(f.p, {NotMet, AlwaysMet}) == Met &&
          probe.calls == 2 && probe.run(f.p, {NeverMet}) == NotMet && probe.calls == 6,
          "mobile scan stops on either met state");
}

void features() {
    Fixture f;
    f.args.feature = 0;
    f.args.tag = "WOODS";
    auto any = std::make_shared<PlotHasAnyFeature>(f.data);
    PlotFeatureTypeMatches type(f.data);
    PlotFeatureTagMatches tag(f.data);
    PlotAdjacentFeatureTypeMatches adjacent(f.data);
    check(any->Initialize(f.params) && any->PlotRequirement_OnInitialize(f.params) &&
          type.Initialize(f.params) && type.PlotRequirement_OnInitialize(f.params) &&
          tag.Initialize(f.params) && tag.PlotRequirement_OnInitialize(f.params) &&
          adjacent.Initialize(f.params) && adjacent.AdjacentPlotRequirement_OnInitialize(f.params),
          "feature subscriptions");
    check(any->TestPlot(nullptr) == NotMet && tag.TestPlot(f.p) == NotMet &&
          type.TestPlot(f.p) == NotMet && adjacent.TestAdjacentPlot(f.p, f.neighbor(0)) == NotMet,
          "mutable missing feature");
    f.plot.feature = 0;
    f.data.placed.Emit(f.neighbor(1), 2);
    check(!any->IsMet() && !type.IsMet() && tag.IsMet(), "tag rescans on every feature change");
    f.data.placed.Emit(f.p, 0);
    check(any->IsMet() && type.IsMet() && tag.IsMet() && !adjacent.IsMet(), "center match");
    f.other(1).feature = 0;
    f.data.placed.Emit(f.neighbor(1), 0);
    check(adjacent.IsMet(), "adjacent added");
    f.other(1).feature = -1;
    f.data.removed.Emit(f.neighbor(1), 0);
    check(!adjacent.IsMet(), "adjacent removed");
    f.plot.feature = -1;
    f.data.removed.Emit(f.p, 0);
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
          type.TestPlot(f.p) == NeverMet && adjacent.TestPlot(f.p) == NeverMet,
          "natural wonder missing");
    f.plot.feature = 1;
    f.other(2).feature = 1;
    check(type.TestPlot(f.p) == Met && adjacent.TestAdjacentPlot(f.p, f.neighbor(2)) == Met,
          "natural wonder match is mutable met");
    any.reset();
    f.data.removed.Emit(f.p, 1);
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
    auto type = std::make_shared<PlotResourceTypeMatches>(f.data);
    auto cls = std::make_shared<PlotResourceClassTypeMatches>(f.data);
    auto any = std::make_shared<PlotHasAnyResource>(f.data);
    PlotAdjacentResourceClassTypeMatches adjacent(f.data);
    PlotResourceVisible visible(f.data);
    PlotResourceTagMatches tag(f.data);
    check(type->Initialize(f.params) && cls->Initialize(f.params) && any->Initialize(f.params) &&
          visible.Initialize(f.params) && tag.Initialize(f.params) && adjacent.Initialize(f.params),
          "resource subscriptions");
    check(type->TestPlot(nullptr) == NeverMet && type->GetState() == NeverMet &&
          cls->TestPlot(f.p) == NotMet && any->TestPlot(nullptr) == NotMet &&
          visible.TestPlot(f.p) == NotMet && tag.TestPlot(f.p) == NotMet &&
          adjacent.TestAdjacentPlot(f.p, f.neighbor(0)) == NotMet, "empty resource states");
    f.plot.resource = 0;
    f.other(0).resource = 0;
    f.defs.resources[0].tech = 2;
    f.data.harvested.Emit(f.neighbor(0));
    check(adjacent.IsMet() && !type->IsMet() && !cls->IsMet(), "only adjacency rescans distant harvest");
    f.data.harvested.Emit(f.p);
    check(type->IsMet() && cls->IsMet() && tag.TestPlot(f.p) == Met && !tag.IsMet() && !any->IsMet(),
          "raw resource tests ignore visibility and the tag test has no harvest subscription");
    f.plot.owner = -1;
    f.data.annexed.Emit(f.p);
    check(any->IsMet(), "unowned plot exposes its resource");
    f.plot.owner = 0;
    any->OnResourceChanged(f.p);
    check(!any->IsMet(), "new owner lacks the resource technology");
    f.viewer.unlocked[0] = true;
    f.data.owner_visibility.Emit(f.neighbor(0));
    check(!any->IsMet(), "owner visibility filtered by subject index");
    f.data.owner_visibility.Emit(f.p);
    check(any->IsMet() && !visible.IsMet(), "owner sees resource but context has no recorded reveal");
    check(f.sight.SetRevealedResourceType(0, f.p->index, 1), "write live resource layer");
    f.data.tile_visibility.Emit(1);
    check(!visible.IsMet(), "other player's reveal ignored");
    f.data.tile_visibility.Emit(0);
    check(visible.IsMet(), "context sees a revealed resource even if it differs from the map");
    check(f.sight.SetRevealedResourceType(0, f.p->index, -1), "clear recorded resource");
    visible.OnTileResourceVisiblityChanged(0);
    check(!visible.IsMet(), "removed reveal");
    f.plot.resource = 1;
    f.other(0).resource = -1;
    adjacent.OnResourceHarvested();
    cls->OnResourceChangedConst(f.p);
    type->OnResourceChangedConst(f.p);
    check(!adjacent.IsMet() && !cls->IsMet() && type->IsMet() && tag.TestPlot(f.p) == NotMet,
          "all configured resource types and exact class names");
    f.plot.resource = -1;
    any->OnResourceChangedConst(f.p);
    f.data.harvested.Emit(f.p);
    check(!any->IsMet() && type->GetState() == NeverMet, "resource disappears");
    f.mobile = true;
    f.args.resources.clear();
    check(type->Initialize(f.params) && type->TestPlot(f.p) == NeverMet && type->Test() == NotMet,
          "mobile subject converts permanent miss");
    any.reset();
    check(f.data.owner_visibility.Empty() && f.data.annexed.Empty(), "release weak callbacks");
}

void improvements() {
    Fixture f;
    f.args.improvement = 1;
    f.builder.definitions.resize(2);
    f.data.player = [&](const Object& obj) { return obj == f.params.subject ? 0 : -1; };
    PlotHasAnyImprovement any(f.data);
    PlotImprovementTypeMatches type(f.data);
    PlotAdjacentImprovementTypeMatches adjacent(f.data);
    f.data.has_plot = [](const Object&) { return false; };
    check(!type.Initialize(f.params) && type.Test() == NeverMet, "no plot interface");
    f.data.has_plot = {};
    bool queried = false;
    f.data.fixed_location = [&](const Object&) { queried = true; return !f.mobile; };
    check(type.Initialize(f.params) && queried && any.Initialize(f.params) && adjacent.Initialize(f.params) &&
          any.TestPlot(nullptr) == NotMet && type.Test() == NotMet &&
          adjacent.TestAdjacentPlot(f.p, f.neighbor(0)) == NotMet, "improvement initialization");
    f.plot.improvement = 1;
    f.data.constructed.Emit(f.neighbor(1), 1);
    check(!type.IsMet() && !any.IsMet(), "unrelated construction");
    f.data.constructed.Emit(f.p, 1);
    check(type.IsMet() && any.IsMet() && !adjacent.IsMet(), "center excluded by default range");
    f.other(0).improvement = 1;
    f.data.constructed.Emit(f.neighbor(0), 1);
    check(adjacent.IsMet(), "matching nearby construction");
    f.other(0).pillaged = f.plot.pillaged = true;
    f.data.pillaged.Emit(f.p, 1);
    check(!type.IsMet() && any.IsMet() && !adjacent.IsMet(), "pillaged improvement still exists");
    f.other(0).pillaged = f.plot.pillaged = false;
    f.data.repaired.Emit(f.p, 1);
    check(type.IsMet() && any.IsMet() && adjacent.IsMet(), "repair dispatch");
    f.other(0).improvement = f.plot.improvement = -1;
    f.data.destroyed.Emit(f.p, 0, 1);
    check(!type.IsMet() && !any.IsMet() && adjacent.IsMet(), "adjacent destroy filters on player argument");
    f.data.destroyed.Emit(f.neighbor(0), 1, 0);
    check(!adjacent.IsMet(), "matching player argument invalidates adjacency");
    f.builder.definitions[1].trait = 12;
    check(type.Test() == NeverMet, "trait unavailable");
    c6::found_city::PlotYieldObject preview(f.cities, f.p->index, f.city.key, 1);
    f.data.plot_yields = [&](const Object&) { return &preview; };
    check(preview.GetImprovementOverride() == 1 && type.Test() == Met, "yield preview overrides missing type");
    preview.improvement = 0;
    f.plot.improvement = 1;
    type.OnImprovementConstructedOrDestroyed(f.p);
    any.OnImprovementConstructedOrDestroyed(f.p);
    f.other(0).improvement = 1;
    adjacent.OnImprovementConstructedOrDestroyed(1);
    check(type.IsMet() && any.IsMet() && adjacent.IsMet(), "other preview type falls back to live tile");
    f.current = nullptr;
    check(type.Test() == NotMet, "plot interface without a plot");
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
    auto leaf = std::make_shared<PlotImprovedResourceClassTypeMatches>(f.data);
    check(leaf->Initialize(f.params) && leaf->TestPlot(nullptr) == NotMet, "missing resource");
    f.plot.resource = f.plot.improvement = 0;
    check(leaf->TestPlot(f.p) == NotMet, "incompatible improvement");
    f.builder.definitions[0].resources.push_back({0});
    f.data.constructed.Emit(f.p, 0);
    check(leaf->IsMet(), "matching resource and improvement");
    f.plot.pillaged = true;
    f.data.pillaged.Emit(f.p, 0);
    check(!leaf->IsMet(), "pillaged");
    f.plot.pillaged = false;
    f.data.repaired.Emit(f.p, 0);
    check(leaf->IsMet(), "repaired");
    f.defs.resources[0].tech = 2;
    f.data.tile_visibility.Emit(1);
    check(leaf->IsMet(), "unrelated visibility change");
    f.data.tile_visibility.Emit(0);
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
    f.data.destroyed.Emit(f.p, 1, 0);
    check(!leaf->IsMet(), "improvement removed");
    f.plot.improvement = 0;
    f.plot.resource = 1;
    f.data.harvested.Emit(f.p);
    check(!leaf->IsMet(), "visible resource has another class");
}

void districts() {
    Fixture f;
    DistrictRules rules;
    rules.replaces[2] = {1};
    f.data.district_rules = &rules;
    f.tags.hash_types.push_back({302, 0});
    c6::district_placement::Placed placed(f.yields, *f.p, 0);
    auto& d = placed.work;
    d.SetLocation(f.map, 6, 6);
    d.SetType(2);
    placed.damage.garrison_max = 100;
    PlotDistrictIsDefended defended(f.data);
    PlotDistrictTypeMatches type(f.data);
    PlotDistrictTagMatches tag(f.data);
    PlotDistrictIsFunctioning functioning(f.data);
    PlotHasAnyDistrict any(f.data);
    check(!type.Initialize(f.params) && !tag.Initialize(f.params) &&
          defended.TestPlot(f.p) == NotMet, "missing district arguments and no live district");
    f.args.district = 1;
    f.args.tag = "WOODS";
    check(type.Initialize(f.params) && tag.Initialize(f.params) && functioning.Initialize(f.params) &&
          any.Initialize(f.params) && !type.IsMet() && !any.IsMet(), "district registration");
    f.plot.district = &placed.state;
    check(type.TestPlot(f.p) == NotMet && functioning.TestPlot(f.p) == NotMet &&
          any.TestPlot(f.p) == NotMet && tag.TestPlot(f.p) == NotMet, "incomplete district");
    placed.damage.city_center = true;
    check(defended.TestPlot(f.p) == Met, "city center defensibility");
    placed.damage.city_center = false;
    placed.state.complete = true;
    f.data.district_constructed.Emit(d);
    check(type.IsMet() && tag.IsMet() && any.IsMet() && functioning.IsMet() &&
          defended.TestPlot(f.p) == Met, "active replacement with garrison and matching tag");
    f.args.exact_match = true;
    PlotDistrictTypeMatches exact(f.data);
    check(exact.Initialize(f.params) && !exact.IsMet(), "exact type excludes replacement");
    f.args.exact_match = false;
    f.args.must_be_functioning = false;
    PlotHasAnyDistrict active(f.data);
    PlotDistrictTypeMatches active_type(f.data);
    check(active.Initialize(f.params) && active_type.Initialize(f.params), "active-only arguments");
    placed.state.pillaged = true;
    f.data.district_pillaged.Emit(d);
    check(!type.IsMet() && tag.IsMet() && !any.IsMet() && !functioning.IsMet() &&
          active.IsMet() && active_type.IsMet() && defended.TestPlot(f.p) == NotMet,
          "pillaged district with and without functioning filter");
    f.data.district_tag_functioning = true;
    check(tag.Initialize(f.params) && !tag.IsMet(), "nonzero native tag flag");
    placed.state.pillaged = false;
    f.data.district_repaired.Emit(d);
    check(type.IsMet() && any.IsMet() && tag.IsMet() && functioning.IsMet(), "repair dispatch");
    f.defs.districts[2].internal_only = true;
    check(any.TestPlot(f.p) == NotMet && functioning.TestPlot(f.p) == NotMet &&
          type.TestPlot(f.p) == Met && tag.TestPlot(f.p) == Met, "internal-only filter is requirement-specific");
    f.defs.districts[2].internal_only = false;
    d.SetLocation(f.map, -10, 6);
    d.MarkForDelete();
    f.data.district_destroyed.Emit(d);
    check(!any.IsMet() && type.IsMet() && tag.IsMet() && functioning.IsMet(),
          "wrapped location matches the plot index but differs in raw coordinates");
    f.data.location = [&](const Object&) { return c6::PlotCoord{-10, 6}; };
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
    PlotAdjacentDistrictTypeMatches leaf(f.data);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "no district");
    c6::plot_yield::DistrictState state{2, true};
    c6::DistrictWork work{state, f.neighbor(0)->index};
    f.other(0).district = &state;
    f.data.district_constructed.Emit(work);
    check(!leaf.IsMet() && leaf.TestAdjacentPlot(f.p, f.neighbor(0)) == Met,
          "replacement matches adjacency but construction filters by exact type");
    state.type = 1;
    leaf.OnDistrictBuiltOrDestroyed(work);
    check(leaf.IsMet(), "exact event invalidates");
    state.pillaged = true;
    f.data.district_pillaged.Emit(work);
    check(leaf.IsMet() && leaf.TestAdjacentPlot(f.p, f.neighbor(0)) == NotMet,
          "pillaged district fails without a pillage subscription");
    state.pillaged = false;
    state.complete = false;
    f.data.district_destroyed.Emit(work);
    check(!leaf.IsMet(), "incomplete district on destruction");
}

void building_sites() {
    Fixture f;
    PlotAdjacentBuildingTypeMatches building(f.data);
    PlotAdjacentToWonder wonder(f.data);
    check(!building.Initialize(f.params), "missing building");
    f.args.building = 0;
    f.world.definitions[0] = {};
    f.data.city_owner = [](const Object&) { return 0; };
    check(building.Initialize(f.params) && wonder.Initialize(f.params) &&
          building.TestAdjacentPlot(f.p, f.neighbor(0)) == NotMet &&
          wonder.TestAdjacentPlot(f.p, nullptr) == NeverMet, "no building or wonder");
    auto& tile = f.other(0);
    tile.owner = 0;
    tile.city_id = 42;
    tile.wonder = 0;
    c6::plot_yield::DistrictState state{3, true};
    tile.district = &state;
    auto& record = f.city.buildings.entries.at(0);
    record.location = f.neighbor(0)->index;
    f.data.building_constructed.Emit(0, 1);
    check(!building.IsMet() && !wonder.IsMet(), "unrelated building");
    f.data.building_constructed.Emit(1, 0);
    check(building.IsMet() && !wonder.IsMet(), "only wonder events require the same owner");
    wonder.OnBuildingConstructed(0, 0);
    check(wonder.IsMet() && building.TestAdjacentPlot(f.p, f.neighbor(0)) == Met,
          "completed wonder at owned site");
    tile.owner = 1;
    check(wonder.TestAdjacentPlot(f.p, f.neighbor(0)) == NotMet, "neighbor owner differs");
    tile.owner = 0;
    record.pillaged = true;
    f.data.building_pillage.Emit(0, 0);
    check(!building.IsMet() && wonder.IsMet(), "building pillage and district pillage are distinct");
    state.pillaged = true;
    wonder.OnBuildingPillageChanged(0, 0);
    check(!wonder.IsMet(), "district pillaged");
    state.pillaged = record.pillaged = false;
    f.data.building_constructed.Emit(0, 0);
    check(building.IsMet() && wonder.IsMet(), "restored building");
    record.location = f.p->index;
    building.OnBuildingChanged(0);
    check(!building.IsMet(), "building moved to center");
    record.location = -1;
    f.data.building_destroyed.Emit(0, 0);
    wonder.OnBuildingDestroyed(0, 0);
    check(!wonder.IsMet(), "destroyed wonder");
}

void wonder_era() {
    Fixture f;
    f.config.eras = {{100, 1}, {101, 0}, {102, 2}};
    f.args.earliest_era = 1; // Ancient
    f.args.latest_era = 0;   // Classical
    c6::BuildingDefinition buildings[2];
    f.data.buildings = buildings;
    f.world.definitions[1] = {};
    f.data.city_owner = [](const Object&) { return 3; };
    c6::modifiers::RequirementSystem system;
    f.factory<PlotWonderEra>(system, "REQUIREMENT_PLOT_WONDER_IS_ERA");
    {
        PlotWonderEra leaf(f.data);
        check(leaf.Initialize(f.params) && leaf.PlotRequirement_OnInitialize(f.params) &&
              leaf.TestPlot(nullptr) == NeverMet && leaf.TestPlot(f.p) == NotMet, "no plot or wonder");
        f.plot.wonder = 9;
        check(leaf.TestPlot(f.p) == NotMet, "unresolved building");
        f.plot.wonder = 1;
        auto& row = buildings[1];
        check(leaf.TestPlot(f.p) == NotMet, "no prerequisite era");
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
        check(leaf.TestPlot(f.p) == Met, "open upper bound");
        f.args.earliest_era = -1;
        auto def = std::make_shared<Definition>();
        def->inverse = true;
        f.params.definition = def;
        check(leaf.Initialize(f.params) && !leaf.IsMet() && leaf.TestPlot(f.p) == Met,
              "inverse applies outside plot test");
    }
    check(f.data.building_constructed.Empty() && f.data.building_destroyed.Empty() &&
          f.data.building_pillage.Empty(), "release building handlers");
}

void test_constructors() {
    Fixture f;
    using c6::test::CheckFreshRequirement;
    CheckFreshRequirement(PlotImprovedResourceClassTypeMatches(f.data));
    CheckFreshRequirement(PlotDistrictTagMatches(f.data));
    CheckFreshRequirement(PlotResourceTypeMatches(f.data));
    CheckFreshRequirement(PlotResourceClassTypeMatches(f.data));
    CheckFreshRequirement(PlotFeatureTagMatches(f.data));
    CheckFreshRequirement(PlotAdjacentResourceClassTypeMatches(f.data));
    CheckFreshRequirement(PlotAdjacentBuildingTypeMatches(f.data));
    CheckFreshRequirement(PlotAdjacentFeatureTypeMatches(f.data));
    CheckFreshRequirement(PlotAdjacentImprovementTypeMatches(f.data));
    CheckFreshRequirement(PlotAdjacentToWonder(f.data));
    CheckFreshRequirement(PlotFeatureTypeMatches(f.data));
    CheckFreshRequirement(PlotHasAnyImprovement(f.data));
    CheckFreshRequirement(PlotImprovementTypeMatches(f.data));
    CheckFreshRequirement(PlotResourceVisible(f.data));
    CheckFreshRequirement(PlotAdjacentDistrictTypeMatches(f.data));
    CheckFreshRequirement(PlotDistrictIsFunctioning(f.data));
    CheckFreshRequirement(PlotDistrictTypeMatches(f.data));
    CheckFreshRequirement(PlotHasAnyDistrict(f.data));
    CheckFreshRequirement(PlotHasAnyFeature(f.data));
    CheckFreshRequirement(PlotHasAnyResource(f.data));
}

} // namespace

int main() try {
    wonder_era();
    test_constructors();
    capital_distance();
    adjacent_rules();
    registration();
    physical();
    terrain_types();
    adjacency();
    features();
    resources();
    improvements();
    improved_resources();
    districts();
    adjacent_districts();
    building_sites();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::AdjacentPlotRequirement
// XP2 test 0x2434f90
void test_0x2434f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434f90";
}
// XP2 test 0x2539b20
void test_0x2539b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2539b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentBuildingTypeMatches
// XP2 test 0x238a0d0
void test_0x238a0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a0d0";
}
// XP2 test 0x238a180
void test_0x238a180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a180";
}
// XP2 test 0x2389e70
void test_0x2389e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2389e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentDistrictTypeMatches
// XP2 test 0x23c4910
void test_0x23c4910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4910";
}
// XP2 test 0x23c4990
void test_0x23c4990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4990";
}
// XP2 test 0x23c4770
void test_0x23c4770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFeatureTypeMatches
// XP2 test 0x238a440
void test_0x238a440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a440";
}
// XP2 test 0x238a4c0
void test_0x238a4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a4c0";
}
// XP2 test 0x238a280
void test_0x238a280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentImprovementTypeMatches
// XP2 test 0x238b830
void test_0x238b830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238b830";
}
// XP2 test 0x238b900
void test_0x238b900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238b900";
}
// XP2 test 0x238b5a0
void test_0x238b5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238b5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches
// XP2 test 0x238bb40
void test_0x238bb40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238bb40";
}
// XP2 test 0x238bbb0
void test_0x238bbb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238bbb0";
}
// XP2 test 0x238b990
void test_0x238b990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238b990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToCoast
// XP2 test 0x2435380
void test_0x2435380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435380";
}
// XP2 test 0x253d4e0
void test_0x253d4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253d4e0";
}
// XP2 test 0x238bc60
void test_0x238bc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238bc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToLake
// XP2 test 0x24353a0
void test_0x24353a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24353a0";
}
// XP2 test 0x253dcd0
void test_0x253dcd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253dcd0";
}
// XP2 test 0x238bcc0
void test_0x238bcc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238bcc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToMountain
// XP2 test 0x24353c0
void test_0x24353c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24353c0";
}
// XP2 test 0x253e4c0
void test_0x253e4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253e4c0";
}
// XP2 test 0x238bd20
void test_0x238bd20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238bd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToNaturalWonder
// XP2 test 0x24353e0
void test_0x24353e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24353e0";
}
// XP2 test 0x253ecb0
void test_0x253ecb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253ecb0";
}
// XP2 test 0x238bd80
void test_0x238bd80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238bd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToRiver
// XP2 test 0x2435400
void test_0x2435400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435400";
}
// XP2 test 0x253fcb0
void test_0x253fcb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253fcb0";
}
// XP2 test 0x238c300
void test_0x238c300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToWonder
// XP2 test 0x238c540
void test_0x238c540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c540";
}
// XP2 test 0x238c5f0
void test_0x238c5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c5f0";
}
// XP2 test 0x238c360
void test_0x238c360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsDefended
// XP2 test 0x2435420
void test_0x2435420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435420";
}
// XP2 test 0x2541510
void test_0x2541510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2541510";
}
// XP2 test 0x238cbf0
void test_0x238cbf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238cbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsFunctioning
// XP2 test 0x23c5ed0
void test_0x23c5ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c5ed0";
}
// XP2 test 0x23c5fa0
void test_0x23c5fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c5fa0";
}
// XP2 test 0x23c5ca0
void test_0x23c5ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c5ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTagMatches
// XP2 test 0x23c6480
void test_0x23c6480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6480";
}
// XP2 test 0x23c6560
void test_0x23c6560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6560";
}
// XP2 test 0x23c60a0
void test_0x23c60a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c60a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTypeMatches
// XP2 test 0x23c6a60
void test_0x23c6a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6a60";
}
// XP2 test 0x23c6b30
void test_0x23c6b30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6b30";
}
// XP2 test 0x23c6690
void test_0x23c6690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTagMatches
// XP2 test 0x238ce70
void test_0x238ce70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238ce70";
}
// XP2 test 0x238cf00
void test_0x238cf00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238cf00";
}
// XP2 test 0x238cc60
void test_0x238cc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238cc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTypeMatches
// XP2 test 0x238d190
void test_0x238d190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238d190";
}
// XP2 test 0x238d210
void test_0x238d210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238d210";
}
// XP2 test 0x238cfa0
void test_0x238cfa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238cfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyDistrict
// XP2 test 0x23c6f10
void test_0x23c6f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6f10";
}
// XP2 test 0x23c6fe0
void test_0x23c6fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6fe0";
}
// XP2 test 0x23c6c50
void test_0x23c6c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c6c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyFeature
// XP2 test 0x23c7410
void test_0x23c7410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7410";
}
// XP2 test 0x23c7490
void test_0x23c7490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7490";
}
// XP2 test 0x23c7100
void test_0x23c7100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyImprovement
// XP2 test 0x238d4e0
void test_0x238d4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238d4e0";
}
// XP2 test 0x238d5b0
void test_0x238d5b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238d5b0";
}
// XP2 test 0x238d280
void test_0x238d280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238d280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyResource
// XP2 test 0x23c7970
void test_0x23c7970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7970";
}
// XP2 test 0x23c7a20
void test_0x23c7a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7a20";
}
// XP2 test 0x23c7540
void test_0x23c7540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovedResourceClassTypeMatches
// XP2 test 0x2641a90
void test_0x2641a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2641a90";
}
// XP2 test 0x2641bc0
void test_0x2641bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2641bc0";
}
// XP2 test 0x2641530
void test_0x2641530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2641530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovementTypeMatches
// XP2 test 0x238e1c0
void test_0x238e1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e1c0";
}
// XP2 test 0x238e2b0
void test_0x238e2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e2b0";
}
// XP2 test 0x238ddd0
void test_0x238ddd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238ddd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoast
// XP2 test 0x2435440
void test_0x2435440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435440";
}
// XP2 test 0x2545b80
void test_0x2545b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2545b80";
}
// XP2 test 0x238e6c0
void test_0x238e6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoastalLand
// XP2 test 0x2435460
void test_0x2435460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435460";
}
// XP2 test 0x2546360
void test_0x2546360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2546360";
}
// XP2 test 0x238e700
void test_0x238e700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsFreshWater
// XP2 test 0x2435480
void test_0x2435480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435480";
}
// XP2 test 0x2546b40
void test_0x2546b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2546b40";
}
// XP2 test 0x238e740
void test_0x238e740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsHills
// XP2 test 0x24354a0
void test_0x24354a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24354a0";
}
// XP2 test 0x2547320
void test_0x2547320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2547320";
}
// XP2 test 0x238e780
void test_0x238e780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsImpassable
// XP2 test 0x2437190
void test_0x2437190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437190";
}
// XP2 test 0x25d88f0
void test_0x25d88f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d88f0";
}
// XP2 test 0x23c7b60
void test_0x23c7b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsLake
// XP2 test 0x24354c0
void test_0x24354c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24354c0";
}
// XP2 test 0x2547b00
void test_0x2547b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2547b00";
}
// XP2 test 0x238e7c0
void test_0x238e7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsMountain
// XP2 test 0x24371b0
void test_0x24371b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24371b0";
}
// XP2 test 0x25d90d0
void test_0x25d90d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d90d0";
}
// XP2 test 0x23c7bb0
void test_0x23c7bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsOwnerCapitalContinent
// XP2 test 0x24354e0
void test_0x24354e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24354e0";
}
// XP2 test 0x25482e0
void test_0x25482e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25482e0";
}
// XP2 test 0x238e800
void test_0x238e800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238e800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceClassTypeMatches
// XP2 test 0x238f520
void test_0x238f520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238f520";
}
// XP2 test 0x238f590
void test_0x238f590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238f590";
}
// XP2 test 0x238f250
void test_0x238f250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238f250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTagMatches
// XP2 test 0x2435500
void test_0x2435500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435500";
}
// XP2 test 0x2435530
void test_0x2435530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435530";
}
// XP2 test 0x254a590
void test_0x254a590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x254a590";
}
// XP2 test 0x238f690
void test_0x238f690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238f690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTypeMatches
// XP2 test 0x238f820
void test_0x238f820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238f820";
}
// XP2 test 0x238f890
void test_0x238f890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238f890";
}
// XP2 test 0x238f810
void test_0x238f810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238f810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceVisible
// XP2 test 0x238fbf0
void test_0x238fbf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238fbf0";
}
// XP2 test 0x238fc50
void test_0x238fc50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238fc50";
}
// XP2 test 0x238fc80
void test_0x238fc80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238fc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainClassMatches
// XP2 test 0x2435550
void test_0x2435550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435550";
}
// XP2 test 0x254bdf0
void test_0x254bdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x254bdf0";
}
// XP2 test 0x238fe20
void test_0x238fe20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238fe20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainTypeMatches
// XP2 test 0x2435570
void test_0x2435570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435570";
}
// XP2 test 0x254c600
void test_0x254c600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x254c600";
}
// XP2 test 0x238ffc0
void test_0x238ffc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238ffc0";
}
#endif // XP2 scaffold
