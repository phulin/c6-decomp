#include "c6/emergency.hpp"

#include "c6/found_city.hpp"
#include "c6/stats.hpp"
#include "c6/turn.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6::emergency;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    c6::congress::Manager session;
    c6::diplomacy::Manager diplomacy;
    Manager m{session, diplomacy};
    c6::religion::PlayerReligion religion{2};
    c6::found_city::Record city{{2, 9}, religion};
    c6::Treasury treasury{0};
    c6::stats::Stats stats{treasury, session.players[0]};
    std::array<c6::diplomacy::PlayerDiplomacy, 4> players{};
    Definition& d = m.definitions[7];

    Fixture() {
        session.alive_majors = {0, 1, 2, 3};
        for (auto id : session.alive_majors) {
            session.players[id].id = id;
            diplomacy.players[id].ai = id == 1;
            m.teams[id] = id;
            players[id].met[2] = id != 3;
            m.relations[id] = &players[id];
        }
        m.stats[0] = &stats;
        m.city_at = [&](Hash plot) { return plot == 5 ? &city : nullptr; };
        m.capital_plot = [](Int id) -> std::optional<Hash> {
            if (id == 2) return 5;
            return {};
        };
        city.identity.original_owner = 3;
        city.identity.owner_before_occupation = 0;
        d.hostile = true;
        d.lockout = 5;
        d.duration = 6;
        d.trigger = 0x193aa34e;
    }

    Instance& active(Int target = 2, Int type = 7) {
        auto& e = m.add(target, type);
        e.start = 10;
        e.end = 17;
        e.members = {0, 1};
        e.data_type = 0;
        e.data = {5};
        e.goals = {false};
        return e;
    }
};

void test_instance() {
    Fixture f;
    auto& e = f.active();
    check(e.GetData(0).front() == 5 && e.GetData(1).empty(), "typed data");
    check(e.GetNumMembers() == 2 && e.ContainsPlayerID(2) && e.ContainsPlayerID(0) &&
          !e.ContainsPlayerID(3), "membership includes target");
    check(e.IsActive() && e.GetTurnsRemaining(18) == -1, "unclamped turns");
    e.end = -1;
    check(!e.IsActive(), "pending");
    e.end = 20;
    e.expired = true;
    check(!e.IsActive(), "expired");
    e.expired = false;
    e.complete = true;
    check(!e.IsActive() && !e.IsGoalCompleted(), "completion independent of goals");
    e.goals.clear();
    check(e.IsGoalCompleted(), "empty goals");
    e.goals = {true, true};
    check(e.IsGoalCompleted(), "all goals");
    e.examined = {true, false};
    e.SetPlayerExamined(0, false);
    check(e.examined.front(), "inconsistent vector ignored");
    f.m.TargetNeedsToLookAtEmergency(&e);
    check(e.examined.size() == 3 && !e.HasPlayerExamined(2) && e.HasPlayerExamined(0)
          && e.HasPlayerExamined(3), "resize and outsider");
    e.SetPlayerExamined(2, true);
    f.m.PlayerGlancedAtEmergency(1, &e);
    check(e.HasPlayerExamined(1) && e.HasPlayerExamined(2), "member and target write");
    f.m.MembersNeedToLookAtEmergency(&e);
    check(e.examined == std::vector<bool>({false, false, true}), "only members reset");
    f.m.TargetNeedsToLookAtEmergency(&e);
    check(!e.HasPlayerExamined(2), "target reset");
}

