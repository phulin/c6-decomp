#include "c6/influence.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using namespace c6::influence;

constexpr Government governments[] = {{1, 100, 1}, {3, 100, 1}, {5, 150, 2}};
constexpr Player owner{0, true, CivilizationLevel{true, false}};

Context Inputs() {
    return {.owner = owner, .cities = 1, .governments = governments};
}

void Check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

void ConstructionAndNotification() {
    PlayerInfluence p;
    Check(!p.initialized && p.GetPlayer() == none && p.IsGivingTokensConsidered() &&
          !p.points_earned_q8 && !p.base_points_per_turn_q8 && !p.not_earning_points &&
          !p.points_threshold && !p.tokens_per_threshold && !p.tokens_to_give &&
          !p.duplicate_first_tokens && !p.tokens_on_first_to_meet && !p.tokens_on_trade_route_started &&
          !p.duplicate_tokens_when_rival_government && !p.duplicate_tokens_when_trade_route_to &&
          !p.duplicate_tokens_when_same_religion, "fresh influence");
    p.owner = 12;
    int calls = 0;
    p.CheckSendTokenNotification([&](const PlayerInfluence& state, Signal signal) {
        Check(&state == &p && state.GetPlayer() == 12 && std::uint32_t(signal) == 0x579b28d1,
              "send to the owner even with no available token");
        ++calls;
    });
    Check(calls == 1 && p.IsGivingTokensConsidered(), "notification leaves state unchanged");
    p.SetGivingTokensConsidered(false);
    Check(!p.IsGivingTokensConsidered(), "considered state read");
}

void ArchivedRoundsAndGovernment() {
    const auto c = Inputs();
    PlayerInfluence p;
    p.OnGovernmentEnacted(c, 0, 0);
    for (int round = 0; round <= 24; ++round) {
        if (round) p.AccrueTurn(c);
        Check(p.points_earned_q8 == round * 256 && p.base_points_per_turn_q8 == 256 &&
              !p.not_earning_points && p.points_threshold == 100 &&
              p.tokens_per_threshold == 1 && p.tokens_to_give == 0, "route round Chiefdom");
    }

    p.SetPointsEarned(c, 768);
    p.OnGovernmentRetracted(c, 0, 0);
    Check(p.base_points_per_turn_q8 == 0 && !p.points_threshold && !p.tokens_per_threshold &&
          p.points_earned_q8 == 768, "retract preserves progress");
    p.OnGovernmentEnacted(c, 0, 1);
    Check(p.points_earned_q8 == 768 && p.base_points_per_turn_q8 == 768 &&
          !p.not_earning_points && p.points_threshold == 100 && p.tokens_per_threshold == 1 &&
          p.tokens_to_give == 0, "Autocracy keeps points");
}

void Eligibility() {
    auto c = Inputs();
    PlayerInfluence p;
    p.OnGovernmentEnacted(c, 0, 0);
    p.SetPointsEarned(c, 100 * 256);
    Check(CanGiveInfluence(owner) && !CanReceiveInfluence(owner), "major level");
    const Player invalid[] = {{none, true, owner.level}, {0, false, owner.level}, {0, true},
                              {0, true, CivilizationLevel{false, true}}};
    int signals = 0;
    Observer observe = [&](const auto&, Signal) { ++signals; };
    for (auto player : invalid) {
        c.owner = player;
        Check(!CanGiveInfluence(player), "owner gate");
        p.SetPointsEarned(c, 0, observe);
        p.CheckForTokensEarned(c, observe);
        p.AccrueTurn(c, observe);
        Check(!signals && p.points_earned_q8 == 25600 && !p.tokens_to_give, "ineligible no-op");
    }

    Recipient target{{10, true, CivilizationLevel{false, true}}};
    Check(CanReceiveInfluence(target.player) && CanReceiveInfluenceFrom(target, 63) &&
          !CanReceiveInfluenceFrom(target, 64) && !CanReceiveInfluenceFrom(target, none), "sender bounds");
    Check(!CanGiveTokensToPlayer(owner, target), "unmet");
    target.met_by_sender = true;
    Check(CanGiveTokensToPlayer(owner, target), "eligible without checking token balance");
    Recipient targets[] = {target, target};
    targets[0].blocked_from.set(0);
    Check(!CanReceiveInfluenceFrom(targets[0], 0) && CanReceiveInfluenceFrom(targets[0], 1),
          "blocking is specific to sender");
    Check(!CanGiveTokensToPlayer(owner, targets[0]) && CanGiveTokensToAnyPlayer(owner, targets),
          "skip blocked target");
    targets[1].player.alive = false;
    Check(!CanGiveTokensToAnyPlayer(owner, targets) && !CanGiveTokensToAnyPlayer(owner, {}),
          "no living unblocked recipient");
    Check(!CanGiveTokensToAnyPlayer(target.player, targets), "ineligible sender");
}

