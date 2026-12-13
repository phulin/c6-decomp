#include "c6/plot_unit_requirements.hpp"

#include "c6/district_placement.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/terrain.hpp"
#include "c6/unit_upgrade.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::requirements;
using Plot = c6::Map::Plot;
using c6::PlotCoord;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : c6::test::ConstructionFixture {
    c6::visibility::Manager sight{game};
    c6::harvest::World harvest{builder, sight};
    c6::terrain::Builder terrain{harvest, world};
    PlotArguments args{};
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    const Plot* context = neighbor(0);
    const Plot* subject = p;
    PlotUnit a{0,1,0x30004}, b{1,1,0x30004}, another{1,1,0x40004};
    Signal<> a_moves, b_moves;
    bool fixed = false;
    c6::diplomacy::DiplomaticRelations diplomacy{3};
    c6::diplomacy::PlayerDiplomacy players[3];
    int turn = 2;
    RelationQueries relations{diplomacy, turn, {}, [](int) { return true; }};
    PlotConditions data{terrain, {
        [&](const Object& obj) { return obj == params.context ? context : subject; },
        [&](const Object& obj) { return fixed ? nullptr : obj == params.context ? &a_moves : &b_moves; },
        [&](const Object& obj) {
            const auto* tile = obj == params.context ? context : subject;
            return tile ? tile->index : -1;
        }}};

    Fixture() {
        for (auto& tile : yields.plots) tile.terrain = 0;
        data.arguments = [&](const Parameters&) { return args; };
        data.unit = [&](const Object& obj) { return obj == params.context ? &a : &b; };
        data.player = [](const Object& obj) { return obj ? obj->instance_id : -1; };
        data.relations = &relations;
        args.district = 1;
        for (int i = 0; i != 3; ++i) {
            game.players[i].id = players[i].player = i;
            diplomacy.players[i] = &players[i];
        }
    }
    template<class T> void factory(c6::modifiers::RequirementSystem& system, std::string_view name) {
        check(T::GetTypeName() == name && data.Register(system, 33, name), "registered name");
        auto leaf = system.leaf_types.at(33).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "typed leaf");
    }
    void moved(const PlotUnit& unit) {
        data.unit_moved.Emit(unit, {2, 4}, {3, 4});
    }
};

void registration() {
    Fixture f;
    c6::modifiers::RequirementSystem s;
    f.factory<PlotAdjacentToOwner>(s, "REQUIREMENT_PLOT_ADJACENT_TO_OWNER");
    f.factory<PlotAdjacentToOwnerAtWar>(s, "REQUIREMENT_PLOT_ADJACENT_TO_OWNER_AT_WAR");
    f.factory<PlotAdjacentFriendlyTerritory>(s, "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_TERRITORY");
    f.factory<PlotUnitCityHasAnyDistrict>(s, "REQUIREMENT_PLOT_UNIT_CITY_HAS_ANY_DISTRICT");
    f.factory<PlotUnitCityHasDistrictSameOwner>(s, "REQUIREMENT_PLOT_UNIT_CITY_HAS_DISTRICT_SAME_OWNER");
    f.factory<PlotUnitEmbarked>(s, "REQUIREMENT_PLOT_UNIT_EMBARKED");
    check(f.data.unit_moved.Empty() && f.a_moves.Empty() && f.b_moves.Empty() &&
          f.relations.war.Empty() && f.relations.peace.Empty(), "released handlers");
}

void distance() {
    Fixture f;
    PlotAdjacentToOwner adjacent(f.data);
    check(adjacent.Initialize(f.params) && adjacent.Test() == Met, "adjacent mobile actors");
    f.context = f.p;
    f.a_moves.Emit();
    check(!adjacent.IsMet(), "zero distance below default minimum");
    f.subject = f.neighbor(0);
    f.b_moves.Emit();
    check(adjacent.IsMet(), "subject move");
    f.context = nullptr;
    check(adjacent.Test() == NotMet, "unplaced mobile actor");
    f.fixed = true;
    check(adjacent.Test() == NeverMet, "unplaced fixed actor");
    f.context = f.p;
    check(adjacent.Test() == AlwaysMet, "fixed success");
    f.args.min_range_q8 = 258 * 256;
    f.args.max_range_q8 = 260 * 256;
    check(adjacent.OnInitialize(f.params) && adjacent.Test() == NeverMet && f.a_moves.Empty(),
          "full signed range and detachment");
    f.data.has_plot = [&](const Object& obj) { return obj == f.params.context; };
    check(adjacent.Initialize(f.params) && adjacent.Test() == NeverMet, "missing plot interface");
}

void war_distance() {
    Fixture f;
    PlotAdjacentToOwnerAtWar leaf(f.data);
    PlayerView a{f.game.players[0]}, b{f.game.players[1]}, c{f.game.players[2]};
    auto& war = f.diplomacy.war_types[f.diplomacy.index(0,1)];
    check(leaf.Initialize(f.params) && leaf.Test() == NotMet, "adjacent and peaceful");
    war = 1;
    f.relations.war.Emit(b, c, 1, false);
    check(!leaf.IsMet(), "war signal ignores subject alone");
    f.relations.war.Emit(b, a, 1, false);
    check(leaf.IsMet(), "context on second side");
    f.context = f.p;
    f.moved(f.another);
    check(leaf.IsMet(), "unit generation matters");
    f.moved(f.a);
    check(!leaf.IsMet(), "context movement invalidates");
    f.fixed = true;
    check(leaf.Test() == NeverMet, "fixed pair outside range");
    f.subject = f.neighbor(0);
    f.moved(f.b);
    check(leaf.GetState() == Met, "in-range war remains mutable");
    war = -1;
    f.relations.peace.Emit(a, b);
    check(!leaf.IsMet(), "peace signal");
    war = 1;
    leaf.OnWarDeclared(0,2);
    check(leaf.IsMet(), "any context war rechecks the pair");
    war = -1;
    leaf.OnPeaceDeclared(2,0);
    leaf.OnUnitMoved(f.a);
    check(!leaf.IsMet(), "direct peace and movement");
    f.data.player = [](const Object&) { return 0; };
    check(leaf.Test() == NeverMet, "same player");
    f.data.player = {};
    check(!leaf.OnInitialize(f.params) && leaf.Test() == NeverMet, "no player interface");
}

