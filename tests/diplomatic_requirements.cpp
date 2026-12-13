#include "c6/diplomatic_requirements.hpp"
#include "c6/city_event_requirements.hpp"
#include "c6/stats.hpp"
#include "construction_fixture.hpp"
#include "c6/treaty_requirements.hpp"

#include "c6/diplomacy_messages.hpp"
#include "c6/initialization.hpp"
#include "c6/relations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/treaty_terms.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Fixture {
    test::ConstructionFixture map;
    diplomacy::DiplomaticRelations game{3};
    diplomacy::PlayerDiplomacy states[3];
    initialization::Player players[3];
    PlayerView a{players[0]}, b{players[1]}, c{players[2]};
    const PlayerView* views[3]{&a, &b, &c};
    int turn = 20;
    int majors[3]{0, 1, 2};
    bool alive[3]{true, true, true};
    PlayerSignals signals;
    Parameters params{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                      std::make_shared<ModifierObject>(1)};
    PlayerQueries q{signals,
        [](const Object& o) -> std::optional<int> { if (o) return o->instance_id; return {}; },
        [this](int id) { return id >= 0 && id < 3 ? views[id] : nullptr; }};
    RelationQueries r{game, turn, majors, [this](int id) { return alive[id]; }};
    deals::Treaties treaties{game, {}, {}, majors};
    deals::Context context;
    deals::Manager manager{context};
    diplomacy::WarContext war{context};
    diplomacy::ProposalEffects promises{war};
    TreatySignals trade{q, r, manager, promises};
    congress::EmergencyStore emergencies;
    CityEventSignals conversions{q, r, promises, emergencies, {}};
    congress::Player owner;
    stats::Stats counters{map.grants.State(0).treasury, owner};
    DiplomaticArguments args;
    std::vector<PlotCoord> camps;
    std::vector<KnownUnitType> units;
    DiplomaticConditions events{conversions, trade, map.cities, map.yields,
        [this](int id) -> const stats::Stats& {
            check(id == 0, "statistics observer");
            return counters;
        },
        [this](int id) -> std::span<const PlotCoord> {
            check(id == 0, "camp observer");
            return camps;
        },
        [this](int id, int other) -> std::span<const KnownUnitType> {
            check(id == 0 && other == 1, "unit observation direction");
            return units;
        }};

    Fixture() {
        map.grants.State(1);
        events.arguments = [&](const Parameters&) { return args; };
        context.treaties = &treaties;
        context.turn = turn;
        for (int i : majors) {
            players[i].id = states[i].player = i;
            states[i].borders_closed_turn.fill(-1);
            game.players[i] = &states[i];
        }
    }

    template<class T> void registration(std::string_view name) {
        modifiers::RequirementSystem system;
        check(name == T::GetTypeName() && events.Register(system, 9, name), "leaf name");
        auto leaf = system.leaf_types.at(9).create();
        check(std::dynamic_pointer_cast<T>(leaf) && leaf->Initialize(params), "registered leaf type");
    }
};

void registration() {
    Fixture f;
    f.registration<PlayerCivilized>("REQUIREMENT_PLAYER_CIVILIZED");
    f.registration<PlayerIsNotWarmonger>("REQUIREMENT_PLAYER_IS_NOT_WARMONGER");
    f.registration<NearCultureBorder>("REQUIREMENT_NEAR_CULTURE_BORDER");
    f.registration<PlayerIsSameReligion>("REQUIREMENT_PLAYER_IS_SAME_RELIGION");
    f.registration<PlayerIsSharingInfo>("REQUIREMENT_PLAYER_IS_SHARING_INFO");
    check(f.r.started.Empty() && f.trade.borders.Empty() && f.trade.embassy.Empty() &&
          f.trade.friendship.Empty() && f.trade.delegation.Empty() && f.conversions.converted.Empty() &&
          f.events.friendship_ended.Empty(), "release listeners");
}