void test_start() {
    Fixture f;
    auto& m = f.m;
    auto& store = f.session.emergencies;
    auto& d = f.d;
    int callbacks = 0;
    auto setup = [&](Instance& e) {
        ++callbacks;
        e.data = {5};
        e.data_type = 0;
    };
    d.target_requirements = "target";
    d.member_requirements = "member";
    bool allow = false;
    m.effects.requirements = [&](const Instance& e, Int id, const std::string& name) {
        check(store.GetEmergency(e.target, e.type) == &e, "requirement lookup");
        if (name == "target") {
            check(store.GetEmergency(e.target, -1) == nullptr && e.start == -1, "temporary exact key");
            return allow;
        }
        return id != 3 || allow;
    };
    m.enabled = false;
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 0, "disabled");
    m.enabled = true;
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 1 && store.evaluating.empty() && store.entries.empty(), "failed requirement");
    allow = true;
    m.teams[1] = 2;
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 2 && store.entries.empty(), "one member insufficient");
    m.teams[1] = 1;
    m.StartEmergency(2, 7, 10, setup);
    auto* e = store.EditEmergency(2, -1);
    check(callbacks == 4 && e && e == store.GetEmergency(2, 7) &&
          e->members == std::vector<Int>({0, 1}) && e->start == 10 && e->end == -1,
          "temporary and stored initialization, team and contact filters");
    m.StartEmergency(2, 7, 10, setup);
    check(callbacks == 4, "duplicate");
    f.players[3].met[2] = true;
    m.ExpandEmergencyInvitees(e);
    check(e->members == std::vector<Int>({0, 1, 3}), "new contact");
    f.players[3].met[2] = false;
    m.PrepareEmergencyForCongress(2, 7);
    check(e->GetNumMembers() == 2, "invitees replaced");
    e->examined.resize(3);
    int rejected = 0;
    m.effects.dispatch = [&](Signal s, const Instance& x) {
        check(s == Signal::rejected && x.members == std::vector<Int>{0} && x.examined[1],
              "examined before removal and signal");
        ++rejected;
    };
    m.RejectEmergency(2, 2, 7);
    m.RejectEmergency(3, 2, 7);
    f.session.current_turn = 13;
    f.session.discussion_definitions = {{4, 104, 7}};
    f.session.discussions = {{2, 0, 4}};
    f.session.segment = c6::world::Congress::special;
    e->members.clear();
    c6::Random rng;
    f.session.OnNewPhaseStarted(-1, rng);
    check(e->GetNumMembers() == 2 && rng.calls == 0, "special session prepares invitees");
    auto& ballot = f.session.discussions.front();
    ballot.votes[0] = 1;
    f.session.OnPhaseEnded();
    check(rejected == 1 && ballot.passed && e->start == 13 && e->end == 20,
          "Congress removes nonpositive voters and schedules shared instance");
    m.effects.dispatch = {};
    m.DoTurn(14);
    check(!e->complete && f.stats.GetEmergenciesJoined() == 1, "voted activation");
    e->expired = true;
    check(!store.GetEmergency(2, 7) && !store.EditEmergency(2, -1), "expired ignored");
    m.StartEmergency(2, 7, 30, setup);
    check(store.entries.size() == 2 && store.GetEmergency(2, 7) != e && e->expired, "retain history");
    m.StartEmergency(-1, 7, 30, setup);
    check(store.GetEmergency(-1, 7)->members == f.session.alive_majors, "global invitation");
}

