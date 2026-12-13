#include "c6/congress_effects.hpp"
#include "c6/civics.hpp"
#include "c6/climate.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/emergency.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/policies.hpp"
#include "c6/starting_grants.hpp"
#include "c6/stats.hpp"
#include "c6/trade_operations.hpp"
#include "c6/world_turn.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6::congress;
using c6::world::Congress;
using c6::Random;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

Manager fixture() {
    Manager m;
    m.alive_majors = {0, 1, 2};
    for (auto id : m.alive_majors) m.players[id].id = id;
    m.current_turn = 121;
    return m;
}

void test_registered_congress() {
    namespace cc = c6::components;
    Manager session;
    check(!session.accumulate_start_votes && !session.established_turns &&
          session.last_regular == -1 && session.last_special == -1 && session.archive_id == 0x55ffff &&
          session.history.empty() && session.discussions.empty() && session.resolutions.empty() &&
          session.resolutions_for_injection.empty() && !session.GetParent(), "initial congress state");

    cc::Context context;
    cc::XP2Game game(context, [&](cc::Group, std::string_view name) -> cc::Factory {
        if (name == "Congress") return [&] { return std::make_unique<PlayerBinding>(session); };
        return [] { return std::make_unique<cc::Component>(); };
    });
    check(!Manager::Get(game), "missing game slot");
    game.congress_index = 1;
    game.AddComponent(std::make_unique<cc::Component>(), "Other");
    game.AddComponent(std::make_unique<cc::CongressComponent>(session), "WorldCongress");
    check(Manager::Get(game) == &session, "live world congress");

    auto& roster = game.CreatePlayerManager();
    check(roster.congress_index == 2, "XP2 Congress registration order");
    Player::Register(roster, "Congress", [&] { return std::make_unique<PlayerBinding>(session); });
    check(roster.entries.size() == 3 && roster.congress_index == 2, "registration replaces same slot");
    auto& owner = roster.roster[3];
    check(!Player::Get(roster, 3) && !Player::Edit(roster, &owner), "missing player slot");
    for (const auto& row : roster.entries) owner.AddComponent(row.create());
    owner.EditComponentByIndex(roster.congress_index)->InitializePlayer(3);
    auto& ballot = session.players.at(3);
    check(Player::Get(roster, &owner) == &ballot && Player::Edit(roster, 3) == &ballot &&
          ballot.id == 3, "registered player shares the ballot");
    Player::Edit(roster, &owner)->favor = 17;
    check(Player::Get(roster, 3)->favor == 17 && ballot.favor == 17, "favor updates reach both views");
    owner.EditComponentByIndex(roster.congress_index)->Uninitialize();
    check(!Player::Get(roster, 3), "unbound player slot");
}

void test_definition_access() {
    Manager session;
    check(!session.size() && !session.At(0), "empty resolution collection");
    session.definitions = {{0, 0xf0213344}, {1, 7}};
    auto& row = session.definitions.front();
    check(session.GetCount() == 2 && session.size() == 2 && session.At(0) == &row &&
          session.At(1) == &session.definitions.back() && !session.At(2) && !session.At(UINT32_MAX),
          "unsigned resolution index and count");
    check(!row.GetEarliestEra() && !row.GetLatestEra() && !row.GetValidationLua() &&
          !row.IsInjectionOnly(), "absent optional resolution properties");
    row.type = "RES_TEST";
    row.injection = true;
    row.earliest_name = "ERA_A";
    row.latest_name = "ERA_B";
    row.earliest_hash = 0x80000002;
    row.latest_hash = 0x90000001;
    row.validator = "";
    row.effects.push_back({1, "MOD"});
    check(row.GetTypeHash() == 0xf0213344 && row.GetTypeName() == row.type.c_str() &&
          row.GetResolutionType() == row.GetTypeName() && row.IsInjectionOnly(), "resolution identity");
    check(row.GetEarliestEra() == row.earliest_name->c_str() && row.GetEarliestEraHash() == 0x80000002 &&
          row.GetLatestEra() == row.latest_name->c_str() && row.GetLatestEraHash() == 0x90000001 &&
          row.GetValidationLua() && !*row.GetValidationLua() && &row.GetEffects() == &row.effects,
          "borrowed names, present empty validator, raw era hashes and effects");
    session.alive_majors = {3};
    Int calls = 0;
    session.validate_targets = [&](const ResolutionDefinition& definition, Int id, const auto& choices) {
        check(&definition == &row && id == 3, "validate the owning row for this voter");
        ++calls;
        return choices;
    };
    Resolution ballot(0);
    ballot.FindResolutionOptions(session, row);
    row.validator.reset();
    ballot.FindResolutionOptions(session, row);
    check(calls == 1, "only a missing validator skips processor dispatch");
}

void test_ballot_construction() {
    Resolution r(9, TargetKind::building);
    r.winner = 4;
    r.options[63] = 3;
    r.votes[1] = 14;
    Resolution copied(r);
    check(copied.type == 9 && copied.winner == 4 && copied.options == r.options &&
          copied.votes == r.votes && copied.target == r.target && r.target.use_count() == 2,
          "resolution copy retains the target");
    copied.votes[1] = 0;
    Resolution moved(std::move(copied));
    check(!copied.target && moved.target == r.target && r.target.use_count() == 2 &&
          moved.type == 9 && moved.winner == 4 && moved.options[63] == 3 && moved.votes[1] == 0 &&
          r.votes[1] == 14, "resolution move transfers ownership and preserves independent votes");
    Resolution blank;
    Resolution inactive(blank);
    check(!inactive.target && inactive.type == -1, "copy without a target");

    Discussion d(2, 7, 19, {3, 6}, 11, 1);
    d.votes[63] = -4;
    Discussion duplicate(d);
    check(duplicate.choices == d.choices && duplicate.votes == d.votes &&
          duplicate.proposer == 7 && duplicate.type == 19 && duplicate.target == 2 &&
          duplicate.applied_turn == 11 && duplicate.passed == 1, "discussion copy includes policy");
    duplicate.choices[0] = 8;
    const auto* storage = duplicate.choices.data();
    Discussion transferred(std::move(duplicate));
    check(transferred.choices.data() == storage && transferred.choices.front() == 8 &&
          transferred.votes[63] == -4 && transferred.proposer == 7 && transferred.type == 19 &&
          transferred.target == 2 && transferred.applied_turn == 11 && transferred.passed == 1 &&
          d.choices.front() == 3, "discussion move transfers independent choices");
}

void test_emergency_construction() {
    Emergency original;
    check(!original.GetNumGoals() && original.members.empty() && original.examined.empty() &&
          original.data.empty() && original.strings.empty(), "empty emergency containers");
    original.target = 5;
    original.type = 9;
    original.start = 12;
    original.end = 14;
    original.failed = true;
    original.members = {7};
    original.examined = {true, false};
    original.goals = {false, true, true};
    original.scores[7] = 100;
    original.strings = {"test"};
    original.data_type = 12;
    original.data = {77};
    Emergency copy(original);
    original.members.clear();
    original.goals.clear();
    original.strings.front().clear();
    original.data.clear();
    original.examined.clear();
    original.scores.fill(0);
    check(copy.GetNumGoals() == 3 && !copy.goals.front() && copy.examined.front() &&
          copy.members.front() == 7 && copy.scores[7] == 100 && copy.data_type == 12 &&
          copy.data.front() == 77 && copy.strings.front() == "test" && copy.target == 5 &&
          copy.type == 9 && copy.start == 12 && copy.end == 14 && copy.failed, "emergency value copy");
}

void test_manager_lifecycle() {
    Congress world;
    auto m = fixture();
    m.last_regular = 88;
    m.last_special = 90;
    m.definitions = {{0, 0x9001}, {1, 0x9002}};
    m.resolutions.emplace_back(0);
    m.discussions.emplace_back();
    m.resolutions_for_injection.emplace_back(1);
    m.history.try_emplace(4, 4);
    m.Initialize(nullptr);
    check(!m.GetParent() && m.history.contains(4) && !m.discussions.empty(), "null parent skips setup");
    m.Initialize(&world);
    check(m.GetParent() == &world && m.EditParent() == &world && world.manager == &m &&
          m.resolutions.empty() && m.discussions.empty() && m.resolutions_for_injection.empty(),
          "setup connects the scheduler and clears ballots");
    check(m.history.size() == 2 && m.FindOldResolution(0x9001)->type == -1 &&
          !m.FindOldResolution(1)->target && !m.FindOldResolution(4), "history reset per definition");
    world.elapsed = 51;
    m.players.at(0).favor = 17;
    m.resolutions.emplace_back(1);
    m.discussions.emplace_back(2, 0);
    m.history.at(0).Copy(m.resolutions.front());
    m.Uninitialize();
    check(!world.manager && m.GetParent() == &world && m.FindOldResolution(0)->type == 1,
          "detach keeps parent and ballot state");
    m.Reset();
    check(world.manager == &m && m.resolutions.empty() && m.discussions.empty() &&
          m.FindOldResolution(0)->type == -1 && m.GetLastSpecialCongressTurn() == 90 &&
          m.GetLastCongressTurn() == 88 && world.elapsed == 51 && m.players.at(0).favor == 17,
          "reset reattaches while preserving counters and player state");
    m.Uninitialize();
}

void test_policy() {
    Policy base;
    check(base.GetTarget() == -1 && base.GetPolicyType() == -1 && !base.IsVotingAllowed(Congress::regular) &&
          base.HasPlayerInteractedWith(5, Congress::regular) && base.passed == -1 && base.applied_turn == -1 &&
          base.votes == Slots{}, "base policy defaults");
    Discussion empty;
    check(empty.GetDiscussionType() == -1 && empty.GetRequestingPlayer() == -1 &&
          !empty.IsDiscussionAvailable(-1), "empty discussion");
    Manager m;
    m.discussion_definitions = {{0, 0x8111}, {1, 0xf0008888}};
    auto& row = m.discussions.emplace_back(2, 4);
    const Policy& policy = row;
    check(row.GetRequestingPlayer() == 4 && row.GetDiscussionType() == -1 &&
          policy.GetTarget() == 2 && policy.GetPolicyType() == 1 && policy.IsVotingAllowed(Congress::special),
          "discussion overrides policy methods");
    row.type = 1;
    const std::vector<Int> choices{0, 0x8111, 67, 0, static_cast<Int>(0xf0008888)};
    row.choices = choices;
    m.FilterDiscussionOptions();
    check(row.choices == choices && row.GetDiscussionType() == 1 && row.IsDiscussionAvailable(67) &&
          !row.IsDiscussionAvailable(1), "raw choices retain duplicates and invalid values");
    auto detached = row;
    check(!m.EditPolicy(base) && !m.EditPolicy(detached) && m.EditPolicy(policy) == &row &&
          !m.SubmitVotes(4, base, 1), "editing requires both a discussion and ballot identity");
}

