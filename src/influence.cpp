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

// Linux XP2 RVA 0x2b25a40
std::int32_t Government::GetInfluencePointsPerTurn() const { return points_per_turn; }

// Linux XP2 RVA 0x2b25a50
std::int32_t Government::GetInfluencePointsThreshold() const { return points_threshold; }

// Linux XP2 RVA 0x2b25ac0
std::int32_t Government::GetInfluenceTokensPerThreshold() const { return tokens_per_threshold; }

// Linux XP2 RVA 0x2b1f5f0
PlayerInfluence::PlayerInfluence() = default;

// Linux XP2 RVA 0x2b25010
Id PlayerInfluence::GetPlayer() const { return owner; }

// Linux XP2 RVA 0x2b22680
bool PlayerInfluence::IsGivingTokensConsidered() const { return giving_tokens_considered; }

// Linux XP2 RVA 0x2b20be0
void PlayerInfluence::CheckSendTokenNotification(const Observer& observe) const {
    if (observe) observe(*this, Signal::SendTokenNotification);
}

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

// Linux XP2 RVA 0x27de9c0
Int PlayerInfluence::GetPointsEarned() const { return points_earned_q8; }

// Linux XP2 RVA 0x20dec50
Int PlayerInfluence::GetPointsThreshold() const { return points_threshold; }

// Linux XP2 RVA 0x208ec50
Int PlayerInfluence::GetTokensPerThreshold() const { return tokens_per_threshold; }

// Linux XP2 RVA 0x208ec40
Int PlayerInfluence::GetTokensToGive() const { return tokens_to_give; }

// Linux XP2 RVA 0x243ada0
Int PlayerInfluence::GetDuplicateFirstTokens() const { return duplicate_first_tokens; }

// Linux XP2 RVA 0x2b21830
void PlayerInfluence::SetDuplicateFirstTokens(const Player& player, Int value) {
    if (CanGiveInfluence(player)) duplicate_first_tokens = std::max<Int>(0, value);
}

// Linux XP2 RVA 0x2420f40
void PlayerInfluence::ChangeDuplicateFirstTokens(const Player& player, Int delta) {
    SetDuplicateFirstTokens(player, Add(GetDuplicateFirstTokens(), delta));
}

// Linux XP2 RVA 0x243b470
Int PlayerInfluence::GetTokensOnFirstToMeet() const { return tokens_on_first_to_meet; }

// Linux XP2 RVA 0x2b21870
void PlayerInfluence::SetTokensOnFirstToMeet(const Player& player, Int value) {
    if (CanGiveInfluence(player)) tokens_on_first_to_meet = std::max<Int>(0, value);
}

// Linux XP2 RVA 0x2421aa0
void PlayerInfluence::ChangeTokensOnFirstToMeet(const Player& player, Int delta) {
    SetTokensOnFirstToMeet(player, Add(GetTokensOnFirstToMeet(), delta));
}

// Linux XP2 RVA 0x243b480
Int PlayerInfluence::GetTokensOnTradeRouteStarted() const { return tokens_on_trade_route_started; }

// Linux XP2 RVA 0x2b218b0
void PlayerInfluence::SetTokensOnTradeRouteStarted(const Player& player, Int value) {
    if (CanGiveInfluence(player)) tokens_on_trade_route_started = std::max<Int>(0, value);
}

// Linux XP2 RVA 0x2421ae0
void PlayerInfluence::ChangeTokensOnTradeRouteStarted(const Player& player, Int delta) {
    SetTokensOnTradeRouteStarted(player, Add(GetTokensOnTradeRouteStarted(), delta));
}

// Linux XP2 RVA 0x243adb0
Int PlayerInfluence::GetDuplicateTokensWhenRivalGovernment() const { return duplicate_tokens_when_rival_government; }

// Linux XP2 RVA 0x2b218f0
void PlayerInfluence::SetDuplicateTokensWhenRivalGovernment(const Player& player, Int value) {
    if (CanGiveInfluence(player)) duplicate_tokens_when_rival_government = std::max<Int>(0, value);
}

// Linux XP2 RVA 0x2420f80
void PlayerInfluence::ChangeDuplicateTokensWhenRivalGovernment(const Player& player, Int delta) {
    SetDuplicateTokensWhenRivalGovernment(player, Add(GetDuplicateTokensWhenRivalGovernment(), delta));
}

