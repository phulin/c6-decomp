#include "c6/influence.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace c6::influence {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;

Int Add(Int a, Int b) {
    return static_cast<Int>(Wide{a} + b);
}

Int Whole(Int value) {
    return static_cast<Int>(Wide{value} * 256);
}

Int Multiply(Int a_q8, Int b_q8) {
    return static_cast<Int>((Wide{a_q8} * b_q8) >> 8);
}

Int AdjustForGameSpeed(Int value, Int cost_percent) {
    const Wide scaled = Wide{Whole(value)} * Whole(cost_percent) / Whole(100);
    return static_cast<Int>(std::clamp<Wide>(
        scaled, std::numeric_limits<Int>::min(), std::numeric_limits<Int>::max()) >> 8);
}

}  // namespace

// Linux XP2 RVA 0x2b20960
bool CanGiveInfluence(const Player& p) {
    return p.id != none && p.alive && p.level && p.level->can_give;
}

// Linux XP2 RVA 0x2b21ec0
bool CanReceiveInfluence(const Player& p) {
    return p.id != none && p.alive && p.level && p.level->can_receive;
}

// Linux XP2 RVA 0x2b210a0
bool CanReceiveInfluenceFrom(const Recipient& target, Id sender) {
    return sender >= 0 && sender < 64 && CanReceiveInfluence(target.player) &&
           !target.blocked_from[sender];
}

// Linux XP2 RVA 0x2b21000
bool CanGiveTokensToPlayer(const Player& sender, const Recipient& target) {
    return CanGiveInfluence(sender) && CanReceiveInfluenceFrom(target, sender.id) &&
           target.met_by_sender;
}

// Linux XP2 RVA 0x2b20f90
bool CanGiveTokensToAnyPlayer(const Player& sender, std::span<const Recipient> targets) {
    if (!CanGiveInfluence(sender)) return false;
    return std::ranges::any_of(targets, [&](const auto& t) { return CanGiveTokensToPlayer(sender, t); });
}

// Linux XP2 RVA 0x2b21180
bool PlayerInfluence::GiveFreeTokenToPlayer(const Player& sender, const Recipient& target,
                                             EnvoyEffects& effects) {
    if (!CanGiveTokensToPlayer(sender, target)) return false;
    const Id from = sender.id;
    const Id to = target.player.id;
    const bool was_suzerain = effects.GetSuzerain(to) == from;
    const Int received = effects.GetTokensReceived(to, from);
    if (received <= effects.GetVirtualTokensReceived(to, from)) {
        effects.ChangeTokensReceived(to, from, duplicate_first_tokens);
    }

    // The first grant can change control before the government comparison.
    const Id suzerain = effects.GetSuzerain(to);
    if (suzerain != none && suzerain != from) {
        const Id government = effects.GetCurrentGovernment(from);
        if (government != effects.GetCurrentGovernment(suzerain)) {
            effects.ChangeTokensReceived(to, from, duplicate_tokens_when_rival_government);
        }
    }
    if (effects.HasAnyRoute(from, to)) {
        effects.ChangeTokensReceived(to, from, duplicate_tokens_when_trade_route_to);
    }
    const Id religion = effects.GetReligionInMajorityOfCities(from);
    if (religion == effects.GetReligionInMajorityOfCities(to) && religion != none) {
        effects.ChangeTokensReceived(to, from, duplicate_tokens_when_same_religion);
    }
    effects.ChangeTokensReceived(to, from, 1);
    effects.LogTokenGiven(from, to, was_suzerain);
    return true;
}

// Linux XP2 RVA 0x2b21140
bool PlayerInfluence::GiveTokenToPlayer(const Player& sender, const Recipient& target,
                                         EnvoyEffects& effects, const Observer& observe) {
    if (tokens_to_give <= 0 || !GiveFreeTokenToPlayer(sender, target, effects)) return false;
    ChangeTokensToGive(-1, observe);
    return true;
}

// Linux XP2 RVA 0x2b21660
Int CountTributaries(Id player, std::span<const Id> alive_suzerains) {
    return static_cast<Int>(std::ranges::count(alive_suzerains, player));
}

// Linux XP2 RVA 0x2aab950
Int GetEnvoyPointsBonusFromAlliances(const Context& c) {
    if (c.ally == none || !c.points_per_ally_tributary) return 0;
    return Multiply(Whole(CountTributaries(c.ally, c.alive_suzerains)), Whole(c.points_per_ally_tributary));
}

// Linux XP2 RVA 0x2b20a00
Int PlayerInfluence::GetPointsPerTurn(const Context& c) const {
    if (!c.cities || not_earning_points) return 0;
    const Int rate = Add(base_points_per_turn_q8, GetEnvoyPointsBonusFromAlliances(c));
    const float ratio = static_cast<float>(c.government_bonus_percent) * 0.01f;
    const Int bonus_q8 = static_cast<Int>(static_cast<Wide>(std::floor(ratio * 256.0f)));
    return Add(rate, Multiply(rate, bonus_q8));
}

// Linux XP2 RVA 0x24287f0
void PlayerInfluence::SetNotEarningPoints(bool value) {
    not_earning_points = value;
}