void test_activation() {
    Congress world;
    world.segments = {{{Congress::special, 1}}, {false, true}};
    auto m = fixture();
    c6::diplomacy::Manager people;
    c6::emergency::Manager events(m, people);
    m.Initialize(&world);
    m.rules.minimum_special_interval = 3;
    m.last_special = 116;
    m.players[1].met = {0};
    m.players[2].met = {0};
    m.discussion_definitions = {{0, 0x89999999, 4}, {1, 0x81234567, -1}};
    events.definitions[4].hostile = true;
    for (Int target : {1, 2}) {
        auto& e = m.emergencies[{target, 4}];
        e.members = {0};
        e.start = 122 - target;
    }
    Discussion row(1, 0, 0);
    auto* e = m.EditDiscussionToEmergency(row);
    check(e && m.DiscussionToEmergency(static_cast<Int>(0x89999999), 1) == e &&
          !m.DiscussionToEmergency(1, 1) && !m.DiscussionToEmergency(-1, 2) &&
          !m.EditDiscussionToEmergency(Discussion(1, 0)), "discussion definition and emergency identity");
    std::vector<Hash> trace;
    m.report = [&](Int player, Hash event) { check(!player, "event recipient"); trace.push_back(event); };
    m.notify = [&](Int player, Hash kind) { check(!player, "notice recipient"); trace.push_back(kind); };
    const auto run = [&](std::vector<Hash> expected) {
        trace.clear();
        m.OnPlayerTurnStarted(0, world);
        check(trace == expected, "Congress activation event and notification order");
    };
    run({0x54e4377b, 0x363b8805, 0x54e4377b, 0x363b8805});
    m.discussions.push_back(row);
    run({0x54e4377b, 0x363b8805});
    m.current_turn = 122;
    run({});
    m.last_special = 119;
    run({});
    m.last_special = 118;
    run({0x54e4377b, 0xe3fdab07});
    world.segments.disabled[1] = false;
    run({0xfdc05d8b, 0x35600c64});
    m.segment = Congress::special;
    run({0x7179594d, 0x43b572fb, 0x3b627e38});
    m.segment = Congress::regular;
    world.segments.disabled[1] = true;
    run({0xdabc2341, 0x3b627e38});
    m.segment = Congress::resolution;
    m.last_special = 121;
    run({0x34b2426d});
    check(m.discussions.size() == 1 && !m.players.at(0).wants_meeting &&
          m.players.at(0).last_considered == -1, "notification leaves choices external");
    m.Uninitialize();
}

void test_emergency_gold() {
    auto m = fixture();
    c6::diplomacy::Manager people;
    c6::emergency::Manager manager(m, people);
    manager.definitions[1].hash = 0x87776666;
    manager.definitions[2].hash = 1;
    check(manager.FindEmergencyIndex(1) == 1 && manager.FindEmergencyIndex(0x87776666) == 1 &&
          manager.FindEmergencyIndex(99) == -1, "definition index before hash");
    auto& rows = m.emergencies.entries;
    auto add = [&](Int target, Int type, Int end, bool complete = false) -> Emergency& {
        auto& e = rows.emplace_back();
        e.target = target;
        e.type = type;
        e.members = {0};
        e.start = 109;
        e.end = end;
        e.complete = complete;
        return e;
    };
    add(-1, 1, 127);
    add(0, 1, 127);
    add(1, 2, 127);
    add(1, 1, 127).members.clear();
    add(2, 1, -1);
    add(2, 1, 119, true);
    add(2, 1, 127);
    add(1, 1, 120, true);
    c6::Treasury gold[] = {c6::Treasury(0), c6::Treasury(1), c6::Treasury(2)};
    std::vector<Int> credited;
    const auto treasury = [&](Int target) -> c6::Treasury& {
        credited.push_back(target);
        return gold[target];
    };
    PlayerSendOutGoldToEmergenciesOfType effect;
    auto& player = m.players.at(0);
    check(effect.Initialize() && effect.Apply(player, manager, treasury) && credited.empty(),
          "missing definition does nothing");
    check(effect.Initialize(321, 0x87776666) && effect.Apply(player, manager, treasury) &&
          credited == std::vector<Int>{2, 1} && !gold[0].GetGoldBalance() &&
          gold[1].GetGoldBalance() == 321 && gold[2].GetGoldBalance() == 321,
          "credit every current eligible target in store order without debiting the member");
    check(effect.Remove(player) && gold[1].GetGoldBalance() == 321 && credited.size() == 2,
          "removal succeeds without reversing grants");
    ++m.current_turn;
    check(effect.Initialize(-57, 1) && effect.Apply(player, manager, treasury) &&
          gold[2].GetGoldBalance() == 264 && gold[1].GetGoldBalance() == 321,
          "negative Q8 change and completed emergency visibility");
}

void test_player() {
    auto m = fixture();
    auto& p = m.players.at(1);
    int notifications = 0;
    p.notify_points = [&](Int id, Int delta) {
        check(id == 1 && delta == (notifications == 0 ? 3 : -4), "points delta");
        check(p.reported_points == (notifications == 0 ? 0 : 3), "report before write");
        ++notifications;
    };
    p.victory_points_q8 = 1023;
    p.DoTurn();
    p.DoTurn();
    p.victory_points_q8 = -1;
    p.DoTurn();
    check(notifications == 2 && p.reported_points == -1, "fractional victory points");

    std::vector<Int> events;
    p.favor_changed = [&](Int id, Int amount, Int reason) {
        check(id == 1 && reason == -1 && p.favor_earned == 11, "award ordering");
        events.push_back(amount);
    };
    p.ChangeDiplomaticFavor(11, -1);
    p.StoreDiplomaticFavorEnteringCongress();
    p.ChangeDiplomaticFavor(-14, -1);
    p.ChangeDiplomaticFavor(0, -1);
    check(p.entering_favor == 11 && p.favor == 0 && events == std::vector<Int>{11,-14,0},
          "report requested favor even for overdraw and zero");
    p.favor_changed = {};
    p.favor = std::numeric_limits<Int>::max();
    p.ChangeDiplomaticFavor(1, 0);
    check(!p.favor && p.favor_earned == 12, "favor wraps before clamp");
    p.favor = 7;
    m.players[3].favor = 40;
    m.StoreFavorEnteringCongress();
    check(p.entering_favor == 7 && m.players[3].entering_favor == 0, "major snapshots");

    p.ChangeResolutionEffectRefundPercent(6, 1, 70);
    p.ChangeResolutionEffectRefundPercent(6, 1, 20);
    p.ChangeResolutionEffectRefundPercent(6, 2, -10);
    check(p.refunds.size() == 2 && p.GetResolutionEffectRefundPercent(6, 1) == 90 &&
          p.GetResolutionEffectRefundPercent(6, 2) == 0, "effect refund keys and lower bound");
    p.refunds.push_back({6,1,30});
    check(p.GetResolutionEffectRefundPercent(6, 1) == 100, "sum before cap");
}

void test_lifecycle() {
    c6::influence::PlayerInfluence influence;
    c6::dismissal_commands::Player levy;
    c6::influence::EnvoyPlayer envoys{influence, levy, c6::influence::Kind::major};
    c6::trade_operations::BonusFavor routes;
    Player p;
    p.Initialize(7, true, {envoys, routes, 3, 2});
    check(p.id == 7 && p.archive_id == 0x540007 && p.slot_favor.size() == 2 &&
          p.bonus_percent.size() == 3 && routes.by_bonus.size() == 3 &&
          envoys.favor_by_bonus.size() == 3 && p.trade_route_modifier.size() == 3, "Congress archive and sizes");
    p.ChangeDiplomaticFavor(14, -1);
    p.StoreDiplomaticFavorEnteringCongress();
    p.ChangeDiplomaticFavor(-5, -1);
    p.ChangeExtraFavorPerTurn(6);
    p.SetLastTurnConsideredCongress(19);
    p.SetCongressCompletedTurn(23);
    std::vector<bool> meetings;
    p.report = [&](Hash event) {
        check(event == 0x23aceece, "meeting report type");
        meetings.push_back(p.wants_meeting);
    };
    p.ChangeWantsCongressToMeet(true);
    p.ChangeWantsCongressToMeet(true);
    p.ChangeWantsCongressToMeet(false);
    check(meetings == std::vector<bool>{true, true, false}, "report after every write");

    AdjustPlayerSendInfluenceTokenFavorByBonusType token;
    envoys.ChangeSendInfluenceTokenFavorByBonusType(1, 3);
    check(token.Initialize(-1, 1) && token.SupportsRemove() && token.Apply(envoys) &&
          envoys.GetSendInfluenceTokenFavorByBonusType(1) == 2 && token.Remove(envoys) &&
          envoys.GetSendInfluenceTokenFavorByBonusType(1) == 3, "envoy table is shared with orders");
    AdjustPlayerSendTradeRouteFavorByBonusType route;
    routes.ChangeSendTradeRouteFavorByBonusType(1, 4);
    check(route.Initialize(512, 1) && route.SupportsRemove() && route.Apply(routes) &&
          routes.GetSendTradeRouteFavorByBonusType(1) == 6 && route.Remove(routes) &&
          routes.GetSendTradeRouteFavorByBonusType(1) == 4, "route favor is shared with orders");
    AdjustPlayerTradeRouteByBonusTypeModifier modifier;
    p.ChangeSendTradeRouteByBonusTypeModifier(1, 17);
    check(modifier.Initialize(10 * 256 + 3, 1) && modifier.SupportsRemove() && modifier.Apply(p) &&
          p.GetSendTradeRouteByBonusTypeModifier(1) == 27 && modifier.Remove(p) &&
          p.GetSendTradeRouteByBonusTypeModifier(1) == 17, "separate route modifier");
    p.ChangeResolutionEffectRefundPercent(9, 1, 3);
    p.ChangeSuzerainFavorByBonusType(0, 2);
    p.ChangeFavorFromGovernmentSlots(4, 0);
    p.Reset({envoys, routes, 2, 1});
    check(p.refunds.empty() && p.bonus_percent.size() == 2 && !p.GetSuzerainFavorByBonusType(0) &&
          p.slot_favor.size() == 1 && !p.GetFavorFromGovernmentSlots(0) &&
          p.trade_route_modifier == std::vector<Int>(2) && envoys.favor_by_bonus == std::vector<Int>(2) &&
          routes.by_bonus.size() == 2 && !routes.GetSendTradeRouteFavorByBonusType(1), "reset indexed tables");
    check(p.favor == 9 && p.favor_earned == 14 && p.GetDiplomaticFavorEnteringCongress() == 14 &&
          p.GetExtraFavorPerTurn() == 6 && p.GetLastTurnConsideredCongress() == 19 &&
          p.GetCongressCompletedTurn() == 23, "balances, modifiers and turns survive reset");
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && p.id == 7 && p.favor == 9, "only archive ID cleared");
    p.Initialize(4, false, {envoys, routes, 0, 0});
    check(p.id == 4 && p.archive_id == UINT32_MAX && p.slot_favor.empty(), "nonparticipant reset");
}

void test_favor_effects() {
    auto m = fixture();
    auto& p = m.players.at(0);
    p.ChangeExtraFavorPerTurn(1);
    AdjustPlayerExtraFavorPerTurn extra;
    check(extra.Initialize(-257) && extra.SupportsRemove() && extra.Apply(p) && p.GetExtraFavorPerTurn() == -1 &&
          p.GetDiplomaticFavorPerTurn(m, false).value_q8 == -256 && extra.Remove(p) &&
          p.GetExtraFavorPerTurn() == 1, "arithmetic shift of a negative favor amount");
    p.extra_favor = INT32_MAX;
    check(extra.Initialize(256) && extra.Apply(p) && p.GetExtraFavorPerTurn() == INT32_MIN &&
          extra.Remove(p) && p.GetExtraFavorPerTurn() == INT32_MAX, "wrapped addition and removal");
    p.extra_favor = 0;
    m.rules.suzerain = 2;
    m.alive_influence = {{0, 2}, {0, -1}, {1, 2}};
    p.ChangeSuzerainFavorMultiplier(10);
    p.ChangeSuzerainFavorByBonusType(2, 5);
    AdjustPlayerSuzerainFavorMultiplier suzerain;
    AdjustPlayerSuzerainFavorByBonusType bonus;
    check(suzerain.Initialize(15 * 256 + 20) && suzerain.SupportsRemove() && suzerain.Apply(p) &&
          p.GetSuzerainFavorMultiplier() == 25 && bonus.Initialize(20 * 256, 2) &&
          bonus.SupportsRemove() && bonus.Apply(p) && p.GetSuzerainFavorByBonusType(2) == 25 &&
          m.CalculateSuzerainFavor(0) == 5, "bonus applied only to matching minor");
    check(suzerain.Remove(p) && bonus.Remove(p) && p.GetSuzerainFavorMultiplier() == 10 &&
          p.GetSuzerainFavorByBonusType(2) == 5 && m.CalculateSuzerainFavor(0) == 4, "remove both multipliers");
    AdjustPlayerBidCostModifier bid;
    p.ChangeBidCostModifier(7);
    check(bid.Initialize(-512) && bid.SupportsRemove() && bid.Apply(p) && p.bid_cost_modifier == 5 &&
          bid.Remove(p) && p.bid_cost_modifier == 7, "bid amount accumulates separately");
}