// Linux XP2 RVA 0x243adc0
Int PlayerInfluence::GetDuplicateTokensWhenTradeRouteTo() const { return duplicate_tokens_when_trade_route_to; }

// Linux XP2 RVA 0x2b21930
void PlayerInfluence::SetDuplicateTokensWhenTradeRouteTo(const Player& player, Int value) {
    if (CanGiveInfluence(player)) duplicate_tokens_when_trade_route_to = std::max<Int>(0, value);
}

// Linux XP2 RVA 0x2420fc0
void PlayerInfluence::ChangeDuplicateTokensWhenTradeRouteTo(const Player& player, Int delta) {
    SetDuplicateTokensWhenTradeRouteTo(player, Add(GetDuplicateTokensWhenTradeRouteTo(), delta));
}

// Linux XP2 RVA 0x208ec70
Int PlayerInfluence::GetDuplicateTokensWhenSameReligion() const { return duplicate_tokens_when_same_religion; }

// Linux XP2 RVA 0x2b21970
void PlayerInfluence::SetDuplicateTokensWhenSameReligion(const Player& player, Int value) {
    if (CanGiveInfluence(player)) duplicate_tokens_when_same_religion = std::max<Int>(0, value);
}

// Linux XP2 RVA 0x2428900
void PlayerInfluence::ChangeDuplicateTokensWhenSameReligion(const Player& player, Int delta) {
    SetDuplicateTokensWhenSameReligion(player, Add(GetDuplicateTokensWhenSameReligion(), delta));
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
        effects.ChangeTokensReceived(to, from, GetDuplicateFirstTokens());
    }

    // The first grant can change control before the government comparison.
    const Id suzerain = effects.GetSuzerain(to);
    if (suzerain != none && suzerain != from) {
        const Id government = effects.GetCurrentGovernment(from);
        if (government != effects.GetCurrentGovernment(suzerain)) {
            effects.ChangeTokensReceived(to, from, GetDuplicateTokensWhenRivalGovernment());
        }
    }
    if (effects.HasAnyRoute(from, to)) {
        effects.ChangeTokensReceived(to, from, GetDuplicateTokensWhenTradeRouteTo());
    }
    const Id religion = effects.GetReligionInMajorityOfCities(from);
    if (religion == effects.GetReligionInMajorityOfCities(to) && religion != none) {
        effects.ChangeTokensReceived(to, from, GetDuplicateTokensWhenSameReligion());
    }
    effects.ChangeTokensReceived(to, from, 1);
    effects.LogTokenGiven(from, to, was_suzerain);
    return true;
}

// Linux XP2 RVA 0x2b21140
bool PlayerInfluence::GiveTokenToPlayer(const Player& sender, const Recipient& target,
                                         EnvoyEffects& effects, const Observer& observe) {
    if (GetTokensToGive() <= 0 || !GiveFreeTokenToPlayer(sender, target, effects)) return false;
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
    SetPointsEarned(c, Add(GetPointsEarned(), delta), observe);
}

