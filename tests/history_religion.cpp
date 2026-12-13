#include "c6/history_religion.hpp"

#include "c6/apostle_operations.hpp"
#include "c6/capabilities.hpp"
#include "c6/eras.hpp"
#include "c6/governors.hpp"
#include "c6/player_events.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"
#include "unit_owner_fixture.hpp"

#include <iostream>

namespace {
using namespace c6;
using namespace c6::history;
using owner_tests::check;
namespace ops = skip_turn;
namespace init = initialization;

constexpr Hash types[]{4100, 4101, 4102}, beliefs[]{4501, 4502, 4503};
constexpr Hash religion_key = 0x971e8b56;

struct Fixture : owner_tests::Fixture {
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    capabilities::Manager caps;
    VariantKeys keys;
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules yields{map, defs};
    builder::World build{cities, yields};
    wonders::World terrain{build};
    TrainingDistricts districts{map, {}};
    teleport_operations::World lookup{terrain, districts};
    diplomacy::DiplomaticRelations relations{3};
    diplomacy::PlayerDiplomacy diplomats[3];
    requirements::RelationQueries queries{relations, processor.turn, {},
        [this](Id id) { return processor.players.at(id).alive; }};
    history::Manager history{ages, lookup, queries};
    ReligionDispatchers dispatch{{history}};
    const std::vector<Moment>& list = history.GetMomentList();