void test_culture_effects() {
    c6::civics::GameCulture game;
    c6::civics::PlayerCulture culture{game};
    AdjustPlayerBuildingFavor building;
    check(building.Initialize() && building.building == -1 && building.Apply(culture) &&
          culture.building_favor.empty(), "unresolved building does nothing");
    culture.SetFavorPerTurnFromBuilding(2, 6);
    check(building.Initialize(2, -1) && building.SupportsRemove() && building.Apply(culture) &&
          culture.GetFavorPerTurnFromBuilding(2) == 5, "building changes existing rate");
    culture.SetFavorPerTurnFromBuilding(2, 8);
    check(building.Remove(culture) && culture.GetFavorPerTurnFromBuilding(2) == 9, "read again on removal");
    AdjustPlayerTourismFavor tourism;
    check(tourism.Initialize(4 * 256 + 1, -257) && tourism.SupportsRemove() && tourism.Apply(culture) &&
          tourism.Apply(culture) && culture.tourism_into_favor == std::vector<std::pair<Int,Int>>{{4,-2},{4,-2}} &&
          tourism.Remove(culture) && culture.tourism_into_favor.empty(), "remove matching conversion pairs");

    auto m = fixture();
    auto& p = m.players.at(1);
    c6::policies::Rules rules;
    c6::policies::PlayerPolicies policies{rules};
    p.current_policies = &policies;
    p.government = policies.current = 2;
    p.slot_counts[1] = 99;
    policies.slots = {{1, 3}, {1, -1}, {0, 2}};
    policies.SetFavorPerTurnFromPolicy(3, 2);
    AdjustPlayerPolicyFavor policy;
    check(policy.Initialize(3, 511) && policy.SupportsRemove() && policy.Apply(policies) &&
          policies.GetFavorPerTurnFromPolicy(3) == 3, "add current policy rate");
    AdjustGovernmentSlotTypeGrantFavor slot;
    p.ChangeFavorFromGovernmentSlots(1, 1);
    check(slot.Initialize(1, 512) && slot.Apply(p) && p.GetFavorFromGovernmentSlots(1) == 3 &&
          p.GetDiplomaticFavorPerTurn(m, false).value_q8 == 9 * 256, "include empty slots in live government");
    policies.slots.erase(policies.slots.begin());
    check(p.GetDiplomaticFavorPerTurn(m, false).value_q8 == 3 * 256 &&
          slot.Remove(p) && p.GetFavorFromGovernmentSlots(1) == 1 &&
          policy.Remove(policies) && policies.GetFavorPerTurnFromPolicy(3) == 2, "live policy and slot changes");
}

void test_emergency_favor() {
    Player p;
    p.ChangeEmergencyMemberFavorModifier(10);
    p.ChangeEmergencyTargetFavorModifier(-20);
    AdjustPlayerEmergencyFavorModifier modifier;
    check(modifier.Initialize() && modifier.Apply(p) && modifier.Remove(p) &&
          p.GetEmergencyMemberFavorModifier() == 10 && p.GetEmergencyTargetFavorModifier() == -20,
          "both flags default off");
    check(modifier.Initialize(true, true, 15 * 256 + 255) && modifier.SupportsRemove() && modifier.Apply(p) &&
          p.GetEmergencyMemberFavorModifier() == 25 && p.GetEmergencyTargetFavorModifier() == -5,
          "member and target independently enabled");
    bool emergency = false;
    AddFavor grant;
    check(grant.Initialize(10 * 256 + 1, [&] { return emergency; }) && grant.Apply(p) && p.favor == 10,
          "ordinary grant ignores member modifier");
    emergency = true;
    check(grant.Apply(p) && p.favor == 22 && modifier.Remove(p) &&
          p.GetEmergencyMemberFavorModifier() == 40 && p.GetEmergencyTargetFavorModifier() == 10 &&
          grant.Apply(p) && p.favor == 36, "same-sign removal and live member percentage");
    check(modifier.Initialize(false, true, -1) && modifier.Apply(p) && modifier.Remove(p) &&
          p.GetEmergencyMemberFavorModifier() == 40 && p.GetEmergencyTargetFavorModifier() == 8,
          "target-only removal repeats negative amount");
    check(!grant.SupportsRemove() && !grant.Remove(p) && p.favor == 36 && p.favor_earned == 36,
          "one-shot grant cannot be reversed");
}

void test_victory_effect() {
    Player p;
    p.id = 3;
    c6::Treasury treasury{3};
    c6::stats::Stats stats{treasury, p};
    TooltippedTrackedValue tracked;
    check(tracked.Initialize({-257, 0, -1, "first"}) && tracked.amount == -2 && !tracked.divisor &&
          tracked.priority == -1 && tracked.source == c6::initialization::MakeHash("first") &&
          tracked.GetChangeAmount() == -512 && tracked.divisor == 1, "zero divisor repaired on first read");
    const auto second = c6::initialization::MakeHash("second");
    auto& steps = stats.history.diplomatic_steps;
    steps = {{tracked.source, {96}}, {second, {256}}, {tracked.source, {32}}};
    p.victory_points_q8 = 384;
    tracked.UpdateTrackedValue(stats, 0);
    check(steps.size() == 3, "zero leaves all rows unchanged");
    tracked.UpdateTrackedValue(stats, 64);
    check(steps.size() == 2 && steps[0].source == second && steps[1].points.Value() == 192 &&
          steps[1].priority == -1 && p.victory_points_q8 == 448, "merge matching steps after other sources");
    std::vector<std::tuple<Int, Int, bool, Int>> events;
    stats.diplomatic_changed = [&](Int owner, Int amount, bool resolution) {
        events.emplace_back(owner, amount, resolution, stats.GetDiplomaticVictoryPoints());
    };
    AdjustPlayerDiplomaticVP effect;
    check(effect.Initialize({5 * 256 + 7, -512, 512, "first"}, true) && effect.Apply(stats) &&
          steps.back().points.Value() == -320 && steps.back().priority == 2, "integer division before Q8");
    check(effect.Initialize({1, 256, 0, "third"}) && effect.Apply(stats) && steps.size() == 2 &&
          !effect.Remove(stats) && p.victory_points_q8 == -64 &&
          events == decltype(events){{3, -2, true, -64}, {3, 0, false, -64}},
          "signal sees updated balance even on zero and removal is rejected");
}

void test_rates() {
    auto m = fixture();
    auto& p = m.players.at(0);
    m.rules.baseline = 2;
    p.extra_favor = 1;
    m.rules.suzerain = 3;
    p.suzerain_multiplier = 25;
    p.bonus_percent = {{2, 25}, {-1, 100}};
    m.alive_influence = {{0,2}, {0,-1}, {2,2}};
    check(m.CalculateSuzerainFavor(0) == 7, "truncate each minor separately");

    m.rules.grievances_start = 10;
    m.rules.grievances = {5, -4, 1};
    p.grievances_from[0] = 800;
    m.players[1].grievances_from[0] = 17;
    m.players[2].grievances_from[0] = 5;
    check(m.CalculateGrievancesFavor(0) == -2 && m.CalculateGrievancesFavor(2) == 1,
          "incoming grievances exclude self and truncate toward zero");
    m.rules.co2 = {7, -3, 0};
    m.average_last_co2 = 60;
    p.this_co2 = 195;
    p.last_co2 = 100;
    check(m.CalculateCO2Favor(0) == -3 && m.CalculateCO2Favor(2) == 0, "climate caps");
    p.this_co2 = 170;
    check(m.CalculateCO2Favor(0) == -1, "climate delta");
    p.cities = {{true,0,true}, {true,1,true}, {false,2,true}, {true,5,false}};
    m.rules.owned_capital = -5;
    check(m.CalculateOriginalCapitalFavor(0) == -5, "only other majors' original capitals");

    p.tourism = 3;
    p.policies = 2;
    p.buildings = 4;
    p.government = 1;
    p.government_favor = 2;
    p.slot_counts = {{1, 4}, {2, 2}};
    p.slot_favor = {{1, -1}, {2, 3}};
    p.trade = 1;
    p.alliances = 4;
    p.delegation = 5;
    p.embassy = 2;
    const auto result = p.GetDiplomaticFavorPerTurn(m, true);
    const std::vector<Int> values{2,1,7,3,2,4,-1,-2,-5,8,1,4,5,2};
    check(result.value_q8 == 31 * 256 && result.steps_q8.size() == values.size(), "favor Q8");
    for (std::size_t i = 0; i < values.size(); ++i) {
        check(result.steps_q8[i] == std::pair{static_cast<Source>(i), values[i]*256}, "source order");
    }
    p.anarchy = true;
    const auto compact = p.GetDiplomaticFavorPerTurn(m, false);
    check(compact.value_q8 == 23*256 && compact.steps_q8.empty(), "anarchy removes slots");
    p.anarchy = false;
    p.government_favor = -6;
    check(p.GetDiplomaticFavorPerTurn(m, true).steps_q8.size() == 13, "nonpositive government");
    p.government_favor = 5;
    p.government = -1;
    check(p.GetDiplomaticFavorPerTurn(m, true).value_q8 == 23*256, "no government");

    c6::ResourceClimate resources;
    c6::climate::Manager climate{resources};
    m.climate = &climate;
    climate.average_last_co2 = 60;
    climate.this_co2[0] = 179;
    climate.last_co2[0] = 100;
    check(m.CalculateCO2Favor(0) == -2, "live climate overrides supplied values");
    c6::policies::Rules definitions;
    c6::policies::PlayerPolicies policies(definitions);
    p.current_policies = &policies;
    policies.slots = {{0, 0}, {1, 1}};
    policies.SetFavorPerTurnFromPolicy(0, 5);
    policies.SetFavorPerTurnFromPolicy(1, -1);
    const auto live = p.GetDiplomaticFavorPerTurn(m, true);
    check(live.value_q8 == 24 * 256 && live.steps_q8.at(4) == std::pair{Source::policies, 4 * 256} &&
          live.steps_q8.at(6) == std::pair{Source::co2, -2 * 256}, "live policies and climate");
    policies.slots.clear();
    climate.last_co2[0] = 120;
    check(p.GetDiplomaticFavorPerTurn(m, false).value_q8 == 22 * 256, "sources re-evaluated each time");
}

void test_costs() {
    Rules r;
    check(r.GetFavorCostOfVotes(-3) == 30 && r.GetFavorCostOfVotes(0) == 0 &&
          r.GetFavorCostOfVotes(1) == 0 && r.GetFavorCostOfVotes(2) == 10, "vote cost");
    check(r.GetMaxVoteswithFavor(-10) == 1 && r.GetMaxVoteswithFavor(0) == 1 &&
          r.GetMaxVoteswithFavor(29) == 2 && r.GetMaxVoteswithFavor(30) == 3, "vote limits");
    r.economic = c6::Economic{50};
    check(r.GetFavorCostOfVotes(3) == 12 && r.GetMaxVoteswithFavor(12) == 3,
          "scale five before multiplication");
}

