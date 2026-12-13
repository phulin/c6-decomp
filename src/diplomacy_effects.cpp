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
    throw "TODO: reconstruct 0x2434020";
}
// XP2 pending 0x2365be0
const char * c6::diplomacy::DiplomacyArchaeology::GetTypeName() {
    throw "TODO: reconstruct 0x2365be0";
}
// XP2 pending 0x2365bf0
void c6::diplomacy::DiplomacyArchaeology::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2365bf0";
}
// XP2 pending 0x2365e40
void c6::diplomacy::DiplomacyArchaeology::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2365e40";
}
// XP2 pending 0x2434040
const char * c6::diplomacy::DiplomacyArchaeology::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2434040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBaseEffect
// XP2 pending 0x2434050
c6::diplomacy::DiplomacyBaseEffect::~DiplomacyBaseEffect() {
    throw "TODO: reconstruct 0x2434050";
}
// XP2 pending 0x2434060
c6::diplomacy::DiplomacyBaseEffect::~DiplomacyBaseEffect() {
    throw "TODO: reconstruct 0x2434060";
}
// XP2 pending 0x2366580
void c6::diplomacy::DiplomacyBaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2366580";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBrokenPledge
// XP2 pending 0x2436af0
c6::diplomacy::DiplomacyBrokenPledge::~DiplomacyBrokenPledge() {
    throw "TODO: reconstruct 0x2436af0";
}
// XP2 pending 0x23ac770
const char * c6::diplomacy::DiplomacyBrokenPledge::GetTypeName() {
    throw "TODO: reconstruct 0x23ac770";
}
// XP2 pending 0x23ac780
void c6::diplomacy::DiplomacyBrokenPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ac780";
}
// XP2 pending 0x23ac900
void c6::diplomacy::DiplomacyBrokenPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23ac900";
}
// XP2 pending 0x2436b10
const char * c6::diplomacy::DiplomacyBrokenPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2436b10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBrokenPromise
// XP2 pending 0x2434070
c6::diplomacy::DiplomacyBrokenPromise::~DiplomacyBrokenPromise() {
    throw "TODO: reconstruct 0x2434070";
}
// XP2 pending 0x2366800
const char * c6::diplomacy::DiplomacyBrokenPromise::GetTypeName() {
    throw "TODO: reconstruct 0x2366800";
}
// XP2 pending 0x2366810
void c6::diplomacy::DiplomacyBrokenPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2366810";
}
// XP2 pending 0x2366990
void c6::diplomacy::DiplomacyBrokenPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2366990";
}
// XP2 pending 0x2434090
const char * c6::diplomacy::DiplomacyBrokenPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2434090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyEspionage
// XP2 pending 0x24340d0
c6::diplomacy::DiplomacyEspionage::~DiplomacyEspionage() {
    throw "TODO: reconstruct 0x24340d0";
}
// XP2 pending 0x2366bf0
const char * c6::diplomacy::DiplomacyEspionage::GetTypeName() {
    throw "TODO: reconstruct 0x2366bf0";
}
// XP2 pending 0x2366c00
void c6::diplomacy::DiplomacyEspionage::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2366c00";
}
// XP2 pending 0x2366e60
void c6::diplomacy::DiplomacyEspionage::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2366e60";
}
// XP2 pending 0x24340f0
const char * c6::diplomacy::DiplomacyEspionage::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x24340f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyForceIncursion
// XP2 pending 0x2434100
c6::diplomacy::DiplomacyForceIncursion::~DiplomacyForceIncursion() {
    throw "TODO: reconstruct 0x2434100";
}
// XP2 pending 0x2366eb0
const char * c6::diplomacy::DiplomacyForceIncursion::GetTypeName() {
    throw "TODO: reconstruct 0x2366eb0";
}
// XP2 pending 0x2366ec0
void c6::diplomacy::DiplomacyForceIncursion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2366ec0";
}
// XP2 pending 0x2367050
void c6::diplomacy::DiplomacyForceIncursion::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2367050";
}
// XP2 pending 0x2434120
const char * c6::diplomacy::DiplomacyForceIncursion::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2434120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyGovernments
// XP2 pending 0x2434130
c6::diplomacy::DiplomacyGovernments::~DiplomacyGovernments() {
    throw "TODO: reconstruct 0x2434130";
}
// XP2 pending 0x23670a0
const char * c6::diplomacy::DiplomacyGovernments::GetTypeName() {
    throw "TODO: reconstruct 0x23670a0";
}
// XP2 pending 0x23670b0
void c6::diplomacy::DiplomacyGovernments::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23670b0";
}
// XP2 pending 0x2367300
void c6::diplomacy::DiplomacyGovernments::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2367300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyKeptPledge
// XP2 pending 0x2436b20
c6::diplomacy::DiplomacyKeptPledge::~DiplomacyKeptPledge() {
    throw "TODO: reconstruct 0x2436b20";
}
// XP2 pending 0x23ac950
const char * c6::diplomacy::DiplomacyKeptPledge::GetTypeName() {
    throw "TODO: reconstruct 0x23ac950";
}
// XP2 pending 0x23ac960
void c6::diplomacy::DiplomacyKeptPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23ac960";
}
// XP2 pending 0x23acae0
void c6::diplomacy::DiplomacyKeptPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23acae0";
}
// XP2 pending 0x2436b40
const char * c6::diplomacy::DiplomacyKeptPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2436b40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyKeptPromise
// XP2 pending 0x2434160
c6::diplomacy::DiplomacyKeptPromise::~DiplomacyKeptPromise() {
    throw "TODO: reconstruct 0x2434160";
}
// XP2 pending 0x2367350
const char * c6::diplomacy::DiplomacyKeptPromise::GetTypeName() {
    throw "TODO: reconstruct 0x2367350";
}
// XP2 pending 0x2367360
void c6::diplomacy::DiplomacyKeptPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2367360";
}
// XP2 pending 0x23674e0
void c6::diplomacy::DiplomacyKeptPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23674e0";
}
// XP2 pending 0x2434180
const char * c6::diplomacy::DiplomacyKeptPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2434180";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNewWarmonger
// XP2 pending 0x2438a50
c6::diplomacy::DiplomacyNewWarmonger::~DiplomacyNewWarmonger() {
    throw "TODO: reconstruct 0x2438a50";
}
// XP2 pending 0x23dc170
const char * c6::diplomacy::DiplomacyNewWarmonger::GetTypeName() {
    throw "TODO: reconstruct 0x23dc170";
}
// XP2 pending 0x23dc180
void c6::diplomacy::DiplomacyNewWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dc180";
}
// XP2 pending 0x23dc300
void c6::diplomacy::DiplomacyNewWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23dc300";
}
// XP2 pending 0x2438a70
const char * c6::diplomacy::DiplomacyNewWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2438a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNoPledge
// XP2 pending 0x2436b50
c6::diplomacy::DiplomacyNoPledge::~DiplomacyNoPledge() {
    throw "TODO: reconstruct 0x2436b50";
}
// XP2 pending 0x23acb30
const char * c6::diplomacy::DiplomacyNoPledge::GetTypeName() {
    throw "TODO: reconstruct 0x23acb30";
}
// XP2 pending 0x23acb40
void c6::diplomacy::DiplomacyNoPledge::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23acb40";
}
// XP2 pending 0x23accc0
void c6::diplomacy::DiplomacyNoPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23accc0";
}
// XP2 pending 0x2436b70
const char * c6::diplomacy::DiplomacyNoPledge::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2436b70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNoPromise
// XP2 pending 0x2434190
c6::diplomacy::DiplomacyNoPromise::~DiplomacyNoPromise() {
    throw "TODO: reconstruct 0x2434190";
}
// XP2 pending 0x2367530
const char * c6::diplomacy::DiplomacyNoPromise::GetTypeName() {
    throw "TODO: reconstruct 0x2367530";
}
// XP2 pending 0x2367540
void c6::diplomacy::DiplomacyNoPromise::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2367540";
}
// XP2 pending 0x23676c0
void c6::diplomacy::DiplomacyNoPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23676c0";
}
// XP2 pending 0x24341b0
const char * c6::diplomacy::DiplomacyNoPromise::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x24341b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyOneSidedTrades
// XP2 pending 0x24341c0
c6::diplomacy::DiplomacyOneSidedTrades::~DiplomacyOneSidedTrades() {
    throw "TODO: reconstruct 0x24341c0";
}
// XP2 pending 0x2367710
const char * c6::diplomacy::DiplomacyOneSidedTrades::GetTypeName() {
    throw "TODO: reconstruct 0x2367710";
}
// XP2 pending 0x2367720
void c6::diplomacy::DiplomacyOneSidedTrades::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2367720";
}
// XP2 pending 0x23678d0
void c6::diplomacy::DiplomacyOneSidedTrades::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23678d0";
}
// XP2 pending 0x24341e0
const char * c6::diplomacy::DiplomacyOneSidedTrades::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x24341e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyRandomEffect
// XP2 pending 0x2436b80
c6::diplomacy::DiplomacyRandomEffect::~DiplomacyRandomEffect() {
    throw "TODO: reconstruct 0x2436b80";
}
// XP2 pending 0x23acd10
const char * c6::diplomacy::DiplomacyRandomEffect::GetTypeName() {
    throw "TODO: reconstruct 0x23acd10";
}
// XP2 pending 0x23acd20
void c6::diplomacy::DiplomacyRandomEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23acd20";
}
// XP2 pending 0x23acf50
void c6::diplomacy::DiplomacyRandomEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23acf50";
}
// XP2 pending 0x2436ba0
const char * c6::diplomacy::DiplomacyRandomEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2436ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacySettledCities
// XP2 pending 0x24341f0
c6::diplomacy::DiplomacySettledCities::~DiplomacySettledCities() {
    throw "TODO: reconstruct 0x24341f0";
}
// XP2 pending 0x2367920
const char * c6::diplomacy::DiplomacySettledCities::GetTypeName() {
    throw "TODO: reconstruct 0x2367920";
}
// XP2 pending 0x2367930
void c6::diplomacy::DiplomacySettledCities::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2367930";
}
// XP2 pending 0x2367c20
void c6::diplomacy::DiplomacySettledCities::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2367c20";
}
// XP2 pending 0x2434210
const char * c6::diplomacy::DiplomacySettledCities::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2434210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacySimpleEffect
// XP2 pending 0x2433e90
c6::diplomacy::DiplomacySimpleEffect::~DiplomacySimpleEffect() {
    throw "TODO: reconstruct 0x2433e90";
}
// XP2 pending 0x2434220
c6::diplomacy::DiplomacySimpleEffect::~DiplomacySimpleEffect() {
    throw "TODO: reconstruct 0x2434220";
}
// XP2 pending 0x2367d70
const char * c6::diplomacy::DiplomacySimpleEffect::GetTypeName() {
    throw "TODO: reconstruct 0x2367d70";
}
// XP2 pending 0x2367d80
void c6::diplomacy::DiplomacySimpleEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2367d80";
}
// XP2 pending 0x235f870
void c6::diplomacy::DiplomacySimpleEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x235f870";
}
// XP2 pending 0x2434150
const char * c6::diplomacy::DiplomacySimpleEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2434150";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyThirdPartyEffects
// XP2 pending 0x2434240
c6::diplomacy::DiplomacyThirdPartyEffects::~DiplomacyThirdPartyEffects() {
    throw "TODO: reconstruct 0x2434240";
}
// XP2 pending 0x2368260
const char * c6::diplomacy::DiplomacyThirdPartyEffects::GetTypeName() {
    throw "TODO: reconstruct 0x2368260";
}
// XP2 pending 0x2368270
void c6::diplomacy::DiplomacyThirdPartyEffects::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2368270";
}
// XP2 pending 0x2369410
void c6::diplomacy::DiplomacyThirdPartyEffects::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2369410";
}
// XP2 pending 0x2368240
const char * c6::diplomacy::DiplomacyThirdPartyEffects::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2368240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyThirdPartyWarmonger
// XP2 pending 0x2438ab0
c6::diplomacy::DiplomacyThirdPartyWarmonger::~DiplomacyThirdPartyWarmonger() {
    throw "TODO: reconstruct 0x2438ab0";
}
// XP2 pending 0x23dc460
const char * c6::diplomacy::DiplomacyThirdPartyWarmonger::GetTypeName() {
    throw "TODO: reconstruct 0x23dc460";
}
// XP2 pending 0x23dc470
void c6::diplomacy::DiplomacyThirdPartyWarmonger::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23dc470";
}
// XP2 pending 0x23dc6c0
void c6::diplomacy::DiplomacyThirdPartyWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23dc6c0";
}
// XP2 pending 0x2438ad0
const char * c6::diplomacy::DiplomacyThirdPartyWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2438ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyTradeRelations
// XP2 pending 0x2436bb0
c6::diplomacy::DiplomacyTradeRelations::~DiplomacyTradeRelations() {
    throw "TODO: reconstruct 0x2436bb0";
}
// XP2 pending 0x23acfa0
const char * c6::diplomacy::DiplomacyTradeRelations::GetTypeName() {
    throw "TODO: reconstruct 0x23acfa0";
}
// XP2 pending 0x23acfb0
void c6::diplomacy::DiplomacyTradeRelations::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23acfb0";
}
// XP2 pending 0x2436bd0
const char * c6::diplomacy::DiplomacyTradeRelations::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    throw "TODO: reconstruct 0x2436bd0";
}
#endif // XP2 scaffold