void camps() {
    Fixture f;
    PlayerCivilized leaf(f.events);
    f.counters.history.observations.camps[1] = 3;
    f.args.cleared_camp_q8 = 2 * 256 + 255;
    f.args.threshold_q8 = 6 * 256;
    f.args.city_distance_q8 = 256;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "strict score threshold");
    f.counters.history.observations.camps[1] = 4;
    f.r.started.Emit(&f.b);
    check(!leaf.IsMet() && leaf.Test() == Met, "subject turn ignored");
    f.r.started.Emit(&f.a);
    check(leaf.IsMet(), "context turn retest");
    auto& cities = f.map.cities.players[1].cities;
    auto add = [&](unsigned id, PlotCoord location) {
        auto& city = cities.try_emplace(id, WorkerCityID{1, id}, f.map.grants.State(1).religion).first->second;
        city.identity.location = location;
    };
    add(0, {0, 2});
    f.camps = {{15, 2}};
    f.args.below_threshold = true;
    f.args.threshold_q8 = -2 * 256;
    f.args.ignored_camp_q8 = 2 * 256;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "one ignored camp at wrapped edge");
    add(1, {14, 2});
    check(leaf.Test() == Met, "same camp counts per city and supersedes cleared score");
    f.params.subject = f.params.context;
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "ignore self");
}

void grievances() {
    Fixture f;
    auto leaf = std::make_shared<PlayerIsNotWarmonger>(f.events);
    auto& pair = f.game.pairs[f.game.index(2,1)];
    pair.holder = 2;
    pair.grievance = 7;
    check(leaf->Initialize(f.params) && leaf->IsMet(), "unmet major");
    f.game.SetHasMet(0, 2, f.turn);
    f.r.started.Emit(&f.a);
    check(leaf->IsMet() && leaf->Test() == NotMet, "context turn ignored");
    f.r.started.Emit(&f.b);
    check(!leaf->IsMet(), "subject turn refreshes known grievance");
    pair.holder = 1;
    check(leaf->Test() == NotMet, "negative modifier also fails");
    f.alive[2] = false;
    check(leaf->Test() == Met, "exclude dead majors");
    leaf.reset();
    check(f.r.started.Empty(), "weak listener releases");
}

void borders() {
    Fixture f;
    NearCultureBorder leaf(f.events);
    f.args.allowed_distance_q8 = 256;
    f.args.units_q8 = 2 * 256 + 201;
    f.args.lookback_q8 = 10 * 256;
    const KnownUnit excluded[]{{0, {6, 6}}, {1, {6, 6}}};
    std::vector<KnownUnit> seen{{2, {6, 6}}, {3, {6, 6}}, {0, {12, 6}}};
    auto& domestic = f.map.yields.plots.at(f.map.map.GetPlotIndex({7, 6}));
    domestic.owner = 1;
    domestic.city_id = 1;
    seen.insert(seen.end(), 3, KnownUnit{1, {7, 6}});
    f.units = {{true, false, 0, excluded}, {false, true, 0, excluded},
               {false, false, 2, excluded}, {false, false, 0, seen}};
    auto& promise = f.states[0].promises[1][0x9c55a0d8];
    promise.turn = 2;
    check(leaf.Initialize(f.params) && !leaf.IsMet() && !promise.broken,
          "skip excluded types and stale observations, truncate three domestic units");
    seen.push_back({0, {7, 6}});
    f.units.back().observations = seen;
    f.states[0].AddIncursionData(1, 0x626c7a34, 10);
    f.r.started.Emit(&f.a);
    check(!leaf.IsMet() && !promise.broken, "ignore observer turn");
    f.r.started.Emit(&f.b);
    check(leaf.IsMet() && promise.broken, "four domestic units and one foreign, strict lookback");
    f.states[0].AddIncursionData(1, 0x626c7a34, 11);
    check(leaf.Test() == NeverMet, "recent liberator");
    f.params.subject = f.params.context;
    check(leaf.Initialize(f.params) && leaf.Test() == NeverMet, "same player");
    f.params.subject.reset();
    check(leaf.Initialize(f.params) && leaf.Test() == NotMet, "missing subject");
}

void religion_match() {
    Fixture f;
    PlayerIsSameReligion leaf(f.events);
    check(leaf.Initialize(f.params) && !leaf.IsMet(), "two absent religions");
    auto& game = f.map.religions;
    game.religions.Edit().push_back({3, 1, {1, 1}});
    f.map.city.faith.majority = 3;
    religion::CityReligion* cities[]{&f.map.city.faith};
    game.ever_alive_cities = cities;
    f.conversions.converted.Emit(f.a, f.c, f.map.city.key);
    check(!leaf.IsMet() && leaf.ArePlayersFollowingSameReligion(0, 1), "only recipient matters");
    f.conversions.converted.Emit(f.b, f.a, f.map.city.key);
    check(leaf.IsMet(), "context majority matches subject founder");
    game.religions.Edit().push_back({4, 0, {2, 2}});
    f.conversions.converted.Emit(f.c, f.b, f.map.city.key);
    check(!leaf.IsMet(), "founded overrides majority and subject recipient invalidates");
}

