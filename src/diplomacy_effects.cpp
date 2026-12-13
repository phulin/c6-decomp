#include "c6/diplomacy_effects.hpp"

#include "c6/diplomacy_messages.hpp"
#include "c6/relations.hpp"
#include "c6/starting_grants.hpp"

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

} // namespace c6::diplomacy
