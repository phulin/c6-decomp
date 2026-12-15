#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/Player/Influence.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace Simulation::Influence {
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

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2b25a40
std::int32_t Government::GetInfluencePointsPerTurn() const { return points_per_turn; }

// Linux XP2 RVA 0x2b25a50
std::int32_t Government::GetInfluencePointsThreshold() const { return points_threshold; }

// Linux XP2 RVA 0x2b25ac0
std::int32_t Government::GetInfluenceTokensPerThreshold() const { return tokens_per_threshold; }

} // namespace GameCore::Definition

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1f5f0
Influence::Influence() = default;

// Linux XP2 RVA 0x2b25870
Instance& Influence::EditPlayer() {
    if (!parent) throw std::logic_error("unbound influence player");
    return *parent;
}

// Linux XP2 RVA 0x2b25010
Simulation::Influence::Id Influence::GetPlayer() const { return owner; }

// Linux XP2 RVA 0x2b22680
bool Influence::IsGivingTokensConsidered() const { return giving_tokens_considered; }

// Linux XP2 RVA 0x2b20be0
void Influence::CheckSendTokenNotification(const Simulation::Influence::Observer& observe) const {
    if (observe) observe(*this, Simulation::Influence::Signal::SendTokenNotification);
}

} // namespace GameCore::Player

