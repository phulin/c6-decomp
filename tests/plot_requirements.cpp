#include "c6/plot_requirements.hpp"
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
    Fixture() {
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

void registration() {
    Fixture f;
    c6::modifiers::RequirementSystem s;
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
} // namespace

int main() try {
    registration();
    physical();
    terrain_types();
    adjacency();
    features();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