void territory() {
    Fixture f;
    PlotAdjacentFriendlyTerritory leaf(f.data);
    c6::unit_upgrade::Territory territory;
    f.data.territory = &territory;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "unowned neighborhood");
    f.cities.plots.at(f.neighbor(0)->index).owner = 2;
    territory.suzerain = [](int) { return 0; };
    leaf.OnPlotAnnexed(nullptr);
    check(!leaf.IsMet() && leaf.TestAdjacentPlot(f.p, f.neighbor(0)) == Met, "suzerain and null event");
    f.data.annexed.Emit(f.p);
    check(leaf.IsMet(), "any annexation refreshes neighbors");
    f.data.unit = {};
    leaf.OnPlotAnnexed(f.p);
    check(!leaf.IsMet(), "missing context unit");
}

void unit_districts() {
    Fixture f;
    auto& tile = f.other(0);
    tile.owner = 0;
    tile.city_id = 42;
    c6::district_placement::Placed placed(f.yields, *f.context, 0);
    auto& d = placed.work;
    d.SetType(2);
    d.SetLocation(f.map, f.context->location.x, f.context->location.y);
    d.SetCity(f.city);
    tile.district = &placed.state;
    f.yields.cities[0].districts.push_back(&placed.state);
    f.defs.districts[1].replaced_by = {2};
    PlotUnitCityHasAnyDistrict any(f.data);
    PlotUnitCityHasDistrictSameOwner same(f.data);
    check(any.Initialize(f.params) && same.Initialize(f.params) && !any.IsMet() &&
          !same.IsMet(), "incomplete and foreign");
    placed.state.complete = true;
    f.data.district_constructed.Emit(d);
    check(!any.IsMet() && any.Test() == Met && !same.IsMet(),
          "context tested, subject location used for district changes");
    f.moved(f.a);
    check(!any.IsMet(), "wrong unit owner");
    f.moved(f.b);
    check(any.IsMet(), "subject unit movement refreshes context");
    f.b.owner = 0;
    same.OnDistrictUpdated(&d);
    check(same.IsMet(), "subject stands elsewhere in same city with replacement");
    f.args.exact_match = true;
    check(same.Initialize(f.params) && same.TestPlot(f.p) == NotMet, "exact match");
    f.args.exact_match = false;
    f.subject = f.context;
    check(same.Initialize(f.params) && same.IsMet(), "matching owner and city");
    placed.state.pillaged = true;
    f.data.district_pillaged.Emit(d);
    check(!any.IsMet() && same.IsMet(), "city HasDistrict uses completion while any-district checks functioning");
    placed.state.pillaged = false;
    f.data.district_repaired.Emit(d);
    check(any.IsMet(), "repair");
    f.defs.districts[2].internal_only = true;
    any.OnDistrictUpdated(&d);
    check(!any.IsMet(), "internal-only district");
    f.defs.districts[2].internal_only = false;
    placed.state.complete = false;
    f.data.district_destroyed.Emit(d);
    check(!same.IsMet(), "city change");
    f.args.must_be_functioning = false;
    check(same.Initialize(f.params) && same.IsMet(), "allow incomplete city entry");
    f.args.district = -1;
    check(!same.PlotRequirement_OnInitialize(f.params), "unresolved district");
    f.data.unit = {};
    any.OnDistrictUpdated(nullptr);
    same.OnDistrictUpdated(nullptr);
    any.OnUnitMoved(f.b);
    check(any.Initialize(f.params) && same.TestPlot(f.p) == NeverMet, "nonunit subject");
    f.data.has_plot = [](const Object&) { return false; };
    check(!any.OnInitialize(f.params) && any.Test() == NotMet, "no plot interfaces");
}

void embarked() {
    Fixture f;
    PlotUnitEmbarked leaf(f.data);
    f.fixed = true;
    check(leaf.Initialize(f.params) && leaf.TestPlot(nullptr) == NeverMet &&
          leaf.GetState() == NeverMet, "no unit count");
    f.grants.layer_zero_counts[f.p->index] = 1;
    f.grants.occupants.AddUnit({0, 9}, f.p->location, 0, f.map);
    f.grants.State(0).movement.units[9].embarked = true;
    f.moved(f.a);
    check(leaf.GetState() == NeverMet && leaf.TestPlot(f.p) == NotMet,
          "land movement ignored and sentinel-layer lookup differs from layer zero");
    f.plot.terrain = 1;
    f.moved(f.another);
    check(leaf.GetState() == NotMet, "occupied water refresh even on unrelated movement");
    f.grants.layer_zero_counts[f.p->index] = 255;
    leaf.OnUnitMoved();
    check(leaf.GetState() == NotMet && leaf.TestPlot(f.p) == NeverMet,
          "signed count gates both update and test");
}
} // namespace

int main() try {
    registration();
    distance();
    war_distance();
    territory();
    unit_districts();
    embarked();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