struct Envoys final : EnvoyEffects {
    static constexpr Id city_state = 10;
    static constexpr Id rival = 2;
    Id suzerain = none;
    int received = 0;
    int virtual_tokens = 0;
    Id rival_government = 1;
    bool route = false;
    Id sender_religion = none;
    Id recipient_religion = none;
    mutable int suzerain_queries = 0;
    std::vector<int> changes;
    std::optional<bool> logged;
    std::function<void()> after_change;

    Id GetSuzerain(Id recipient) const override {
        Check(recipient == city_state, "suzerain recipient");
        ++suzerain_queries;
        return suzerain;
    }
    int GetTokensReceived(Id recipient, Id sender) const override {
        Check(recipient == city_state && sender == owner.id, "received IDs");
        return received;
    }
    int GetVirtualTokensReceived(Id recipient, Id sender) const override {
        Check(recipient == city_state && sender == owner.id, "virtual IDs");
        return virtual_tokens;
    }
    Id GetCurrentGovernment(Id player) const override {
        Check(suzerain == rival && (player == rival || player == owner.id), "rival required");
        return player == rival ? rival_government : 0;
    }
    bool HasAnyRoute(Id sender, Id recipient) const override {
        Check(sender == owner.id && recipient == city_state, "route direction");
        return route;
    }
    Id GetReligionInMajorityOfCities(Id player) const override {
        Check(player == owner.id || player == city_state, "religion IDs");
        return player == owner.id ? sender_religion : recipient_religion;
    }
    void ChangeTokensReceived(Id recipient, Id sender, int delta) override {
        Check(recipient == city_state && sender == owner.id && !logged, "recipient before log");
        changes.push_back(delta);
        received += delta;
        if (after_change) after_change();
    }
    void LogTokenGiven(Id sender, Id recipient, bool was_suzerain) override {
        Check(sender == owner.id && recipient == city_state && !logged, "single grant log");
        logged = was_suzerain;
    }
};

void FreeToken() {
    PlayerInfluence p;
    p.duplicate_first_tokens = 2;
    p.duplicate_tokens_when_rival_government = 3;
    p.duplicate_tokens_when_trade_route_to = 4;
    p.duplicate_tokens_when_same_religion = 5;
    Recipient target{{Envoys::city_state, true, CivilizationLevel{false, true}}};
    Envoys all;
    Check(!p.GiveFreeTokenToPlayer(owner, target, all) && !all.suzerain_queries &&
          all.changes.empty() && !all.logged, "unmet skips all grant work");

    target.met_by_sender = true;
    all.received = all.virtual_tokens = 6;
    all.suzerain = Envoys::rival;
    all.sender_religion = 0;
    all.after_change = [&] {
        if (all.changes.size() == 2) all.route = true;
        if (all.changes.size() == 3) all.recipient_religion = 0;
    };
    Check(p.GiveFreeTokenToPlayer(owner, target, all) &&
          all.changes == std::vector<int>{2, 3, 4, 5, 1} && all.received == 21 &&
          all.logged == false && !p.tokens_to_give && p.giving_tokens_considered,
          "virtual-only first envoy, live route and religion, base last");

    Envoys takeover;
    takeover.suzerain = Envoys::rival;
    takeover.after_change = [&] { takeover.suzerain = owner.id; };
    Check(p.GiveFreeTokenToPlayer(owner, target, takeover) &&
          takeover.changes == std::vector<int>{2, 1} && takeover.logged == false,
          "new suzerain suppresses rival bonus, log remembers previous control");

    Envoys incumbent;
    incumbent.suzerain = owner.id;
    incumbent.received = 2;
    incumbent.virtual_tokens = 3;
    incumbent.after_change = [&] { incumbent.suzerain = none; };
    Check(p.GiveFreeTokenToPlayer(owner, target, incumbent) &&
          incumbent.changes == std::vector<int>{2, 1} && incumbent.logged == true,
          "signed less-than also gets first bonus, absent suzerain and no religion");

    Envoys same;
    same.received = 1;
    same.suzerain = Envoys::rival;
    same.rival_government = 0;
    same.sender_religion = 2;
    same.recipient_religion = 3;
    Check(p.GiveFreeTokenToPlayer(owner, target, same) &&
          same.changes == std::vector<int>{1} && same.logged == false,
          "existing real token, same government, different religion");
}

