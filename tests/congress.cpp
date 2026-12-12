#include "c6/congress.hpp"
#include "c6/turn.hpp"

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
    t.FindResolutionOptions({2,0});
    t.SetPlayerChoiceToDefault(0);
    t.SetFinalTarget(2);
    check(t.possible[0] == std::vector<Int>{2,0} && t.chosen[2] == -1 &&
          r.DidPlayerChooseWinningTarget(0) && !r.DidPlayerChooseWinningTarget(-1), "target order");
    ResolutionDefinition d{2,102};
    d.check_targets = true;
    m.validate_targets = [](Int type, Int player, const std::vector<Int>& possible)
        -> std::optional<std::vector<Int>> {
        check(type == 2 && possible == std::vector<Int>{0,1,2}, "validator input");
        if (player == 0) return std::nullopt;
        if (player == 1) return std::vector<Int>{2,1};
        return std::vector<Int>{};
    };
    r.FindResolutionOptions(m, d);
    check(t.possible[0].size() == 3 && t.possible[1].front() == 2 && t.possible[2].empty(),
          "per-player scripted validation");
    m.resolutions.push_back(r);
    m.definitions.push_back({2,102});
    m.FindResolutionOptions();
    check(t.possible[2].size() == 3, "rebuild options");
}

void test_submission() {
    auto m = fixture();
    m.definitions = {{2,102}};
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
    check(m.SubmitResolutionVotes(1, 102, -2) && !r.votes[1] && p.favor == 60,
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
    t.FindResolutionOptions(m.alive_majors);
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
    m.players[0].ChangeResolutionEffectRefundPercent(8, 2, 25);
    m.RefundVotes(r);
    check(m.players[0].favor == 27 && m.players[0].victory_points_q8 == 256 &&
          m.players[1].favor == 16 && m.players[2].favor == 60,
          "winning effect, wrong target and wrong option refunds");
    m.definitions = {{8,108}};
    m.definitions.front().effects = {{2, "first"}, {1, "skip"}, {2, "last"}};
    std::vector<std::string> applied;
    m.attach_modifier = [&](const auto& id, Int target, bool flag) {
        check(target == 2 && flag, "modifier target");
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
    e = {2,9,100,-1,false,false,{0,2},12,true};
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
    m.definitions.front().player_target = false;
    bool unsupported = false;
    try { m.OnNewPhaseStarted(0, rng); } catch (const std::logic_error&) { unsupported = true; }
    check(unsupported && rng.calls == 8, "explicit target boundary after draw");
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
        test_player();
        test_rates();
        test_costs();
        test_resolution();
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