void test_resolution() {
    auto m = fixture();
    Resolution r(2);
    check(r.GetSelectedOption() == -1 && r.GetSelectedOption(63) == -1 &&
          r.GetSelectedOption(-1) == -1 && r.winner == -1 && r.type == 2 && r.target,
          "initial resolution");
    check(!r.IsVotingAllowed(Congress::special) && r.IsVotingAllowed(Congress::regular), "segment");
    check(!r.SetPlayerVotes(-1, 3) && !r.SetPlayerVotes(64, 2) &&
          r.GetPlayerVotes(64) == 0 && r.SetPlayerVotes(63, -6) && !r.GetPlayerVotes(63),
          "resolution vote bounds");
    r.options[0] = 2;
    r.Reset(true);
    check(r.GetTotalVotes() == -64 && r.options[0] == 2, "inactive reset leaves options");
    r.Reset(false);
    r.SetPlayerVotes(0, 5);
    Resolution copy;
    copy.Copy(r);
    r.SetPlayerVotes(0, 1);
    check(copy.GetTotalVotes() == 5 && copy.target == r.target, "independent votes, shared target");

    auto& t = *r.target;
    m.alive_majors = {2,0};
    t.FindResolutionOptions(m);
    m.alive_majors = {0,1,2};
    t.SetPlayerChoiceToDefault(0);
    t.SetFinalTarget(2);
    check(t.possible[0] == std::vector<Int>{2,0} && t.chosen[2] == -1 &&
          r.DidPlayerChooseWinningTarget(0) && !r.DidPlayerChooseWinningTarget(-1), "target order");
    ResolutionDefinition d{2,102};
    d.validator = "validate";
    m.validate_targets = [](const auto& def, Int player, const std::vector<Hash>& possible)
        -> std::optional<std::vector<Hash>> {
        check(def.id == 2 && possible == std::vector<Hash>{0,1,2}, "validator input");
        if (player == 0) return std::nullopt;
        if (player == 1) return std::vector<Hash>{2,1};
        return std::vector<Hash>{};
    };
    r.FindResolutionOptions(m, d);
    check(t.possible[0].size() == 3 && t.possible[1].front() == 2 && t.possible[2].empty(),
          "per-player scripted validation");
    m.resolutions.push_back(r);
    m.definitions.push_back({2,102});
    m.FindResolutionOptions();
    check(t.possible[2].size() == 3, "rebuild options");
}

struct TargetCase { Hash kind; std::string_view key; };
constexpr TargetCase kinds[] = {
    {0x971e421c, "PlayerType"}, {0x2999974a, "ReligionType"},
    {0x855d97a5, "ResourceType"}, {0x3fb57bdb, "UnitPromotionClass"},
    {0x080d3734, "DistrictType"}, {0xff7a3d6f, "PolicyType"},
    {0x5f149060, "GovernmentType"}, {0xef09d10b, "ProjectType"},
    {0x9ecbb9d8, "GreatWorkObjectType"}, {0xa0ac91ec, "GreatPersonClassType"},
    {0x12739664, "MinorCivBonusType"}, {0xa886d6d0, "GovernorType"},
    {0xb1ee7844, "YieldType"}, {0xd8a30267, "BuildingType"},
    {0xdf6d7483, "FeatureType"}, {0x9bccf485, "OperationType"},
};

void test_targets() {
    auto m = fixture();
    m.alive_majors = {2, 0, 1};
    m.religions = {2, 1};
    Resolution empty;
    check(empty.GetResolutionType() == -1 && empty.GetWinningPlayer() == -1 &&
          !empty.GetResolutionTypeString() && empty.GetTargetTypeString(m).empty() &&
          empty.GetSelectedOption(63) == -1 && empty.GetTotalVotes() == 0, "empty resolution");
    empty.InitializeTarget();
    check(!empty.target && !Resolution(-1, TargetKind::government).target &&
          !Resolution(3, static_cast<TargetKind>(0)).target, "no inferred target for missing kind");
    empty.InitializeTarget(TargetKind::government);
    auto saved = empty.target;
    empty.InitializeTarget(static_cast<TargetKind>(0x12345678));
    check(saved && saved == empty.target, "unrecognized explicit hash leaves existing target");

    for (auto [hash, key] : kinds) {
        const auto kind = static_cast<TargetKind>(hash);
        const bool player = kind == TargetKind::player;
        const bool religion = kind == TargetKind::religion;
        m.target_definitions[kind] = {{501, "A"}, {502, "B"}, {0xf1234567, "C"}};
        Resolution r(3, kind);
        check(r.target && r.target->kind == kind && r.GetResolutionType() == 3 &&
              r.GetWinningPlayer() == -1 && r.IsBiddingAllowed(Congress::special) &&
              !r.IsBiddingAllowed(Congress::regular), "typed constructor and bidding");
        auto previous = r.target;
        r.InitializeTarget();
        check(r.target && r.target->kind == kind && r.target != previous, "definition kind fallback");
        auto& t = *r.target;
        check(t.GetResolutionTypeString() == key && r.GetResolutionTypeString() == key &&
              t.GetFinalTargetIndex() == 0 && t.chosen[1] == 0, "zeroed concrete target and key");
        t.possible[63] = t.possible[2] = {44};
        t.SubmitTarget(63, 17);
        t.FindResolutionOptions(m);
        const auto expected = player ? m.alive_majors : religion ? m.religions : std::vector<Int>{0,1,2};
        check(t.GetPossibleResolutionTargetsFor(2) == expected && t.possible[0] == expected &&
              t.possible[63] == std::vector<Int>{44} && t.chosen[63] == 17 && t.chosen[2] == -1,
              "live options rebuilt without touching other slots");
        t.possible[2].push_back(99);
        std::vector<Hash> hashes{555};
        t.GetPossibleResolutionTargetHashesFor(m, 2, hashes);
        const auto exported = player ? std::vector<Hash>{2,0,1,99} :
            religion ? std::vector<Hash>{0xf1234567,502} : std::vector<Hash>{501,502,0xf1234567};
        check(hashes == exported, "hash export resets output and skips invalid definition indices");
        const Hash returned[] = {0xf1234567, 88, 0, 502, 502};
        t.SetPossibleResolutionTargetsByHashFor(m, 2, returned);
        const std::vector<Int> raw{static_cast<Int>(0xf1234567), 88, 0, 502, 502};
        check(t.possible[2] == (player ? raw : std::vector<Int>{2,0,1,1}) &&
              t.possible[1] == expected, "ordered lookup, duplicate preservation, raw player IDs");
        t.SetPlayerChoiceToDefault(2);
        check(t.chosen[2] == t.possible[2][0], "default uses the first validated value");
        t.SubmitTarget(2, 1);
        t.SetFinalTarget(1);
        Slots indices;
        indices.fill(123);
        check(t.GetChosenTargetIndices(m, indices) == (player ? 64u : 3u) && indices == t.chosen &&
              indices[0] == -1 && indices[2] == 1 && t.GetFinalTargetIndex() == 1 &&
              r.DidPlayerChooseWinningTarget(2), "copy all voters and return collection capacity");
        check(t.GetTargetTypeString(m) == (player ? "1" : "B") &&
              r.GetTargetTypeString(m) == (player ? "1" : "B"), "modifier target type");
        t.SetFinalTarget(0xf1234567);
        if (!player) check(t.GetTargetTypeString(m) == "C", "final hash lookup");
        t.SetFinalTarget(0xffffffff);
        check(t.GetTargetTypeString(m) == (player ? "-1" : ""), "missing modifier target");
    }
}

void test_resolution_lookup() {
    auto m = fixture();
    m.definitions = {{7, 1}, {1, 0xfa321234}, {6, 0x7ff}, {2, 0x800}};
    auto& d = m.definitions[1];
    d.kind = TargetKind::building;
    check(d.GetCollectionIndex() == 1 && d.GetTargetKindHash() == 0xd8a30267 &&
          m.FindResolutionDefinition(1) == &d && m.FindResolutionDefinition(d.hash) == &d &&
          !m.FindResolutionDefinition(5000), "definition uses collection index before hash");
    check(GetResolutionTypeIndex(m.definitions, 1) == 1 &&
          GetResolutionTypeIndex(m.definitions, d.hash) == 1 &&
          m.GetResolutionIndex(static_cast<Int>(d.hash)) == 1 &&
          m.GetResolutionIndex(7) == 7 && m.GetResolutionIndex(0x800) == 2 &&
          m.GetResolutionIndex(0x7ff) == -1 && m.GetResolutionIndex(0x801) == -1 &&
          m.FindResolutionDefinition(0x7ff) == &m.definitions[2],
          "GetIndex tests the hash threshold while direct definition lookup does not");
    m.resolutions.emplace_back(6);
    m.history.try_emplace(6, 6);
    auto& r = m.resolutions.back();
    m.segment = Congress::regular;
    check(r.MatchesType(6) && !r.MatchesType(0x7ff) && !m.FindResolution(0x7ff) &&
          !m.FindOldResolution(0x7ff) && !m.GetResolutionTypeString(0x7ff) &&
          !m.SubmitResolutionVotes(1, 0x7ff, 1) && !r.votes[1] &&
          m.SubmitResolutionVotes(1, 6, 1) && r.votes[1] == 1,
          "current lookup, archived lookup and votes share index conversion");
}

void test_decisions() {
    constexpr Hash hash = 0x81234567;
    constexpr Int by_hash = static_cast<Int>(hash);
    auto m = fixture();
    m.definitions = {{5, hash}, {6, 3006}};
    std::set<const std::vector<Int>*> empty_lists;
    for (const auto& c : kinds) {
        const auto kind = static_cast<TargetKind>(c.kind);
        const bool promotion = kind == TargetKind::promotion_class;
        m.definitions.front().kind = kind;
        auto& defs = m.target_definitions[kind];
        defs = {{0x98765432, "A"}, {0x12000, "B"}};
        if (kind != TargetKind::player) {
            check(GetTargetTypeHash(defs, 0) == defs[0].hash && GetTargetTypeHash(defs, 1) == defs[1].hash &&
                  GetTargetTypeHash(defs, 2) == UINT32_MAX && GetTargetTypeHash(defs, 0x800) == 0x800 &&
                  m.GetTargetHash(kind, 0) == defs[0].hash && m.GetTargetHash(kind, 0x7ff) == UINT32_MAX &&
                  m.GetTargetHash(kind, by_hash) == hash, "typed hash conversion and pass-through");
        }

        m.resolutions.clear();
        m.resolutions.emplace_back(6, kind == TargetKind::player ? TargetKind::religion : TargetKind::player);
        m.resolutions.emplace_back(5, kind);
        m.resolutions.emplace_back(5, kind);
        auto& wrong = m.resolutions[0];
        auto& other = *wrong.target;
        other.possible[1] = {42};
        other.chosen.fill(17);
        const auto saved = other.chosen;
        other.SubmitTargetFallback(1, kind, hash);
        other.SubmitTarget(m, 1, kind, 0);
        other.SubmitTarget(m, 64, kind, by_hash);
        const auto& empty = other.EmptyTargets(kind);
        check(other.chosen == saved && empty.empty() && empty_lists.insert(&empty).second &&
              &other.GetPossibleResolutionTargetsFor(1, kind) == &empty &&
              &other.GetPossibleResolutionTargetsFor(-1, kind) == &empty,
              "wrong-kind methods skip the slot and return a stable empty vector per overload");
        std::vector<Int> out{43};
        wrong.GetResolutionTargets(1, kind, out);
        check(out.empty() && !m.SubmitResolutionDecisionFromUi(1, 6, kind, 0, 12) &&
              wrong.options[1] == -1 && m.SubmitResolutionDecision(1, 6, kind, 1, 12) &&
              wrong.options[1] == 12 && other.chosen == saved && other.possible[1] == std::vector<Int>{42},
              "wrong-kind position rejected, direct decision writes just the option");
        wrong.SubmitTargetAndOption(m, 64, kind, 1, 33);
        check(wrong.options[1] == 12 && other.chosen == saved, "option bounds independent of dispatch");

        auto& r = m.resolutions[1];
        auto& t = *r.target;
        t.possible[63] = {9, 4, 9, -1};
        t.chosen[63] = -1;
        out = {42};
        m.GetPossibleResolutionTargets(63, 99, kind, out);
        r.GetResolutionTargets(-1, kind, out);
        r.GetResolutionTargets(64, kind, out);
        check(out == std::vector<Int>{42}, "invalid player and missing resolution preserve output");
        check(r.MatchesType(5) && !wrong.MatchesType(5) &&
              &t.GetPossibleResolutionTargetsFor(63, kind) == &t.possible[63],
              "matching overload returns the player's vector");
        r.GetResolutionTargets(63, kind, out);
        check(out == t.possible[63], "resolution copies the matching vector");
        out[0] = 0;
        m.GetPossibleResolutionTargets(63, by_hash, kind, out);
        check(out == std::vector<Int>{9, 4, 9, -1}, "manager resolves the first match and copies in order");
        r.SubmitTargetAndOption(m, 63, kind, 88, -13);
        check(t.chosen[63] == 88 && r.options[63] == -13 && r.options[0] == -1,
              "direct typed write has no option or availability filter");
        check(!m.SubmitResolutionDecisionFromUi(63, 5, kind, -1, 1) &&
              !m.SubmitResolutionDecisionFromUi(63, 5, kind, 4, 1) &&
              !m.SubmitResolutionDecisionFromUi(-1, 5, kind, 0, 1) &&
              !m.SubmitResolutionDecisionFromUi(63, 99, kind, 0, 1) &&
              !m.SubmitResolutionDecision(63, 99, kind, 1, 1) &&
              t.chosen[63] == 88 && r.options[63] == -13, "rejections preserve choice");
        check(m.SubmitResolutionDecision(63, by_hash, kind, 400, 3) &&
              t.chosen[63] == 400 && r.options[63] == 3 &&
              m.SubmitResolutionDecision(63, 5, kind, by_hash, 4) == promotion &&
              t.chosen[63] == (promotion ? by_hash : 400) && r.options[63] == (promotion ? 4 : 3),
              "direct submissions use the supplied value and promotion class is unsigned");
        check(m.SubmitResolutionDecisionFromUi(63, by_hash, kind, 1, 2) &&
              t.chosen[63] == 4 && r.options[63] == 2 && m.resolutions.back().options[63] == -1 &&
              m.SubmitResolutionDecisionFromUi(63, 5, kind, 3, 0) && t.chosen[63] == -1 &&
              r.options[63] == 0 && !r.GetTotalVotes(), "list position is checked independently of value");
        r.target.reset();
        out = {13};
        r.GetResolutionTargets(63, kind, out);
        check(out == std::vector<Int>{13} && !m.SubmitResolutionDecisionFromUi(63, 5, kind, 0, 7) &&
              m.SubmitResolutionDecision(63, 5, kind, 1, 8) && r.options[63] == 8,
              "absent target leaves output intact and permits a direct option");
    }
}