void test_history() {
    Fixture f;
    auto& store = f.session.emergencies;
    auto& old = f.active();
    old.expired = old.complete = true;
    auto& current = f.active();
    current.start = 24;
    auto& pending = f.active(3, 9);
    pending.end = -1;
    pending.members = {0, 0};
    auto& canceled = f.active(0, 8);
    canceled.complete = true;
    canceled.end = canceled.start;
    auto& prior = f.active(1);
    prior.complete = true;
    prior.end = 27;
    check(store.GetEmergency(2, -1, 10) == &old && store.EditEmergency(2, 7, 10) == &old &&
          !store.GetEmergency(2, 7, 11) && !store.EditEmergency(2, 9, 10), "exact history");
    check(store.GetEmergency({2, 7, 10}) == &old && store.EditEmergency({2, 7, 10}) == &old &&
          store.GetEmergency({2, 7, -1}) == &current && store.EditEmergency({2, 7, -1}) == &current,
          "modifier reference resolution");
    using List = std::vector<const Instance*>;
    List result{&old};
    store.GetPlayersEmergencies(result, 0);
    check(result == List{&current, &pending, &canceled, &prior} &&
          store.GetPlayersEmergencies(0, -1) == result &&
          store.GetPlayersEmergencies(0, 7) == List{&current, &prior}, "filtered insertion order");
    check(store.GetPlayersCompletedEmergencies(0, 7) == List{&old, &prior} &&
          store.GetPlayersCompletedEmergencies(0, -1).empty(), "completed exact type includes history");
    store.GetCurrentEmergencies(result, 28);
    check(result == List{&current, &prior}, "current includes yesterday's resolution");
    store.GetCurrentEmergencies(result, 11);
    check(result == List{&current}, "excluded immediate cancellation");
    store.GetPendingEmergencies(result, 28);
    check(result == List{&pending}, "pending only");
    std::vector<Instance*> edits{&old};
    store.EditPlayersEmergencies(edits, 2);
    check(edits == std::vector<Instance*>{&current}, "editable target lookup");
    int removed = 0;
    f.m.effects.dispatch = [&](Signal s, const Instance&) { removed += s == Signal::member_lost; };
    f.m.OnPlayerDestroyed(0);
    check(removed == 4 && pending.members.empty() && current.members == std::vector<Int>{1} &&
          old.members.size() == 2 && canceled.members.size() == 2, "remove every occurrence except targets");
}

void test_confirm_fill() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& d = f.d;
    check(m.ConfirmEmergency(nullptr, false) == -1 && m.ConfirmEmergency(&e, false) == -1, "valid");
    f.city.key.owner = 3;
    check(m.ConfirmEmergency(&e, false) == 2, "capture checks the target first");
    d.trigger = 0x61a4d669;
    check(m.ConfirmEmergency(&e, false) == 0, "original owner");
    f.city.key.owner = 0;
    check(m.ConfirmEmergency(&e, false) == 1, "pre-occupation owner");
    e.data = {99};
    check(m.ConfirmEmergency(&e, false) == 3 && m.ConfirmEmergency(&e, true) == -1, "missing plot");
    d.goal_trigger = 0xda9861cd;
    check(m.ConfirmEmergency(&e, true) == 3, "goal confirmation");
    e.data = {5, 6};
    m.FillEmergency(&e);
    check(e.data == std::vector<Hash>{5} && !e.goals.front(), "capital fallback");
    f.city.key.owner = 2;
    e.data = {5, 7};
    f.m.capital_plot = [](Int) { return std::optional<Hash>{}; };
    m.FillEmergency(&e);
    check(e.data == std::vector<Hash>{5}, "owned city retained");
    d.trigger = 0xf4a7407b;
    m.FillEmergency(&e);
    check(e.data.empty() && e.goals.empty() && e.data_type == 0, "no capital");
    d.trigger = 0x193aa34e;
    e.data = {5, 6};
    m.FillEmergency(&e);
    check(e.data.size() == 1 && e.goals.size() == 1, "capture truncates");
    d.trigger = 0x7088855a;
    m.speed.scaling = {{0xafc894aa, 100, {{6, 9}}}};
    m.FillEmergency(&e);
    check(e.data == std::vector<Hash>(5, 5) && e.goals == std::vector<bool>(5), "scaled religious goals");
    e.data_type = 4;
    d.trigger = 0x4822d7a8;
    m.FillEmergency(&e);
    check(e.goals.size() == 1 && e.data.size() == 5 && e.data_type == 4, "non-city goal");
    d.trigger = 0;
    e.goals[0] = true;
    m.FillEmergency(&e);
    check(e.goals[0], "unrecognized trigger");
}

