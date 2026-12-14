#include "c6/diplomacy_effects.hpp"

#include "c6/diplomacy_messages.hpp"
#include "c6/policies.hpp"
#include "c6/relations.hpp"
#include "c6/starting_grants.hpp"
#include "c6/trade.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>

namespace c6::diplomacy {
namespace {
Int Fixed(Int n) { return Int(Id(n) << 8); }
Int Multiply(Int a, Int b) { return Int(Id(a) * Id(b)); }
Int Negate(Int n) { return Int(0u - Id(n)); }
} // namespace

// Linux XP2 RVA 0x2365e90
DiplomacyBaseEffect::DiplomacyBaseEffect() = default;

// Linux XP2 RVA 0x2365ee0
bool DiplomacyBaseEffect::Initialize(DiplomacyEffectContext& game, const modifiers::Object& source,
                                     const modifiers::SimpleModifierDefinition& definition,
                                     const DiplomacyArguments& args) {
    context = &game;
    auto* player = source ? game.player(source) : nullptr;
    if (!player) return false;
    owner = player;
    score_visibility = args.score_visibility >> 8;
    reason_visibility = args.reason_visibility >> 8;
    initial_value = args.initial_value >> 8;
    max_value = args.max_value.value_or(Fixed(initial_value)) >> 8;
    increment_turns = args.increment_turns >> 8;
    increment_value = args.increment_value >> 8;
    if (Multiply(Int(Id(max_value) - Id(initial_value)), increment_value) < 0)
        increment_value = Negate(increment_value);
    reduction_turns = args.reduction_turns >> 8;
    reduction_value = args.reduction_value >> 8;
    if (Multiply(max_value, reduction_value) > 0) reduction_value = Negate(reduction_value);
    accumulates = args.accumulates;
    update_while_dead = args.update_while_dead;
    return DiplomacyBaseEffect_Initialize(definition, args);
}

// Linux XP2 RVA 0x2366280
bool DiplomacyBaseEffect::DiplomacyBaseEffect_Initialize(const modifiers::SimpleModifierDefinition&,
                                                         const DiplomacyArguments&) { return true; }

// Linux XP2 RVA 0x2366290
void DiplomacyBaseEffect::BeforeUpdate(Int id) { modifier = id; }

// Linux XP2 RVA 0x23662a0
void DiplomacyBaseEffect::AfterUpdate(Int) {}

// Linux XP2 RVA 0x2423570
PlayerDiplomacy& DiplomacyBaseEffect::GetOwner() const { return *owner; }

// Linux XP2 RVA 0x23667f0
modifiers::ModifierSystem* DiplomacyBaseEffect::GetGameEffects() const { return context ? context->effects : nullptr; }

// Linux XP2 RVA 0x24236f0
void DiplomacyBaseEffect::SetMaxValue(Int value) { max_value = value; }

// Linux XP2 RVA 0x24239d0
Int DiplomacyBaseEffect::GetMaxValue() const { return max_value; }

// Linux XP2 RVA 0x2423700
void DiplomacyBaseEffect::SetInitialValue(Int value) { initial_value = value; }

// Linux XP2 RVA 0x2423710
void DiplomacyBaseEffect::SetIncrementValue(Int value) { increment_value = value; }

// Linux XP2 RVA 0x2423720
void DiplomacyBaseEffect::SetIncrementTurns(Int value) { increment_turns = value; }

// Linux XP2 RVA 0x235f5b0
void DiplomacyBaseEffect::SetModifierValue(Int value) { override_value = value; }

// Linux XP2 RVA 0x235f7d0
Int DiplomacyBaseEffect::GetCurrentValue(Int other) const {
    return GetOwner().GetBlackboard().GetDiplomaticModifierFrom(other, -1, Id(modifier)) >> 8;
}

// Linux XP2 RVA 0x2366500
void DiplomacyBaseEffect::AccumulateExtraValue(Int amount, Int other) {
    override_value = Int(Id(GetCurrentValue(other)) + Id(amount));
    if (Multiply(*override_value, increment_value) < 0) increment_value = Negate(increment_value);
    if (Multiply(*override_value, reduction_value) > 0) reduction_value = Negate(reduction_value);
}

// Linux XP2 RVA 0x23662b0
bool DiplomacyBaseEffect::Apply(const modifiers::Object& subject, Int id) {
    auto* player = context->player(subject);
    if (!player) return false;
    if (!player->manager->players.at(player->player).alive && !update_while_dead) return true;
    return Apply(player->player, id);
}

// Linux XP2 RVA 0x2366320
bool DiplomacyBaseEffect::Remove(const modifiers::Object& subject, Int id) {
    auto* player = context->player(subject);
    if (!player) return false;
    if (!player->manager->players.at(player->player).alive && !update_while_dead) return true;
    return Remove(player->player, id);
}

// Linux XP2 RVA 0x2366390
bool DiplomacyBaseEffect::Apply(Int other, Int id) {
    // The accumulating path adds the current value here and again in the callee.
    if (accumulates && !override_value)
        AccumulateExtraValue(Int(Id(initial_value) + Id(GetCurrentValue(other))), other);
    const Int start = override_value.value_or(initial_value);
    const Int limit = override_value.value_or(max_value);
    if (start != GetCurrentValue(other))
        GetOwner().EditBlackboard().Activate(other, Id(id), Fixed(start), Fixed(limit), Fixed(increment_value),
                                             increment_turns, reduction_turns, Fixed(reduction_value),
                                             description, score_visibility);
    if (accumulates) Remove(other, id);
    override_value.reset();
    return true;
}

// Linux XP2 RVA 0x2366540
bool DiplomacyBaseEffect::Remove(Int other, Int id) {
    GetOwner().EditBlackboard().Deactivate(other, Id(id));
    return true;
}

// Linux XP2 RVA 0x2366700
bool DiplomacyBaseEffect::GetMetaDataValue(std::string_view key, const modifiers::Object& subject,
                                          Int id, Int& out_q8) const {
    if (!subject || key != "DiplomaticValue") return false;
    const auto* player = context->player(subject);
    if (!player) return false;
    const auto& board = GetOwner().GetBlackboard();
    out_q8 = Fixed(board.GetDiplomaticModifierFrom(player->player, score_visibility, Id(id)) >> 8);
    return true;
}

// Linux XP2 RVA 0x23667e0
bool DiplomacyBaseEffect::GetMetaDataValue(std::string_view, const modifiers::Object&, Int, std::string&) const {
    return false;
}

// Linux XP2 RVA 0x2367cd0
DiplomacySimpleEffect::DiplomacySimpleEffect() = default;

// Linux XP2 RVA 0x2367d90
bool DiplomacySimpleEffect::DiplomacyBaseEffect_Initialize(const modifiers::SimpleModifierDefinition& definition,
                                                         const DiplomacyArguments& args) {
    diplomacy_key = args.diplomacy_key;
    throttle = args.message_throttle >> 8;
    threshold = args.message_threshold >> 8;
    reason = initialization::MakeHash(definition.GetId().c_str());
    statement_key = args.statement_key;
    hidden_agenda = args.hidden_agenda;
    description = args.description;
    DiplomacySimpleEffect_Initialize(args);
    return true;
}

// Linux XP2 RVA 0x2368030
bool DiplomacySimpleEffect::DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) { return true; }

// Linux XP2 RVA 0x2368040
void DiplomacySimpleEffect::AttachModifier(Int) {}

// Linux XP2 RVA 0x2368050
void DiplomacySimpleEffect::DetachModifier(Int) {}

// Linux XP2 RVA 0x24237f0
Int DiplomacySimpleEffect::GetMessageThrottleTurns() const { return throttle; }

// Linux XP2 RVA 0x2368060
bool DiplomacySimpleEffect::CanSendStatement(Int other, Int id) const {
    const auto& sender = GetOwner();
    const Id last = sender.GetBlackboard().GetUnsigned(Id(id), message_sent_turn, other);
    const auto& participant = sender.manager->players.at(sender.player);
    if (!participant.ai || !participant.alive || !sender.HasMet(other, context->relations)) return false;
    if (last && Int(Id(context->turn) - last) <= throttle) return false;
    const Int value = GetCurrentValue(other);
    return (threshold >= 0 && value > threshold) || (threshold <= 0 && value < threshold);
}

// Linux XP2 RVA 0x235f5c0
bool DiplomacySimpleEffect::Apply(Int other, Int id) {
    const Int turn = context->turn;
    const Int previous = GetCurrentValue(other);
    DiplomacyBaseEffect::Apply(other, id);
    if (!CanSendStatement(other, id) || context->unserializing || context->generating ||
        (statement_key.empty() && diplomacy_key.empty())) return true;
    const Int current = GetCurrentValue(other);
    if (previous == current) return true;
    auto& sender = GetOwner();
    if (current >= 0 && current > previous) {
        if (!statement_key.empty()) sender.SendKudoTo(other, reason, hidden_agenda);
    } else if (current < 0 && current < previous) {
        if (!statement_key.empty()) sender.SendWarningTo(other, reason, hidden_agenda);
        else {
            const Id warning = initialization::MakeHash(diplomacy_key.c_str());
            if (sender.HasFavorFor(warning))
                sender.manager->RequestSession(Warning::Create(warning, sender.player, other, nullptr));
        }
    }
    sender.EditBlackboard().SetUnsigned(Id(id), message_sent_turn, other, Id(turn));
    return true;
}