void test_target_session() {
    auto m = fixture();
    Random rng;
    m.segment = Congress::regular;
    m.definitions = {{7, 3107}, {8, 3108, true}};
    auto& d = m.definitions.front();
    d.kind = TargetKind::building;
    d.validator = "custom";
    d.type = "RES_A";
    d.effects = {{1, "selected"}, {2, "rejected"}, {1, "second"}};
    m.definitions.back().kind = TargetKind::religion;
    m.religions = {2};
    m.target_definitions[TargetKind::religion] = {{301,"R0"}, {302,"R1"}, {303,"R2"}};
    auto& buildings = m.target_definitions[TargetKind::building];
    for (Hash i = 0; i < 80; ++i) buildings.push_back({1000 + i, "B" + std::to_string(i)});
    std::vector<Int> validators;
    m.validate_targets = [&](const auto& def, Int player, const std::vector<Hash>& choices)
        -> std::optional<std::vector<Hash>> {
        check(def.type == "RES_A" && def.validator == "custom" && choices.size() == 80 &&
              choices.front() == 1000 && choices.back() == 1079, "named validator and hash arguments");
        validators.push_back(player);
        if (player == 1) return std::nullopt;
        return std::vector<Hash>{1079, 4000, 1078};
    };
    m.OnNewPhaseStarted(-1, rng);
    check(validators == m.alive_majors && rng.calls == 2 && m.resolutions.size() == 2 &&
          m.resolutions[0].target->possible[0] == std::vector<Int>{79,78} &&
          m.resolutions[0].target->possible[1].size() == 80 &&
          m.resolutions[1].target->possible[1] == m.religions, "ordinary and injected target dispatch");
    auto& r = m.resolutions[0];
    check(m.SubmitResolutionDecisionFromUi(1, 3107, TargetKind::building, 78, 1),
          "explicit decision from filtered list");
    m.players[1].favor = 100;
    check(m.SubmitResolutionVotes(1, 3107, 2) && m.players[1].favor == 90, "vote by hash");
    std::vector<std::string> effects;
    m.destroy_congress_object = [&] {
        check(r.winner == -1, "previous effects removed before results");
        effects.push_back("remove");
    };
    m.RemoveEffects();
    check(effects == std::vector<std::string>{"remove"}, "destroy Congress modifier object");
    effects.clear();
    m.attach_modifier = [&](const auto& name, std::string_view key, const auto& value, bool flag) {
        check(flag && key == "BuildingType" && value == "B78" && r.target->final_target == 78,
              "large collection, favor tie break, typed modifier argument");
        effects.push_back(name);
    };
    m.OnPhaseEnded();
    check(effects == std::vector<std::string>{"remove","selected","second"} &&
          r.GetWinningPlayer() == 0 && r.target->chosen[0] == 79 &&
          m.players[1].victory_points_q8 == 512 && m.players[0].victory_points_q8 == 256 &&
          m.resolutions[1].target->final_target == 2 && rng.calls == 2,
          "victory points, defaults and winner without extra draws");
    check(m.FindResolution(3107) == &r && m.FindResolution(8) == &m.resolutions[1] &&
          !m.FindResolution(99) && !m.FindOldResolution(7) &&
          std::string_view(m.GetResolutionTypeString(3108)) == "ReligionType" &&
          !m.GetResolutionTypeString(999), "current lookup, type string and empty archive");
    auto shared = r.target;
    m.validate_resolutions = [](const auto&) { return std::vector<Hash>{8, 999}; };
    m.OnNewPhaseStarted(0, rng);
    check(!m.FindResolution(7) && m.FindResolution(3108) && m.FindOldResolution(3107) &&
          m.FindOldResolution(7)->target == shared && !m.FindOldResolution(999) && rng.calls == 3,
          "archive target sharing and processor index lookup");
}

void test_session_queries() {
    auto m = fixture();
    m.resolutions.emplace_back(2);
    m.discussion_definitions = {{3,103,9}, {4,104,10}};
    m.discussions = {{0,1,3,{},8}, {1,1,4,{},9}, {2,0,3,{},10}};
    m.emergencies[{0,9}] = {0,9,8,15};
    m.emergencies[{1,10}] = {1,10,9,12,true};
    std::vector<const Discussion*> items{nullptr};
    std::vector<Int> ids{44};
    m.GetItemsFromLastSession(items, ids);
    check(items.empty() && ids.empty() && m.GetLastCongressTurn() == -1, "no session");
    m.last_regular = 9;
    m.GetItemsFromLastSession(items, ids);
    check(m.GetLastCongressTurn() == 9 && ids == std::vector<Int>{2} &&
          items == std::vector<const Discussion*>{&m.discussions[1], &m.discussions[2]} &&
          items[0]->IsNew(10) && !items[1]->IsNew(10), "regular threshold and prior-turn test");
    m.last_special = 10;
    m.GetItemsFromLastSession(items, ids);
    check(ids.empty() && items == std::vector<const Discussion*>{&m.discussions[2]}, "special threshold");
    m.last_regular = 10;
    m.GetItemsFromLastSession(items, ids);
    check(items.empty() && ids.empty(), "same-turn tie reports neither");
    for (Hash segment : {Congress::regular, Congress::special, Congress::resolution}) {
        m.segment = segment;
        items.push_back(nullptr);
        check(!m.GetActiveDiscussions(items) && items.empty(), "active discussions gated");
    }
    m.segment = 0;
    check(m.GetActiveDiscussions(items) && items == std::vector<const Discussion*>{&m.discussions[0]},
          "only discussions with active emergencies");
}

void test_stock_validation() {
    auto m = fixture();
    auto& stock = m.stock_validation.emplace();
    auto& rows = m.target_definitions;
    rows[TargetKind::resource] = {{401,"A"}, {402,"B"}, {403,"C"}, {404,"D"}};
    stock.resources = {{401,{true,0,0,1}}, {402,{true,0,1,0}},
                       {403,{false,1,1,1,4}}, {404,{true,1,0,0}}};
    stock.consumption_resources = {403,403,401,405};
    m.definitions = {{0,101}, {1,102}, {2,103}, {3,104}};
    m.definitions[0].type = "WC_RES_DIPLOVICTORY";
    m.definitions[1].type = "WC_RES_LUXURY";
    m.definitions[2].type = "WC_RES_WORLD_RELIGION";
    m.definitions[3].type = "WC_RES_TRADE_TREATY";
    m.definitions[3].validator = "WC_Validate_TradeTreaty";
    m.players[0].met = {2};
    m.players[2].met = {0};
    m.segment = Congress::regular;
    Random rng;
    m.OnNewPhaseStarted(-1, rng);
    check(m.resolutions.size() == 1 && rng.calls == 1 && m.FindResolution(3) &&
          m.FindResolution(3)->target->possible[0] == std::vector<Int>{0,2} &&
          m.FindResolution(3)->target->possible[1] == std::vector<Int>{1},
          "stock resolution admission and individual contact checks");
    m.religions = {1};
    stock.resources[402].map_count = 1;
    stock.diplomatic_victory = true;
    const std::vector<Hash> all{104,102,101,103};
    check(stock.CanUseResolutions(m, all) == all, "live religion, victory and sea luxury");
    ResolutionDefinition d{4,105};
    auto validate = [&](const char* validator, Int player = 0) {
        d.validator = validator;
        return stock.Validate(m, d, player, {801,802});
    };
    auto expect = [&](const char* validator, const std::vector<Hash>& wanted) {
        check(validate(validator) == wanted, validator);
    };
    expect("WC_Validate_LuxuryBan", {402});
    stock.resources[402].map_count = 0;
    stock.resources[404].map_count = 2;
    expect("WC_Validate_LuxuryBan", {402});
    expect("WC_Validate_PowerResourceBan", {403,403});
    for (auto name : {"WC_Validate_BorderControl", "WC_Validate_MigrationTreaty",
                      "WC_Validate_ArmsControlTreaty", "WC_Validate_DiploVictory"})
        expect(name, {0,2});
    expect("WC_Validate_GreatWorkObjects", {801,802});
    check(!validate("unknown"), "unbound processor fails");
    rows[TargetKind::district] = {{601,"DISTRICT_CAMPUS"}, {602,"DISTRICT_CITY_CENTER"},
                                  {603,"DISTRICT_TEST"}, {604,"DISTRICT_GOVERNMENT"}};
    stock.district_tech_era[601] = 2;
    stock.district_civic_era[604] = 3;
    m.chronology = 1;
    expect("WC_Validate_UrbanDevelopment", {602});
    m.chronology = 2;
    expect("WC_Validate_UrbanDevelopment", {601,602});
    m.chronology = 3;
    expect("WC_Validate_UrbanDevelopment", {601,602,604});
    const std::vector<TargetDefinition> trio{{501,"A"}, {502,"B"}, {503,"C"}};
    for (auto kind : {TargetKind::great_person_class, TargetKind::project, TargetKind::governor,
                      TargetKind::government, TargetKind::policy, TargetKind::unit_operation})
        rows[kind] = trio;
    expect("WC_Validate_Patronage", {801,802});
    stock.available_class = [](Int i) { return i == 2; };
    expect("WC_Validate_Patronage", {503});
    stock.available_class = [](Int i) { return i == 0; };
    expect("WC_Validate_Patronage", {501});
    stock.space_projects = {501};
    stock.wmd_projects = {503};
    expect("WC_Validate_PublicWorks", {501,503});
    stock.trait_governors = {502};
    expect("WC_ValidateGovernanceDoctrine", {501,503});
    stock.wildcard_governments = {502};
    expect("WC_Validate_WorldIdeology", {502});
    stock.offensive_spy_probabilities = {{501,0},{503,2}};
    expect("WC_Validate_ESPIONAGE_PACT", {503});
    stock.unlocked = [](Int player, Hash hash) { return !player && hash < 503; };
    stock.obsolete = [](Int, Hash hash) { return hash == 501; };
    expect("WC_Validate_PolicyTreaty", {502});
    check(validate("WC_Validate_PolicyTreaty", 1)->empty(), "policy availability is per player");
    rows[TargetKind::promotion_class] = {{700,"PROMOTION_CLASS_MELEE"}, {701,"OTHER"}};
    rows[TargetKind::yield] = {{702,"YIELD_GOLD"}, {703,"YIELD_FOOD"}, {704,"YIELD_FAITH"}};
    rows[TargetKind::feature] = {{705,"FEATURE_MARSH"}, {706,"OTHER"}};
    rows[TargetKind::building] = {{707,"OTHER"}, {708,"BUILDING_POWER_PLANT"}};
    expect("WC_Validate_MILITARY_ADVISORY", {700});
    expect("WC_Validate_YieldBan", {702,704});
    expect("WC_Validate_DeforestationFeature", {705});
    expect("WC_Validate_PowerBuilding", {708});
}