void test_relations() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    e.members.push_back(3);
    using Pair = std::pair<Int, Int>;
    std::vector<Pair> pairs;
    std::vector<Relation> calls;
    std::vector<bool> flags;
    m.effects.relation = [&](Relation what, Int a, Int b, bool flag) {
        pairs.emplace_back(a, b);
        calls.push_back(what);
        flags.push_back(flag);
        if (what == Relation::war || what == Relation::peace)
            f.players[a].at_war[b] = f.players[b].at_war[a] = what == Relation::war;
    };
    f.players[0].at_war[3] = true;
    f.players[1].at_war[3] = true;
    m.ApplyPeace(&e);
    check(pairs == std::vector<Pair>{{0,3}, {1,3}} && !f.players[0].at_war[3], "peace pairs");
    pairs.clear();
    calls.clear();
    m.friendships = {{0,2}, {2,0}};
    f.players[0].allied[2] = f.players[2].allied[0] = true;
    f.players[1].at_war[2] = true;
    m.ApplyWar(&e);
    using enum Relation;
    check(pairs == std::vector<Pair>{{0,2},{2,0},{0,2},{2,0},{0,2},{3,2}} &&
          calls == std::vector<Relation>{end_friendship,end_friendship,end_alliance,end_alliance,war,war}
          && m.friendships.empty() && !f.players[2].allied[0], "friendship then alliance then new war");
    m.friendships = {{0,2}, {2,0}};
    m.ApplyNotDeclaredFriends(&e);
    check(m.friendships.size() == 1 && m.friendships.contains({2,0}), "one-way friendship call");
    auto verify = [&](Relation kind, bool enabled) {
        check(pairs == std::vector<Pair>{{0,3},{3,0},{0,1},{1,0},{1,3},{3,1}}
              && calls == std::vector<Relation>(6, kind) && flags == std::vector<bool>(6, enabled),
              "reverse inner pair ordering");
        pairs.clear();
        calls.clear();
        flags.clear();
    };
    pairs.clear();
    calls.clear();
    flags.clear();
    m.ApplyOpenBorders(&e);
    verify(borders, true);
    m.ApplySharedVis(&e);
    verify(visibility, true);
    m.RemoveOpenBorders(&e);
    verify(borders, false);
    m.RemoveSharedVis(&e);
    verify(visibility, false);
}

void test_effects() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& d = f.d;
    d.buffs = {"A", "B", "A"};
    d.rewards = {{true, "win"}, {false, "lose"}, {true, "extra"}};
    std::vector<std::string> steps;
    m.effects.attach = [&](const Instance& owner, const std::string& name, bool flag) {
        check(&owner == &e && flag && !owner.complete, "attach to active object");
        steps.push_back(name);
    };
    m.effects.owned = [](const Instance&) {
        return std::vector<Modifier>{{9,"B"}, {12,"other"}, {3,"A"}};
    };
    m.effects.clear = [&](Hash id) { steps.push_back(std::to_string(id)); };
    m.ApplyBuffs(&e);
    m.RemoveBuffs(&e);
    m.ApplyRewards(&e, true);
    m.ApplyRewards(&e, false);
    m.ApplyRewards(nullptr, false);
    check(steps == std::vector<std::string>{"A","B","A","9","3","win","extra","lose"},
          "buff definition order, single clear per owned instance, reward polarity");
    steps.clear();
    d.open_borders = d.shared_visibility = true;
    m.effects.relation = [&](Relation r, Int, Int, bool) {
        steps.push_back(r == Relation::borders ? "border" : "vis");
    };
    std::vector<Hash> notices;
    m.effects.notify = [&](Int, Hash kind, const Instance& x, Int) {
        check(!x.complete, "notify before completion");
        notices.push_back(kind);
    };
    m.effects.dispatch = [&](Signal s, const Instance& x) {
        if (s == Signal::started) {
            check(!f.stats.GetEmergenciesJoined() && m.signals.empty(), "start before member accounting");
            steps.push_back("start");
        } else {
            check(x.complete && x.end == 13, "completion before dispatch");
            steps.push_back("end");
        }
    };
    EmergencySignal signal{3, e, 7};
    check(signal.player == 3 && signal.target == 2 && signal.start == 10 &&
          signal.type == 7 && signal.event == 7, "signal snapshot");
    m.ApplyEmergency(&e);
    check(steps == std::vector<std::string>{"A","B","A","border","border","vis","vis","start"} &&
          notices == std::vector<Hash>{0xb5dc4ce3, 0xb5dc4ce3} &&
          f.stats.GetEmergenciesJoined() == 1 && m.signals.size() == 2 &&
          m.signals.front().player == 2 && m.signals.back().player == 0, "activation");
    std::vector<Hash> reports;
    m.effects.report = [&](Hash kind, Int target, Int type, Int start) {
        check(target == 2 && type == 7 && start == 10, "report key");
        reports.push_back(kind);
    };
    m.OnPlayerTurnStarted(1);
    m.OnPlayerTurnStarted(0);
    check(reports == std::vector<Hash>{start_event, update_event} && m.signals.size() == 2,
          "human replay without consumption");
    steps.clear();
    notices.clear();
    e.examined.assign(3, true);
    m.RemoveEmergency(&e, true, 14);
    check(steps == std::vector<std::string>{"9","3","win","extra","border","border","vis","vis","end"}
          && notices == std::vector<Hash>{0x2ddcd4d1,0x488e63f4,0x2ddcd4d1}
          && e.examined == std::vector<bool>(3) && m.signals.front().event == target_end,
          "resolution order");
    reports.clear();
    m.OnPlayerTurnStarted(0);
    check(reports == std::vector<Hash>{update_event, start_event, update_event}, "newest signal first");
}