    Fixture() {
        config.eras = {{1001, 0}};
        config.start_era = 1001;
        game.allocation = {0, 1, 2};
        for (auto id : game.allocation) {
            game.players[id].id = id;
            processor.players[id].alive = true;
            diplomats[id].player = id;
            relations.players[id] = &diplomats[id];
            grants.State(id);
        }
        game.InitializeLists();
        processor.turn = 12;
        ages.Reset();
        people.current_era = 0;
        caps.Initialize(capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        religions.beliefs = {beliefs, {}, 4};
        religions.religion_hashes = types;
    }

    void define(std::initializer_list<Hash> moments) {
        for (auto type : moments) history.definitions[type].era_score = 1;
    }
    void expect(unsigned index, Hash type, Id player, std::vector<std::pair<Hash, Id>> extra,
                PlotCoord where = PlotCoord::Default()) const {
        const auto& m = list.at(index);
        check(m.id == Id(index) && m.type == type && m.actor == player && m.extra == extra &&
              m.location == where && m.turn == 12 && m.era_score == 1, "moment fields and extra order");
    }
};

void belief_added() {
    Fixture f;
    f.define({0x785b330f, 0x4b477ed1});
    auto& d = f.dispatch;
    auto& r = f.religions;
    f.game.game_attached = false;
    check(d.InitializeBeliefAdded() && r.belief_added.Empty(), "no detached belief subscription");
    f.game.game_attached = true;
    check(d.InitializeBeliefAdded() && !r.belief_added.Empty(), "belief subscription");
    // Pantheon selection uses a separate XP2 signal despite sharing a host callback.
    f.grants.State(0).religion.beliefs_earned = 3;
    r.FoundPantheon(f.grants.State(0).religion, beliefs[2], f.faith, f);
    check(f.faith.players.at(0).GetPantheon() == 2 && f.list.empty(), "separate pantheon signal");
    r.religions.Edit().push_back({1, 0, {1, 2}});
    f.grants.State(0).religion.beliefs_earned = 2;
    r.AddBelief(0, beliefs[0], f);
    f.grants.State(0).religion.beliefs_earned = 3;
    r.AddBelief(0, beliefs[0], f);
    d.OnBeliefAdded(-1, 1, 1);
    d.OnBeliefAdded(0, -1, 1);
    d.OnBeliefAdded(0, 1, -1);
    f.game.game_attached = false;
    d.OnBeliefAdded(0, 1, 1);
    f.game.game_attached = true;
    check(f.list.empty(), "insufficient earned beliefs, duplicate belief, invalid arguments and detached game");
    auto stop = f.game.GetSignals().moment_recorded.Subscribe([&](Id, Hash, Id) {
        check(r.GetReligion(1)->beliefs == std::vector<Id>{0, 1}, "belief stored before recording");
    });
    r.AddBelief(0, beliefs[1], f);
    stop();
    f.expect(0, 0x785b330f, 0, {{religion_key, 1}, {0xfff6ad73, 1}});
    d.OnBeliefAdded(0, 1, 2);
    f.grants.State(1).religion.beliefs_earned = 3;
    d.OnBeliefAdded(1, 2, 0);
    d.OnBeliefAdded(1, 2, 2);
    f.expect(1, 0x4b477ed1, 1, {{religion_key, 2}, {0xfff6ad73, 0}});
    check(f.list.size() == 2, "both awards suppress further beliefs per founder");
    f.history.Reset();
    d.OnBeliefAdded(1, 0, 1);
    f.expect(0, 0x785b330f, 1, {{religion_key, 0}, {0xfff6ad73, 1}});
    f.history.UnsubscribeFromSignals();
    check(r.belief_added.Empty(), "belief unsubscribe");
    f.unchanged_rng();
}

void inquisition_launched() {
    Fixture f;
    f.define({0x2baa45f6, 0x927544a5});
    auto& d = f.dispatch;
    auto& r = f.religions;
    f.game.game_attached = false;
    check(d.InitializeInquisitionLaunched() && r.inquisition_launched.Empty(), "detached launch");
    f.game.game_attached = true;
    check(d.InitializeInquisitionLaunched() && !r.inquisition_launched.Empty(), "launch subscription");
    d.OnInquisitionLaunched(0, -1);
    d.OnInquisitionLaunched(-1, 1);
    check(f.list.empty(), "invalid launch");
    r.religions.Edit().push_back({1, 0, owner_tests::center});
    auto& player = f.grants.State(0).religion;
    player.SetStartInquisitionCharges(1);
    auto& unit = *f.grants.InitUnit(0, owner_tests::apostle, owner_tests::center);
    ops::Context context{0, unit.id, 0, -1, 31, -1, -1, true, true, true, false, false, true, true, 1, 1};
    context.map = &f.map;
    ops::Manager operation{f.moving(unit), unit.operations, nullptr, context, f};
    ops::StartData data;
    apostle_operations::Rules rules{f.cities, f, {}};
    bool reported = false;
    rules.inquisition_launched = [&](Id player_id, Id religion) {
        reported = player_id == 0 && religion == 1 && player.HasLaunchedInquisition() &&
                   unit.religion.GetSpreadCharges() == 3;
    };
    auto stop = f.game.GetSignals().moment_recorded.Subscribe([&](Id, Hash, Id) {
        check(player.HasLaunchedInquisition() && unit.religion.GetSpreadCharges() == 3,
              "launch recorded after player flag and before charge expenditure");
    });
    apostle_operations::LaunchInquisition{rules}.Start(operation, {}, data);
    stop();
    check(reported && unit.religion.GetSpreadCharges() == 2, "launch state before charge expenditure");
    f.expect(0, 0x2baa45f6, 0, {{religion_key, 1}});
    d.OnInquisitionLaunched(1, 2);
    d.OnInquisitionLaunched(0, 1);
    f.expect(1, 0x927544a5, 1, {{religion_key, 2}});
    f.expect(2, 0x927544a5, 0, {{religion_key, 1}});
    f.history.UnsubscribeFromSignals();
    check(r.inquisition_launched.Empty(), "launch unsubscribe");
    f.unchanged_rng();
}

void religion_founded() {
    Fixture f;
    f.define({0xd3363fa5, 0xaffac969});
    auto& d = f.dispatch;
    auto& r = f.religions;
    f.game.game_attached = false;
    check(d.InitializeReligionFounded() && r.religion_founded.Empty(), "detached founding");
    d.OnReligionFounded(0, 1);
    f.game.game_attached = true;
    check(d.InitializeReligionFounded() && !r.religion_founded.Empty(), "founding subscription");
    d.OnReligionFounded(-1, 1);
    check(f.list.empty(), "rejected founding");
    auto& player = f.grants.State(0).religion;
    player.SetGreatPersonFounder(17);
    r.FoundReligion(player, types[1], nullptr, 12, f);
    r.FoundReligion(player, types[2], nullptr, 12, f);
    f.expect(0, 0xd3363fa5, 0, {{religion_key, 1}, {0xe6d72764, 17}});
    f.grants.State(1).religion.SetGreatPersonFounder(42);
    d.OnReligionFounded(1, 2);
    f.expect(1, 0xaffac969, 1, {{religion_key, 2}, {0xe6d72764, 42}});
    d.OnReligionFounded(0, -1);
    f.expect(2, 0xaffac969, 0, {{religion_key, -1}, {0xe6d72764, 17}});
    f.history.UnsubscribeFromSignals();
    check(r.religion_founded.Empty(), "founding unsubscribe");
    f.unchanged_rng();
}

void city_changes_religion() {
    Fixture f;
    f.define({0x3590dca3, 0x3c7d7917});
    auto& d = f.dispatch;
    auto& r = f.religions;
    f.game.game_attached = false;
    check(d.InitializeCityChangesReligion() && r.city_changed_religion.Empty(), "detached conversion");
    constexpr PlotCoord site{3, 4};
    auto& city = f.cities.players[1].cities.try_emplace(87, WorkerCityID{1, 87},
        f.grants.State(1).religion).first->second;
    city.city.population = 3;
    city.view.location = city.identity.location = site;
    city.faith.Initialize(city.view);
    city.faith.entries = {{1, 0, 300 * 256}};
    auto& rows = r.religions.Edit();
    rows = {{1, 0, site}, {2, 1, site}, {3, -1, site}, {4, 1, {7, 7}}};
    auto& war = f.relations.war_types.at(f.relations.index(0, 1));
    war = 0;
    d.OnCityChangesReligion(&city.faith, 2, 1);
    f.game.game_attached = true;
    check(d.InitializeCityChangesReligion() && !r.city_changed_religion.Empty(), "conversion subscription");
    d.OnCityChangesReligion(nullptr, 2, 1);
    d.OnCityChangesReligion(&city.faith, 1, 1);
    d.OnCityChangesReligion(&city.faith, 2, -1);
    d.OnCityChangesReligion(&city.faith, 2, 5);
    d.OnCityChangesReligion(&city.faith, 2, 3);
    check(f.list.empty(), "detached, null, unchanged, absent and founderless conversions");
    auto stop = f.game.GetSignals().moment_recorded.Subscribe([&](Id, Hash, Id) {
        check(city.faith.GetMajorityReligion() == 1 && !city.faith.HasBeenInitiated(1),
              "conversion recorded before initiation");
    });
    city.faith.RecomputeFollowers(2, 0, r);
    stop();
    check(f.list.size() == 2 && city.faith.GetMajorityReligion() == 1, "one event per conversion kind");
    check(city.faith.HasBeenInitiated(1), "religion initiated after recording");
    f.expect(0, 0x3590dca3, 0, {{religion_key, 1}, {other_player, 1}}, site);
    f.expect(1, 0x3c7d7917, 0, {{religion_key, 1}, {0xc49926ac, 2}}, site);
    d.OnCityChangesReligion(&city.faith, -1, 1);
    f.expect(2, 0x3c7d7917, 0, {{religion_key, 1}, {0xc49926ac, 3}}, site);
    d.OnCityChangesReligion(&city.faith, -1, 1);
    city.view.location = {8, 5};
    rows[1].holy_city = city.view.location;
    f.config.slots[1].level = init::free_cities;
    d.OnCityChangesReligion(&city.faith, 3, 1);
    check(f.list.size() == 3, "ignore Free Cities and repeated holy religion even at another plot");
    f.config.slots[1].level = init::major;
    d.OnCityChangesReligion(&city.faith, 3, 1);
    f.expect(3, 0x3590dca3, 0, {{religion_key, 1}, {other_player, 1}}, city.view.location);
    war = -1;
    city.view.location = {7, 7};
    d.OnCityChangesReligion(&city.faith, 3, 1);
    f.expect(4, 0x3c7d7917, 0, {{religion_key, 1}, {0xc49926ac, 4}}, city.view.location);
    check(f.list.size() == 5 && f.scores.GetPlayerCurrentScore(0) == 5, "independent peace conversion");
    f.history.UnsubscribeFromSignals();
    check(r.city_changed_religion.Empty(), "conversion unsubscribe");
    f.unchanged_rng();
}

struct GovernorFixture : Fixture {
    identity::Player owner{.id = 0};
    identity::Context context{.map = &map};
    governors::Rules rules;
    governors::Governors roster{owner, context, rules};
    init::GameSignals& signals = game.GetSignals();