void exchanges() {
    Fixture f;
    PlayerIsSharingInfo well(f.events), poorly(f.events);
    check(well.Initialize(f.params), "default sharing");
    f.args.sharing_well = false;
    check(poorly.Initialize(f.params) && poorly.IsMet(), "no sharing");
    f.states[1].open_borders_from[0] = 1;
    f.states[0].delegation[1] = true;
    f.trade.delegation.Emit(f.a, f.b);
    check(poorly.IsMet(), "reverse borders ignored");
    f.states[0].open_borders_from[1] = 1;
    f.trade.borders.Emit(f.b, f.c);
    check(poorly.IsMet(), "wrong pair ignored");
    f.trade.borders.Emit(f.b, f.a);
    check(!well.IsMet() && !poorly.IsMet(), "two signals meet neither threshold");
    f.states[1].embassy[0] = true;
    f.trade.embassy.Emit(f.a, f.b);
    check(well.IsMet(), "third signal from reverse embassy");
    f.states[1].embassy[0] = false;
    f.trade.embassy_ended.Emit(f.b, f.a);
    check(!well.IsMet(), "ended embassy");
    f.game.SetHasDeclaredFriendship(0, 1, true, f.turn);
    f.trade.friendship.Emit(f.b, f.a);
    check(well.IsMet(), "friendship counts");
    f.game.SetHasDeclaredFriendship(0, 1, false, f.turn);
    f.events.friendship_ended.Emit(f.a, f.b);
    check(!well.IsMet(), "friendship ended");
    f.states[0].delegation[1] = false;
    f.trade.delegation_ended.Emit(f.a, f.b);
    check(poorly.IsMet(), "delegation ended");
    f.states[0].open_borders_from[1] = 0;
    f.states[1].delegation[0] = true;
    f.states[0].embassy[1] = true;
    f.trade.borders_ended.Emit(f.a, f.b);
    check(!poorly.IsMet(), "opposite delegations and embassies");
}
} // namespace

int main() {
    try {
        registration();
        camps();
        grievances();
        borders();
        religion_match();
        exchanges();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Requirements::NearCultureBorder
// XP2 test 0x25b4f50
void test_0x25b4f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25b4f50";
}
// XP2 test 0x23b5ca0
void test_0x23b5ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5ca0";
}
// XP2 test 0x23b5d00
void test_0x23b5d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5d00";
}
// XP2 test 0x23b5ac0
void test_0x23b5ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23b5ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerCivilized
// XP2 test 0x2518530
void test_0x2518530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2518530";
}
// XP2 test 0x237c980
void test_0x237c980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c980";
}
// XP2 test 0x237c9e0
void test_0x237c9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c9e0";
}
// XP2 test 0x237c700
void test_0x237c700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x237c700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsNotWarmonger
// XP2 test 0x252fd00
void test_0x252fd00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x252fd00";
}
// XP2 test 0x2386a10
void test_0x2386a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386a10";
}
// XP2 test 0x2386a70
void test_0x2386a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386a70";
}
// XP2 test 0x2386830
void test_0x2386830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2386830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSameReligion
// XP2 test 0x25ca610
void test_0x25ca610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ca610";
}
// XP2 test 0x23bf800
void test_0x23bf800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf800";
}
// XP2 test 0x23bf860
void test_0x23bf860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf860";
}
// XP2 test 0x23bf740
void test_0x23bf740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bf740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsSharingInfo
// XP2 test 0x25cbe10
void test_0x25cbe10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25cbe10";
}
// XP2 test 0x23c0240
void test_0x23c0240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c0240";
}
// XP2 test 0x23c03b0
void test_0x23c03b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c03b0";
}
// XP2 test 0x23bfe20
void test_0x23bfe20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23bfe20";
}
#endif // XP2 scaffold