// Linux XP2 RVA 0x2b243a0
void PlayerInfluence::SetPointsThreshold(Int value, const Observer& observe) {
    points_threshold = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25a60
void PlayerInfluence::ChangePointsThreshold(Int delta, const Observer& observe) {
    SetPointsThreshold(Add(GetPointsThreshold(), delta), observe);
}

// Linux XP2 RVA 0x2b24400
void PlayerInfluence::SetTokensPerThreshold(Int value, const Observer& observe) {
    tokens_per_threshold = std::max<Int>(0, value);
    if (observe) observe(*this, Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25a90
void PlayerInfluence::ChangeTokensPerThreshold(Int delta, const Observer& observe) {
    SetTokensPerThreshold(Add(GetTokensPerThreshold(), delta), observe);
}

// Linux XP2 RVA 0x2b21770
void PlayerInfluence::SetTokensToGive(Int value, const Observer& observe) {
    const Int previous = tokens_to_give;
    const Int balance = std::max<Int>(0, value);
    tokens_to_give = balance;
    if (observe) observe(*this, Signal::InfluenceChanged);
    CheckSendTokenNotification(observe);
    if (balance > previous) SetGivingTokensConsidered(false, observe);
}

// Linux XP2 RVA 0x2423e90
void PlayerInfluence::ChangeTokensToGive(Int delta, const Observer& observe) {
    SetTokensToGive(Add(GetTokensToGive(), delta), observe);
}

// Linux XP2 RVA 0x2b217f0
void PlayerInfluence::SetGivingTokensConsidered(bool value, const Observer& observe) {
    if (giving_tokens_considered == value) return;
    giving_tokens_considered = value;
    CheckSendTokenNotification(observe);
    if (observe) observe(*this, Signal::UpdateEndTurnBlocking);
}

// Linux XP2 RVA 0x2b20ae0
void PlayerInfluence::CheckForTokensEarned(const Context& c, const Observer& observe) {
    if (!CanGiveInfluence(c.owner) || GetPointsThreshold() <= 0) return;
    const Int cost = Whole(GetPointsThreshold());
    if (GetPointsEarned() < cost) return;
    if (!cost) throw std::domain_error("Influence threshold wraps to zero in Q8");
    const Int awards = static_cast<Int>(Wide{GetPointsEarned()} * 256 / cost) >> 8;
    ChangeTokensToGive(static_cast<Int>(Wide{awards} * GetTokensPerThreshold()), observe);
    ChangePointsEarned(c, Whole(static_cast<Int>(-Wide{awards} * GetPointsThreshold())), observe);
}

void PlayerInfluence::ApplyGovernment(const Context& c, Id player, Id government, int sign,
                                      const Observer& observe) {
    if (player == none || player != c.owner.id) return;
    if (government != none) {
        if (government < 0 || static_cast<std::size_t>(government) >= c.governments.size()) return;
        const auto& g = c.governments[government];
        ChangeBasePointsPerTurn(Whole(static_cast<Int>(Wide{sign} * g.GetInfluencePointsPerTurn())), observe);
        ChangePointsThreshold(sign * AdjustForGameSpeed(g.GetInfluencePointsThreshold(), c.speed_cost_percent), observe);
        ChangeTokensPerThreshold(static_cast<Int>(Wide{sign} * g.GetInfluenceTokensPerThreshold()), observe);
    }
    CheckForTokensEarned(c, observe);
    CheckSendTokenNotification(observe);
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
    CheckSendTokenNotification(observe);
}

}  // namespace c6::influence

#if 0 // XP2 scaffold
// GameCore::Definition::Government
// XP2 pending 0x2235cf0
c6::influence::Government::Government() {
    throw "TODO: reconstruct 0x2235cf0";
}
// XP2 pending 0x227c4d0
c6::influence::Government::~Government() {
    throw "TODO: reconstruct 0x227c4d0";
}
// XP2 pending 0x227c560
c6::influence::Government::~Government() {
    throw "TODO: reconstruct 0x227c560";
}
// XP2 pending 0x22884e0
int32 c6::influence::Government::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x22884e0";
}
// XP2 pending 0x2235e50
void c6::influence::Government::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2235e50";
}
// XP2 pending 0x2036410
uint32 c6::influence::Government::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x2036410";
}
// XP2 pending 0x22d14d0
void c6::influence::Government::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22d14d0";
}
// XP2 pending 0x203c740
uint32 c6::influence::Government::GetTypeHash() const {
    throw "TODO: reconstruct 0x203c740";
}
// XP2 pending 0x231c330
const char * c6::influence::Government::GetTypeName() const {
    throw "TODO: reconstruct 0x231c330";
}
// XP2 pending 0x21fa980
void c6::influence::Government::SetAccumulatedBonusDesc(const char * accumulatedBonusDesc) {
    throw "TODO: reconstruct 0x21fa980";
}
// XP2 pending 0x21fa9a0
void c6::influence::Government::SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc) {
    throw "TODO: reconstruct 0x21fa9a0";
}
// XP2 pending 0x21fa9c0
void c6::influence::Government::SetBonusType(const char * bonusType) {
    throw "TODO: reconstruct 0x21fa9c0";
}
// XP2 pending 0x203afb0
const char * c6::influence::Government::GetGovernmentType() const {
    throw "TODO: reconstruct 0x203afb0";
}
// XP2 pending 0x2a80f70
uint32 c6::influence::Government::GetGovernmentTypeHash() const {
    throw "TODO: reconstruct 0x2a80f70";
}
// XP2 pending 0x21fa9e0
void c6::influence::Government::SetGovernmentType(const char * governmentType) {
    throw "TODO: reconstruct 0x21fa9e0";
}
// XP2 pending 0x2235e60
void c6::influence::Government::SetInfluencePointsPerTurn(int32 influencePointsPerTurn) {
    throw "TODO: reconstruct 0x2235e60";
}
// XP2 pending 0x2235e70
void c6::influence::Government::SetInfluencePointsThreshold(int32 influencePointsThreshold) {
    throw "TODO: reconstruct 0x2235e70";
}
// XP2 pending 0x2235e80
void c6::influence::Government::SetInfluenceTokensPerThreshold(int32 influenceTokensPerThreshold) {
    throw "TODO: reconstruct 0x2235e80";
}
// XP2 pending 0x21faa20
void c6::influence::Government::SetInherentBonusDesc(const char * inherentBonusDesc) {
    throw "TODO: reconstruct 0x21faa20";
}
// XP2 pending 0x2645860
const char * c6::influence::Government::GetName() const {
    throw "TODO: reconstruct 0x2645860";
}
// XP2 pending 0x21faa40
void c6::influence::Government::SetName(const char * name) {
    throw "TODO: reconstruct 0x21faa40";
}
// XP2 pending 0x2235e90
void c6::influence::Government::SetOtherGovernmentIntolerance(int32 otherGovernmentIntolerance) {
    throw "TODO: reconstruct 0x2235e90";
}
// XP2 pending 0x21faa60
void c6::influence::Government::SetPolicyToUnlock(const char * policyToUnlock) {
    throw "TODO: reconstruct 0x21faa60";
}
// XP2 pending 0x21faac0
void c6::influence::Government::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x21faac0";
}
// XP2 pending 0x2849cb0
const char * c6::influence::Government::GetTier() const {
    throw "TODO: reconstruct 0x2849cb0";
}
// XP2 pending 0x21fab20
void c6::influence::Government::SetTier(const char * tier) {
    throw "TODO: reconstruct 0x21fab20";
}
// XP2 pending 0x21d5b70
const GameCore::Definition::Government_SlotCountReferenceCollection & c6::influence::Government::GetGovernmentSlotsReference() const {
    throw "TODO: reconstruct 0x21d5b70";
}
// XP2 pending 0x2294ca0
void c6::influence::Government::SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference) {
    throw "TODO: reconstruct 0x2294ca0";
}
// XP2 pending 0x2a80ee0
const GameCore::Definition::Policy * c6::influence::Government::GetPolicyToUnlockReference() const {
    throw "TODO: reconstruct 0x2a80ee0";
}
// XP2 pending 0x2294d60
void c6::influence::Government::SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference) {
    throw "TODO: reconstruct 0x2294d60";
}
// XP2 pending 0x2a80f80
const GameCore::Definition::Civic * c6::influence::Government::GetPrereqCivicReference() const {
    throw "TODO: reconstruct 0x2a80f80";
}
// XP2 pending 0x2294d90
void c6::influence::Government::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x2294d90";
}
// XP2 pending 0x2294dc0
void c6::influence::Government::SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    throw "TODO: reconstruct 0x2294dc0";
}
// XP2 pending 0x231c300
void c6::influence::Government::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231c300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Influence
// XP2 pending 0x2b34030
c6::influence::PlayerInfluence::~PlayerInfluence() {
    throw "TODO: reconstruct 0x2b34030";
}
// XP2 pending 0x2b25870
GameCore::Player::Instance & c6::influence::PlayerInfluence::EditPlayer() {
    throw "TODO: reconstruct 0x2b25870";
}
// XP2 pending 0x2b20220
void c6::influence::PlayerInfluence::InitializeLogging() const {
    throw "TODO: reconstruct 0x2b20220";
}
// XP2 pending 0x2b21550
void c6::influence::PlayerInfluence::LogTokenGiven(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const {
    throw "TODO: reconstruct 0x2b21550";
}
// XP2 pending 0x2b24cc0
void c6::influence::PlayerInfluence::LogEvent(const char * sEvent, GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver) const {
    throw "TODO: reconstruct 0x2b24cc0";
}
// XP2 pending 0x2b24dc0
void c6::influence::PlayerInfluence::LogUnique(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const {
    throw "TODO: reconstruct 0x2b24dc0";
}
#endif // XP2 scaffold