void test_turn() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& d = f.d;
    e.end = -1;
    m.signals.emplace_front(0, e, start_event);
    m.enabled = false;
    m.DoTurn(11);
    check(m.signals.size() == 1 && e.end == -1, "capability gate");
    m.enabled = true;
    m.DoTurn(11);
    check(m.signals.empty() && e.end == -1, "wait for Congress");
    d.no_congress = true;
    m.speed.cost_percent = 150;
    m.effects.dispatch = [&](Signal s, const Instance& x) {
        if (s == Signal::started && x.target == 2) {
            auto& extra = f.active(3);
            extra.members.clear();
        }
    };
    m.DoTurn(11);
    auto* extra = f.session.emergencies.EditEmergency(3, 7);
    check(e.end == 20 && !e.complete && extra && !extra->complete, "speed and snapshot");
    m.DoTurn(12);
    check(!e.complete && extra->complete && extra->end == 11, "late empty membership");
    f.city.key.owner = 1;
    d.goal_trigger = 0xda9861cd;
    m.DoTurn(13);
    check(!e.goals[0], "religious goals ignore changes of ownership");
    d.goal_trigger = 0;
    m.DoTurn(14);
    check(e.complete && e.end == 13 && e.goals[0], "ordinary ownership change wins");
    m.DoTurn(17);
    check(!e.expired, "lockout retained");
    m.DoTurn(18);
    check(e.expired, "inclusive lockout");

    Fixture g;
    auto& invalid = g.active();
    invalid.data = {99};
    auto& empty = g.active(3);
    empty.members.clear();
    auto& missing = g.active(2, 8);
    auto& absent = g.active(3, 9);
    g.m.definitions[9].no_congress = true;
    absent.end = -1;
    int notices = 0;
    g.m.effects.notify = [&](Int id, Hash kind, const Instance& x, Int reason) {
        check(id == 0 && reason == 3 && !x.complete && kind == 0x8c168dfc, "human rejection");
        ++notices;
    };
    g.m.DoTurn(11);
    check(notices == 1 && invalid.complete && invalid.end == 10 && empty.complete &&
          empty.end == 10 && !missing.complete && absent.end == -1, "first-turn rejection and missing rows");

    Fixture h;
    auto& dead = h.active();
    dead.members.clear();
    dead.failed = true;
    h.diplomacy.players[2].alive = false;
    auto& failed = h.active(3);
    failed.failed = true;
    auto& neutral = h.active(-1, 8);
    auto& hostile = h.active(-1, 9);
    auto& expired = h.active(-1, 10);
    for (Int type : {8, 9, 10}) h.m.definitions[type].lockout = type == 10 ? 0 : 3;
    h.m.definitions[8].hostile = false;
    h.d.rewards = {{true, "success"}, {false, "failure"}};
    std::vector<std::string> result;
    h.m.effects.attach = [&](const Instance&, const std::string& name, bool) { result.push_back(name); };
    neutral.data.clear();
    hostile.data.clear();
    h.m.DoTurn(17);
    check(dead.goals[0] && !failed.goals[0] && result == std::vector<std::string>{"success","failure"},
          "dead target precedes no members and failure");
    check(neutral.complete && neutral.goals[0] && hostile.complete && !hostile.goals[0] &&
          expired.expired && !expired.complete, "non-hostile, default hostile and zero lockout");
}