void PaidToken() {
    PlayerInfluence p;
    Recipient target{{Envoys::city_state, true, CivilizationLevel{false, true}}, {}, true};
    Envoys effects;
    std::vector<Signal> signals;
    Observer observe = [&](const PlayerInfluence& state, Signal signal) {
        Check(effects.logged == false && state.tokens_to_give == 1, "debit after delivery and log");
        signals.push_back(signal);
    };
    for (int balance : {-1, 0}) {
        p.tokens_to_give = balance;
        Check(!p.GiveTokenToPlayer(owner, target, effects, observe) && p.tokens_to_give == balance,
              "nonpositive balance rejected");
    }
    p.tokens_to_give = 2;
    target.blocked_from.set(owner.id);
    Check(!p.GiveTokenToPlayer(owner, target, effects, observe) && p.tokens_to_give == 2 &&
          !effects.suzerain_queries && effects.changes.empty() && !effects.logged && signals.empty(),
          "failed grants preserve balance without signals");

    target.blocked_from.reset(owner.id);
    effects.after_change = [&] { Check(p.tokens_to_give == 2, "balance during grants"); };
    Check(p.GiveTokenToPlayer(owner, target, effects, observe) && p.tokens_to_give == 1 &&
          effects.changes == std::vector<int>{0, 1} && p.giving_tokens_considered &&
          signals == std::vector<Signal>{Signal::InfluenceChanged, Signal::SendTokenNotification},
          "even zero duplicate goes through recipient, then one debit");
}

void TokenModifiers() {
    PlayerInfluence p;
    p.points_earned_q8 = 257;
    p.points_threshold = 200;
    p.tokens_per_threshold = 4;
    p.tokens_to_give = 3;
    Check(p.GetPointsEarned() == 257 && p.GetPointsThreshold() == 200 &&
          p.GetTokensPerThreshold() == 4 && p.GetTokensToGive() == 3, "raw Q8 and whole token getters");
    Player dead = owner;
    dead.alive = false;
    p.SetDuplicateFirstTokens(owner, 3);
    p.ChangeDuplicateFirstTokens(owner, -1);
    p.ChangeDuplicateFirstTokens(dead, 4);
    Check(p.GetDuplicateFirstTokens() == 2 && p.duplicate_first_tokens == 2,
          "duplicate_first_tokens requires an eligible giver");
    p.ChangeDuplicateFirstTokens(owner, std::numeric_limits<int>::max());
    Check(!p.GetDuplicateFirstTokens(), "overflow clamps to zero");
    p.SetTokensOnFirstToMeet(owner, 3);
    p.ChangeTokensOnFirstToMeet(owner, -1);
    p.ChangeTokensOnFirstToMeet(dead, 4);
    Check(p.GetTokensOnFirstToMeet() == 2 && p.tokens_on_first_to_meet == 2,
          "tokens_on_first_to_meet requires an eligible giver");
    p.ChangeTokensOnFirstToMeet(owner, std::numeric_limits<int>::max());
    Check(!p.GetTokensOnFirstToMeet(), "overflow clamps to zero");
    p.SetTokensOnTradeRouteStarted(owner, 3);
    p.ChangeTokensOnTradeRouteStarted(owner, -1);
    p.ChangeTokensOnTradeRouteStarted(dead, 4);
    Check(p.GetTokensOnTradeRouteStarted() == 2 && p.tokens_on_trade_route_started == 2,
          "tokens_on_trade_route_started requires an eligible giver");
    p.ChangeTokensOnTradeRouteStarted(owner, std::numeric_limits<int>::max());
    Check(!p.GetTokensOnTradeRouteStarted(), "overflow clamps to zero");
    p.SetDuplicateTokensWhenRivalGovernment(owner, 3);
    p.ChangeDuplicateTokensWhenRivalGovernment(owner, -1);
    p.ChangeDuplicateTokensWhenRivalGovernment(dead, 4);
    Check(p.GetDuplicateTokensWhenRivalGovernment() == 2 && p.duplicate_tokens_when_rival_government == 2,
          "duplicate_tokens_when_rival_government requires an eligible giver");
    p.ChangeDuplicateTokensWhenRivalGovernment(owner, std::numeric_limits<int>::max());
    Check(!p.GetDuplicateTokensWhenRivalGovernment(), "overflow clamps to zero");
    p.SetDuplicateTokensWhenTradeRouteTo(owner, 3);
    p.ChangeDuplicateTokensWhenTradeRouteTo(owner, -1);
    p.ChangeDuplicateTokensWhenTradeRouteTo(dead, 4);
    Check(p.GetDuplicateTokensWhenTradeRouteTo() == 2 && p.duplicate_tokens_when_trade_route_to == 2,
          "duplicate_tokens_when_trade_route_to requires an eligible giver");
    p.ChangeDuplicateTokensWhenTradeRouteTo(owner, std::numeric_limits<int>::max());
    Check(!p.GetDuplicateTokensWhenTradeRouteTo(), "overflow clamps to zero");
    p.SetDuplicateTokensWhenSameReligion(owner, 3);
    p.ChangeDuplicateTokensWhenSameReligion(owner, -1);
    p.ChangeDuplicateTokensWhenSameReligion(dead, 4);
    Check(p.GetDuplicateTokensWhenSameReligion() == 2 && p.duplicate_tokens_when_same_religion == 2,
          "duplicate_tokens_when_same_religion requires an eligible giver");
    p.ChangeDuplicateTokensWhenSameReligion(owner, std::numeric_limits<int>::max());
    Check(!p.GetDuplicateTokensWhenSameReligion(), "overflow clamps to zero");
}