namespace Simulation::Influence {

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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x27de9c0
Simulation::Influence::Int Influence::GetPointsEarned() const { return points_earned_q8; }

// Linux XP2 RVA 0x20dec50
Simulation::Influence::Int Influence::GetPointsThreshold() const { return points_threshold; }

// Linux XP2 RVA 0x208ec50
Simulation::Influence::Int Influence::GetTokensPerThreshold() const { return tokens_per_threshold; }

// Linux XP2 RVA 0x208ec40
Simulation::Influence::Int Influence::GetTokensToGive() const { return tokens_to_give; }

// Linux XP2 RVA 0x243ada0
Simulation::Influence::Int Influence::GetDuplicateFirstTokens() const { return duplicate_first_tokens; }

// Linux XP2 RVA 0x2b21830
void Influence::SetDuplicateFirstTokens(const Simulation::Influence::Player& player, Simulation::Influence::Int value) {
    if (Simulation::Influence::CanGiveInfluence(player)) duplicate_first_tokens = std::max<Simulation::Influence::Int>(0, value);
}

// Linux XP2 RVA 0x2420f40
void Influence::ChangeDuplicateFirstTokens(const Simulation::Influence::Player& player, Simulation::Influence::Int delta) {
    SetDuplicateFirstTokens(player, Simulation::Influence::Add(GetDuplicateFirstTokens(), delta));
}

// Linux XP2 RVA 0x243b470
Simulation::Influence::Int Influence::GetTokensOnFirstToMeet() const { return tokens_on_first_to_meet; }

// Linux XP2 RVA 0x2b21870
void Influence::SetTokensOnFirstToMeet(const Simulation::Influence::Player& player, Simulation::Influence::Int value) {
    if (Simulation::Influence::CanGiveInfluence(player)) tokens_on_first_to_meet = std::max<Simulation::Influence::Int>(0, value);
}

// Linux XP2 RVA 0x2421aa0
void Influence::ChangeTokensOnFirstToMeet(const Simulation::Influence::Player& player, Simulation::Influence::Int delta) {
    SetTokensOnFirstToMeet(player, Simulation::Influence::Add(GetTokensOnFirstToMeet(), delta));
}

// Linux XP2 RVA 0x243b480
Simulation::Influence::Int Influence::GetTokensOnTradeRouteStarted() const { return tokens_on_trade_route_started; }

// Linux XP2 RVA 0x2b218b0
void Influence::SetTokensOnTradeRouteStarted(const Simulation::Influence::Player& player, Simulation::Influence::Int value) {
    if (Simulation::Influence::CanGiveInfluence(player)) tokens_on_trade_route_started = std::max<Simulation::Influence::Int>(0, value);
}

// Linux XP2 RVA 0x2421ae0
void Influence::ChangeTokensOnTradeRouteStarted(const Simulation::Influence::Player& player, Simulation::Influence::Int delta) {
    SetTokensOnTradeRouteStarted(player, Simulation::Influence::Add(GetTokensOnTradeRouteStarted(), delta));
}

// Linux XP2 RVA 0x243adb0
Simulation::Influence::Int Influence::GetDuplicateTokensWhenRivalGovernment() const { return duplicate_tokens_when_rival_government; }

// Linux XP2 RVA 0x2b218f0
void Influence::SetDuplicateTokensWhenRivalGovernment(Simulation::Influence::Int value) {
    if (Simulation::Influence::CanGiveInfluence(EditPlayer().active_upkeep()->influence_context.owner))
        duplicate_tokens_when_rival_government = std::max<Simulation::Influence::Int>(0, value);
}

// Linux XP2 RVA 0x2420f80
void Influence::ChangeDuplicateTokensWhenRivalGovernment(Simulation::Influence::Int delta) {
    SetDuplicateTokensWhenRivalGovernment(Simulation::Influence::Add(GetDuplicateTokensWhenRivalGovernment(), delta));
}

// Linux XP2 RVA 0x243adc0
Simulation::Influence::Int Influence::GetDuplicateTokensWhenTradeRouteTo() const { return duplicate_tokens_when_trade_route_to; }

// Linux XP2 RVA 0x2b21930
void Influence::SetDuplicateTokensWhenTradeRouteTo(Simulation::Influence::Int value) {
    if (Simulation::Influence::CanGiveInfluence(EditPlayer().active_upkeep()->influence_context.owner))
        duplicate_tokens_when_trade_route_to = std::max<Simulation::Influence::Int>(0, value);
}

// Linux XP2 RVA 0x2420fc0
void Influence::ChangeDuplicateTokensWhenTradeRouteTo(Simulation::Influence::Int delta) {
    SetDuplicateTokensWhenTradeRouteTo(Simulation::Influence::Add(GetDuplicateTokensWhenTradeRouteTo(), delta));
}

// Linux XP2 RVA 0x208ec70
Simulation::Influence::Int Influence::GetDuplicateTokensWhenSameReligion() const { return duplicate_tokens_when_same_religion; }

// Linux XP2 RVA 0x2b21970
void Influence::SetDuplicateTokensWhenSameReligion(Simulation::Influence::Int value) {
    if (Simulation::Influence::CanGiveInfluence(EditPlayer().active_upkeep()->influence_context.owner))
        duplicate_tokens_when_same_religion = std::max<Simulation::Influence::Int>(0, value);
}

// Linux XP2 RVA 0x2428900
void Influence::ChangeDuplicateTokensWhenSameReligion(Simulation::Influence::Int delta) {
    SetDuplicateTokensWhenSameReligion(Simulation::Influence::Add(GetDuplicateTokensWhenSameReligion(), delta));
}

// Linux XP2 RVA 0x2b21180
bool Influence::GiveFreeTokenToPlayer(const Simulation::Influence::Player& sender, const Simulation::Influence::Recipient& target,
                                             Simulation::Influence::EnvoyEffects& effects) {
    if (!Simulation::Influence::CanGiveTokensToPlayer(sender, target)) return false;
    const Simulation::Influence::Id from = sender.id;
    const Simulation::Influence::Id to = target.player.id;
    const bool was_suzerain = effects.GetSuzerain(to) == from;
    const Simulation::Influence::Int received = effects.GetTokensReceived(to, from);
    if (received <= effects.GetVirtualTokensReceived(to, from)) {
        effects.ChangeTokensReceived(to, from, GetDuplicateFirstTokens());
    }

    // The first grant can change control before the government comparison.
    const Simulation::Influence::Id suzerain = effects.GetSuzerain(to);
    if (suzerain != Simulation::Influence::none && suzerain != from) {
        const Simulation::Influence::Id government = effects.GetCurrentGovernment(from);
        if (government != effects.GetCurrentGovernment(suzerain)) {
            effects.ChangeTokensReceived(to, from, GetDuplicateTokensWhenRivalGovernment());
        }
    }
    if (effects.HasAnyRoute(from, to)) {
        effects.ChangeTokensReceived(to, from, GetDuplicateTokensWhenTradeRouteTo());
    }
    const Simulation::Influence::Id religion = effects.GetReligionInMajorityOfCities(from);
    if (religion == effects.GetReligionInMajorityOfCities(to) && religion != Simulation::Influence::none) {
        effects.ChangeTokensReceived(to, from, GetDuplicateTokensWhenSameReligion());
    }
    effects.ChangeTokensReceived(to, from, 1);
    effects.LogTokenGiven(from, to, was_suzerain);
    return true;
}

// Linux XP2 RVA 0x2b21140
bool Influence::GiveTokenToPlayer(const Simulation::Influence::Player& sender, const Simulation::Influence::Recipient& target,
                                         Simulation::Influence::EnvoyEffects& effects, const Simulation::Influence::Observer& observe) {
    if (GetTokensToGive() <= 0 || !GiveFreeTokenToPlayer(sender, target, effects)) return false;
    ChangeTokensToGive(-1, observe);
    return true;
}

} // namespace GameCore::Player