void test_religious() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    auto& other = f.active(3);
    other.end = -1;
    auto& complete = f.active(0);
    complete.complete = true;
    int calls = 0;
    m.ApplyFunctionToMatchingEmergencies(7, [&](Instance& x) {
        check(&x == &e, "only active goal");
        ++calls;
    });
    check(calls == 1, "matching callback");
    m.religion_created = [](Int) { return 3; };
    f.city.faith.majority = 4;
    e.goals = {false, false, false};
    e.data = {5, 5, 5};
    m.CheckReligiousProgress(e, 11, 11);
    check(!e.goals[0], "first turn excluded");
    m.CheckNewReligiousGoal(7, 12, 12);
    check(e.goals == std::vector<bool>{true, false, false}, "one goal per event");
    f.city.faith.majority = 3;
    m.CheckReligiousProgress(e, 15, 15);
    check(!e.failed, "equal time remaining");
    m.CheckReligiousProgress(e, 16, 16);
    check(e.failed && !e.complete, "insufficient time recorded for turn processing");
}

void test_scores() {
    Fixture f;
    auto& e = f.active();
    auto& other = f.active(3);
    auto& m = f.m;
    auto& pending = f.active(1);
    pending.end = -1;
    m.ChangePlayerScore(0, 2, 7, 12);
    m.ChangePlayerScore(2, 2, 7, 1000);
    m.ChangePlayerScore(3, 2, 7, 1000);
    m.ChangePlayerScore(0, 7, -2);
    check(e.GetPlayerScore(0) == 10 && other.GetPlayerScore(0) == -2 &&
          pending.GetPlayerScore(0) == 0 && !e.GetPlayerScore(2) && !e.GetPlayerScore(3)
          && !e.GetPlayerScore(-1) && !e.GetPlayerScore(64), "targeted and general scores");
    other.expired = true;
    e.complete = true;
    m.ChangePlayerScore(0, 7, 1);
    check(other.scores[0] == -1 && e.scores[0] == 10, "skip complete but not expired");
    e.complete = false;
    e.scores[1] = std::numeric_limits<Int>::max();
    m.ChangePlayerScore(1, 7, 1);
    check(e.scores[1] == std::numeric_limits<Int>::min(), "wrapped addition");

    e.members = {0,1,3,4,5,6,7,8,9,10};
    e.scores = {80,80,120,60,50,40,30,20,10,0,-10,55};
    check(e.IsPlayerInFirstPlace(0) && e.IsPlayerInFirstPlace(1) && !e.IsPlayerInFirstPlace(2),
          "positive first-place ties only for members");
    check(e.IsPlayerInTopScoreBracket(3) && !e.IsPlayerInTopScoreBracket(4) &&
          !e.IsPlayerInTopScoreBracket(9), "positive count quarter inclusive");
    check(!e.IsPlayerInBottomScoreBracket(3) && e.IsPlayerInBottomScoreBracket(4) &&
          e.IsPlayerInBottomScoreBracket(5) && !e.IsPlayerInBottomScoreBracket(6),
          "lower bracket boundaries");
    check(e.GetPlayerTier(0) == 1 && e.GetPlayerTier(1) == 1 && e.GetPlayerTier(3) == 2 &&
          e.GetPlayerTier(5) == 3 && e.GetPlayerTier(6) == 0 && e.GetPlayerTier(9) == -1 &&
          e.GetPlayerTier(10) == 0 && e.GetPlayerTier(11) == -1, "tier precedence and sign");
    e.scores[3] = e.scores[4];
    check(e.IsPlayerInTopScoreBracket(3) && !e.IsPlayerInTopScoreBracket(4), "small tie order");
    e.scores.fill(0);
    check(!e.IsPlayerInFirstPlace(0) && !e.IsPlayerInBottomScoreBracket(0), "zero scores");
    e.members.clear();
    e.scores.fill(10);
    for (Int id = 0; id < 33; ++id) e.members.push_back(id);
    e.scores[0] = e.scores[25] = 20;
    e.scores[32] = 5;
    check(!e.IsPlayerInTopScoreBracket(1) && e.IsPlayerInTopScoreBracket(8) &&
          e.IsPlayerInBottomScoreBracket(9), "33 positive scores move a tied member behind the pivot");
    for (Int id = 33; id < 64; ++id) e.members.push_back(id);
    for (Int id = 0; id < 64; ++id) e.scores[id] = id + 1;
    check(e.IsPlayerInTopScoreBracket(47) && !e.IsPlayerInTopScoreBracket(46) &&
          e.IsPlayerInBottomScoreBracket(31) && !e.IsPlayerInBottomScoreBracket(30),
          "full roster with ascending scores");
}