    GovernorFixture() {
        rules.governors = {{.hash = 501, .promotions = {0, 1}}, {.hash = 502, .promotions = {2, 3}},
                           {.hash = 503}, {.hash = 504, .trait = 1000}};
        rules.promotions = {{.base = true}, {.prerequisites = {0}}, {.base = true}, {.prerequisites = {2}}};
        rules.assignment_rules = {std::nullopt, governors::GovernorCannotAssign{502, false},
                                  governors::GovernorCannotAssign{503, true}};
        roster.maximum = roster.points = 4;
        roster.game_eras = &ages;
        relations.sources[0].governors = &roster;
        define({0x04b3da64, 0xa88f2aa9});
    }
};

void governor_appointed() {
    GovernorFixture f;
    auto& d = f.dispatch;
    auto& m = f.roster;
    f.game.game_attached = false;
    check(d.InitializeGovernorAppointed() && f.signals.governor_appointed.Empty(), "detached appointment");
    f.game.game_attached = true;
    check(d.InitializeGovernorAppointed() && !f.signals.governor_appointed.Empty(), "appointment subscription");
    d.OnGovernorAppointed(nullptr);
    check(m.AppointGovernor(0) && f.list.empty(), "missing assignable governor");
    d.OnGovernorAppointed(m.GetGovernor(0));
    check(f.list.empty(), "matching false assignment rule permits second governor");
    check(m.AppointGovernor(1) && !m.AppointGovernor(1), "last eligible appointment");
    f.expect(0, 0x04b3da64, 0, {{0x1601cacc, 1}});
    d.OnGovernorAppointed(m.GetGovernor(0));
    check(f.list.size() == 1, "appointment deduplicated per player");
    f.history.UnsubscribeFromSignals();
    check(f.signals.governor_appointed.Empty(), "appointment unsubscribe");
    f.unchanged_rng();
}

void governor_promoted() {
    GovernorFixture f;
    auto& d = f.dispatch;
    auto& m = f.roster;
    f.game.game_attached = false;
    check(d.InitializeGovernorPromoted() && f.signals.governor_promoted.Empty(), "detached promotion");
    f.game.game_attached = true;
    check(d.InitializeGovernorPromoted() && !f.signals.governor_promoted.Empty(), "promotion subscription");
    d.OnGovernorPromoted(nullptr, 0);
    governors::Instance absent;
    absent.SetOwner(0);
    absent.SetType(2000);
    d.OnGovernorPromoted(&absent, 0);
    absent.SetType(2);
    d.OnGovernorPromoted(&absent, 0);
    check(m.AppointGovernor(0) && f.list.empty(), "missing definition, disabled assignment or incomplete tree");
    d.OnGovernorPromoted(m.GetGovernor(0), 1);
    check(f.list.empty(), "promotion argument alone cannot complete tree");
    check(m.PromoteGovernor(0, 1) && !m.PromoteGovernor(0, 1), "last promotion granted once");
    f.expect(0, 0xa88f2aa9, 0, {{0x1601cacc, 0}});
    check(m.AppointGovernor(1) && m.PromoteGovernor(1, 3) && f.list.size() == 1,
          "fully promoting second governor gives no second award");
    f.history.Reset();
    d.OnGovernorPromoted(m.GetGovernor(1), -1);
    f.expect(0, 0xa88f2aa9, 0, {{0x1601cacc, 1}});
    f.history.UnsubscribeFromSignals();
    check(f.signals.governor_promoted.Empty(), "promotion unsubscribe");
    f.unchanged_rng();
}

void subscriptions() {
    GovernorFixture f;
    auto& r = f.religions;
    auto active = [&] {
        return !r.belief_added.Empty() && !r.religion_founded.Empty() &&
               !r.inquisition_launched.Empty() && !r.city_changed_religion.Empty() &&
               !f.signals.governor_appointed.Empty() && !f.signals.governor_promoted.Empty();
    };
    f.history.Initialize(f.keys);
    check(active(), "manager subscribes to religion and governor signals");
    f.history.Reset();
    check(active(), "dispatchers survive reset");
    f.rules.governors.resize(1);
    f.rules.governors[0].promotions = {0};
    check(f.roster.AppointGovernor(0), "one governor with base promotion");
    f.expect(0, 0xa88f2aa9, 0, {{0x1601cacc, 0}});
    f.expect(1, 0x04b3da64, 0, {{0x1601cacc, 0}});
    f.history.Uninitialize();
    check(r.belief_added.Empty() && r.religion_founded.Empty() &&
          r.inquisition_launched.Empty() && r.city_changed_religion.Empty() &&
          f.signals.governor_appointed.Empty() && f.signals.governor_promoted.Empty(),
          "manager removes dispatchers");
    f.unchanged_rng();
}

} // namespace

int main() try {
    belief_added();
    inquisition_launched();
    religion_founded();
    city_changes_religion();
    governor_appointed();
    governor_promoted();
    subscriptions();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameCore::Game::History::BeliefAddedToReligionMomentDispatcher
// XP2 test 0x29ef420
void test_0x29ef420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ef420";
}
// XP2 test 0x29ed590
void test_0x29ed590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CityChangesReligionMomentDispatcher
// XP2 test 0x29efc90
void test_0x29efc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29efc90";
}
// XP2 test 0x29ed5f0
void test_0x29ed5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernorAppointedMomentDispatcher
// XP2 test 0x29f2170
void test_0x29f2170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f2170";
}
// XP2 test 0x29ed7d0
void test_0x29ed7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed7d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::GovernorPromotedMomentDispatcher
// XP2 test 0x29f1f00
void test_0x29f1f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f1f00";
}
// XP2 test 0x29ed7b0
void test_0x29ed7b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed7b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::InquisitionLaunchedMomentDispatcher
// XP2 test 0x29f2540
void test_0x29f2540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f2540";
}
// XP2 test 0x29ed810
void test_0x29ed810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::ReligionFoundedMomentDispatcher
// XP2 test 0x29f2f50
void test_0x29f2f50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f2f50";
}
// XP2 test 0x29ed890
void test_0x29ed890() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed890";
}
#endif // XP2 scaffold