void Rates() {
    auto c = Inputs();
    PlayerInfluence p;
    p.SetBasePointsPerTurn(257);
    constexpr Id suzerains[] = {3, none, 0, 3, 2};
    c.alive_suzerains = suzerains;
    c.points_per_ally_tributary = 2;
    Check(!GetEnvoyPointsBonusFromAlliances(c), "absent alliance");
    c.ally = 3;
    Check(CountTributaries(3, suzerains) == 2 && GetEnvoyPointsBonusFromAlliances(c) == 1024,
          "ally's tributaries");
    c.government_bonus_percent = 10;
    Check(p.GetPointsPerTurn(c) == 1281 + 125, "10 percent quantizes to 25/256 on combined rate");
    c.government_bonus_percent = -10;
    Check(p.GetPointsPerTurn(c) == 1281 - 131, "negative bonus and product floor");
    c.cities = 0;
    Check(!p.GetPointsPerTurn(c), "city required");
    c.cities = 1;
    p.SetNotEarningPoints(true);
    Check(!p.GetPointsPerTurn(c), "earning disabled");
    p.SetNotEarningPoints(false);
    c.points_per_ally_tributary = 0;
    Check(!GetEnvoyPointsBonusFromAlliances(c) && p.GetPointsPerTurn(c) == 230, "zero bonus");
    p.ChangeBasePointsPerTurn(-300);
    Check(!p.base_points_per_turn_q8, "base floor");
}

struct Step {
    Signal signal;
    int points, tokens;
    bool considered;
    bool operator==(const Step&) const = default;
};