void test_submission() {
    auto m = fixture();
    m.definitions = {{2,3102}};
    auto& r = m.resolutions.emplace_back(2);
    auto& p = m.players.at(1);
    p.favor = 70;
    std::vector<Int> events;
    p.favor_changed = [&](Int, Int amount, Int reason) {
        events.push_back(reason);
        events.push_back(amount);
    };
    check(!m.SubmitResolutionVotes(1, 2, 3) && p.favor == 70 && events.empty(), "wrong phase");
    m.segment = Congress::regular;
    check(!m.SubmitResolutionVotes(-1, 2, 3) && !m.SubmitResolutionVotes(1, 3, 3), "unknown votes");
    check(m.SubmitResolutionVotes(1, 3102, -2) && !r.votes[1] && p.favor == 60,
          "negative resolution charged and clamped");
    check(m.SubmitResolutionVotes(1, 2, 5) && r.votes[1] == 4 && !p.favor, "favor cap");
    check(m.SubmitResolutionVotes(1, 2, 0) && !r.votes[1] &&
          events == std::vector<Int>{1,-10,1,-60,1,0}, "overwrite without refund");

    auto& d = m.discussions.emplace_back();
    auto detached = d;
    check(!m.SubmitVotes(1, detached, 1) && !d.SetPlayerVotes(64, 4) &&
          !d.GetPlayerVotes(-1), "discussion identity and bounds");
    check(d.IsVotingAllowed(Congress::regular) && !d.IsVotingAllowed(Congress::resolution) &&
          !d.HasPlayerInteractedWith(0, Congress::regular) && d.HasPlayerInteractedWith(0, 0),
          "interaction outside segment");
    m.segment = Congress::special;
    p.favor = 12;
    check(m.SubmitVotes(1, d, -5) && p.favor == 2 && d.GetPlayerVotes(1) == -2 &&
          d.HasPlayerInteractedWith(1, m.segment) && events[6] == 2, "signed discussion");
    check(d.SetPlayerVotes(63, -3) && d.GetPlayerVotes(63) == -3, "signed vote storage");
    m.has_player_manager = false;
    check(!m.SubmitVotes(1, d, 0) && d.votes[1] == -2, "reject detached player manager");
}

void test_winner() {
    auto m = fixture();
    Resolution r(8);
    auto& t = *r.target;
    t.FindResolutionOptions(m);
    t.possible[1] = {2};
    check(r.CalculateWinningPlayer(m) == 0 && r.votes[1] == 1 && r.options[1] == 1 &&
          t.chosen[1] == 2 && t.final_target == 0, "zero votes take first available target");
    r.votes[0] = 2;
    r.votes[1] = 2;
    r.votes[2] = 2;
    t.chosen[0] = 1;
    t.chosen[1] = 2;
    t.chosen[2] = 0;
    m.players[0].favor = 20;
    m.players[1].favor = 1;
    m.players[2].favor = 30;
    check(r.CalculateWinningPlayer(m) == 0 && t.final_target == 2, "favor fraction breaks tie");
    r.votes[0] = r.votes[1] = r.votes[2] = 1;
    check(r.CalculateWinningPlayer(m) == 0 && t.final_target == 2, "least balance breaks free tie");
    r.votes[0] = 2;
    r.votes[1] = 1;
    r.votes[2] = 3;
    t.chosen[0] = t.chosen[1] = 1;
    m.players[0].favor = m.players[1].favor = 0;
    m.players[2].favor = 30;
    check(r.CalculateWinningPlayer(m) == 0 && t.final_target == 0,
          "running costs make both shares one half, larger spend wins");
    r.votes[0] = r.votes[1] = r.votes[2] = 1;
    t.chosen[1] = 2;
    m.players[0].favor = 20;
    m.players[1].favor = 1;
    r.options[0] = r.options[1] = r.options[2] = 2;
    check(r.CalculateWinningPlayer(m) == 0 && t.final_target == 0, "second option uses first supporters");
    r.options[2] = 1;
    r.votes[2] = 2;
    check(r.CalculateWinningPlayer(m) == 2 && t.final_target == 0, "higher target peak wins equal side totals");
    t.chosen[0] = t.chosen[1] = 2;
    check(r.CalculateWinningPlayer(m) == 0 && t.final_target == 2, "lower voter slot wins equal peak");

    r.votes[0] = 3;
    r.votes[1] = 3;
    r.votes[2] = 3;
    t.chosen[1] = 1;
    AdjustPlayerFavorRefundForSuccessfulResolution refund;
    check(refund.Initialize(m) && refund.resolution == -1 && !refund.option && !refund.percent,
          "missing resolution still initializes");
    m.definitions = {{8,108}};
    m.definitions.front().effects = {{1,"first"}, {2,"second"}};
    check(refund.Initialize(m, 8, 3 * 256, 256) && refund.Apply(m.players[0]) &&
          m.players[0].GetResolutionEffectRefundPercent(8, 3) == 1 && refund.Remove(m.players[0]) &&
          !m.players[0].GetResolutionEffectRefundPercent(8, 3), "unmatched effect still creates refund");
    check(refund.Initialize(m, 8, 2 * 256 + 1, 25 * 256 + 4) && refund.SupportsRemove() &&
          refund.Apply(m.players[0]), "winning option refund modifier");
    c6::Treasury gold(0);
    c6::stats::Stats stats{gold, m.players.at(0)};
    m.players.at(0).statistics = &stats;
    Int signals = 0;
    stats.diplomatic_changed = [&](Int id, Int delta, bool resolution) {
        check(id == 0 && delta == 1 && !resolution && stats.GetDiplomaticVictoryPoints() == 256,
              "voting point signal sees the new total");
        ++signals;
    };
    m.RefundVotes(r);
    check(m.players[0].favor == 27 && m.players[0].victory_points_q8 == 256 &&
          m.players[1].favor == 16 && m.players[2].favor == 60,
          "winning effect, wrong target and wrong option refunds");
    check(signals == 1 && stats.history.diplomatic_steps.size() == 1 &&
          stats.history.diplomatic_steps.front().source ==
              c6::initialization::MakeHash("LOC_DVP_TOOLTIP_AGREEING_RESOLUTIONS"), "voting point source");
    m.definitions = {{8,108}};
    m.definitions.front().effects = {{2, "first"}, {1, "skip"}, {2, "last"}};
    std::vector<std::string> applied;
    m.attach_modifier = [&](const auto& id, std::string_view key, const auto& value, bool flag) {
        check(key == "PlayerType" && value == "2" && flag, "modifier target");
        applied.push_back(id);
    };
    m.ApplyResolution(r);
    check(applied == std::vector<std::string>{"first","last"}, "selected effect order");
    m.change_victory_points = [](Player& p, Int amount) { p.victory_points_q8 += 512 * amount; };
    m.RefundVotes(r);
    check(m.players[0].victory_points_q8 == 768, "external stats subscriber");
}

void test_sessions() {
    auto m = fixture();
    Congress world;
    world.turns_between_sessions = 30;
    world.elapsed = 19;
    check(m.GetTurnsUntilNextNormalSession(world) == 11, "before first session");
    m.last_regular = 110;
    check(m.GetTurnsUntilNextNormalSession(world) == 19, "since last session");
    m.last_regular = 121;
    check(!m.GetTurnsUntilNextNormalSession(world), "during session");
    m.last_special = 119;
    m.rules.minimum_special_interval = 2;
    world.initial_era = 2;
    world.era = 2;
    check(!m.CanCallSpecialSession(world), "strict special interval");
    m.last_special = 121;
    check(m.CanCallSpecialSession(world), "same-turn exception");
    world.era = 1;
    check(!m.CanCallSpecialSession(world), "era gate");
    world.era = 2;
    m.last_special = 118;

    m.discussion_definitions = {{3, 103, 9}};
    m.rules.emergency_cost = 10;
    m.players[0].favor = 4;
    check(!m.SubmitDiscussionDecision(0, 2, 999, world) && m.players[0].favor == 4,
          "reject unknown discussion");
    check(m.SubmitDiscussionDecision(0, 2, 103, world) && m.players[0].favor == 0,
          "charge at most available favor");
    check(m.FindDiscussion(0, 2) == &m.discussions.front() && !m.FindDiscussion(2, 0),
          "proposer and target order");
    check(!m.GetWorldCongressHasDiscussions(), "missing emergency");
    auto& e = m.emergencies[{2,9}];
    e = {2,9,100,-1,false,false,{0,2},12};
    e.hostile = true;
    check(m.DiscussionToEmergency(m.discussions.front()) == &e &&
          m.GetWorldCongressHasDiscussions(), "pending discussion");
    e.expired = true;
    check(!m.GetWorldCongressHasDiscussions(), "expired discussion");
    e.expired = false;
    m.SubmitDiscussionDecision(1, 2, 3, world);

    Random rng;
    m.segment = Congress::special;
    std::vector<Signal> signals;
    m.signal = [&](Signal signal, Int) { signals.push_back(signal); };
    m.prepare_emergency = [&](Int target, Int type) {
        check(target == 2 && type == 9 && m.discussions.size() == 1 &&
              m.discussions[0].proposer == 0, "special dedup before preparation");
        m.players[0].favor = 12;
    };
    m.OnNewPhaseStarted(-1, rng);
    check(m.IsInSession() && m.last_special == 121 && rng.calls == 0 &&
          m.players[0].entering_favor == 12 &&
          signals == std::vector<Signal>{Signal::special_start,Signal::special_event,
                                         Signal::special_ready}, "special callback order");

    std::vector<Hash> reasons{123};
    std::vector<const Discussion*> ballot;
    check(m.GetDiscussionsToVoteOn(ballot, reasons, 0) && ballot.size() == 1 &&
          reasons == std::vector<Hash>{123, 0x132c85afu}, "unmet restriction and reason append");
    m.players[0].met.insert(2);
    m.players[1].met.insert(2);
    m.GetDiscussionsToVoteOn(ballot, reasons, 0);
    m.GetDiscussionsToVoteOn(ballot, reasons, 1);
    m.GetDiscussionsToVoteOn(ballot, reasons, 2);
    e.hostile = false;
    m.GetDiscussionsToVoteOn(ballot, reasons, 2);
    check(reasons == std::vector<Hash>{123,0x132c85afu,0x16032d43u,0x3b9d34a2u,
                                       0xe828215bu,0x40aeebb6u}, "special restrictions");
    std::vector<Discussion*> apply;
    m.GetDiscussionsToApplyThisTurn(apply);
    check(apply.size() == 1 && apply[0] == ballot[0], "pending emergency");
    auto& d = m.discussions[0];
    d.votes[0] = 3;
    d.votes[1] = -2;
    std::vector<Int> rejected;
    m.reject_emergency = [&](Int id, Int, Int) { rejected.push_back(id); };
    m.OnPhaseEnded();
    check(d.passed == 1 && d.applied_turn == 121 && e.start == 121 && e.end == 134 &&
          rejected.size() == 63 && rejected.front() == 1 && rejected.back() == 63 &&
          m.players[1].favor == 10, "pass, reject nonpositive voters and refund");
    m.GetDiscussionsToApplyThisTurn(apply);
    check(apply.empty(), "active emergency excluded");
    d.votes[0] = -2;
    d.votes[1] = 3;
    m.ApplyDiscussion(d);
    check(!d.passed && e.complete && e.end == 121, "majority without member support fails");
    m.RefundVotes(d);
    check(m.players[1].favor == 40 && m.players[0].favor == 12, "failed side refund");
}