// Linux XP2 RVA 0x2b216f0
void PlayerInfluence::SetBasePointsPerTurn(Int value, const Observer& observe) {
    base_points_per_turn_q8 = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2421460
void PlayerInfluence::ChangeBasePointsPerTurn(Int delta, const Observer& observe) {
    SetBasePointsPerTurn(Add(base_points_per_turn_q8, delta), observe);
}

// Linux XP2 RVA 0x2b24310
void PlayerInfluence::SetPointsEarned(const Context& c, Int value, const Observer& observe) {
    if (!CanGiveInfluence(c.owner)) return;
    points_earned_q8 = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25800
void PlayerInfluence::ChangePointsEarned(const Context& c, Int delta, const Observer& observe) {
    SetPointsEarned(c, Add(points_earned_q8, delta), observe);
}

// Linux XP2 RVA 0x2b243a0
void PlayerInfluence::SetPointsThreshold(Int value, const Observer& observe) {
    points_threshold = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25a60
void PlayerInfluence::ChangePointsThreshold(Int delta, const Observer& observe) {
    SetPointsThreshold(Add(points_threshold, delta), observe);
}

// Linux XP2 RVA 0x2b24400
void PlayerInfluence::SetTokensPerThreshold(Int value, const Observer& observe) {
    tokens_per_threshold = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25a90
void PlayerInfluence::ChangeTokensPerThreshold(Int delta, const Observer& observe) {
    SetTokensPerThreshold(Add(tokens_per_threshold, delta), observe);
}

// Linux XP2 RVA 0x2b21770
void PlayerInfluence::SetTokensToGive(Int value, const Observer& observe) {
    const Int previous = tokens_to_give;
    const Int balance = std::max<Int>(0, value);
    tokens_to_give = balance;
    if (observe) {
        observe(*this, Signal::InfluenceChanged);
        observe(*this, Signal::SendTokenNotification);
    }
    if (balance > previous) SetGivingTokensConsidered(false, observe);
}

// Linux XP2 RVA 0x2423e90
void PlayerInfluence::ChangeTokensToGive(Int delta, const Observer& observe) {
    SetTokensToGive(Add(tokens_to_give, delta), observe);
}

// Linux XP2 RVA 0x2b217f0
void PlayerInfluence::SetGivingTokensConsidered(bool value, const Observer& observe) {
    if (giving_tokens_considered == value) return;
    giving_tokens_considered = value;
    if (observe) {
        observe(*this, Signal::SendTokenNotification);
        observe(*this, Signal::UpdateEndTurnBlocking);
    }
}

// Linux XP2 RVA 0x2b20ae0
void PlayerInfluence::CheckForTokensEarned(const Context& c, const Observer& observe) {
    if (!CanGiveInfluence(c.owner) || points_threshold <= 0) return;
    const Int cost = Whole(points_threshold);
    if (points_earned_q8 < cost) return;
    if (!cost) throw std::domain_error("Influence threshold wraps to zero in Q8");
    const Int awards = static_cast<Int>(Wide{points_earned_q8} * 256 / cost) >> 8;
    ChangeTokensToGive(static_cast<Int>(Wide{awards} * tokens_per_threshold), observe);
    ChangePointsEarned(c, Whole(static_cast<Int>(-Wide{awards} * points_threshold)), observe);
}

void PlayerInfluence::ApplyGovernment(const Context& c, Id player, Id government, int sign,
                                      const Observer& observe) {
    if (player == none || player != c.owner.id) return;
    if (government != none) {
        if (government < 0 || static_cast<std::size_t>(government) >= c.governments.size()) return;
        const auto& g = c.governments[government];
        ChangeBasePointsPerTurn(Whole(static_cast<Int>(Wide{sign} * g.points_per_turn)), observe);
        ChangePointsThreshold(sign * AdjustForGameSpeed(g.points_threshold, c.speed_cost_percent), observe);
        ChangeTokensPerThreshold(static_cast<Int>(Wide{sign} * g.tokens_per_threshold), observe);
    }
    CheckForTokensEarned(c, observe);
    if (observe) observe(*this, Signal::SendTokenNotification);
}

// Linux XP2 RVA 0x2b234a0
void PlayerInfluence::OnGovernmentEnacted(const Context& c, Id player, Id gov, const Observer& observe) {
    ApplyGovernment(c, player, gov, 1, observe);
}

// Linux XP2 RVA 0x2b23570
void PlayerInfluence::OnGovernmentRetracted(const Context& c, Id player, Id gov, const Observer& observe) {
    ApplyGovernment(c, player, gov, -1, observe);
}

// Linux XP2 RVA 0x2b207a0 (DoTurn, accrual segment)
void PlayerInfluence::AccrueTurn(const Context& c, const Observer& observe) {
    if (!CanGiveInfluence(c.owner)) return;
    ChangePointsEarned(c, GetPointsPerTurn(c), observe);
    CheckForTokensEarned(c, observe);
    if (observe) observe(*this, Signal::SendTokenNotification);
}

}  // namespace c6::influence