void Awards() {
    auto c = Inputs();
    PlayerInfluence p;
    p.SetPointsThreshold(10);
    p.SetTokensPerThreshold(2);
    p.SetBasePointsPerTurn(1);
    p.SetPointsEarned(c, 2559);
    p.CheckForTokensEarned(c);
    Check(!p.tokens_to_give && p.points_earned_q8 == 2559, "one Q8 unit short");
    std::vector<Step> steps;
    Observer observe = [&](const PlayerInfluence& state, Signal signal) {
        steps.push_back({signal, state.points_earned_q8, state.tokens_to_give,
                         state.giving_tokens_considered});
    };
    using enum Signal;
    p.AccrueTurn(c, observe);
    Check(steps == std::vector<Step>{
        {InfluenceChanged, 2560, 0, true}, {InfluenceChanged, 2560, 2, true},
        {SendTokenNotification, 2560, 2, true}, {SendTokenNotification, 2560, 2, false},
        {UpdateEndTurnBlocking, 2560, 2, false}, {InfluenceChanged, 0, 2, false},
        {SendTokenNotification, 0, 2, false}}, "award and blocking order");
    steps.clear();
    p.SetGivingTokensConsidered(false, observe);
    Check(steps.empty(), "unchanged considered flag");
    p.SetGivingTokensConsidered(true, observe);
    p.SetTokensToGive(2, observe);
    p.ChangeTokensToGive(-3, observe);
    Check(steps == std::vector<Step>{
        {SendTokenNotification, 0, 2, true}, {UpdateEndTurnBlocking, 0, 2, true},
        {InfluenceChanged, 0, 2, true}, {SendTokenNotification, 0, 2, true},
        {InfluenceChanged, 0, 0, true}, {SendTokenNotification, 0, 0, true}}, "equal and lower balance");
    p.SetTokensToGive(1, [&](const auto&, Signal signal) {
        if (signal == InfluenceChanged) p.SetTokensToGive(0);
    });
    Check(!p.tokens_to_give && !p.giving_tokens_considered, "compare original grant across callbacks");
    p.SetNotEarningPoints(true);
    p.SetPointsEarned(c, 3 * 2560 + 129);
    p.AccrueTurn(c);
    Check(p.tokens_to_give == 6 && p.points_earned_q8 == 129, "paused rate, multiple awards");
    p.ChangeTokensPerThreshold(-3);
    p.ChangePointsEarned(c, 2560);
    p.CheckForTokensEarned(c);
    Check(!p.tokens_per_threshold && p.tokens_to_give == 6 && p.points_earned_q8 == 129,
          "zero award consumes points");
    p.ChangePointsThreshold(-11);
    p.ChangePointsEarned(c, 2560);
    p.CheckForTokensEarned(c);
    Check(!p.points_threshold && p.points_earned_q8 == 2689, "zero threshold keeps points");
    p.ChangePointsEarned(c, -3000);
    Check(!p.points_earned_q8, "negative points clamp");
    p.SetPointsEarned(c, std::numeric_limits<int>::max());
    p.ChangePointsEarned(c, 1);
    Check(!p.points_earned_q8, "wrap before clamp");

    p.SetPointsThreshold(2);
    p.SetTokensPerThreshold(3);
    p.SetPointsEarned(c, 1025);
    p.CheckForTokensEarned(c);
    Check(p.tokens_to_give == 12 && p.points_earned_q8 == 1, "two awards and Q8 remainder");
    p.SetPointsThreshold(1 << 24);
    try {
        p.CheckForTokensEarned(c);
        Check(false, "wrapped divisor accepted");
    } catch (const std::domain_error&) {
        Check(p.tokens_to_give == 12 && p.points_earned_q8 == 1, "wrapped divisor preserves state");
    }
}

void GovernmentChanges() {
    auto c = Inputs();
    c.speed_cost_percent = 67;
    PlayerInfluence p;
    p.SetBasePointsPerTurn(128);
    p.SetPointsEarned(c, 201 * 256);
    std::vector<int> order;
    Observer observe = [&](const PlayerInfluence& s, Signal signal) {
        if (signal == Signal::InfluenceChanged)
            order.push_back(s.base_points_per_turn_q8 + s.points_threshold + s.tokens_per_threshold);
        if (signal == Signal::SendTokenNotification) order.push_back(-1);
    };
    p.OnGovernmentEnacted(c, none, 1, observe);
    p.OnGovernmentRetracted(c, 2, 1, observe);
    p.OnGovernmentEnacted(c, 0, 9, observe);
    Check(order.empty(), "skip absent or mismatched owner and missing definition");
    p.OnGovernmentEnacted(c, 0, 2, observe);
    Check(order == std::vector<int>{1408, 1508, 1510, 1510, -1, -1, 1510, -1} &&
          p.points_threshold == 100 && p.points_earned_q8 == 256 && p.tokens_to_give == 4,
          "speed floors before immediate award");
    p.ChangePointsThreshold(5);
    p.ChangeTokensPerThreshold(1);
    p.SetPointsEarned(c, 11 * 256);
    p.OnGovernmentRetracted(c, 0, 2);
    Check(p.base_points_per_turn_q8 == 128 && p.points_threshold == 5 && p.tokens_per_threshold == 1 &&
          p.points_earned_q8 == 256 && p.tokens_to_give == 6, "retraction also checks awards");
    p.SetPointsEarned(c, 5 * 256);
    p.OnGovernmentEnacted(c, 0, none);
    Check(p.tokens_to_give == 7 && !p.points_earned_q8, "no government still checks awards");
    order.clear();
    p.OnGovernmentRetracted(c, 0, none, observe);
    Check(order == std::vector<int>{-1}, "notification even with no award");
}

}  // namespace