void test_regular() {
    Random rng;
    rng.seed = 11;
    std::vector<Int> pool{2,16,7,8};
    check(RemoveAtRandom(pool, rng) == 8 && pool == std::vector<Int>{2,16,7} &&
          rng.calls == 1 && rng.seed == 3548745448u, "random removal");
    rng.seed = 11;
    rng.calls = 0;

    auto m = fixture();
    m.alive_majors = {0,1};
    m.players[0].favor = 20;
    m.segment = Congress::regular;
    m.definitions = {{2,102}, {16,116}, {7,107}, {8,108}, {9,109,false,4}, {10,110,false,{},2}};
    m.chronology = 3;
    m.validate_resolutions = [](const std::vector<Hash>& candidates) {
        check(candidates == std::vector<Hash>{102,116,107,108}, "era-filtered script input");
        return candidates;
    };
    m.resolutions.emplace_back(8).votes[0] = 10;
    std::vector<std::pair<Signal,Int>> order;
    m.signal = [&](Signal signal, Int arg) {
        if (signal == Signal::regular_start)
            check(m.last_regular == 121 && m.resolutions.at(0).type == 8, "start before archive");
        if (signal == Signal::resolved) check(m.resolutions[1].winner == 0, "all winners before apply");
        order.emplace_back(signal,arg);
    };
    m.has_player_manager = false;
    m.OnNewPhaseStarted(-1, rng);
    check(rng.calls == 0 && order.empty(), "no manager");
    m.has_player_manager = true;
    m.OnNewPhaseStarted(-1, rng);
    check(m.history.at(8).votes[0] == 10 && m.players[0].entering_favor == 20 &&
          rng.calls == 3 && rng.seed == 745227174u, "archive, skip first repeat, snapshot");
    std::vector<Int> ballot{88};
    check(m.GetResolutionsToVoteOn(ballot, 0) && ballot == std::vector<Int>{2,16},
          "turn 121 recorded ballot fields with synthetic inputs");
    for (const auto& r : m.resolutions) {
        check(!r.votes[0] && !r.votes[1] && r.options[0] == -1 && r.options[1] == -1 &&
              r.winner == -1 && r.target, "pending ballot");
    }
    check(!m.GetResolutionsToDecideOn(ballot, 0) && ballot.empty(), "wrong decision segment");
    m.OnPhaseEnded();
    check(order == std::vector<std::pair<Signal,Int>>{{Signal::regular_start,-1},
          {Signal::regular_ready,-1},{Signal::remove_effects,-1},{Signal::resolved,2},
          {Signal::apply_resolution,2},{Signal::resolved,16},{Signal::apply_resolution,16}},
          "phase end signal order");
    check(m.players[0].victory_points_q8 == 512 && m.players[1].victory_points_q8 == 512 &&
          rng.calls == 3, "zero fallback and award for each matching target");
    m.segment = Congress::resolution;
    check(m.GetResolutionsToDecideOn(ballot, 0) && ballot == std::vector<Int>{2,16} &&
          !m.GetActiveResolutions(ballot) && ballot.empty(), "decision segment");
    m.segment = 0;
    m.OnNewPhaseStarted(static_cast<Int>(Congress::regular), rng);
    m.OnPhaseEnded();
    check(order.size() == 10 && order[7].first == Signal::closed &&
          order[9] == std::pair{Signal::notify_results,1}, "closing notification order");
    check(m.GetActiveResolutions(ballot) && ballot == std::vector<Int>{2,16} &&
          !m.GetResolutionsToVoteOn(ballot, 0) && ballot.empty(), "normal phase");

    m.signal = {};
    m.segment = Congress::regular;
    m.definitions = {{9,109,true,4}};
    m.validate_resolutions = {};
    m.OnNewPhaseStarted(0, rng);
    check(rng.calls == 4 && m.resolutions.at(0).type == 9, "failed processor keeps all bits");
    m.validate_resolutions = [](const auto&) { return std::vector<Hash>{}; };
    m.OnNewPhaseStarted(0, rng);
    check(rng.calls == 4 && m.GetResolutionsToVoteOn(ballot, 0) && ballot.empty(),
          "successful empty script result");
    m.definitions = {{2,102}, {16,116}, {7,107}, {8,108}};
    m.validate_resolutions = {};
    m.resolutions.emplace_back(2);
    rng.seed = 11;
    m.OnNewPhaseStarted(0, rng);
    check(rng.calls == 7 && m.GetResolutionsToVoteOn(ballot, 0) &&
          ballot == std::vector<Int>{8,2}, "only first draw is compared with prior resolutions");
    m.definitions = {{2,102}};
    m.definitions.front().kind = static_cast<TargetKind>(111);
    m.OnNewPhaseStarted(0, rng);
    check(!m.resolutions.at(0).target && rng.calls == 8, "unknown target survives an unvalidated draw");
}

void test_injections() {
    auto m = fixture();
    Random rng;
    m.discussion_definitions = {{3,103,9},{4,104,10}};
    m.emergencies[{-1,9}] = {-1,9,10,-1,false,false,{0,1,2},5};
    m.emergencies[{1,10}] = {1,10,10,-1,false,false,{0},5};
    m.FindDiscussionInjections(rng);
    check(rng.calls == 1 && m.discussions.at(0).type == 103 &&
          m.discussions[0].choices == std::vector<Int>{103}, "untargeted discussion hash");
    m.discussions.push_back({1,0,4});
    m.discussions.push_back({1,2,4,{},12,0});
    m.segment = Congress::regular;
    m.OnNewPhaseStarted(0, rng);
    check(m.discussions.size() == 2 && m.discussions[0].target == 1 &&
          m.discussions[1].target == -1 && rng.calls == 2, "regular carry over and injection");
    std::vector<const Discussion*> ballot;
    std::vector<Hash> reasons;
    check(m.GetDiscussionsToVoteOn(ballot, reasons, 0) && ballot.size() == 1 &&
          ballot[0] == &m.discussions[1] && reasons[0] == 0x16032d43u, "regular discussion ballot");
    m.discussions[1].votes[1] = 2;
    m.OnPhaseEnded();
    check(m.discussions[1].votes[0] == -1 && m.discussions[1].votes[2] == -1 &&
          !m.discussions[1].passed && m.discussions[0].passed == -1, "member default and tied rejection");
}
} // namespace

