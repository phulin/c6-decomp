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
    c6::TagRepository tags{{"UNIT_ONE"}, {"FIRST"}, {{101, 0}}, {{0, 0}}};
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
        args.tag = "FIRST";
        args.unit_type = 1;
        data.tags = &tags;
        grants.types.resize(3);
        grants.types[1].hash = 101;
        grants.types[2].hash = 102;
        a.operations.location = context->location;
        b.operations.location = subject->location;
        for (int i = 0; i != 3; ++i) {
            game.players[i].id = players[i].player = i;
            diplomacy.players[i] = &players[i];
            grants.State(i).build_units = {0, 1, 2};
        }
    }
    template<class T> void factory(c6::modifiers::RequirementSystem& system, std::string_view name) {
        check(T::GetTypeName() == name && data.Register(system, 33, name), "registered name");
        auto leaf = system.leaf_types.at(33).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "typed leaf");
    }
    PlotUnit& place(int owner, unsigned id, int type, const Plot* at, int layer = 0) {
        auto& state = grants.State(owner);
        auto& result = state.units.try_emplace(id, PlotUnit{owner, type, id}).first->second;
        result.operations.location = at->location;
        grants.occupants.AddUnit({owner, id}, at->location, layer, map);
        state.movement.units[id].combat = 1;
        return result;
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
    f.factory<PlotAdjacentFriendlyUnitTagMatches>(s, "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TAG_MATCHES");
    f.factory<PlotAdjacentFriendlyUnitTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_FRIENDLY_UNIT_TYPE_MATCHES");
    f.factory<PlotAdjacentUnitTypeMatches>(s, "REQUIREMENT_PLOT_ADJACENT_UNIT_TYPE_MATCHES");
    f.factory<PlotUnitTypeMatches>(s, "REQUIREMENT_PLOT_UNIT_TYPE_MATCHES");
    f.factory<PlotNearbyFriendlyUnitTagMatches>(s, "REQUIREMENT_PLOT_NEARBY_UNIT_TAG_MATCHES");
    f.factory<PlotUnitFlanked>(s, "REQUIREMENT_PLOT_UNIT_FLANKED");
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

void friendly_tag() {
    Fixture f;
    PlotAdjacentFriendlyUnitTagMatches leaf(f.data);
    f.args.tag = "UNKNOWN";
    check(!leaf.Initialize(f.params), "unknown unit tag");
    f.args.tag = "FIRST";
    f.place(0, 8, 2, f.context, 0);
    f.place(0, 9, 1, f.context, 41);
    check(leaf.Initialize(f.params) && leaf.IsMet(), "tag includes context center and higher layers by default");
    f.args.include_center = false;
    check(leaf.Initialize(f.params) && leaf.Test() == NotMet, "exclude center");
    auto& candidate = f.place(2, 7, 1, f.p, 41);
    c6::unit_upgrade::Territory territory;
    f.data.territory = &territory;
    check(!leaf.IsFriendlyUnit(0, 2) && leaf.Test() == NotMet, "foreign unit");
    territory.suzerain = [](int owner) { return owner == 2 ? 0 : -1; };
    f.tags.type_tags.clear();
    check(leaf.IsFriendlyUnit(0, 2) && leaf.Test() == Met, "cached definition mask and suzerain");
    f.moved(f.b);
    check(leaf.IsMet(), "bound subject invalidates to rescan context");
    territory.suzerain = {};
    f.moved(f.b);
    check(!leaf.IsMet(), "lost friendship");
    candidate.type = 2;
    territory.allied = [](int owner, int observer) { return owner == 2 && observer == 1; };
    const PlotCoord far{1, 1};
    leaf.OnUnitMoved(candidate, far, f.neighbor(2)->location);
    check(!leaf.IsMet(), "untagged arrival");
    candidate.type = 1;
    f.data.unit_moved.Emit(candidate, far, f.neighbor(2)->location);
    check(leaf.IsMet() && leaf.Test() == NotMet, "arrival uses subject alliance and subject neighborhood");
    leaf.OnUnitMoved(candidate, f.neighbor(2)->location, f.subject->location);
    check(!leaf.IsMet(), "excluded center triggers rescan");
    leaf.OnUnitMoved(candidate, far, f.neighbor(1)->location);
    leaf.OnUnitMoved(candidate, f.neighbor(1)->location, PlotCoord::Default());
    check(leaf.IsMet(), "invalid destination ignored");
    leaf.OnUnitMoved(candidate, f.neighbor(1)->location, far);
    check(!leaf.IsMet(), "leaving adjacency");
    f.fixed = true;
    check(leaf.Initialize(f.params) && f.data.unit_moved.Empty(), "fixed plot skips movement");
}

void friendly_type() {
    Fixture f;
    struct Binding : PlotPairRequirement {
        using PlotPairRequirement::PlotPairRequirement;
        using PlotPairRequirement::CascadePlayer;
        using PlotPairRequirement::CascadeUnit;
        State Test() override { return NotMet; }
    } binding(f.data);
    check(binding.Initialize(f.params) && binding.CascadeUnit() == &f.b && binding.CascadePlayer() == 1,
          "interfaces prefer subject");
    PlotAdjacentFriendlyUnitTypeMatches leaf(f.data);
    f.args.unit_type = -1;
    check(!leaf.Initialize(f.params), "unknown unit type");
    f.args.unit_type = 1;
    auto& candidate = f.place(1, 5, 2, f.p, 7);
    f.grants.State(1).build_units[1] = 2;
    check(leaf.Initialize(f.params) && leaf.Test() == NotMet && leaf.TestUnit(1, candidate),
          "default excludes center even with replacement");
    const PlotCoord far{1, 1};
    f.data.unit_moved.Emit(candidate, far, f.p->location);
    check(leaf.IsMet() && leaf.Test() == NotMet, "type callback accepts arrival at excluded center");
    leaf.OnUnitMoved(candidate, f.p->location, far);
    check(!leaf.IsMet(), "leaving center");
    f.args.include_center = true;
    check(leaf.Initialize(f.params) && leaf.IsMet(), "include center");
    f.args.include_center = false;
    f.place(1, 6, 1, f.neighbor(4), 7);
    check(leaf.Initialize(f.params) && leaf.IsMet(), "exact type accepted despite replacement");
    f.data.unit = [&](const Object& o) -> const PlotUnit* { return o == f.params.context ? &f.a : nullptr; };
    f.data.player = [&](const Object& o) { return o == f.params.context ? 0 : -1; };
    check(binding.CascadeUnit() == &f.a && binding.CascadePlayer() == 0, "context fallback");
    f.moved(f.a);
    check(!leaf.IsMet() && !leaf.IsFriendlyUnit(0, 1), "fallback movement rescan");
    c6::unit_upgrade::Territory territory;
    f.data.territory = &territory;
    territory.allied = [](int owner, int observer) { return owner == 1 && observer == 0; };
    check(leaf.IsFriendlyUnit(0, 1) && leaf.Test() == Met, "candidate owner's alliance");
    f.fixed = true;
    check(leaf.Initialize(f.params) && f.data.unit_moved.Empty(), "fixed subject");
}

void unit_types() {
    Fixture f;
    PlotAdjacentUnitTypeMatches adj(f.data);
    PlotUnitTypeMatches same(f.data);
    f.a.operations.location = f.p->location;
    f.args.layer_q8 = 7 * 256 + 1;
    f.grants.State(2).build_units[1] = 2;
    f.grants.occupants.AddUnit({2, 77}, f.p->location, 7, f.map);
    auto& center = f.place(2, 5, 1, f.p, 7);
    f.place(2, 6, 2, f.neighbor(1), 7);
    check(adj.Initialize(f.params) && same.Initialize(f.params) && !adj.IsMet() && !same.IsMet(),
          "adjacent default layer, stale id and replaced base type");
    center.type = 2;
    f.place(2, 7, 2, f.neighbor(3));
    f.moved(f.b);
    check(!adj.IsMet() && !same.IsMet() && adj.Test() == Met && same.Test() == Met,
          "subject movement ignored, context unit location and explicit layer id used");
    f.moved(f.a);
    check(adj.IsMet() && same.IsMet(), "context movement");
    f.a.operations.location = PlotCoord::Default();
    same.OnUnitMoved(f.a);
    adj.OnUnitMoved(f.a);
    check(!same.IsMet() && !adj.IsMet(), "no center plot");
    f.data.unit = {};
    check(same.Initialize(f.params) && adj.Initialize(f.params) && f.data.unit_moved.Empty(),
          "nonunit subject does not subscribe");
}

void nearby() {
    Fixture f;
    PlotNearbyFriendlyUnitTagMatches leaf(f.data);
    check(leaf.Initialize(f.params) && leaf.IsMet(), "foreign subject with tag at range one");
    f.b.type = 2;
    check(leaf.Test() == Met, "successful tag cached");
    f.subject = f.context;
    f.moved(f.another);
    check(leaf.IsMet(), "different generation");
    f.moved(f.b);
    check(leaf.GetState() == NotMet, "zero range");
    f.context = f.p;
    f.moved(f.a);
    check(leaf.IsMet(), "context motion");
    check(leaf.Initialize(f.params) && leaf.Test() == NeverMet, "new initialization resets tag cache");
    f.b.type = -1;
    leaf.OnUnitMoved(f.b);
    check(leaf.IsMet(), "missing definition still allows distance");
    f.b.type = 1;
    f.args.max_range_q8 = 0;
    check(leaf.Initialize(f.params) && leaf.Test() == NotMet, "inverted bounds");
    f.data.unit = {};
    check(leaf.Initialize(f.params) && leaf.Test() == NeverMet && f.data.unit_moved.Empty(), "missing subject unit");
}

void flanked() {
    Fixture f;
    f.fixed = true;
    PlotUnitFlanked leaf(f.data);
    f.place(0, 2, 1, f.context);
    f.place(1, 3, 1, f.p);
    f.place(0, 4, 1, f.p);
    f.place(2, 5, 1, f.p, 7);
    auto& second = f.place(2, 6, 1, f.p);
    second.operations.delayed_death = true;
    check(leaf.Initialize(f.params) && leaf.GetState() == NeverMet, "friendly, upper layer and dying units excluded");
    second.operations.delayed_death = false;
    f.grants.State(2).movement.units[6].combat = 0;
    check(leaf.TestPlot(f.p) == NeverMet, "noncombat neighbor");
    f.grants.State(2).movement.units[6].ranged_combat = 1;
    check(leaf.TestPlot(nullptr) == Met, "two different foreign owners on one neighbor of context");
    f.grants.layer_zero_counts[f.p->index] = 3;
    f.moved(f.a);
    check(!leaf.IsMet(), "land subject does not refresh");
    f.plot.terrain = 1;
    f.moved(f.another);
    check(leaf.IsMet(), "occupied water subject refreshes on any movement");
    f.data.player = {};
    leaf.OnUnitMoved();
    check(leaf.GetState() == NeverMet, "missing context player");
}
} // namespace