int main() {
    ConstructionAndNotification();
    ArchivedRoundsAndGovernment();
    Eligibility();
    FreeToken();
    PaidToken();
    TokenModifiers();
    Rates();
    Awards();
    GovernmentChanges();
    std::cout << "Influence checks passed\n";
}

#if 0 // XP2 scaffold
// GameCore::Definition::Government
// XP2 test 0x2235cf0
void test_0x2235cf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235cf0";
}
// XP2 test 0x227c4d0
void test_0x227c4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c4d0";
}
// XP2 test 0x227c560
void test_0x227c560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227c560";
}
// XP2 test 0x22884e0
void test_0x22884e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22884e0";
}
// XP2 test 0x2235e50
void test_0x2235e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235e50";
}
// XP2 test 0x2036410
void test_0x2036410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2036410";
}
// XP2 test 0x22d14d0
void test_0x22d14d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d14d0";
}
// XP2 test 0x203c740
void test_0x203c740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203c740";
}
// XP2 test 0x231c330
void test_0x231c330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c330";
}
// XP2 test 0x21fa980
void test_0x21fa980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fa980";
}
// XP2 test 0x21fa9a0
void test_0x21fa9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fa9a0";
}
// XP2 test 0x21fa9c0
void test_0x21fa9c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fa9c0";
}
// XP2 test 0x203afb0
void test_0x203afb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203afb0";
}
// XP2 test 0x2a80f70
void test_0x2a80f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a80f70";
}
// XP2 test 0x21fa9e0
void test_0x21fa9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fa9e0";
}
// XP2 test 0x2235e60
void test_0x2235e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235e60";
}
// XP2 test 0x2235e70
void test_0x2235e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235e70";
}
// XP2 test 0x2235e80
void test_0x2235e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235e80";
}
// XP2 test 0x21faa20
void test_0x21faa20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21faa20";
}
// XP2 test 0x2645860
void test_0x2645860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2645860";
}
// XP2 test 0x21faa40
void test_0x21faa40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21faa40";
}
// XP2 test 0x2235e90
void test_0x2235e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2235e90";
}
// XP2 test 0x21faa60
void test_0x21faa60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21faa60";
}
// XP2 test 0x21faac0
void test_0x21faac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21faac0";
}
// XP2 test 0x2849cb0
void test_0x2849cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2849cb0";
}
// XP2 test 0x21fab20
void test_0x21fab20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21fab20";
}
// XP2 test 0x21d5b70
void test_0x21d5b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5b70";
}
// XP2 test 0x2294ca0
void test_0x2294ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2294ca0";
}
// XP2 test 0x2a80ee0
void test_0x2a80ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a80ee0";
}
// XP2 test 0x2294d60
void test_0x2294d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2294d60";
}
// XP2 test 0x2a80f80
void test_0x2a80f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a80f80";
}
// XP2 test 0x2294d90
void test_0x2294d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2294d90";
}
// XP2 test 0x2294dc0
void test_0x2294dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2294dc0";
}
// XP2 test 0x231c300
void test_0x231c300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231c300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Influence
// XP2 test 0x2b34030
void test_0x2b34030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b34030";
}
// XP2 test 0x2b25870
void test_0x2b25870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b25870";
}
// XP2 test 0x2b20220
void test_0x2b20220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b20220";
}
// XP2 test 0x2b21550
void test_0x2b21550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b21550";
}
// XP2 test 0x2b24cc0
void test_0x2b24cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b24cc0";
}
// XP2 test 0x2b24dc0
void test_0x2b24dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b24dc0";
}
#endif // XP2 scaffold