int main() {
    try {
        test_registered_congress();
        test_definition_access();
        test_ballot_construction();
        test_emergency_construction();
        test_manager_lifecycle();
        test_policy();
        test_activation();
        test_emergency_gold();
        test_player();
        test_lifecycle();
        test_favor_effects();
        test_culture_effects();
        test_emergency_favor();
        test_victory_effect();
        test_rates();
        test_costs();
        test_resolution();
        test_targets();
        test_resolution_lookup();
        test_decisions();
        test_stock_validation();
        test_target_session();
        test_session_queries();
        test_submission();
        test_winner();
        test_sessions();
        test_regular();
        test_injections();
    } catch (const std::exception& e) {
        std::cerr << "congress: " << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Congress::Discussion
// XP2 test 0x2c4f630
void test_0x2c4f630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4f630";
}
// XP2 test 0x2c4e4d0
void test_0x2c4e4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4e4d0";
}
// XP2 test 0x2c4fec0
void test_0x2c4fec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4fec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Manager
// XP2 test 0x2c49d80
void test_0x2c49d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c49d80";
}
// XP2 test 0x2c4a260
void test_0x2c4a260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4a260";
}
// XP2 test 0x2c4a310
void test_0x2c4a310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4a310";
}
// XP2 test 0x2c4d580
void test_0x2c4d580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4d580";
}
// XP2 test 0x2c4d630
void test_0x2c4d630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4d630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Policy
// XP2 test 0x2c4ff30
void test_0x2c4ff30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4ff30";
}
// XP2 test 0x2c50a50
void test_0x2c50a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c50a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Resolution
// XP2 test 0x2c4f4c0
void test_0x2c4f4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c4f4c0";
}
// XP2 test 0x2c50ec0
void test_0x2c50ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c50ec0";
}
// XP2 test 0x2c542a0
void test_0x2c542a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c542a0";
}
// XP2 test 0x2c56780
void test_0x2c56780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c56780";
}
// XP2 test 0x2c56820
void test_0x2c56820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c56820";
}
// XP2 test 0x2c568c0
void test_0x2c568c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c568c0";
}
// XP2 test 0x280cdc0
void test_0x280cdc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x280cdc0";
}
// XP2 test 0x2c58440
void test_0x2c58440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58440";
}
// XP2 test 0x2c58460
void test_0x2c58460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58460";
}
// XP2 test 0x2c58420
void test_0x2c58420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionBuildingTarget
// XP2 test 0x2c5f560
void test_0x2c5f560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f560";
}
// XP2 test 0x2c63aa0
void test_0x2c63aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c63aa0";
}
// XP2 test 0x2c5de80
void test_0x2c5de80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5de80";
}
// XP2 test 0x2c5dfe0
void test_0x2c5dfe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5dfe0";
}
// XP2 test 0x2c5e0a0
void test_0x2c5e0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5e0a0";
}
// XP2 test 0x2c5e310
void test_0x2c5e310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5e310";
}
// XP2 test 0x2c5e430
void test_0x2c5e430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5e430";
}
// XP2 test 0x2c5e490
void test_0x2c5e490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5e490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionDistrictTarget
// XP2 test 0x2c5f3b0
void test_0x2c5f3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f3b0";
}
// XP2 test 0x2c62f60
void test_0x2c62f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c62f60";
}
// XP2 test 0x2c5a010
void test_0x2c5a010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a010";
}
// XP2 test 0x2c5a170
void test_0x2c5a170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a170";
}
// XP2 test 0x2c5a230
void test_0x2c5a230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a230";
}
// XP2 test 0x2c5a4a0
void test_0x2c5a4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a4a0";
}
// XP2 test 0x2c5a5c0
void test_0x2c5a5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a5c0";
}
// XP2 test 0x2c5a620
void test_0x2c5a620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionFeatureTarget
// XP2 test 0x2c5f590
void test_0x2c5f590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f590";
}
// XP2 test 0x2c63be0
void test_0x2c63be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c63be0";
}
// XP2 test 0x2c5e570
void test_0x2c5e570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5e570";
}
// XP2 test 0x2c5e6d0
void test_0x2c5e6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5e6d0";
}
// XP2 test 0x2c5e790
void test_0x2c5e790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5e790";
}
// XP2 test 0x2c5ea00
void test_0x2c5ea00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5ea00";
}
// XP2 test 0x2c5eb20
void test_0x2c5eb20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5eb20";
}
// XP2 test 0x2c5eb80
void test_0x2c5eb80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5eb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernmentTarget
// XP2 test 0x2c5f410
void test_0x2c5f410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f410";
}
// XP2 test 0x2c631e0
void test_0x2c631e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c631e0";
}
// XP2 test 0x2c5adf0
void test_0x2c5adf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5adf0";
}
// XP2 test 0x2c5af50
void test_0x2c5af50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5af50";
}
// XP2 test 0x2c5b010
void test_0x2c5b010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b010";
}
// XP2 test 0x2c5b280
void test_0x2c5b280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b280";
}
// XP2 test 0x2c5b3a0
void test_0x2c5b3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b3a0";
}
// XP2 test 0x2c5b400
void test_0x2c5b400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernorTarget
// XP2 test 0x2c5f500
void test_0x2c5f500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f500";
}
// XP2 test 0x2c63820
void test_0x2c63820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c63820";
}
// XP2 test 0x2c5d0a0
void test_0x2c5d0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d0a0";
}
// XP2 test 0x2c5d200
void test_0x2c5d200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d200";
}
// XP2 test 0x2c5d2c0
void test_0x2c5d2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d2c0";
}
// XP2 test 0x2c5d530
void test_0x2c5d530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d530";
}
// XP2 test 0x2c5d650
void test_0x2c5d650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d650";
}
// XP2 test 0x2c5d6b0
void test_0x2c5d6b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatPersonClassTarget
// XP2 test 0x2c5f4a0
void test_0x2c5f4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f4a0";
}
// XP2 test 0x2c635a0
void test_0x2c635a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c635a0";
}
// XP2 test 0x2c5c2c0
void test_0x2c5c2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c2c0";
}
// XP2 test 0x2c5c420
void test_0x2c5c420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c420";
}
// XP2 test 0x2c5c4e0
void test_0x2c5c4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c4e0";
}
// XP2 test 0x2c5c750
void test_0x2c5c750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c750";
}
// XP2 test 0x2c5c870
void test_0x2c5c870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c870";
}
// XP2 test 0x2c5c8d0
void test_0x2c5c8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatWorkObjectTarget
// XP2 test 0x2c5f470
void test_0x2c5f470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f470";
}
// XP2 test 0x2c63460
void test_0x2c63460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c63460";
}
// XP2 test 0x2c5bbd0
void test_0x2c5bbd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5bbd0";
}
// XP2 test 0x2c5bd30
void test_0x2c5bd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5bd30";
}
// XP2 test 0x2c5bdf0
void test_0x2c5bdf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5bdf0";
}
// XP2 test 0x2c5c060
void test_0x2c5c060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c060";
}
// XP2 test 0x2c5c180
void test_0x2c5c180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c180";
}
// XP2 test 0x2c5c1e0
void test_0x2c5c1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionMinorCivBonusTarget
// XP2 test 0x2c5f4d0
void test_0x2c5f4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f4d0";
}
// XP2 test 0x2c636e0
void test_0x2c636e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c636e0";
}
// XP2 test 0x2c5c9b0
void test_0x2c5c9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5c9b0";
}
// XP2 test 0x2c5cb10
void test_0x2c5cb10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5cb10";
}
// XP2 test 0x2c5cbd0
void test_0x2c5cbd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5cbd0";
}
// XP2 test 0x2c5ce40
void test_0x2c5ce40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5ce40";
}
// XP2 test 0x2c5cf60
void test_0x2c5cf60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5cf60";
}
// XP2 test 0x2c5cfc0
void test_0x2c5cfc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5cfc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPlayerTarget
// XP2 test 0x2c5f2f0
void test_0x2c5f2f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f2f0";
}
// XP2 test 0x2c62a60
void test_0x2c62a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c62a60";
}
// XP2 test 0x2c584f0
void test_0x2c584f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c584f0";
}
// XP2 test 0x2c58620
void test_0x2c58620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58620";
}
// XP2 test 0x2c586e0
void test_0x2c586e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c586e0";
}
// XP2 test 0x2c58910
void test_0x2c58910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58910";
}
// XP2 test 0x2c58a60
void test_0x2c58a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58a60";
}
// XP2 test 0x2c58ac0
void test_0x2c58ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPolicyTarget
// XP2 test 0x2c5f3e0
void test_0x2c5f3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f3e0";
}
// XP2 test 0x2c630a0
void test_0x2c630a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c630a0";
}
// XP2 test 0x2c5a700
void test_0x2c5a700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a700";
}
// XP2 test 0x2c5a860
void test_0x2c5a860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a860";
}
// XP2 test 0x2c5a920
void test_0x2c5a920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5a920";
}
// XP2 test 0x2c5ab90
void test_0x2c5ab90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5ab90";
}
// XP2 test 0x2c5acb0
void test_0x2c5acb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5acb0";
}
// XP2 test 0x2c5ad10
void test_0x2c5ad10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5ad10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionProjectTarget
// XP2 test 0x2c5f440
void test_0x2c5f440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f440";
}
// XP2 test 0x2c63320
void test_0x2c63320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c63320";
}
// XP2 test 0x2c5b4e0
void test_0x2c5b4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b4e0";
}
// XP2 test 0x2c5b640
void test_0x2c5b640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b640";
}
// XP2 test 0x2c5b700
void test_0x2c5b700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b700";
}
// XP2 test 0x2c5b970
void test_0x2c5b970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5b970";
}
// XP2 test 0x2c5ba90
void test_0x2c5ba90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5ba90";
}
// XP2 test 0x2c5baf0
void test_0x2c5baf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5baf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionReligionTarget
// XP2 test 0x2c5f320
void test_0x2c5f320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f320";
}
// XP2 test 0x2c62ba0
void test_0x2c62ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c62ba0";
}
// XP2 test 0x2c58b80
void test_0x2c58b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58b80";
}
// XP2 test 0x2c58ca0
void test_0x2c58ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58ca0";
}
// XP2 test 0x2c58d60
void test_0x2c58d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58d60";
}
// XP2 test 0x2c58fd0
void test_0x2c58fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c58fd0";
}
// XP2 test 0x2c59130
void test_0x2c59130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59130";
}
// XP2 test 0x2c59190
void test_0x2c59190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionResourceTarget
// XP2 test 0x2c5f350
void test_0x2c5f350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f350";
}
// XP2 test 0x2c62ce0
void test_0x2c62ce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c62ce0";
}
// XP2 test 0x2c59250
void test_0x2c59250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59250";
}
// XP2 test 0x2c593b0
void test_0x2c593b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c593b0";
}
// XP2 test 0x2c59470
void test_0x2c59470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59470";
}
// XP2 test 0x2c596e0
void test_0x2c596e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c596e0";
}
// XP2 test 0x2c59800
void test_0x2c59800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59800";
}
// XP2 test 0x2c59860
void test_0x2c59860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionTarget
// XP2 test 0x2c61860
void test_0x2c61860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c61860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitOperationTarget
// XP2 test 0x2c5f5c0
void test_0x2c5f5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f5c0";
}
// XP2 test 0x2c63d20
void test_0x2c63d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c63d20";
}
// XP2 test 0x2c5ec60
void test_0x2c5ec60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5ec60";
}
// XP2 test 0x2c5edc0
void test_0x2c5edc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5edc0";
}
// XP2 test 0x2c5ee80
void test_0x2c5ee80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5ee80";
}
// XP2 test 0x2c5f0f0
void test_0x2c5f0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f0f0";
}
// XP2 test 0x2c5f210
void test_0x2c5f210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f210";
}
// XP2 test 0x2c5f270
void test_0x2c5f270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitPromotionTarget
// XP2 test 0x2c5f380
void test_0x2c5f380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f380";
}
// XP2 test 0x2c62e20
void test_0x2c62e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c62e20";
}
// XP2 test 0x2c59920
void test_0x2c59920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59920";
}
// XP2 test 0x2c59a80
void test_0x2c59a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59a80";
}
// XP2 test 0x2c59b40
void test_0x2c59b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59b40";
}
// XP2 test 0x2c59db0
void test_0x2c59db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59db0";
}
// XP2 test 0x2c59ed0
void test_0x2c59ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59ed0";
}
// XP2 test 0x2c59f30
void test_0x2c59f30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c59f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionYieldTarget
// XP2 test 0x2c5f530
void test_0x2c5f530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5f530";
}
// XP2 test 0x2c63960
void test_0x2c63960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c63960";
}
// XP2 test 0x2c5d790
void test_0x2c5d790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d790";
}
// XP2 test 0x2c5d8f0
void test_0x2c5d8f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d8f0";
}
// XP2 test 0x2c5d9b0
void test_0x2c5d9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5d9b0";
}
// XP2 test 0x2c5dc20
void test_0x2c5dc20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5dc20";
}
// XP2 test 0x2c5dd40
void test_0x2c5dd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5dd40";
}
// XP2 test 0x2c5dda0
void test_0x2c5dda0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c5dda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>
// XP2 test 0x22472f0
void test_0x22472f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22472f0";
}
// XP2 test 0x2248230
void test_0x2248230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2248230";
}
// XP2 test 0x22a4420
void test_0x22a4420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a4420";
}
// XP2 test 0x22fc170
void test_0x22fc170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22fc170";
}
// XP2 test 0x22fc1b0
void test_0x22fc1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22fc1b0";
}
// XP2 test 0x231dcd0
void test_0x231dcd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231dcd0";
}
// XP2 test 0x203d630
void test_0x203d630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203d630";
}
// XP2 test 0x231dce0
void test_0x231dce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231dce0";
}
// XP2 test 0x203d640
void test_0x203d640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203d640";
}
// XP2 test 0x210e3d0
void test_0x210e3d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x210e3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resolution
// XP2 test 0x226b060
void test_0x226b060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b060";
}
// XP2 test 0x227f9e0
void test_0x227f9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227f9e0";
}
// XP2 test 0x227fa80
void test_0x227fa80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227fa80";
}
// XP2 test 0x210e420
void test_0x210e420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x210e420";
}
// XP2 test 0x226b1e0
void test_0x226b1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b1e0";
}
// XP2 test 0x22fc1a0
void test_0x22fc1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22fc1a0";
}
// XP2 test 0x2214980
void test_0x2214980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214980";
}
// XP2 test 0x2037af0
void test_0x2037af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2037af0";
}
// XP2 test 0x22149e0
void test_0x22149e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22149e0";
}
// XP2 test 0x2214a60
void test_0x2214a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214a60";
}
// XP2 test 0x280cd60
void test_0x280cd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x280cd60";
}
// XP2 test 0x2214ae0
void test_0x2214ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214ae0";
}
// XP2 test 0x280cd90
void test_0x280cd90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x280cd90";
}
// XP2 test 0x2214b40
void test_0x2214b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214b40";
}
// XP2 test 0x226b1f0
void test_0x226b1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226b1f0";
}
// XP2 test 0x2214bb0
void test_0x2214bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214bb0";
}
// XP2 test 0x295e110
void test_0x295e110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295e110";
}
// XP2 test 0x2214c30
void test_0x2214c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214c30";
}
// XP2 test 0x280cd30
void test_0x280cd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x280cd30";
}
// XP2 test 0x2214c50
void test_0x2214c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214c50";
}
// XP2 test 0x2214c90
void test_0x2214c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214c90";
}
// XP2 test 0x2214cd0
void test_0x2214cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2214cd0";
}
// XP2 test 0x231f4e0
void test_0x231f4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231f4e0";
}
// XP2 test 0x231f7d0
void test_0x231f7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231f7d0";
}
// XP2 test 0x231dcf0
void test_0x231dcf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231dcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Instance
// XP2 test 0x2938ee0
void test_0x2938ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2938ee0";
}
// XP2 test 0x2939c50
void test_0x2939c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2939c50";
}
// XP2 test 0x21d5ab0
void test_0x21d5ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5ab0";
}
// XP2 test 0x21d5ac0
void test_0x21d5ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5ac0";
}
// XP2 test 0x272ecf0
void test_0x272ecf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x272ecf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Congress
// XP2 test 0x2a659e0
void test_0x2a659e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a659e0";
}
// XP2 test 0x2a65a50
void test_0x2a65a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a65a50";
}
// XP2 test 0x2a65ae0
void test_0x2a65ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a65ae0";
}
// XP2 test 0x2a65b50
void test_0x2a65b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a65b50";
}
// XP2 test 0x2a66320
void test_0x2a66320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a66320";
}
// XP2 test 0x2a66430
void test_0x2a66430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a66430";
}
// XP2 test 0x2a66f70
void test_0x2a66f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a66f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement
// XP2 test 0x2c547a0
void test_0x2c547a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c547a0";
}
// XP2 test 0x2c54920
void test_0x2c54920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c54920";
}
#endif // XP2 scaffold