int main() try {
    registration();
    distance();
    war_distance();
    territory();
    unit_districts();
    embarked();
    friendly_tag();
    friendly_type();
    unit_types();
    nearby();
    flanked();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyTerritory
// XP2 test 0x25d32c0
void test_0x25d32c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d32c0";
}
// XP2 test 0x23c4a60
void test_0x23c4a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4a60";
}
// XP2 test 0x23c4ac0
void test_0x23c4ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4ac0";
}
// XP2 test 0x23c4af0
void test_0x23c4af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4af0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTagMatches
// XP2 test 0x253aba0
void test_0x253aba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253aba0";
}
// XP2 test 0x238a860
void test_0x238a860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a860";
}
// XP2 test 0x238a8d0
void test_0x238a8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a8d0";
}
// XP2 test 0x238a540
void test_0x238a540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238a540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFriendlyUnitTypeMatches
// XP2 test 0x253b9f0
void test_0x253b9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253b9f0";
}
// XP2 test 0x238b030
void test_0x238b030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238b030";
}
// XP2 test 0x238b090
void test_0x238b090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238b090";
}
// XP2 test 0x238ae20
void test_0x238ae20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238ae20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwner
// XP2 test 0x253f490
void test_0x253f490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x253f490";
}
// XP2 test 0x238c130
void test_0x238c130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c130";
}
// XP2 test 0x238c1b0
void test_0x238c1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c1b0";
}
// XP2 test 0x238bde0
void test_0x238bde0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238bde0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToOwnerAtWar
// XP2 test 0x25d4310
void test_0x25d4310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d4310";
}
// XP2 test 0x23c52d0
void test_0x23c52d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c52d0";
}
// XP2 test 0x23c5380
void test_0x23c5380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c5380";
}
// XP2 test 0x23c4f90
void test_0x23c4f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c4f90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentUnitTypeMatches
// XP2 test 0x2540d00
void test_0x2540d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2540d00";
}
// XP2 test 0x238c950
void test_0x238c950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c950";
}
// XP2 test 0x238c9b0
void test_0x238c9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c9b0";
}
// XP2 test 0x238c810
void test_0x238c810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x238c810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotNearbyFriendlyUnitTagMatches
// XP2 test 0x25d98c0
void test_0x25d98c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25d98c0";
}
// XP2 test 0x23c7e90
void test_0x23c7e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7e90";
}
// XP2 test 0x23c7f00
void test_0x23c7f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7f00";
}
// XP2 test 0x23c7c00
void test_0x23c7c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c7c00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasAnyDistrict
// XP2 test 0x25da120
void test_0x25da120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25da120";
}
// XP2 test 0x23c84c0
void test_0x23c84c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c84c0";
}
// XP2 test 0x23c85b0
void test_0x23c85b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c85b0";
}
// XP2 test 0x23c8160
void test_0x23c8160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c8160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitCityHasDistrictSameOwner
// XP2 test 0x25da9d0
void test_0x25da9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25da9d0";
}
// XP2 test 0x23c8b50
void test_0x23c8b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c8b50";
}
// XP2 test 0x23c8c20
void test_0x23c8c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c8c20";
}
// XP2 test 0x23c8760
void test_0x23c8760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c8760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitEmbarked
// XP2 test 0x25db230
void test_0x25db230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25db230";
}
// XP2 test 0x23c8e70
void test_0x23c8e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c8e70";
}
// XP2 test 0x23c8ed0
void test_0x23c8ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c8ed0";
}
// XP2 test 0x23c8db0
void test_0x23c8db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c8db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitFlanked
// XP2 test 0x254cde0
void test_0x254cde0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x254cde0";
}
// XP2 test 0x2390140
void test_0x2390140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2390140";
}
// XP2 test 0x23901a0
void test_0x23901a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23901a0";
}
// XP2 test 0x2390080
void test_0x2390080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2390080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotUnitTypeMatches
// XP2 test 0x254d5f0
void test_0x254d5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x254d5f0";
}
// XP2 test 0x2390600
void test_0x2390600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2390600";
}
// XP2 test 0x2390660
void test_0x2390660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2390660";
}
// XP2 test 0x2390460
void test_0x2390460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2390460";
}
#endif // XP2 scaffold