namespace Simulation::Influence {

// Linux XP2 RVA 0x2b21660
Int CountTributaries(Id player, std::span<const Id> alive_suzerains) {
    return static_cast<Int>(std::ranges::count(alive_suzerains, player));
}

// Linux XP2 RVA 0x2aab950
Int GetEnvoyPointsBonusFromAlliances(const Context& c) {
    if (c.ally == none || !c.points_per_ally_tributary) return 0;
    return Multiply(Whole(CountTributaries(c.ally, c.alive_suzerains)), Whole(c.points_per_ally_tributary));
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b20a00
Simulation::Influence::Int Influence::GetPointsPerTurn(const Simulation::Influence::Context& c) const {
    if (!c.cities || not_earning_points) return 0;
    const Simulation::Influence::Int rate = Simulation::Influence::Add(base_points_per_turn_q8, Simulation::Influence::GetEnvoyPointsBonusFromAlliances(c));
    const float ratio = static_cast<float>(c.government_bonus_percent) * 0.01f;
    const Simulation::Influence::Int bonus_q8 = static_cast<Simulation::Influence::Int>(static_cast<Simulation::Influence::Wide>(std::floor(ratio * 256.0f)));
    return Simulation::Influence::Add(rate, Simulation::Influence::Multiply(rate, bonus_q8));
}

// Linux XP2 RVA 0x24287f0
void Influence::SetNotEarningPoints(bool value) {
    not_earning_points = value;
}

// Linux XP2 RVA 0x2b216f0
void Influence::SetBasePointsPerTurn(Simulation::Influence::Int value, const Simulation::Influence::Observer& observe) {
    base_points_per_turn_q8 = std::max<Simulation::Influence::Int>(0, value);
    if (observe) observe(*this, Simulation::Influence::Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2421460
void Influence::ChangeBasePointsPerTurn(Simulation::Influence::Int delta, const Simulation::Influence::Observer& observe) {
    SetBasePointsPerTurn(Simulation::Influence::Add(base_points_per_turn_q8, delta), observe);
}

// Linux XP2 RVA 0x2b24310
void Influence::SetPointsEarned(const Simulation::Influence::Context& c, Simulation::Influence::Int value, const Simulation::Influence::Observer& observe) {
    if (!Simulation::Influence::CanGiveInfluence(c.owner)) return;
    points_earned_q8 = std::max<Simulation::Influence::Int>(0, value);
    if (observe) observe(*this, Simulation::Influence::Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25800
void Influence::ChangePointsEarned(const Simulation::Influence::Context& c, Simulation::Influence::Int delta, const Simulation::Influence::Observer& observe) {
    SetPointsEarned(c, Simulation::Influence::Add(GetPointsEarned(), delta), observe);
}

// Linux XP2 RVA 0x2b243a0
void Influence::SetPointsThreshold(Simulation::Influence::Int value, const Simulation::Influence::Observer& observe) {
    points_threshold = std::max<Simulation::Influence::Int>(0, value);
    if (observe) observe(*this, Simulation::Influence::Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25a60
void Influence::ChangePointsThreshold(Simulation::Influence::Int delta, const Simulation::Influence::Observer& observe) {
    SetPointsThreshold(Simulation::Influence::Add(GetPointsThreshold(), delta), observe);
}

// Linux XP2 RVA 0x2b24400
void Influence::SetTokensPerThreshold(Simulation::Influence::Int value, const Simulation::Influence::Observer& observe) {
    tokens_per_threshold = std::max<Simulation::Influence::Int>(0, value);
    if (observe) observe(*this, Simulation::Influence::Signal::InfluenceChanged);
}

// Linux XP2 RVA 0x2b25a90
void Influence::ChangeTokensPerThreshold(Simulation::Influence::Int delta, const Simulation::Influence::Observer& observe) {
    SetTokensPerThreshold(Simulation::Influence::Add(GetTokensPerThreshold(), delta), observe);
}

// Linux XP2 RVA 0x2b21770
void Influence::SetTokensToGive(Simulation::Influence::Int value, const Simulation::Influence::Observer& observe) {
    const Simulation::Influence::Int previous = tokens_to_give;
    const Simulation::Influence::Int balance = std::max<Simulation::Influence::Int>(0, value);
    tokens_to_give = balance;
    if (observe) observe(*this, Simulation::Influence::Signal::InfluenceChanged);
    CheckSendTokenNotification(observe);
    if (balance > previous) SetGivingTokensConsidered(false, observe);
}

// Linux XP2 RVA 0x2423e90
void Influence::ChangeTokensToGive(Simulation::Influence::Int delta, const Simulation::Influence::Observer& observe) {
    SetTokensToGive(Simulation::Influence::Add(GetTokensToGive(), delta), observe);
}

// Linux XP2 RVA 0x2b217f0
void Influence::SetGivingTokensConsidered(bool value, const Simulation::Influence::Observer& observe) {
    if (giving_tokens_considered == value) return;
    giving_tokens_considered = value;
    CheckSendTokenNotification(observe);
    if (observe) observe(*this, Simulation::Influence::Signal::UpdateEndTurnBlocking);
}

// Linux XP2 RVA 0x2b20ae0
void Influence::CheckForTokensEarned(const Simulation::Influence::Context& c, const Simulation::Influence::Observer& observe) {
    if (!Simulation::Influence::CanGiveInfluence(c.owner) || GetPointsThreshold() <= 0) return;
    const Simulation::Influence::Int cost = Simulation::Influence::Whole(GetPointsThreshold());
    if (GetPointsEarned() < cost) return;
    if (!cost) throw std::domain_error("Influence threshold wraps to zero in Q8");
    const Simulation::Influence::Int awards = static_cast<Simulation::Influence::Int>(Simulation::Influence::Wide{GetPointsEarned()} * 256 / cost) >> 8;
    ChangeTokensToGive(static_cast<Simulation::Influence::Int>(Simulation::Influence::Wide{awards} * GetTokensPerThreshold()), observe);
    ChangePointsEarned(c, Simulation::Influence::Whole(static_cast<Simulation::Influence::Int>(-Simulation::Influence::Wide{awards} * GetPointsThreshold())), observe);
}

void Influence::ApplyGovernment(const Simulation::Influence::Context& c, Simulation::Influence::Id player, Simulation::Influence::Id government, int sign,
                                      const Simulation::Influence::Observer& observe) {
    if (player == Simulation::Influence::none || player != c.owner.id) return;
    if (government != Simulation::Influence::none) {
        if (government < 0 || static_cast<std::size_t>(government) >= c.governments.size()) return;
        const auto& g = c.governments[government];
        ChangeBasePointsPerTurn(Simulation::Influence::Whole(static_cast<Simulation::Influence::Int>(Simulation::Influence::Wide{sign} * g.GetInfluencePointsPerTurn())), observe);
        ChangePointsThreshold(sign * Simulation::Influence::AdjustForGameSpeed(g.GetInfluencePointsThreshold(), c.speed_cost_percent), observe);
        ChangeTokensPerThreshold(static_cast<Simulation::Influence::Int>(Simulation::Influence::Wide{sign} * g.GetInfluenceTokensPerThreshold()), observe);
    }
    CheckForTokensEarned(c, observe);
    CheckSendTokenNotification(observe);
}

// Linux XP2 RVA 0x2b234a0
void Influence::OnGovernmentEnacted(const Simulation::Influence::Context& c, Simulation::Influence::Id player, Simulation::Influence::Id gov, const Simulation::Influence::Observer& observe) {
    ApplyGovernment(c, player, gov, 1, observe);
}

// Linux XP2 RVA 0x2b23570
void Influence::OnGovernmentRetracted(const Simulation::Influence::Context& c, Simulation::Influence::Id player, Simulation::Influence::Id gov, const Simulation::Influence::Observer& observe) {
    ApplyGovernment(c, player, gov, -1, observe);
}

// Linux XP2 RVA 0x2b207a0 (DoTurn, accrual segment)
void Influence::AccrueTurn(const Simulation::Influence::Context& c, const Simulation::Influence::Observer& observe) {
    if (!Simulation::Influence::CanGiveInfluence(c.owner)) return;
    ChangePointsEarned(c, GetPointsPerTurn(c), observe);
    CheckForTokensEarned(c, observe);
    CheckSendTokenNotification(observe);
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa980
void Government::SetAccumulatedBonusDesc(const char* value) {
    accumulated_bonus_desc = value ? value : "";
}

// Linux XP2 RVA 0x21fa9a0
void Government::SetAccumulatedBonusShortDesc(const char* value) {
    accumulated_bonus_short_desc = value ? value : "";
}

// Linux XP2 RVA 0x21fa9c0
void Government::SetBonusType(const char* value) {
    bonus_type = value ? value : "";
}

// Linux XP2 RVA 0x21fa9e0
void Government::SetGovernmentType(const char* value) {
    type = value ? value : "";
    hash = value ? GameCore::Utilities::MakeHash(type.c_str()) : 0;
}

// Linux XP2 RVA 0x21faa20
void Government::SetInherentBonusDesc(const char* value) {
    inherent_bonus_desc = value ? value : "";
}

// Linux XP2 RVA 0x21faa40
void Government::SetName(const char* value) {
    name = value ? value : "";
}

// Linux XP2 RVA 0x21faa60
void Government::SetPolicyToUnlock(const char* value) {
    if (value) policy_to_unlock = value;
    else policy_to_unlock.reset();
}

// Linux XP2 RVA 0x21faac0
void Government::SetPrereqCivic(const char* value) {
    if (value) prereq_civic = value;
    else prereq_civic.reset();
}

// Linux XP2 RVA 0x21fab20
void Government::SetTier(const char* value) {
    if (value) tier = value;
    else tier.reset();
}

// XP2 pending 0x2235cf0
void Government::Construct() {
    /* XP2 assembly
    0x2235cf0: push   rbp
    0x2235cf1: push   r15
    0x2235cf3: push   r14
    0x2235cf5: push   r13
    0x2235cf7: push   r12
    0x2235cf9: push   rbx
    0x2235cfa: sub    rsp,0x28
    0x2235cfe: mov    rbx,rdi
    0x2235d01: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235d06: mov    rax,QWORD PTR [rip+0x18df643]        # 3b15350 <vtable for GameCore::Definition::Government+0xf0128>
    0x2235d0d: add    rax,0x10
    0x2235d11: mov    QWORD PTR [rbx],rax
    0x2235d14: lea    r14,[rbx+0x30]
    0x2235d18: mov    rdi,r14
    0x2235d1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d20: lea    rbp,[rbx+0x38]
    0x2235d24: mov    rdi,rbp
    0x2235d27: mov    QWORD PTR [rsp+0x20],r14
    0x2235d2c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d31: lea    r15,[rbx+0x40]
    0x2235d35: mov    rdi,r15
    0x2235d38: mov    QWORD PTR [rsp+0x18],rbp
    0x2235d3d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d42: lea    r13,[rbx+0x48]
    0x2235d46: mov    rdi,r13
    0x2235d49: mov    QWORD PTR [rsp+0x10],r15
    0x2235d4e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d53: lea    rbp,[rbx+0x50]
    0x2235d57: mov    rdi,rbp
    0x2235d5a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d5f: lea    r14,[rbx+0x58]
    0x2235d63: mov    rdi,r14
    0x2235d66: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d6b: lea    r15,[rbx+0x60]
    0x2235d6f: mov    rdi,r15
    0x2235d72: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235d77: lea    r12,[rbx+0x70]
    0x2235d7b: mov    rdi,r12
    0x2235d7e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235d83: mov    rdi,rbx
    0x2235d86: sub    rdi,0xffffffffffffff80
    0x2235d8a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235d8f: lea    rdi,[rbx+0x90]
    0x2235d96: call   1f8d4a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::DefinitionReferenceCollection()@plt>
    0x2235d9b: add    rbx,0xb8
    0x2235da2: mov    rdi,rbx
    0x2235da5: add    rsp,0x28
    0x2235da9: pop    rbx
    0x2235daa: pop    r12
    0x2235dac: pop    r13
    0x2235dae: pop    r14
    0x2235db0: pop    r15
    0x2235db2: pop    rbp
    0x2235db3: jmp    1f12270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::DefinitionReferenceCollection()@plt>
    0x2235db8: mov    QWORD PTR [rsp+0x8],rax
    0x2235dbd: mov    rdi,r12
    0x2235dc0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2235dc5: jmp    2235dcc
    0x2235dc7: mov    QWORD PTR [rsp+0x8],rax
    0x2235dcc: mov    rdi,r15
    0x2235dcf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2235dd4: jmp    2235ddb
    0x2235dd6: mov    QWORD PTR [rsp+0x8],rax
    0x2235ddb: mov    rdi,r14
    0x2235dde: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235de3: jmp    2235dea
    0x2235de5: mov    QWORD PTR [rsp+0x8],rax
    0x2235dea: mov    rdi,rbp
    0x2235ded: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235df2: jmp    2235df9
    0x2235df4: mov    QWORD PTR [rsp+0x8],rax
    0x2235df9: mov    rdi,r13
    0x2235dfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e01: mov    rdi,QWORD PTR [rsp+0x10]
    0x2235e06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e0b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2235e10: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e15: mov    rdi,QWORD PTR [rsp+0x20]
    0x2235e1a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e1f: mov    rdi,rbx
    0x2235e22: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235e27: mov    rdi,QWORD PTR [rsp+0x8]
    0x2235e2c: call   1f76d40 <_Unwind_Resume@plt>
    0x2235e31: mov    QWORD PTR [rsp+0x8],rax
    0x2235e36: jmp    2235e01
    0x2235e38: mov    QWORD PTR [rsp+0x8],rax
    0x2235e3d: jmp    2235e0b
    0x2235e3f: mov    QWORD PTR [rsp+0x8],rax
    0x2235e44: jmp    2235e15
    0x2235e46: mov    QWORD PTR [rsp+0x8],rax
    0x2235e4b: jmp    2235e1f
    */
    ::xp2::unimplemented(0x2235cf0);
}

// Linux XP2 RVA 0x2235e50
void Government::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x2235e60
void Government::SetInfluencePointsPerTurn(std::int32_t value) {
    points_per_turn = value;
}

// Linux XP2 RVA 0x2235e70
void Government::SetInfluencePointsThreshold(std::int32_t value) {
    points_threshold = value;
}

// Linux XP2 RVA 0x2235e80
void Government::SetInfluenceTokensPerThreshold(std::int32_t value) {
    tokens_per_threshold = value;
}

// Linux XP2 RVA 0x2235e90
void Government::SetOtherGovernmentIntolerance(std::int32_t value) {
    other_government_intolerance = value;
}

// XP2 pending 0x227c4d0
// XP2 pending 0x227c560
void Government::Destruct() {
    /* XP2 assembly
    0x227c4d0: push   rbx
    0x227c4d1: mov    rbx,rdi
    0x227c4d4: mov    rax,QWORD PTR [rip+0x1898e75]        # 3b15350 <vtable for GameCore::Definition::Government+0xf0128>
    0x227c4db: add    rax,0x10
    0x227c4df: mov    QWORD PTR [rbx],rax
    0x227c4e2: lea    rdi,[rbx+0xb8]
    0x227c4e9: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x227c4ee: lea    rdi,[rbx+0x90]
    0x227c4f5: call   1f20470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::~DefinitionReferenceCollection()@plt>
    0x227c4fa: mov    rdi,rbx
    0x227c4fd: sub    rdi,0xffffffffffffff80
    0x227c501: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c506: lea    rdi,[rbx+0x70]
    0x227c50a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c50f: lea    rdi,[rbx+0x60]
    0x227c513: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c518: lea    rdi,[rbx+0x58]
    0x227c51c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c521: lea    rdi,[rbx+0x50]
    0x227c525: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c52a: lea    rdi,[rbx+0x48]
    0x227c52e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c533: lea    rdi,[rbx+0x40]
    0x227c537: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c53c: lea    rdi,[rbx+0x38]
    0x227c540: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c545: lea    rdi,[rbx+0x30]
    0x227c549: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c54e: mov    rdi,rbx
    0x227c551: pop    rbx
    0x227c552: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c560: push   rbx
    0x227c561: mov    rbx,rdi
    0x227c564: call   1e1b190 <GameCore::Definition::Government::~Government()@plt>
    0x227c569: mov    rdi,rbx
    0x227c56c: pop    rbx
    0x227c56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c4d0);
}

// Linux XP2 RVA 0x22884e0
std::int32_t Government::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2294ca0
void Government::SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference) {
    slots = std::move(governmentSlotsReference);
}

// Linux XP2 RVA 0x2294d60
void Government::SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference) {
    unlock = policyToUnlockReference;
}

// Linux XP2 RVA 0x2294d90
void Government::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    prerequisite = prereqCivicReference;
}

// Linux XP2 RVA 0x2294dc0
void Government::SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    starting_government_collection = std::move(startingGovernmentCollection);
}

// Linux XP2 RVA 0x22d14d0
void Government::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231c300
void Government::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x2645860
const char* Government::GetName() const {
    return name.c_str();
}

} // namespace GameCore::Definition

namespace GameCore::Player {

// XP2 pending 0x2b20220
void Influence::InitializeLogging() const {
    /* XP2 assembly
    0x2b20220: push   r15
    0x2b20222: push   r14
    0x2b20224: push   rbx
    0x2b20225: sub    rsp,0x10
    0x2b20229: lea    rsi,[rip+0x44209a]        # 2f622ca <Serialization::CurrentVersion+0x386>
    0x2b20230: lea    r14,[rsp+0x8]
    0x2b20235: mov    rdi,r14
    0x2b20238: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b2023d: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b20242: mov    rbx,rax
    0x2b20245: mov    rax,QWORD PTR [rbx]
    0x2b20248: mov    r15,QWORD PTR [rax+0x40]
    0x2b2024c: mov    rdi,r14
    0x2b2024f: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b20254: lea    rdx,[rip+0x4420ed]        # 2f62348 <Serialization::CurrentVersion+0x404>
    0x2b2025b: mov    esi,0x8d28d491
    0x2b20260: xor    ecx,ecx
    0x2b20262: mov    rdi,rbx
    0x2b20265: mov    r8,rax
    0x2b20268: call   r15
    0x2b2026b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b20270: mov    rcx,QWORD PTR [rax]
    0x2b20273: mov    esi,0x8d28d491
    0x2b20278: mov    edx,0x1
    0x2b2027d: mov    rdi,rax
    0x2b20280: call   QWORD PTR [rcx+0x28]
    0x2b20283: lea    rdi,[rsp+0x8]
    0x2b20288: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b2028d: add    rsp,0x10
    0x2b20291: pop    rbx
    0x2b20292: pop    r14
    0x2b20294: pop    r15
    0x2b20296: ret
    0x2b20297: mov    rbx,rax
    0x2b2029a: lea    rdi,[rsp+0x8]
    0x2b2029f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b202a4: mov    rdi,rbx
    0x2b202a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2b20220);
}

// XP2 pending 0x2b21550
void Influence::LogTokenGiven(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const {
    /* XP2 assembly
    0x2b21550: push   rbp
    0x2b21551: push   r15
    0x2b21553: push   r14
    0x2b21555: push   rbx
    0x2b21556: push   rax
    0x2b21557: mov    r14d,ecx
    0x2b2155a: mov    ebx,edx
    0x2b2155c: mov    ebp,esi
    0x2b2155e: lea    rsi,[rip+0x2db7ed]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2b21565: mov    r15,rsp
    0x2b21568: mov    rdi,r15
    0x2b2156b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b21570: lea    rsi,[rip+0x440d90]        # 2f62307 <Serialization::CurrentVersion+0x3c3>
    0x2b21577: xor    eax,eax
    0x2b21579: mov    rdi,r15
    0x2b2157c: mov    edx,ebp
    0x2b2157e: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2b21583: mov    rdi,rsp
    0x2b21586: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b2158b: mov    rsi,rax
    0x2b2158e: mov    edx,ebp
    0x2b21590: mov    ecx,ebx
    0x2b21592: call   1e4be60 <GameCore::Player::Influence::LogEvent(char const*, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2b21597: movzx  ecx,r14b
    0x2b2159b: mov    esi,ebp
    0x2b2159d: mov    edx,ebx
    0x2b2159f: call   1f1eee0 <GameCore::Player::Influence::LogUnique(GameCore::PlayerTypes, GameCore::PlayerTypes, bool) const@plt>
    0x2b215a4: mov    rdi,rsp
    0x2b215a7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b215ac: add    rsp,0x8
    0x2b215b0: pop    rbx
    0x2b215b1: pop    r14
    0x2b215b3: pop    r15
    0x2b215b5: pop    rbp
    0x2b215b6: ret
    0x2b215b7: mov    rbx,rax
    0x2b215ba: mov    rdi,rsp
    0x2b215bd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b215c2: mov    rdi,rbx
    0x2b215c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2b21550);
}

// XP2 pending 0x2b24cc0
void Influence::LogEvent(const char * sEvent, GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver) const {
    /* XP2 assembly
    0x2b24cc0: push   rbp
    0x2b24cc1: push   r15
    0x2b24cc3: push   r14
    0x2b24cc5: push   r13
    0x2b24cc7: push   r12
    0x2b24cc9: push   rbx
    0x2b24cca: sub    rsp,0x18
    0x2b24cce: mov    r14d,ecx
    0x2b24cd1: mov    ebp,edx
    0x2b24cd3: mov    r15,rsi
    0x2b24cd6: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2b24cdb: mov    rcx,QWORD PTR [rax]
    0x2b24cde: mov    esi,0x8d28d491
    0x2b24ce3: mov    rdi,rax
    0x2b24ce6: call   QWORD PTR [rcx+0x48]
    0x2b24ce9: mov    rbx,rax
    0x2b24cec: test   rbx,rbx
    0x2b24cef: je     2b24d99
    0x2b24cf5: mov    rax,QWORD PTR [rbx]
    0x2b24cf8: mov    rdi,rbx
    0x2b24cfb: call   QWORD PTR [rax+0x38]
    0x2b24cfe: test   al,al
    0x2b24d00: je     2b24d99
    0x2b24d06: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b24d0b: mov    rdi,rax
    0x2b24d0e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2b24d13: mov    DWORD PTR [rsp+0x14],eax
    0x2b24d17: mov    edi,ebp
    0x2b24d19: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b24d1e: mov    edi,r14d
    0x2b24d21: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b24d26: mov    rdi,rax
    0x2b24d29: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2b24d2e: mov    rdi,rax
    0x2b24d31: mov    esi,ebp
    0x2b24d33: call   1fb9078 <GameCore::Player::Influence::GetTokensReceived(GameCore::PlayerTypes) const@plt>
    0x2b24d38: mov    r13d,eax
    0x2b24d3b: lea    rsi,[rip+0x2d8010]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2b24d42: lea    r12,[rsp+0x8]
    0x2b24d47: mov    rdi,r12
    0x2b24d4a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b24d4f: mov    DWORD PTR [rsp],r13d
    0x2b24d53: lea    rsi,[rip+0x43d5da]        # 2f62334 <Serialization::CurrentVersion+0x3f0>
    0x2b24d5a: xor    eax,eax
    0x2b24d5c: mov    rdi,r12
    0x2b24d5f: mov    edx,DWORD PTR [rsp+0x14]
    0x2b24d63: mov    rcx,r15
    0x2b24d66: mov    r8d,ebp
    0x2b24d69: mov    r9d,r14d
    0x2b24d6c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2b24d71: mov    rax,QWORD PTR [rbx]
    0x2b24d74: mov    rbp,QWORD PTR [rax+0x10]
    0x2b24d78: lea    rdi,[rsp+0x8]
    0x2b24d7d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b24d82: mov    rcx,rax
    0x2b24d85: xor    eax,eax
    0x2b24d87: mov    rdi,rbx
    0x2b24d8a: mov    rsi,rcx
    0x2b24d8d: call   rbp
    0x2b24d8f: lea    rdi,[rsp+0x8]
    0x2b24d94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24d99: add    rsp,0x18
    0x2b24d9d: pop    rbx
    0x2b24d9e: pop    r12
    0x2b24da0: pop    r13
    0x2b24da2: pop    r14
    0x2b24da4: pop    r15
    0x2b24da6: pop    rbp
    0x2b24da7: ret
    0x2b24da8: mov    rbx,rax
    0x2b24dab: lea    rdi,[rsp+0x8]
    0x2b24db0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24db5: mov    rdi,rbx
    0x2b24db8: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2b24cc0);
}

// XP2 pending 0x2b24dc0
void Influence::LogUnique(GameCore::PlayerTypes tokenSender, GameCore::PlayerTypes tokenReceiver, bool hadUnique) const {
    /* XP2 assembly
    0x2b24dc0: push   rbp
    0x2b24dc1: push   r14
    0x2b24dc3: push   rbx
    0x2b24dc4: sub    rsp,0x10
    0x2b24dc8: mov    ebx,ecx
    0x2b24dca: mov    r14d,edx
    0x2b24dcd: mov    ebp,esi
    0x2b24dcf: mov    edi,r14d
    0x2b24dd2: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b24dd7: mov    rdi,rax
    0x2b24dda: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2b24ddf: mov    rdi,rax
    0x2b24de2: call   1fb8c08 <GameCore::Player::Influence::GetSuzerain() const@plt>
    0x2b24de7: cmp    eax,ebp
    0x2b24de9: jne    2b24e37
    0x2b24deb: test   bl,bl
    0x2b24ded: jne    2b24e37
    0x2b24def: lea    rsi,[rip+0x2d7f5c]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2b24df6: lea    rbx,[rsp+0x8]
    0x2b24dfb: mov    rdi,rbx
    0x2b24dfe: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2b24e03: lea    rsi,[rip+0x43d50e]        # 2f62318 <Serialization::CurrentVersion+0x3d4>
    0x2b24e0a: xor    eax,eax
    0x2b24e0c: mov    rdi,rbx
    0x2b24e0f: mov    edx,ebp
    0x2b24e11: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2b24e16: lea    rdi,[rsp+0x8]
    0x2b24e1b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b24e20: mov    rsi,rax
    0x2b24e23: mov    edx,ebp
    0x2b24e25: mov    ecx,r14d
    0x2b24e28: call   1e4be60 <GameCore::Player::Influence::LogEvent(char const*, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2b24e2d: lea    rdi,[rsp+0x8]
    0x2b24e32: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24e37: add    rsp,0x10
    0x2b24e3b: pop    rbx
    0x2b24e3c: pop    r14
    0x2b24e3e: pop    rbp
    0x2b24e3f: ret
    0x2b24e40: mov    rbx,rax
    0x2b24e43: lea    rdi,[rsp+0x8]
    0x2b24e48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2b24e4d: mov    rdi,rbx
    0x2b24e50: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2b24dc0);
}

// XP2 pending 0x2b34030
void Influence::Destruct() {
    /* XP2 assembly
    0x2b34030: push   rbx
    0x2b34031: mov    rbx,rdi
    0x2b34034: lea    rdi,[rbx+0x4a0]
    0x2b3403b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b34040: lea    rdi,[rbx+0x488]
    0x2b34047: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3404c: lea    rdi,[rbx+0x470]
    0x2b34053: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34058: lea    rdi,[rbx+0x458]
    0x2b3405f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34064: lea    rdi,[rbx+0x440]
    0x2b3406b: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34070: lea    rdi,[rbx+0x428]
    0x2b34077: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3407c: lea    rdi,[rbx+0x410]
    0x2b34083: call   1f4d820 <FAutoVariable<GameCore::PlayerTypes, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34088: lea    rdi,[rbx+0x3e0]
    0x2b3408f: call   1e34a50 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34094: lea    rdi,[rbx+0x3b0]
    0x2b3409b: call   1e34a50 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340a0: lea    rdi,[rbx+0x380]
    0x2b340a7: call   1e34a50 <FAutoVariable<eastl::vector<FixedPointT<8u>, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340ac: lea    rdi,[rbx+0x350]
    0x2b340b3: call   1ecf930 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340b8: lea    rdi,[rbx+0x320]
    0x2b340bf: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340c4: lea    rdi,[rbx+0x2f0]
    0x2b340cb: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340d0: lea    rdi,[rbx+0x2c0]
    0x2b340d7: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340dc: lea    rdi,[rbx+0x290]
    0x2b340e3: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340e8: lea    rdi,[rbx+0x260]
    0x2b340ef: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b340f4: lea    rdi,[rbx+0x230]
    0x2b340fb: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34100: lea    rdi,[rbx+0x200]
    0x2b34107: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3410c: lea    rdi,[rbx+0x1d0]
    0x2b34113: call   1e4a490 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34118: lea    rdi,[rbx+0x1b8]
    0x2b3411f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34124: lea    rdi,[rbx+0x1a0]
    0x2b3412b: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34130: lea    rdi,[rbx+0x188]
    0x2b34137: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3413c: lea    rdi,[rbx+0x170]
    0x2b34143: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34148: lea    rdi,[rbx+0x158]
    0x2b3414f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34154: lea    rdi,[rbx+0x140]
    0x2b3415b: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34160: lea    rdi,[rbx+0x128]
    0x2b34167: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3416c: lea    rdi,[rbx+0x110]
    0x2b34173: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34178: lea    rdi,[rbx+0xf8]
    0x2b3417f: call   1e89d60 <FAutoVariable<int, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34184: lea    rdi,[rbx+0xe0]
    0x2b3418b: call   1e86bc0 <FAutoVariable<bool, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b34190: lea    rdi,[rbx+0xc8]
    0x2b34197: call   1e610f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b3419c: lea    rdi,[rbx+0xb0]
    0x2b341a3: call   1e610f0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b341a8: lea    rdi,[rbx+0x98]
    0x2b341af: call   1e86bc0 <FAutoVariable<bool, GameCore::Player::Influence>::~FAutoVariable()@plt>
    0x2b341b4: mov    rdi,rbx
    0x2b341b7: pop    rbx
    0x2b341b8: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2b34030);
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// Linux XP2 RVA 0x2036410
std::uint32_t Government::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x203c740
std::uint32_t Government::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x231c330
const char* Government::GetTypeName() const { return type.c_str(); }

// Linux XP2 RVA 0x203afb0
const char* Government::GetGovernmentType() const { return type.c_str(); }

// Linux XP2 RVA 0x2a80f70
std::uint32_t Government::GetGovernmentTypeHash() const { return hash; }

// Linux XP2 RVA 0x2849cb0
const char* Government::GetTier() const { return tier ? tier->c_str() : nullptr; }

// Linux XP2 RVA 0x21d5b70
const Government::Slots& Government::GetGovernmentSlotsReference() const { return slots; }

// Linux XP2 RVA 0x2a80ee0
const GameCore::Definition::Policy* Government::GetPolicyToUnlockReference() const { return unlock; }

// Linux XP2 RVA 0x2a80f80
const GameCore::Definition::Civic* Government::GetPrereqCivicReference() const { return prerequisite; }

} // namespace GameCore::Definition