// Linux XP2 RVA 0x235fda0
bool DiplomacySimpleEffect::Remove(Int other, Int id) {
    DiplomacyBaseEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x2368150
bool DiplomacySimpleEffect::SupportsRemove() const { return false; }

modifiers::Effect DiplomacySimpleEffect::Bind() {
    return {
        [this](Int id) { AttachModifier(id); },
        [this](Int id) { DetachModifier(id); },
        [this](Int id) { BeforeUpdate(id); },
        [this](Int id) { AfterUpdate(id); },
        [this](const modifiers::Object& subject, Int id) { return Apply(subject, id); },
        [this](const modifiers::Object& subject, Int id) { return Remove(subject, id); }
    };
}

// Linux XP2 RVA 0x24dc550
DiplomacyBrokenPromise::DiplomacyBrokenPromise() = default;

// Linux XP2 RVA 0x2366820
bool DiplomacyBrokenPromise::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_transgression.value_or(-6 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23668b0
bool DiplomacyBrokenPromise::Apply(Int other, Int id) {
    const Int count = GetOwner().GetBlackboard().GetBrokenPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Multiply(count, amount), other);
        GetOwner().EditBlackboard().ResetBrokenPromisesOn(other);
        DiplomacySimpleEffect::Apply(other, id);
        Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x2366970
bool DiplomacyBrokenPromise::Remove(Int other, Int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x2366980
bool DiplomacyBrokenPromise::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24de230
DiplomacyKeptPromise::DiplomacyKeptPromise() = default;

// Linux XP2 RVA 0x2367370
bool DiplomacyKeptPromise::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_kept_promise.value_or(4 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x2367400
bool DiplomacyKeptPromise::Apply(Int other, Int id) {
    const Int count = GetOwner().GetBlackboard().GetKeptPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Multiply(count, amount), other);
        GetOwner().EditBlackboard().ChangeKeptPromisesOn(other, -count);
        DiplomacySimpleEffect::Apply(other, id);
        DiplomacySimpleEffect::Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x23674c0
bool DiplomacyKeptPromise::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x23674d0
bool DiplomacyKeptPromise::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24de7f0
DiplomacyNoPromise::DiplomacyNoPromise() = default;

// Linux XP2 RVA 0x2367550
bool DiplomacyNoPromise::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_transgression.value_or(-3 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23675e0
bool DiplomacyNoPromise::Apply(Int other, Int id) {
    const Int count = GetOwner().GetBlackboard().GetNoPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Multiply(count, amount), other);
        GetOwner().EditBlackboard().ChangeNoPromisesOn(other, -count);
        DiplomacySimpleEffect::Apply(other, id);
        DiplomacySimpleEffect::Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x23676a0
bool DiplomacyNoPromise::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x23676b0
bool DiplomacyNoPromise::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259cc50
DiplomacyBrokenPledge::DiplomacyBrokenPledge() = default;

// Linux XP2 RVA 0x23ac790
bool DiplomacyBrokenPledge::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_transgression.value_or(-6 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ac820
bool DiplomacyBrokenPledge::Apply(Int other, Int id) {
    const Int count = GetOwner().GetBlackboard().GetBrokenPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Multiply(count, amount), other);
        GetOwner().EditBlackboard().ResetBrokenPledgesOn(other);
        DiplomacySimpleEffect::Apply(other, id);
        Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x23ac8e0
bool DiplomacyBrokenPledge::Remove(Int other, Int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23ac8f0
bool DiplomacyBrokenPledge::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259d210
DiplomacyKeptPledge::DiplomacyKeptPledge() = default;

// Linux XP2 RVA 0x23ac970
bool DiplomacyKeptPledge::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_kept_pledge.value_or(4 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23aca00
bool DiplomacyKeptPledge::Apply(Int other, Int id) {
    const Int count = GetOwner().GetBlackboard().GetKeptPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Multiply(count, amount), other);
        GetOwner().EditBlackboard().ChangeKeptPledgesOn(other, -count);
        DiplomacySimpleEffect::Apply(other, id);
        DiplomacySimpleEffect::Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x23acac0
bool DiplomacyKeptPledge::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x23acad0
bool DiplomacyKeptPledge::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259d7d0
DiplomacyNoPledge::DiplomacyNoPledge() = default;

// Linux XP2 RVA 0x23acb50
bool DiplomacyNoPledge::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_transgression.value_or(-3 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23acbe0
bool DiplomacyNoPledge::Apply(Int other, Int id) {
    const Int count = GetOwner().GetBlackboard().GetNoPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Multiply(count, amount), other);
        GetOwner().EditBlackboard().ChangeNoPledgesOn(other, -count);
        DiplomacySimpleEffect::Apply(other, id);
        DiplomacySimpleEffect::Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x23acca0
bool DiplomacyNoPledge::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x23accb0
bool DiplomacyNoPledge::SupportsRemove() const { return false; }

namespace {
constexpr Id archaeology = 0x1347b09f, espionage = 0xc298a89c, settled_cities = 0xfadf5055;

Int ProductQ8(Int a, Int b) { return Int((std::int64_t{a} * b) >> 8); }

template<class Effect>
bool CanReportIncursion(const Effect& effect, Int other, Int id, bool skip_start) {
    const auto& owner = effect.GetOwner();
    const Id last = owner.GetBlackboard().GetUnsigned(Id(id), Effect::message_sent_turn, other);
    if (!owner.manager->players.at(owner.player).ai || !owner.HasMet(other, effect.context->relations))
        return false;
    const Int turn = effect.context->turn;
    if (skip_start && turn == effect.context->start_turn) return false;
    if (last && Int(Id(turn) - last) <= effect.GetMessageThrottleTurns()) return false;
    return effect.HasNewIncursions(other, last);
}
} // namespace

// Linux XP2 RVA 0x24dbf90
DiplomacyArchaeology::DiplomacyArchaeology() = default;

// Linux XP2 RVA 0x2365c00
bool DiplomacyArchaeology::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_transgression.value_or(-5 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x2365c90
bool DiplomacyArchaeology::HasNewIncursions(Int other, Id since) const {
    return GetOwner().GetIncursionsSince(other, archaeology, Int(since)) > 0;
}

// Linux XP2 RVA 0x2365ce0
bool DiplomacyArchaeology::CanSendStatement(Int other, Int id) const {
    return CanReportIncursion(*this, other, id, false);
}

// Linux XP2 RVA 0x2365da0
bool DiplomacyArchaeology::Apply(Int other, Int id) {
    const Int count = GetOwner().GetIncursionsSince(other, archaeology, 0);
    if (count > 0) SetModifierValue(Multiply(count, amount));
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x2365e20
bool DiplomacyArchaeology::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x2365e30
bool DiplomacyArchaeology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24dd0d0
DiplomacyEspionage::DiplomacyEspionage() = default;

// Linux XP2 RVA 0x2366c10
bool DiplomacyEspionage::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    amount = args.per_transgression.value_or(-5 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x2366ca0
bool DiplomacyEspionage::HasNewIncursions(Int other, Id since) const {
    return GetOwner().GetIncursionsSince(other, espionage, Int(since)) > 0;
}

// Linux XP2 RVA 0x2366cf0
bool DiplomacyEspionage::CanSendStatement(Int other, Int id) const {
    return CanReportIncursion(*this, other, id, false);
}

// Linux XP2 RVA 0x2366db0
bool DiplomacyEspionage::Apply(Int other, Int id) {
    if (GetOwner().GetIncursionsSince(other, espionage, 0) > 0) {
        AccumulateExtraValue(amount, other);
        DiplomacySimpleEffect::Apply(other, id);
        DiplomacySimpleEffect::Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x2366e40
bool DiplomacyEspionage::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x2366e50
bool DiplomacyEspionage::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24dd6a0
DiplomacyForceIncursion::DiplomacyForceIncursion() = default;

// Linux XP2 RVA 0x2366ed0
bool DiplomacyForceIncursion::Apply(Int other, Int id) {
    const Int low = context->first_threshold_q8(GetOwner().player);
    const Int high = context->second_threshold_q8(GetOwner().player);
    const Int value = Fixed(context->regional_strength(GetOwner().player, other));
    Int score = 0;
    if (value >= ProductQ8(128, low)) {
        if (value < low) score = -1;
        else if (value < high) score = -2;
        else score = value < ProductQ8(512, high) ? -3 : -4;
    }
    SetModifierValue(score);
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x2367030
bool DiplomacyForceIncursion::Remove(Int other, Int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x2367040
bool DiplomacyForceIncursion::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24ddc70
DiplomacyGovernments::DiplomacyGovernments() = default;

// Linux XP2 RVA 0x23670c0
bool DiplomacyGovernments::Apply(Int other, Int id) {
    const auto& a = context->governments.at(GetOwner().player);
    const auto& b = context->governments.at(other);
    const Int first = a.policies.current, second = b.policies.current;
    Int value = 0;
    if (first != -1 && second != -1) {
        const auto& rules = *context->government_rules;
        const auto intolerance = [&](const DiplomacyGovernment& side, Int own, Int opposite) {
            const Int base = rules.governments.at(own).GetOtherGovernmentIntolerance();
            const Int scaled = ProductQ8(Fixed(base), side.culture.GetOtherGovernmentIntoleranceMultiplier()) >> 8;
            if (own == opposite) return Id(scaled);
            return Id(scaled) + Id(side.culture.GetOtherGovernmentIntoleranceModifier(rules, own, opposite));
        };
        const Id left = intolerance(a, first, second);
        const Id total = left + intolerance(b, second, first);
        value = first == second ? Int(0u - total) / 2 : Int(total);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x23672f0
bool DiplomacyGovernments::Remove(Int other, Int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x24dedb0
DiplomacyOneSidedTrades::DiplomacyOneSidedTrades() = default;

// Linux XP2 RVA 0x2367730
bool DiplomacyOneSidedTrades::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    trade_per_point = Id(args.trade_value_per_modifier_point >> 8);
    return true;
}

// Linux XP2 RVA 0x23677c0
bool DiplomacyOneSidedTrades::Apply(Int other, Int id) {
    const auto& subject = context->relations.player(other);
    const Int value = subject.GetBlackboard().GetOneSidedTradeValueTo(GetOwner().player);
    if (value > 0 && trade_per_point) {
        const Int previous = GetOwner().GetBlackboard().GetDiplomaticModifierFrom(other, -1, Id(id)) >> 8;
        SetModifierValue(std::min(Int(Id(GetMaxValue()) - Id(previous)), Int(Id(value) / trade_per_point)));
        DiplomacySimpleEffect::Apply(other, id);
        DiplomacySimpleEffect::Remove(other, id);
    }
    return true;
}

// Linux XP2 RVA 0x23678b0
bool DiplomacyOneSidedTrades::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x23678c0
bool DiplomacyOneSidedTrades::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24df380
DiplomacySettledCities::DiplomacySettledCities() = default;

// Linux XP2 RVA 0x2367940
bool DiplomacySettledCities::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    penalty = args.penalty >> 8;
    include_capital = args.include_capital;
    const Int distance = args.range >> 8;
    range = distance < 0 ? -distance : distance;
    return true;
}

// Linux XP2 RVA 0x2367a50
bool DiplomacySettledCities::HasNewIncursions(Int other, Id since) const {
    return GetOwner().GetIncursionsSince(other, settled_cities, Int(since)) > 0;
}

// Linux XP2 RVA 0x2367aa0
bool DiplomacySettledCities::CanSendStatement(Int other, Int id) const {
    return CanReportIncursion(*this, other, id, true);
}

// Linux XP2 RVA 0x2367b80
bool DiplomacySettledCities::Apply(Int other, Int id) {
    const Int count = GetOwner().GetIncursionsSince(other, settled_cities, 0);
    SetModifierValue(count > 0 ? Multiply(-count, penalty) : 0);
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x2367c00
bool DiplomacySettledCities::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x2367c10
bool DiplomacySettledCities::SupportsRemove() const { return false; }

namespace {
enum class Incident { war, denouncement, friendship, alliance };

Int FadedAmount(const DiplomacyThirdPartyEffects& effect, Int turn) {
    const Int age = std::max(0, Int(Id(effect.context->turn) - Id(turn)));
    const Int remaining = effect.turns - std::min(effect.turns, age);
    if (!effect.turns) throw std::domain_error("zero diplomacy incident duration");
    const Int fraction = Int((std::int64_t{Fixed(remaining)} * 256) / Fixed(effect.turns));
    const Int value = ProductQ8(fraction, Fixed(effect.amount));
    return (value >> 8) + (value >= 0 && (value & 255));
}

Int Incidents(const DiplomacyThirdPartyEffects& effect, Int first, Int second, bool friendly, Incident kind) {
    const auto& game = effect.context->relations;
    const auto& observer = game.player(first);
    const auto& subject = game.player(second);
    Id total = 0;
    for (Int third : effect.GetOwner().alive_majors) {
        if (friendly) {
            if (!observer.HasDeclaredFriendship(third, game) && !observer.HasAllied(third, game)) continue;
        } else if (!observer.HasDenounced(third) && !game.IsAtWar(first, third)) continue;
        Int turn = 0;
        switch (kind) {
        case Incident::war:
            if (!game.IsAtWar(second, third) || game.GetWarType(second, third) != 0x4396d725 ||
                !game.StartedWarWith(second, third)) continue;
            turn = subject.GetAtWarChangeTurn(third, game);
            break;
        case Incident::denouncement:
            if (!subject.HasDenounced(third)) continue;
            turn = subject.GetDenouncedTurn(third);
            break;
        case Incident::friendship:
            if (!subject.HasDeclaredFriendship(third, game)) continue;
            turn = game.GetDeclaredFriendshipTurn(second, third);
            break;
        case Incident::alliance:
            if (!subject.HasAllied(third, game)) continue;
            turn = game.GetDeclaredAllianceTurn(second, third);
            break;
        }
        total += Id(FadedAmount(effect, turn));
    }
    return Int(total);
}
} // namespace

// Linux XP2 RVA 0x24dfed0
DiplomacyThirdPartyEffects::DiplomacyThirdPartyEffects() = default;

// Linux XP2 RVA 0x2368160
DiplomacyThirdPartyEffects::Type DiplomacyThirdPartyEffects::ConvertTPETNameToEnum(const char* name) const {
    static constexpr const char* names[] = {
        "DeclaredSurpriseWarOnFriend", "DenoucedFriend", "DeclaredFriendshipWithFriend", "AlliedWithFriend",
        "DeclaredSurpriseWarOnEnemy", "DenouncedEnemy", "DeclaredFriendshipWithEnemy", "AlliedWithEnemy"
    };
    for (Int i = 0; i < 8; ++i)
        if (!std::strcmp(name, names[i])) return Type(i + 1);
    return Type::none;
}

// Linux XP2 RVA 0x2368280
bool DiplomacyThirdPartyEffects::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    type = ConvertTPETNameToEnum(args.effect_type.c_str());
    max_magnitude = args.max_effect_magnitude >> 8;
    amount = args.amount_per_incident >> 8;
    turns = args.turns_to_fade >> 8;
    return true;
}

// Linux XP2 RVA 0x2368400
bool DiplomacyThirdPartyEffects::Apply(Int other, Int id) {
    const Int first = GetOwner().player;
    Int value = 0;
    switch (type) {
    case Type::war_friend: value = CalculateDeclaredSurpriseWarOnFriend(first, other); break;
    case Type::denounce_friend: value = CalculateDenoucedFriend(first, other); break;
    case Type::friendship_friend: value = CalculateDeclaredFriendshipWithFriend(first, other); break;
    case Type::alliance_friend: value = CalculateAlliedWithFriend(first, other); break;
    case Type::war_enemy: value = CalculateDeclaredSurpriseWarOnEnemy(first, other); break;
    case Type::denounce_enemy: value = CalculateDenouncedEnemy(first, other); break;
    case Type::friendship_enemy: value = CalculateDeclaredFriendshipWithEnemy(first, other); break;
    case Type::alliance_enemy: value = CalculateAlliedWithEnemy(first, other); break;
    case Type::none: break;
    }
    SetModifierValue(std::min(std::max(value, -max_magnitude), max_magnitude));
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x23684f0
Int DiplomacyThirdPartyEffects::CalculateDeclaredSurpriseWarOnFriend(Int first, Int second) const {
    return Incidents(*this, first, second, true, Incident::war);
}

// Linux XP2 RVA 0x2368710
Int DiplomacyThirdPartyEffects::CalculateDenoucedFriend(Int first, Int second) const {
    return Incidents(*this, first, second, true, Incident::denouncement);
}

// Linux XP2 RVA 0x23688d0
Int DiplomacyThirdPartyEffects::CalculateDeclaredFriendshipWithFriend(Int first, Int second) const {
    return Incidents(*this, first, second, true, Incident::friendship);
}

// Linux XP2 RVA 0x2368aa0
Int DiplomacyThirdPartyEffects::CalculateAlliedWithFriend(Int first, Int second) const {
    return Incidents(*this, first, second, true, Incident::alliance);
}

// Linux XP2 RVA 0x2368c70
Int DiplomacyThirdPartyEffects::CalculateDeclaredSurpriseWarOnEnemy(Int first, Int second) const {
    return Incidents(*this, first, second, false, Incident::war);
}

// Linux XP2 RVA 0x2368e90
Int DiplomacyThirdPartyEffects::CalculateDenouncedEnemy(Int first, Int second) const {
    return Incidents(*this, first, second, false, Incident::denouncement);
}

// Linux XP2 RVA 0x2369050
Int DiplomacyThirdPartyEffects::CalculateDeclaredFriendshipWithEnemy(Int first, Int second) const {
    return Incidents(*this, first, second, false, Incident::friendship);
}

// Linux XP2 RVA 0x2369220
Int DiplomacyThirdPartyEffects::CalculateAlliedWithEnemy(Int first, Int second) const {
    return Incidents(*this, first, second, false, Incident::alliance);
}

// Linux XP2 RVA 0x23693f0
bool DiplomacyThirdPartyEffects::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x2369400
bool DiplomacyThirdPartyEffects::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259dd90
DiplomacyRandomEffect::DiplomacyRandomEffect() = default;

// Linux XP2 RVA 0x23acd30
bool DiplomacyRandomEffect::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    range = args.random_range >> 8;
    difficulty_offset = args.difficulty_offset >> 8;
    return true;
}

// Linux XP2 RVA 0x23ace00
bool DiplomacyRandomEffect::Apply(Int other, Int id) {
    auto& set = GetOwner().EditBlackboard().GetBool(Id(id), relationship_set, other);
    if (!set) {
        set = true;
        const float roll = float(GetOwner().GetBlackboard().GetFirstImpression(other)) * 0.01f;
        const Int fraction = Int(std::floor(roll * 256.0f));
        const Int scaled = ProductQ8(fraction, Fixed(2 * range + 1));
        Int value = Int(Id(scaled) - Id(Fixed(range))) >> 8;
        if (!GetOwner().manager->players.at(other).ai) value = Int(Id(value) + Id(difficulty_offset));
        SetModifierValue(value);
    }
    DiplomacySimpleEffect::Apply(other, id);
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23acf30
bool DiplomacyRandomEffect::Remove(Int, Int) { return true; }

// Linux XP2 RVA 0x23acf40
bool DiplomacyRandomEffect::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259e360
DiplomacyTradeRelations::DiplomacyTradeRelations() = default;

// Linux XP2 RVA 0x23acfc0
bool DiplomacyTradeRelations::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    bonus = args.trade_bonus >> 8;
    penalty = args.no_trade_penalty >> 8;
    per_route = args.bonus_per_route;
    only_inbound = args.only_inbound_trade;
    return true;
}

// Linux XP2 RVA 0x23ad0f0
bool DiplomacyTradeRelations::Apply(Int other, Int id) {
    const auto& trade = *context->relations.trade;
    const Int first = GetOwner().player;
    const Int out = CountOutgoingRoutesTo(trade, first, other);
    const Int in = CountOutgoingRoutesTo(trade, other, first);
    Id value = in > 0 ? Id(Multiply(per_route ? in : 1, bonus)) : 0;
    if (!only_inbound && out > 0 && (per_route || !in))
        value += Id(Multiply(per_route ? out : 1, bonus));
    const bool waiting = HasTraderWaitingToRenew(other, first);
    const Int routes = trade.CountOutgoingRoutes(other);
    if ((only_inbound ? routes > 0 && !in : !out && !in) && !waiting) value -= Id(penalty);
    SetModifierValue(Int(value));
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x23ad280
bool DiplomacyTradeRelations::HasTraderWaitingToRenew(Int first, Int second) const {
    const auto* game = context->relations.trade;
    return game->players.at(first).AnyUnit([&](const trade::Unit& unit) {
        return unit.type_hash == 0xe2be9ece /* UNIT_TRADER */ && !unit.IsOnActiveRoute(game) &&
            unit.GetLastDestinationTradeCity().owner == second;
    });
}

// Linux XP2 RVA 0x23ad380
bool DiplomacyTradeRelations::Remove(Int other, Int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23ad390
bool DiplomacyTradeRelations::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x261c410
DiplomacyNewWarmonger::DiplomacyNewWarmonger() = default;

// Linux XP2 RVA 0x23dc190
bool DiplomacyNewWarmonger::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    lower_limit = args.lower_limit.value_or(-60 * 256) >> 8;
    percent = args.percent_of_grievances >> 8;
    return true;
}

// Linux XP2 RVA 0x23dc260
bool DiplomacyNewWarmonger::Apply(Int other, Int id) {
    const Int grievances = GetOwner().GetGrievancesFromPlayer(other, context->relations);
    SetModifierValue(grievances > 0 ? std::max(lower_limit, Multiply(grievances, percent) / -100) : 0);
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x23dc2e0
bool DiplomacyNewWarmonger::Remove(Int other, Int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23dc2f0
bool DiplomacyNewWarmonger::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x261cfa0
DiplomacyThirdPartyWarmonger::DiplomacyThirdPartyWarmonger() = default;

// Linux XP2 RVA 0x23dc480
bool DiplomacyThirdPartyWarmonger::DiplomacySimpleEffect_Initialize(const DiplomacyArguments& args) {
    lower_limit = args.lower_limit.value_or(-40 * 256) >> 8;
    percent = args.percent_of_grievances_delta >> 8;
    return true;
}

// Linux XP2 RVA 0x23dc550
bool DiplomacyThirdPartyWarmonger::Apply(Int other, Int id) {
    const Int first = GetOwner().player;
    const Int ours = GetTotalGrievancesAgainst(first, other);
    const Int theirs = GetTotalGrievancesAgainst(other, first);
    const Int delta = Int(Id(ours) - Id(theirs));
    SetModifierValue(delta < 0 ? std::max(lower_limit, Multiply(delta, percent) / 100) : 0);
    DiplomacySimpleEffect::Apply(other, id);
    return true;
}

// Linux XP2 RVA 0x23dc600
Int DiplomacyThirdPartyWarmonger::GetTotalGrievancesAgainst(Int first, Int second) const {
    const auto& game = context->relations;
    Id result = 0;
    for (Int third : GetOwner().alive_majors)
        if (third != first && third != second)
            result += Id(game.player(third).GetGrievancesFromPlayer(first, game));
    return std::max(0, Int(result));
}

// Linux XP2 RVA 0x23dc6a0
bool DiplomacyThirdPartyWarmonger::Remove(Int other, Int id) {
    DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23dc6b0
bool DiplomacyThirdPartyWarmonger::SupportsRemove() const { return false; }

} // namespace c6::diplomacy

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyArchaeology
// XP2 pending 0x2434020
c6::diplomacy::DiplomacyArchaeology::~DiplomacyArchaeology() {
    /* XP2 assembly
    0x2434020: push   rbx
    0x2434021: mov    rbx,rdi
    0x2434024: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434029: mov    rdi,rbx
    0x243402c: pop    rbx
    0x243402d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434020";
}
// XP2 pending 0x2365be0
const char * c6::diplomacy::DiplomacyArchaeology::GetTypeName() {
    /* XP2 assembly
    0x2365be0: lea    rax,[rip+0xb34bb7]        # 2e9a79e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x506e>
    0x2365be7: ret
    */
    throw "TODO: reconstruct 0x2365be0";
}
// XP2 pending 0x2365bf0
void c6::diplomacy::DiplomacyArchaeology::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2365bf0: ret
    */
    throw "TODO: reconstruct 0x2365bf0";
}
// XP2 pending 0x2365e40
void c6::diplomacy::DiplomacyArchaeology::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2365e40: push   rbx
    0x2365e41: sub    rsp,0x10
    0x2365e45: mov    rax,QWORD PTR [rcx]
    0x2365e48: mov    QWORD PTR [rsp],rax
    0x2365e4c: mov    rax,QWORD PTR [rcx+0x8]
    0x2365e50: mov    QWORD PTR [rsp+0x8],rax
    0x2365e55: test   rax,rax
    0x2365e58: je     2365e63
    0x2365e5a: lock add QWORD PTR [rax+0x8],0x1
    0x2365e63: mov    rcx,rsp
    0x2365e66: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2365e6b: mov    rdi,rsp
    0x2365e6e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365e73: add    rsp,0x10
    0x2365e77: pop    rbx
    0x2365e78: ret
    0x2365e79: mov    rbx,rax
    0x2365e7c: mov    rdi,rsp
    0x2365e7f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2365e84: mov    rdi,rbx
    0x2365e87: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2365e40";
}
// XP2 pending 0x2434040
const char * c6::diplomacy::DiplomacyArchaeology::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434040: lea    rax,[rip+0xa719ca]        # 2ea5a11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x102e1>
    0x2434047: ret
    */
    throw "TODO: reconstruct 0x2434040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBaseEffect
// XP2 pending 0x2434050
c6::diplomacy::DiplomacyBaseEffect::~DiplomacyBaseEffect() {
    /* XP2 assembly
    0x2434050: ret
    */
    throw "TODO: reconstruct 0x2434050";
}
// XP2 pending 0x2434060
c6::diplomacy::DiplomacyBaseEffect::~DiplomacyBaseEffect() {
    /* XP2 assembly
    0x2434060: ud2
    */
    throw "TODO: reconstruct 0x2434060";
}
// XP2 pending 0x2366580
void c6::diplomacy::DiplomacyBaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366580: push   rbp
    0x2366581: push   r15
    0x2366583: push   r14
    0x2366585: push   r12
    0x2366587: push   rbx
    0x2366588: sub    rsp,0x10
    0x236658c: mov    rbx,rcx
    0x236658f: mov    r14d,edx
    0x2366592: mov    r12,rsi
    0x2366595: mov    rbp,rdi
    0x2366598: mov    rdi,QWORD PTR [rbx]
    0x236659b: test   rdi,rdi
    0x236659e: je     2366615
    0x23665a0: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23665a5: test   rax,rax
    0x23665a8: je     2366615
    0x23665aa: mov    rdi,QWORD PTR [rbx]
    0x23665ad: call   1eafba0 <GameEffects::IPlayerInterface* GameEffects::IModifierObject::QueryInterface<GameEffects::IPlayerInterface>()@plt>
    0x23665b2: mov    rcx,QWORD PTR [rax]
    0x23665b5: mov    rdi,rax
    0x23665b8: call   QWORD PTR [rcx+0x8]
    0x23665bb: mov    r15,rax
    0x23665be: mov    rdi,r15
    0x23665c1: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23665c6: mov    rbx,rax
    0x23665c9: mov    rdi,QWORD PTR [rbp+0x28]
    0x23665cd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23665d2: mov    rdi,rbx
    0x23665d5: mov    esi,eax
    0x23665d7: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x23665dc: cmp    eax,DWORD PTR [rbp+0xc]
    0x23665df: jge    2366641
    0x23665e1: mov    rdi,r15
    0x23665e4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x23665e9: mov    rbx,rax
    0x23665ec: mov    rdi,QWORD PTR [rbp+0x28]
    0x23665f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23665f5: mov    rdi,rbx
    0x23665f8: mov    esi,eax
    0x23665fa: call   1fb89b8 <GameCore::Player::Diplomacy::GetVisibilityOn(GameCore::PlayerTypes) const@plt>
    0x23665ff: cmp    eax,DWORD PTR [rbp+0x8]
    0x2366602: jge    2366668
    0x2366604: lea    rsi,[rip+0xb34258]        # 2e9a863 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5133>
    0x236660b: mov    rdi,r12
    0x236660e: call   1f27430 <Localization::String& operator<< <27u>(Localization::String&, char const (&) [27u])@plt>
    0x2366613: jmp    2366677
    0x2366615: mov    rax,QWORD PTR [rbp+0x0]
    0x2366619: mov    esi,0xffffffff
    0x236661e: mov    rdi,rbp
    0x2366621: call   QWORD PTR [rax+0x80]
    0x2366627: mov    rdi,r12
    0x236662a: mov    rsi,rax
    0x236662d: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2366632: xor    esi,esi
    0x2366634: mov    rdi,rax
    0x2366637: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x236663c: jmp    23666ef
    0x2366641: mov    rax,QWORD PTR [rbp+0x0]
    0x2366645: mov    rbx,QWORD PTR [rax+0x80]
    0x236664c: mov    rdi,r15
    0x236664f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2366654: mov    rdi,rbp
    0x2366657: mov    esi,eax
    0x2366659: call   rbx
    0x236665b: mov    rdi,r12
    0x236665e: mov    rsi,rax
    0x2366661: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2366666: jmp    2366677
    0x2366668: lea    rsi,[rip+0xa9d9e8]        # 2e04057 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x4b7>
    0x236666f: mov    rdi,r12
    0x2366672: call   1e6f460 <Localization::String& operator<< <37u>(Localization::String&, char const (&) [37u])@plt>
    0x2366677: mov    rdi,r12
    0x236667a: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x236667f: lea    rdx,[rip+0xb341f8]        # 2e9a87e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x514e>
    0x2366686: mov    rdi,r12
    0x2366689: mov    esi,eax
    0x236668b: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2366690: mov    rdi,QWORD PTR [rbp+0x28]
    0x2366694: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2366699: mov    rdi,rax
    0x236669c: call   1f49a30 <GameCore::Player::Diplomacy::GetBlackboard() const@plt>
    0x23666a1: mov    rbx,rax
    0x23666a4: mov    rdi,r15
    0x23666a7: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x23666ac: mov    ecx,DWORD PTR [rbp+0x8]
    0x23666af: lea    rbp,[rsp+0x8]
    0x23666b4: mov    rdi,rbp
    0x23666b7: mov    rsi,rbx
    0x23666ba: mov    edx,eax
    0x23666bc: mov    r8d,r14d
    0x23666bf: call   1ee30f0 <GameCore::Player::DiplomacyBlackboard::GetDiplomaticModifierFrom(GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes, unsigned int) const@plt>
    0x23666c4: mov    rdi,rbp
    0x23666c7: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x23666cc: mov    rdi,r12
    0x23666cf: mov    esi,eax
    0x23666d1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x23666d6: mov    rdi,r12
    0x23666d9: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x23666de: lea    rdx,[rip+0xb341aa]        # 2e9a88f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x515f>
    0x23666e5: mov    rdi,r12
    0x23666e8: mov    esi,eax
    0x23666ea: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x23666ef: add    rsp,0x10
    0x23666f3: pop    rbx
    0x23666f4: pop    r12
    0x23666f6: pop    r14
    0x23666f8: pop    r15
    0x23666fa: pop    rbp
    0x23666fb: ret
    */
    throw "TODO: reconstruct 0x2366580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBrokenPledge
// XP2 pending 0x2436af0
c6::diplomacy::DiplomacyBrokenPledge::~DiplomacyBrokenPledge() {
    /* XP2 assembly
    0x2436af0: push   rbx
    0x2436af1: mov    rbx,rdi
    0x2436af4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436af9: mov    rdi,rbx
    0x2436afc: pop    rbx
    0x2436afd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436af0";
}
// XP2 pending 0x23ac770
const char * c6::diplomacy::DiplomacyBrokenPledge::GetTypeName() {
    /* XP2 assembly
    0x23ac770: lea    rax,[rip+0xaf2bbf]        # 2e9f336 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c06>
    0x23ac777: ret
    */
    throw "TODO: reconstruct 0x23ac770";
}
// XP2 pending 0x23ac780
void c6::diplomacy::DiplomacyBrokenPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ac780: ret
    */
    throw "TODO: reconstruct 0x23ac780";
}
// XP2 pending 0x23ac900
void c6::diplomacy::DiplomacyBrokenPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23ac900: push   rbx
    0x23ac901: sub    rsp,0x10
    0x23ac905: mov    rax,QWORD PTR [rcx]
    0x23ac908: mov    QWORD PTR [rsp],rax
    0x23ac90c: mov    rax,QWORD PTR [rcx+0x8]
    0x23ac910: mov    QWORD PTR [rsp+0x8],rax
    0x23ac915: test   rax,rax
    0x23ac918: je     23ac923
    0x23ac91a: lock add QWORD PTR [rax+0x8],0x1
    0x23ac923: mov    rcx,rsp
    0x23ac926: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23ac92b: mov    rdi,rsp
    0x23ac92e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac933: add    rsp,0x10
    0x23ac937: pop    rbx
    0x23ac938: ret
    0x23ac939: mov    rbx,rax
    0x23ac93c: mov    rdi,rsp
    0x23ac93f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23ac944: mov    rdi,rbx
    0x23ac947: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23ac900";
}
// XP2 pending 0x2436b10
const char * c6::diplomacy::DiplomacyBrokenPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436b10: lea    rax,[rip+0xa6f0ca]        # 2ea5be1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x104b1>
    0x2436b17: ret
    */
    throw "TODO: reconstruct 0x2436b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBrokenPromise
// XP2 pending 0x2434070
c6::diplomacy::DiplomacyBrokenPromise::~DiplomacyBrokenPromise() {
    /* XP2 assembly
    0x2434070: push   rbx
    0x2434071: mov    rbx,rdi
    0x2434074: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434079: mov    rdi,rbx
    0x243407c: pop    rbx
    0x243407d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434070";
}
// XP2 pending 0x2366800
const char * c6::diplomacy::DiplomacyBrokenPromise::GetTypeName() {
    /* XP2 assembly
    0x2366800: lea    rax,[rip+0xb34098]        # 2e9a89f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x516f>
    0x2366807: ret
    */
    throw "TODO: reconstruct 0x2366800";
}
// XP2 pending 0x2366810
void c6::diplomacy::DiplomacyBrokenPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2366810: ret
    */
    throw "TODO: reconstruct 0x2366810";
}
// XP2 pending 0x2366990
void c6::diplomacy::DiplomacyBrokenPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366990: push   rbx
    0x2366991: sub    rsp,0x10
    0x2366995: mov    rax,QWORD PTR [rcx]
    0x2366998: mov    QWORD PTR [rsp],rax
    0x236699c: mov    rax,QWORD PTR [rcx+0x8]
    0x23669a0: mov    QWORD PTR [rsp+0x8],rax
    0x23669a5: test   rax,rax
    0x23669a8: je     23669b3
    0x23669aa: lock add QWORD PTR [rax+0x8],0x1
    0x23669b3: mov    rcx,rsp
    0x23669b6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23669bb: mov    rdi,rsp
    0x23669be: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23669c3: add    rsp,0x10
    0x23669c7: pop    rbx
    0x23669c8: ret
    0x23669c9: mov    rbx,rax
    0x23669cc: mov    rdi,rsp
    0x23669cf: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23669d4: mov    rdi,rbx
    0x23669d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2366990";
}
// XP2 pending 0x2434090
const char * c6::diplomacy::DiplomacyBrokenPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434090: lea    rax,[rip+0xa719a3]        # 2ea5a3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1030a>
    0x2434097: ret
    */
    throw "TODO: reconstruct 0x2434090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyEspionage
// XP2 pending 0x24340d0
c6::diplomacy::DiplomacyEspionage::~DiplomacyEspionage() {
    /* XP2 assembly
    0x24340d0: push   rbx
    0x24340d1: mov    rbx,rdi
    0x24340d4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24340d9: mov    rdi,rbx
    0x24340dc: pop    rbx
    0x24340dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24340d0";
}
// XP2 pending 0x2366bf0
const char * c6::diplomacy::DiplomacyEspionage::GetTypeName() {
    /* XP2 assembly
    0x2366bf0: lea    rax,[rip+0xb33cf8]        # 2e9a8ef <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51bf>
    0x2366bf7: ret
    */
    throw "TODO: reconstruct 0x2366bf0";
}
// XP2 pending 0x2366c00
void c6::diplomacy::DiplomacyEspionage::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2366c00: ret
    */
    throw "TODO: reconstruct 0x2366c00";
}
// XP2 pending 0x2366e60
void c6::diplomacy::DiplomacyEspionage::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2366e60: push   rbx
    0x2366e61: sub    rsp,0x10
    0x2366e65: mov    rax,QWORD PTR [rcx]
    0x2366e68: mov    QWORD PTR [rsp],rax
    0x2366e6c: mov    rax,QWORD PTR [rcx+0x8]
    0x2366e70: mov    QWORD PTR [rsp+0x8],rax
    0x2366e75: test   rax,rax
    0x2366e78: je     2366e83
    0x2366e7a: lock add QWORD PTR [rax+0x8],0x1
    0x2366e83: mov    rcx,rsp
    0x2366e86: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2366e8b: mov    rdi,rsp
    0x2366e8e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366e93: add    rsp,0x10
    0x2366e97: pop    rbx
    0x2366e98: ret
    0x2366e99: mov    rbx,rax
    0x2366e9c: mov    rdi,rsp
    0x2366e9f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2366ea4: mov    rdi,rbx
    0x2366ea7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2366e60";
}
// XP2 pending 0x24340f0
const char * c6::diplomacy::DiplomacyEspionage::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24340f0: lea    rax,[rip+0xa71999]        # 2ea5a90 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10360>
    0x24340f7: ret
    */
    throw "TODO: reconstruct 0x24340f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyForceIncursion
// XP2 pending 0x2434100
c6::diplomacy::DiplomacyForceIncursion::~DiplomacyForceIncursion() {
    /* XP2 assembly
    0x2434100: push   rbx
    0x2434101: mov    rbx,rdi
    0x2434104: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434109: mov    rdi,rbx
    0x243410c: pop    rbx
    0x243410d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434100";
}
// XP2 pending 0x2366eb0
const char * c6::diplomacy::DiplomacyForceIncursion::GetTypeName() {
    /* XP2 assembly
    0x2366eb0: lea    rax,[rip+0xb33a53]        # 2e9a90a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51da>
    0x2366eb7: ret
    */
    throw "TODO: reconstruct 0x2366eb0";
}
// XP2 pending 0x2366ec0
void c6::diplomacy::DiplomacyForceIncursion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2366ec0: ret
    */
    throw "TODO: reconstruct 0x2366ec0";
}
// XP2 pending 0x2367050
void c6::diplomacy::DiplomacyForceIncursion::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2367050: push   rbx
    0x2367051: sub    rsp,0x10
    0x2367055: mov    rax,QWORD PTR [rcx]
    0x2367058: mov    QWORD PTR [rsp],rax
    0x236705c: mov    rax,QWORD PTR [rcx+0x8]
    0x2367060: mov    QWORD PTR [rsp+0x8],rax
    0x2367065: test   rax,rax
    0x2367068: je     2367073
    0x236706a: lock add QWORD PTR [rax+0x8],0x1
    0x2367073: mov    rcx,rsp
    0x2367076: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236707b: mov    rdi,rsp
    0x236707e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367083: add    rsp,0x10
    0x2367087: pop    rbx
    0x2367088: ret
    0x2367089: mov    rbx,rax
    0x236708c: mov    rdi,rsp
    0x236708f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367094: mov    rdi,rbx
    0x2367097: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2367050";
}
// XP2 pending 0x2434120
const char * c6::diplomacy::DiplomacyForceIncursion::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434120: lea    rax,[rip+0xa71990]        # 2ea5ab7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10387>
    0x2434127: ret
    */
    throw "TODO: reconstruct 0x2434120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyGovernments
// XP2 pending 0x2434130
c6::diplomacy::DiplomacyGovernments::~DiplomacyGovernments() {
    /* XP2 assembly
    0x2434130: push   rbx
    0x2434131: mov    rbx,rdi
    0x2434134: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434139: mov    rdi,rbx
    0x243413c: pop    rbx
    0x243413d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434130";
}
// XP2 pending 0x23670a0
const char * c6::diplomacy::DiplomacyGovernments::GetTypeName() {
    /* XP2 assembly
    0x23670a0: lea    rax,[rip+0xb33884]        # 2e9a92b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x51fb>
    0x23670a7: ret
    */
    throw "TODO: reconstruct 0x23670a0";
}
// XP2 pending 0x23670b0
void c6::diplomacy::DiplomacyGovernments::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23670b0: ret
    */
    throw "TODO: reconstruct 0x23670b0";
}
// XP2 pending 0x2367300
void c6::diplomacy::DiplomacyGovernments::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2367300: push   rbx
    0x2367301: sub    rsp,0x10
    0x2367305: mov    rax,QWORD PTR [rcx]
    0x2367308: mov    QWORD PTR [rsp],rax
    0x236730c: mov    rax,QWORD PTR [rcx+0x8]
    0x2367310: mov    QWORD PTR [rsp+0x8],rax
    0x2367315: test   rax,rax
    0x2367318: je     2367323
    0x236731a: lock add QWORD PTR [rax+0x8],0x1
    0x2367323: mov    rcx,rsp
    0x2367326: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236732b: mov    rdi,rsp
    0x236732e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367333: add    rsp,0x10
    0x2367337: pop    rbx
    0x2367338: ret
    0x2367339: mov    rbx,rax
    0x236733c: mov    rdi,rsp
    0x236733f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367344: mov    rdi,rbx
    0x2367347: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2367300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyKeptPledge
// XP2 pending 0x2436b20
c6::diplomacy::DiplomacyKeptPledge::~DiplomacyKeptPledge() {
    /* XP2 assembly
    0x2436b20: push   rbx
    0x2436b21: mov    rbx,rdi
    0x2436b24: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436b29: mov    rdi,rbx
    0x2436b2c: pop    rbx
    0x2436b2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436b20";
}
// XP2 pending 0x23ac950
const char * c6::diplomacy::DiplomacyKeptPledge::GetTypeName() {
    /* XP2 assembly
    0x23ac950: lea    rax,[rip+0xaf29fe]        # 2e9f355 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c25>
    0x23ac957: ret
    */
    throw "TODO: reconstruct 0x23ac950";
}
// XP2 pending 0x23ac960
void c6::diplomacy::DiplomacyKeptPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23ac960: ret
    */
    throw "TODO: reconstruct 0x23ac960";
}
// XP2 pending 0x23acae0
void c6::diplomacy::DiplomacyKeptPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23acae0: push   rbx
    0x23acae1: sub    rsp,0x10
    0x23acae5: mov    rax,QWORD PTR [rcx]
    0x23acae8: mov    QWORD PTR [rsp],rax
    0x23acaec: mov    rax,QWORD PTR [rcx+0x8]
    0x23acaf0: mov    QWORD PTR [rsp+0x8],rax
    0x23acaf5: test   rax,rax
    0x23acaf8: je     23acb03
    0x23acafa: lock add QWORD PTR [rax+0x8],0x1
    0x23acb03: mov    rcx,rsp
    0x23acb06: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23acb0b: mov    rdi,rsp
    0x23acb0e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acb13: add    rsp,0x10
    0x23acb17: pop    rbx
    0x23acb18: ret
    0x23acb19: mov    rbx,rax
    0x23acb1c: mov    rdi,rsp
    0x23acb1f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acb24: mov    rdi,rbx
    0x23acb27: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23acae0";
}
// XP2 pending 0x2436b40
const char * c6::diplomacy::DiplomacyKeptPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436b40: lea    rax,[rip+0xa6f0c5]        # 2ea5c0c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x104dc>
    0x2436b47: ret
    */
    throw "TODO: reconstruct 0x2436b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyKeptPromise
// XP2 pending 0x2434160
c6::diplomacy::DiplomacyKeptPromise::~DiplomacyKeptPromise() {
    /* XP2 assembly
    0x2434160: push   rbx
    0x2434161: mov    rbx,rdi
    0x2434164: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434169: mov    rdi,rbx
    0x243416c: pop    rbx
    0x243416d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434160";
}
// XP2 pending 0x2367350
const char * c6::diplomacy::DiplomacyKeptPromise::GetTypeName() {
    /* XP2 assembly
    0x2367350: lea    rax,[rip+0xb335f1]        # 2e9a948 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5218>
    0x2367357: ret
    */
    throw "TODO: reconstruct 0x2367350";
}
// XP2 pending 0x2367360
void c6::diplomacy::DiplomacyKeptPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367360: ret
    */
    throw "TODO: reconstruct 0x2367360";
}
// XP2 pending 0x23674e0
void c6::diplomacy::DiplomacyKeptPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23674e0: push   rbx
    0x23674e1: sub    rsp,0x10
    0x23674e5: mov    rax,QWORD PTR [rcx]
    0x23674e8: mov    QWORD PTR [rsp],rax
    0x23674ec: mov    rax,QWORD PTR [rcx+0x8]
    0x23674f0: mov    QWORD PTR [rsp+0x8],rax
    0x23674f5: test   rax,rax
    0x23674f8: je     2367503
    0x23674fa: lock add QWORD PTR [rax+0x8],0x1
    0x2367503: mov    rcx,rsp
    0x2367506: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236750b: mov    rdi,rsp
    0x236750e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367513: add    rsp,0x10
    0x2367517: pop    rbx
    0x2367518: ret
    0x2367519: mov    rbx,rax
    0x236751c: mov    rdi,rsp
    0x236751f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367524: mov    rdi,rbx
    0x2367527: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23674e0";
}
// XP2 pending 0x2434180
const char * c6::diplomacy::DiplomacyKeptPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434180: lea    rax,[rip+0xa71957]        # 2ea5ade <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x103ae>
    0x2434187: ret
    */
    throw "TODO: reconstruct 0x2434180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNewWarmonger
// XP2 pending 0x2438a50
c6::diplomacy::DiplomacyNewWarmonger::~DiplomacyNewWarmonger() {
    /* XP2 assembly
    0x2438a50: push   rbx
    0x2438a51: mov    rbx,rdi
    0x2438a54: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438a59: mov    rdi,rbx
    0x2438a5c: pop    rbx
    0x2438a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438a50";
}
// XP2 pending 0x23dc170
const char * c6::diplomacy::DiplomacyNewWarmonger::GetTypeName() {
    /* XP2 assembly
    0x23dc170: lea    rax,[rip+0xac827b]        # 2ea43f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xecc2>
    0x23dc177: ret
    */
    throw "TODO: reconstruct 0x23dc170";
}
// XP2 pending 0x23dc180
void c6::diplomacy::DiplomacyNewWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc180: ret
    */
    throw "TODO: reconstruct 0x23dc180";
}
// XP2 pending 0x23dc300
void c6::diplomacy::DiplomacyNewWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23dc300: push   rbx
    0x23dc301: sub    rsp,0x10
    0x23dc305: mov    rax,QWORD PTR [rcx]
    0x23dc308: mov    QWORD PTR [rsp],rax
    0x23dc30c: mov    rax,QWORD PTR [rcx+0x8]
    0x23dc310: mov    QWORD PTR [rsp+0x8],rax
    0x23dc315: test   rax,rax
    0x23dc318: je     23dc323
    0x23dc31a: lock add QWORD PTR [rax+0x8],0x1
    0x23dc323: mov    rcx,rsp
    0x23dc326: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23dc32b: mov    rdi,rsp
    0x23dc32e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc333: add    rsp,0x10
    0x23dc337: pop    rbx
    0x23dc338: ret
    0x23dc339: mov    rbx,rax
    0x23dc33c: mov    rdi,rsp
    0x23dc33f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc344: mov    rdi,rbx
    0x23dc347: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23dc300";
}
// XP2 pending 0x2438a70
const char * c6::diplomacy::DiplomacyNewWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438a70: lea    rax,[rip+0xa6d3df]        # 2ea5e56 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10726>
    0x2438a77: ret
    */
    throw "TODO: reconstruct 0x2438a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNoPledge
// XP2 pending 0x2436b50
c6::diplomacy::DiplomacyNoPledge::~DiplomacyNoPledge() {
    /* XP2 assembly
    0x2436b50: push   rbx
    0x2436b51: mov    rbx,rdi
    0x2436b54: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436b59: mov    rdi,rbx
    0x2436b5c: pop    rbx
    0x2436b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436b50";
}
// XP2 pending 0x23acb30
const char * c6::diplomacy::DiplomacyNoPledge::GetTypeName() {
    /* XP2 assembly
    0x23acb30: lea    rax,[rip+0xaf2851]        # 2e9f388 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c58>
    0x23acb37: ret
    */
    throw "TODO: reconstruct 0x23acb30";
}
// XP2 pending 0x23acb40
void c6::diplomacy::DiplomacyNoPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23acb40: ret
    */
    throw "TODO: reconstruct 0x23acb40";
}
// XP2 pending 0x23accc0
void c6::diplomacy::DiplomacyNoPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23accc0: push   rbx
    0x23accc1: sub    rsp,0x10
    0x23accc5: mov    rax,QWORD PTR [rcx]
    0x23accc8: mov    QWORD PTR [rsp],rax
    0x23acccc: mov    rax,QWORD PTR [rcx+0x8]
    0x23accd0: mov    QWORD PTR [rsp+0x8],rax
    0x23accd5: test   rax,rax
    0x23accd8: je     23acce3
    0x23accda: lock add QWORD PTR [rax+0x8],0x1
    0x23acce3: mov    rcx,rsp
    0x23acce6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23acceb: mov    rdi,rsp
    0x23accee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23accf3: add    rsp,0x10
    0x23accf7: pop    rbx
    0x23accf8: ret
    0x23accf9: mov    rbx,rax
    0x23accfc: mov    rdi,rsp
    0x23accff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acd04: mov    rdi,rbx
    0x23acd07: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23accc0";
}
// XP2 pending 0x2436b70
const char * c6::diplomacy::DiplomacyNoPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436b70: lea    rax,[rip+0xa6f0be]        # 2ea5c35 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10505>
    0x2436b77: ret
    */
    throw "TODO: reconstruct 0x2436b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNoPromise
// XP2 pending 0x2434190
c6::diplomacy::DiplomacyNoPromise::~DiplomacyNoPromise() {
    /* XP2 assembly
    0x2434190: push   rbx
    0x2434191: mov    rbx,rdi
    0x2434194: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434199: mov    rdi,rbx
    0x243419c: pop    rbx
    0x243419d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434190";
}
// XP2 pending 0x2367530
const char * c6::diplomacy::DiplomacyNoPromise::GetTypeName() {
    /* XP2 assembly
    0x2367530: lea    rax,[rip+0xb33446]        # 2e9a97d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x524d>
    0x2367537: ret
    */
    throw "TODO: reconstruct 0x2367530";
}
// XP2 pending 0x2367540
void c6::diplomacy::DiplomacyNoPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367540: ret
    */
    throw "TODO: reconstruct 0x2367540";
}
// XP2 pending 0x23676c0
void c6::diplomacy::DiplomacyNoPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23676c0: push   rbx
    0x23676c1: sub    rsp,0x10
    0x23676c5: mov    rax,QWORD PTR [rcx]
    0x23676c8: mov    QWORD PTR [rsp],rax
    0x23676cc: mov    rax,QWORD PTR [rcx+0x8]
    0x23676d0: mov    QWORD PTR [rsp+0x8],rax
    0x23676d5: test   rax,rax
    0x23676d8: je     23676e3
    0x23676da: lock add QWORD PTR [rax+0x8],0x1
    0x23676e3: mov    rcx,rsp
    0x23676e6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23676eb: mov    rdi,rsp
    0x23676ee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23676f3: add    rsp,0x10
    0x23676f7: pop    rbx
    0x23676f8: ret
    0x23676f9: mov    rbx,rax
    0x23676fc: mov    rdi,rsp
    0x23676ff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367704: mov    rdi,rbx
    0x2367707: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23676c0";
}
// XP2 pending 0x24341b0
const char * c6::diplomacy::DiplomacyNoPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24341b0: lea    rax,[rip+0xa71951]        # 2ea5b08 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x103d8>
    0x24341b7: ret
    */
    throw "TODO: reconstruct 0x24341b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyOneSidedTrades
// XP2 pending 0x24341c0
c6::diplomacy::DiplomacyOneSidedTrades::~DiplomacyOneSidedTrades() {
    /* XP2 assembly
    0x24341c0: push   rbx
    0x24341c1: mov    rbx,rdi
    0x24341c4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24341c9: mov    rdi,rbx
    0x24341cc: pop    rbx
    0x24341cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24341c0";
}
// XP2 pending 0x2367710
const char * c6::diplomacy::DiplomacyOneSidedTrades::GetTypeName() {
    /* XP2 assembly
    0x2367710: lea    rax,[rip+0xb33282]        # 2e9a999 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5269>
    0x2367717: ret
    */
    throw "TODO: reconstruct 0x2367710";
}
// XP2 pending 0x2367720
void c6::diplomacy::DiplomacyOneSidedTrades::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367720: ret
    */
    throw "TODO: reconstruct 0x2367720";
}
// XP2 pending 0x23678d0
void c6::diplomacy::DiplomacyOneSidedTrades::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23678d0: push   rbx
    0x23678d1: sub    rsp,0x10
    0x23678d5: mov    rax,QWORD PTR [rcx]
    0x23678d8: mov    QWORD PTR [rsp],rax
    0x23678dc: mov    rax,QWORD PTR [rcx+0x8]
    0x23678e0: mov    QWORD PTR [rsp+0x8],rax
    0x23678e5: test   rax,rax
    0x23678e8: je     23678f3
    0x23678ea: lock add QWORD PTR [rax+0x8],0x1
    0x23678f3: mov    rcx,rsp
    0x23678f6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23678fb: mov    rdi,rsp
    0x23678fe: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367903: add    rsp,0x10
    0x2367907: pop    rbx
    0x2367908: ret
    0x2367909: mov    rbx,rax
    0x236790c: mov    rdi,rsp
    0x236790f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367914: mov    rdi,rbx
    0x2367917: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23678d0";
}
// XP2 pending 0x24341e0
const char * c6::diplomacy::DiplomacyOneSidedTrades::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x24341e0: lea    rax,[rip+0xa71949]        # 2ea5b30 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10400>
    0x24341e7: ret
    */
    throw "TODO: reconstruct 0x24341e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyRandomEffect
// XP2 pending 0x2436b80
c6::diplomacy::DiplomacyRandomEffect::~DiplomacyRandomEffect() {
    /* XP2 assembly
    0x2436b80: push   rbx
    0x2436b81: mov    rbx,rdi
    0x2436b84: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436b89: mov    rdi,rbx
    0x2436b8c: pop    rbx
    0x2436b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436b80";
}
// XP2 pending 0x23acd10
const char * c6::diplomacy::DiplomacyRandomEffect::GetTypeName() {
    /* XP2 assembly
    0x23acd10: lea    rax,[rip+0xaf269d]        # 2e9f3b4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9c84>
    0x23acd17: ret
    */
    throw "TODO: reconstruct 0x23acd10";
}
// XP2 pending 0x23acd20
void c6::diplomacy::DiplomacyRandomEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23acd20: ret
    */
    throw "TODO: reconstruct 0x23acd20";
}
// XP2 pending 0x23acf50
void c6::diplomacy::DiplomacyRandomEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23acf50: push   rbx
    0x23acf51: sub    rsp,0x10
    0x23acf55: mov    rax,QWORD PTR [rcx]
    0x23acf58: mov    QWORD PTR [rsp],rax
    0x23acf5c: mov    rax,QWORD PTR [rcx+0x8]
    0x23acf60: mov    QWORD PTR [rsp+0x8],rax
    0x23acf65: test   rax,rax
    0x23acf68: je     23acf73
    0x23acf6a: lock add QWORD PTR [rax+0x8],0x1
    0x23acf73: mov    rcx,rsp
    0x23acf76: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23acf7b: mov    rdi,rsp
    0x23acf7e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acf83: add    rsp,0x10
    0x23acf87: pop    rbx
    0x23acf88: ret
    0x23acf89: mov    rbx,rax
    0x23acf8c: mov    rdi,rsp
    0x23acf8f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23acf94: mov    rdi,rbx
    0x23acf97: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23acf50";
}
// XP2 pending 0x2436ba0
const char * c6::diplomacy::DiplomacyRandomEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436ba0: lea    rax,[rip+0xa6f0b5]        # 2ea5c5c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1052c>
    0x2436ba7: ret
    */
    throw "TODO: reconstruct 0x2436ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacySettledCities
// XP2 pending 0x24341f0
c6::diplomacy::DiplomacySettledCities::~DiplomacySettledCities() {
    /* XP2 assembly
    0x24341f0: push   rbx
    0x24341f1: mov    rbx,rdi
    0x24341f4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x24341f9: mov    rdi,rbx
    0x24341fc: pop    rbx
    0x24341fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24341f0";
}
// XP2 pending 0x2367920
const char * c6::diplomacy::DiplomacySettledCities::GetTypeName() {
    /* XP2 assembly
    0x2367920: lea    rax,[rip+0xb330af]        # 2e9a9d6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52a6>
    0x2367927: ret
    */
    throw "TODO: reconstruct 0x2367920";
}
// XP2 pending 0x2367930
void c6::diplomacy::DiplomacySettledCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367930: ret
    */
    throw "TODO: reconstruct 0x2367930";
}
// XP2 pending 0x2367c20
void c6::diplomacy::DiplomacySettledCities::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2367c20: push   r14
    0x2367c22: push   rbx
    0x2367c23: sub    rsp,0x18
    0x2367c27: mov    rbx,rsi
    0x2367c2a: mov    r14,rdi
    0x2367c2d: mov    rax,QWORD PTR [rcx]
    0x2367c30: mov    QWORD PTR [rsp+0x8],rax
    0x2367c35: mov    rax,QWORD PTR [rcx+0x8]
    0x2367c39: mov    QWORD PTR [rsp+0x10],rax
    0x2367c3e: test   rax,rax
    0x2367c41: je     2367c4c
    0x2367c43: lock add QWORD PTR [rax+0x8],0x1
    0x2367c4c: lea    rcx,[rsp+0x8]
    0x2367c51: mov    rdi,r14
    0x2367c54: mov    rsi,rbx
    0x2367c57: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x2367c5c: lea    rdi,[rsp+0x8]
    0x2367c61: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367c66: movzx  esi,BYTE PTR [r14+0x78]
    0x2367c6b: mov    rdi,rbx
    0x2367c6e: call   1f2b080 <Localization::String& operator<< <bool>(Localization::String&, bool)@plt>
    0x2367c73: mov    esi,DWORD PTR [r14+0x7c]
    0x2367c77: mov    rdi,rax
    0x2367c7a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2367c7f: mov    rdi,rbx
    0x2367c82: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2367c87: lea    esi,[rax-0x1]
    0x2367c8a: lea    rdx,[rip+0xb32d74]        # 2e9aa05 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52d5>
    0x2367c91: mov    rdi,rbx
    0x2367c94: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2367c99: mov    rdi,rbx
    0x2367c9c: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2367ca1: lea    rdx,[rip+0xb32a05]        # 2e9a6ad <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4f7d>
    0x2367ca8: mov    rdi,rbx
    0x2367cab: mov    esi,eax
    0x2367cad: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x2367cb2: add    rsp,0x18
    0x2367cb6: pop    rbx
    0x2367cb7: pop    r14
    0x2367cb9: ret
    0x2367cba: mov    rbx,rax
    0x2367cbd: lea    rdi,[rsp+0x8]
    0x2367cc2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2367cc7: mov    rdi,rbx
    0x2367cca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2367c20";
}
// XP2 pending 0x2434210
const char * c6::diplomacy::DiplomacySettledCities::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434210: lea    rax,[rip+0xa71947]        # 2ea5b5e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1042e>
    0x2434217: ret
    */
    throw "TODO: reconstruct 0x2434210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacySimpleEffect
// XP2 pending 0x2433e90
c6::diplomacy::DiplomacySimpleEffect::~DiplomacySimpleEffect() {
    /* XP2 assembly
    0x2433e90: push   rbx
    0x2433e91: mov    rbx,rdi
    0x2433e94: mov    rax,QWORD PTR [rip+0x16e2fdd]        # 3b16e78 <vtable for GameEffects::Effects::DiplomacySimpleEffect+0xed3a8>
    0x2433e9b: add    rax,0x10
    0x2433e9f: mov    QWORD PTR [rbx],rax
    0x2433ea2: lea    rdi,[rbx+0x70]
    0x2433ea6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2433eab: lea    rdi,[rbx+0x68]
    0x2433eaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2433eb4: lea    rdi,[rbx+0x50]
    0x2433eb8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2433ebd: mov    rdi,rbx
    0x2433ec0: pop    rbx
    0x2433ec1: jmp    1f0e960 <GameEffects::Effects::DiplomacyBaseEffect::~DiplomacyBaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433e90";
}
// XP2 pending 0x2434220
c6::diplomacy::DiplomacySimpleEffect::~DiplomacySimpleEffect() {
    /* XP2 assembly
    0x2434220: push   rbx
    0x2434221: mov    rbx,rdi
    0x2434224: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434229: mov    rdi,rbx
    0x243422c: pop    rbx
    0x243422d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434220";
}
// XP2 pending 0x2367d70
const char * c6::diplomacy::DiplomacySimpleEffect::GetTypeName() {
    /* XP2 assembly
    0x2367d70: lea    rax,[rip+0xb32cb0]        # 2e9aa27 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x52f7>
    0x2367d77: ret
    */
    throw "TODO: reconstruct 0x2367d70";
}
// XP2 pending 0x2367d80
void c6::diplomacy::DiplomacySimpleEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2367d80: ret
    */
    throw "TODO: reconstruct 0x2367d80";
}
// XP2 pending 0x235f870
void c6::diplomacy::DiplomacySimpleEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x235f870: push   r14
    0x235f872: push   rbx
    0x235f873: sub    rsp,0x18
    0x235f877: mov    r14,rsi
    0x235f87a: mov    rbx,rdi
    0x235f87d: mov    rax,QWORD PTR [rcx]
    0x235f880: mov    QWORD PTR [rsp+0x8],rax
    0x235f885: mov    rax,QWORD PTR [rcx+0x8]
    0x235f889: mov    QWORD PTR [rsp+0x10],rax
    0x235f88e: test   rax,rax
    0x235f891: je     235f89c
    0x235f893: lock add QWORD PTR [rax+0x8],0x1
    0x235f89c: lea    rcx,[rsp+0x8]
    0x235f8a1: mov    rdi,rbx
    0x235f8a4: mov    rsi,r14
    0x235f8a7: call   1ed3c70 <GameEffects::Effects::DiplomacyBaseEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x235f8ac: lea    rdi,[rsp+0x8]
    0x235f8b1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f8b6: add    rbx,0x50
    0x235f8ba: mov    rdi,rbx
    0x235f8bd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x235f8c2: mov    rdi,r14
    0x235f8c5: mov    rsi,rax
    0x235f8c8: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x235f8cd: mov    rdi,r14
    0x235f8d0: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x235f8d5: lea    rdx,[rip+0xb3b1cc]        # 2e9aaa8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5378>
    0x235f8dc: mov    rdi,r14
    0x235f8df: mov    esi,eax
    0x235f8e1: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x235f8e6: add    rsp,0x18
    0x235f8ea: pop    rbx
    0x235f8eb: pop    r14
    0x235f8ed: ret
    0x235f8ee: mov    rbx,rax
    0x235f8f1: lea    rdi,[rsp+0x8]
    0x235f8f6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x235f8fb: mov    rdi,rbx
    0x235f8fe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x235f870";
}
// XP2 pending 0x2434150
const char * c6::diplomacy::DiplomacySimpleEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2434150: add    rdi,0x70
    0x2434154: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2434150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyThirdPartyEffects
// XP2 pending 0x2434240
c6::diplomacy::DiplomacyThirdPartyEffects::~DiplomacyThirdPartyEffects() {
    /* XP2 assembly
    0x2434240: push   rbx
    0x2434241: mov    rbx,rdi
    0x2434244: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2434249: mov    rdi,rbx
    0x243424c: pop    rbx
    0x243424d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434240";
}
// XP2 pending 0x2368260
const char * c6::diplomacy::DiplomacyThirdPartyEffects::GetTypeName() {
    /* XP2 assembly
    0x2368260: lea    rax,[rip+0xb32aa6]        # 2e9ad0d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x55dd>
    0x2368267: ret
    */
    throw "TODO: reconstruct 0x2368260";
}
// XP2 pending 0x2368270
void c6::diplomacy::DiplomacyThirdPartyEffects::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2368270: ret
    */
    throw "TODO: reconstruct 0x2368270";
}
// XP2 pending 0x2369410
void c6::diplomacy::DiplomacyThirdPartyEffects::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2369410: push   rbx
    0x2369411: sub    rsp,0x10
    0x2369415: mov    rax,QWORD PTR [rcx]
    0x2369418: mov    QWORD PTR [rsp],rax
    0x236941c: mov    rax,QWORD PTR [rcx+0x8]
    0x2369420: mov    QWORD PTR [rsp+0x8],rax
    0x2369425: test   rax,rax
    0x2369428: je     2369433
    0x236942a: lock add QWORD PTR [rax+0x8],0x1
    0x2369433: mov    rcx,rsp
    0x2369436: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x236943b: mov    rdi,rsp
    0x236943e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2369443: add    rsp,0x10
    0x2369447: pop    rbx
    0x2369448: ret
    0x2369449: mov    rbx,rax
    0x236944c: mov    rdi,rsp
    0x236944f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2369454: mov    rdi,rbx
    0x2369457: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2369410";
}
// XP2 pending 0x2368240
const char * c6::diplomacy::DiplomacyThirdPartyEffects::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2368240: mov    eax,DWORD PTR [rdi+0x78]
    0x2368243: add    eax,0xffffffff
    0x2368246: cmp    eax,0x7
    0x2368249: ja     2368259
    0x236824b: cdqe
    0x236824d: lea    rcx,[rip+0x170780c]        # 3a6fa60 <typeinfo for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x38>
    0x2368254: mov    rax,QWORD PTR [rcx+rax*8]
    0x2368258: ret
    0x2368259: xor    eax,eax
    0x236825b: ret
    */
    throw "TODO: reconstruct 0x2368240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyThirdPartyWarmonger
// XP2 pending 0x2438ab0
c6::diplomacy::DiplomacyThirdPartyWarmonger::~DiplomacyThirdPartyWarmonger() {
    /* XP2 assembly
    0x2438ab0: push   rbx
    0x2438ab1: mov    rbx,rdi
    0x2438ab4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2438ab9: mov    rdi,rbx
    0x2438abc: pop    rbx
    0x2438abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438ab0";
}
// XP2 pending 0x23dc460
const char * c6::diplomacy::DiplomacyThirdPartyWarmonger::GetTypeName() {
    /* XP2 assembly
    0x23dc460: lea    rax,[rip+0xac7fe2]        # 2ea4449 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed19>
    0x23dc467: ret
    */
    throw "TODO: reconstruct 0x23dc460";
}
// XP2 pending 0x23dc470
void c6::diplomacy::DiplomacyThirdPartyWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23dc470: ret
    */
    throw "TODO: reconstruct 0x23dc470";
}
// XP2 pending 0x23dc6c0
void c6::diplomacy::DiplomacyThirdPartyWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23dc6c0: push   rbx
    0x23dc6c1: sub    rsp,0x10
    0x23dc6c5: mov    rax,QWORD PTR [rcx]
    0x23dc6c8: mov    QWORD PTR [rsp],rax
    0x23dc6cc: mov    rax,QWORD PTR [rcx+0x8]
    0x23dc6d0: mov    QWORD PTR [rsp+0x8],rax
    0x23dc6d5: test   rax,rax
    0x23dc6d8: je     23dc6e3
    0x23dc6da: lock add QWORD PTR [rax+0x8],0x1
    0x23dc6e3: mov    rcx,rsp
    0x23dc6e6: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23dc6eb: mov    rdi,rsp
    0x23dc6ee: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc6f3: add    rsp,0x10
    0x23dc6f7: pop    rbx
    0x23dc6f8: ret
    0x23dc6f9: mov    rbx,rax
    0x23dc6fc: mov    rdi,rsp
    0x23dc6ff: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23dc704: mov    rdi,rbx
    0x23dc707: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x23dc6c0";
}
// XP2 pending 0x2438ad0
const char * c6::diplomacy::DiplomacyThirdPartyWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2438ad0: lea    rax,[rip+0xa6d3cc]        # 2ea5ea3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10773>
    0x2438ad7: ret
    */
    throw "TODO: reconstruct 0x2438ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyTradeRelations
// XP2 pending 0x2436bb0
c6::diplomacy::DiplomacyTradeRelations::~DiplomacyTradeRelations() {
    /* XP2 assembly
    0x2436bb0: push   rbx
    0x2436bb1: mov    rbx,rdi
    0x2436bb4: call   1e2ba10 <GameEffects::Effects::DiplomacySimpleEffect::~DiplomacySimpleEffect()@plt>
    0x2436bb9: mov    rdi,rbx
    0x2436bbc: pop    rbx
    0x2436bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2436bb0";
}
// XP2 pending 0x23acfa0
const char * c6::diplomacy::DiplomacyTradeRelations::GetTypeName() {
    /* XP2 assembly
    0x23acfa0: lea    rax,[rip+0xaf2442]        # 2e9f3e9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x9cb9>
    0x23acfa7: ret
    */
    throw "TODO: reconstruct 0x23acfa0";
}
// XP2 pending 0x23acfb0
void c6::diplomacy::DiplomacyTradeRelations::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23acfb0: ret
    */
    throw "TODO: reconstruct 0x23acfb0";
}
// XP2 pending 0x2436bd0
const char * c6::diplomacy::DiplomacyTradeRelations::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436bd0: lea    rax,[rip+0xa6f0a9]        # 2ea5c80 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x10550>
    0x2436bd7: ret
    */
    throw "TODO: reconstruct 0x2436bd0";
}
#endif // XP2 scaffold
