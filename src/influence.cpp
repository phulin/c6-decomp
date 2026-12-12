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

bool CanGiveInfluence(const Player& p) {
    return p.id != none && p.alive && p.level && p.level->can_give;
}

bool CanReceiveInfluence(const Player& p) {
    return p.id != none && p.alive && p.level && p.level->can_receive;
}

bool CanReceiveInfluenceFrom(const Recipient& target, Id sender) {
    return sender >= 0 && sender < 64 && CanReceiveInfluence(target.player) &&
           !target.blocked_from[sender];
}

bool CanGiveTokensToPlayer(const Player& sender, const Recipient& target) {
    return CanGiveInfluence(sender) && CanReceiveInfluenceFrom(target, sender.id) &&
           target.met_by_sender;
}

bool CanGiveTokensToAnyPlayer(const Player& sender, std::span<const Recipient> targets) {
    if (!CanGiveInfluence(sender)) return false;
    return std::ranges::any_of(targets, [&](const auto& t) { return CanGiveTokensToPlayer(sender, t); });
}

Int CountTributaries(Id player, std::span<const Id> alive_suzerains) {
    return static_cast<Int>(std::ranges::count(alive_suzerains, player));
}

Int GetEnvoyPointsBonusFromAlliances(const Context& c) {
    if (c.ally == none || !c.points_per_ally_tributary) return 0;
    return Multiply(Whole(CountTributaries(c.ally, c.alive_suzerains)), Whole(c.points_per_ally_tributary));
}

Int PlayerInfluence::GetPointsPerTurn(const Context& c) const {
    if (!c.cities || not_earning_points) return 0;
    const Int rate = Add(base_points_per_turn_q8, GetEnvoyPointsBonusFromAlliances(c));
    const float ratio = static_cast<float>(c.government_bonus_percent) * 0.01f;
    const Int bonus_q8 = static_cast<Int>(static_cast<Wide>(std::floor(ratio * 256.0f)));
    return Add(rate, Multiply(rate, bonus_q8));
}

void PlayerInfluence::SetNotEarningPoints(bool value) {
    not_earning_points = value;
}

void PlayerInfluence::SetBasePointsPerTurn(Int value, const Observer& observe) {
    base_points_per_turn_q8 = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

void PlayerInfluence::ChangeBasePointsPerTurn(Int delta, const Observer& observe) {
    SetBasePointsPerTurn(Add(base_points_per_turn_q8, delta), observe);
}

void PlayerInfluence::SetPointsEarned(const Context& c, Int value, const Observer& observe) {
    if (!CanGiveInfluence(c.owner)) return;
    points_earned_q8 = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

void PlayerInfluence::ChangePointsEarned(const Context& c, Int delta, const Observer& observe) {
    SetPointsEarned(c, Add(points_earned_q8, delta), observe);
}

void PlayerInfluence::SetPointsThreshold(Int value, const Observer& observe) {
    points_threshold = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

void PlayerInfluence::ChangePointsThreshold(Int delta, const Observer& observe) {
    SetPointsThreshold(Add(points_threshold, delta), observe);
}

void PlayerInfluence::SetTokensPerThreshold(Int value, const Observer& observe) {
    tokens_per_threshold = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

void PlayerInfluence::ChangeTokensPerThreshold(Int delta, const Observer& observe) {
    SetTokensPerThreshold(Add(tokens_per_threshold, delta), observe);
}

void PlayerInfluence::SetTokensToGive(Int value, const Observer& observe) {
    const Int previous = tokens_to_give;
    tokens_to_give = std::max<Int>(0, value);
    if (observe) {
        observe(*this, Signal::InfluenceChanged);
        observe(*this, Signal::SendTokenNotification);
    }
    if (tokens_to_give > previous) SetGivingTokensConsidered(false, observe);
}

void PlayerInfluence::ChangeTokensToGive(Int delta, const Observer& observe) {
    SetTokensToGive(Add(tokens_to_give, delta), observe);
}

void PlayerInfluence::SetGivingTokensConsidered(bool value, const Observer& observe) {
    if (giving_tokens_considered == value) return;
    giving_tokens_considered = value;
    if (observe) {
        observe(*this, Signal::SendTokenNotification);
        observe(*this, Signal::UpdateEndTurnBlocking);
    }
}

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

void PlayerInfluence::OnGovernmentEnacted(const Context& c, Id player, Id gov, const Observer& observe) {
    ApplyGovernment(c, player, gov, 1, observe);
}

void PlayerInfluence::OnGovernmentRetracted(const Context& c, Id player, Id gov, const Observer& observe) {
    ApplyGovernment(c, player, gov, -1, observe);
}

void PlayerInfluence::AccrueTurn(const Context& c, const Observer& observe) {
    if (!CanGiveInfluence(c.owner)) return;
    ChangePointsEarned(c, GetPointsPerTurn(c), observe);
    CheckForTokensEarned(c, observe);
    if (observe) observe(*this, Signal::SendTokenNotification);
}

}  // namespace c6::influence