void test_sources() {
    Fixture f;
    auto& m = f.m;
    auto& e = f.active();
    f.session.alive_majors = {0};
    f.stats.history.current_favor = 43;
    f.stats.history.previous_favor = 40;
    m.ScoreOnFavorPerTurn({7, 5});
    f.stats.history.current_favor = 12;
    m.ScoreOnFavorPerTurn({7, 5});
    check(e.scores[0] == 15, "positive favor only");
    auto& p = f.session.players[0];
    p.this_co2 = 43;
    p.last_co2 = 30;
    m.ScoreOnCO2PerTurn({7, 2}, 15);
    m.ScoreOnCO2PerTurn({7, 2}, 10);
    check(e.scores[0] == 19, "worst CO2 minus emissions delta");
    f.session.average_last_co2 = 8;
    m.ScoreOnBadCO2PerTurn({7, -501});
    check(e.scores[0] == 17, "bad CO2 truncated toward zero");

    c6::score::Player empire;
    c6::CityBuildings buildings{{{}, {1}, {2}}};
    c6::score::CityView views[]{{f.city.city, buildings}};
    c6::score::District districts[]{{1, true, true}, {2, false, false}, {2, true, false}};
    empire.cities = views;
    empire.districts = districts;
    m.scores[0] = &empire;
    m.ScoreFromBuilding({7, 1, 0, {1, 2}});
    m.ScoreFromBuilding({7, 3, 1, {2}});
    m.ScoreFromBuilding({7, 4, {}, {2}});
    check(e.scores[0] == 22, "buildings use replacements only without base");
    m.ScoreFromDistrict({7, 5, 0, {1, 2}});
    m.ScoreFromDistrict({7, 2, 1, {2}});
    check(e.scores[0] == 34, "complete districts include pillaged");
    c6::movement::Unit soldier{}, civilian{};
    soldier.combat = 1;
    c6::skip_turn::Operations active, dead;
    dead.delayed_death = true;
    auto& other = f.active(3);
    f.session.alive_majors = {0, 2, 3};
    std::map<Int, std::vector<UnitView>> units{
        {0, {{civilian, active}, {soldier, dead}, {soldier, active}, {soldier, active}}},
        {2, {}}, {3, {}}};
    int lookups = 0;
    m.ScoreOnMilitaryInEnemyTerritory({7, 6}, units, [&](c6::PlotCoord) {
        ++lookups;
        return 2;
    });
    check(lookups == 3 && e.scores[0] == 40 && other.scores[0] == 0,
          "once per target with early exit, no delayed or civilian units");
}
} // namespace

int main() {
    try {
        test_instance();
        test_start();
        test_history();
        test_confirm_fill();
        test_relations();
        test_effects();
        test_turn();
        test_religious();
        test_scores();
        test_sources();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
