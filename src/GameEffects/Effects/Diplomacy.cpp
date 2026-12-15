#include "GameEffects/Effects/Diplomacy.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Player/Diplomacy.hpp"

#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Trade.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>

namespace Simulation::Diplomacy {

namespace {
Int Fixed(Int n) { return Int(Id(n) << 8); }
Int Multiply(Int a, Int b) { return Int(Id(a) * Id(b)); }
Int Negate(Int n) { return Int(0u - Id(n)); }
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365e90
DiplomacyBaseEffect::DiplomacyBaseEffect() = default;

// Linux XP2 RVA 0x2365ee0
bool DiplomacyBaseEffect::Initialize(const EffectParameters& parameters) {
    game_effects = &parameters.GameEffects;
    if (!parameters.Owner) return false;
    auto* player = parameters.Owner->QueryInterface<IPlayerInterface>();
    if (!player) return false;
    owner = player->EditPlayer();
    const ArgumentProcessor args(parameters);
    score_visibility = args.GetNumericValue("ScoreVisibility", 0) >> 8;
    reason_visibility = args.GetNumericValue("ReasonVisibility", 256) >> 8;
    initial_value = args.GetNumericValue("InitialValue", 0) >> 8;
    max_value = args.GetNumericValue("MaxValue", Simulation::Diplomacy::Fixed(initial_value)) >> 8;
    increment_turns = args.GetNumericValue("IncrementTurns", 0) >> 8;
    increment_value = args.GetNumericValue("IncrementValue", 256) >> 8;
    if (Simulation::Diplomacy::Multiply(Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(max_value) - Simulation::Diplomacy::Id(initial_value)), increment_value) < 0)
        increment_value = Simulation::Diplomacy::Negate(increment_value);
    reduction_turns = args.GetNumericValue("ReductionTurns", 0) >> 8;
    reduction_value = args.GetNumericValue("ReductionValue", 256) >> 8;
    if (Simulation::Diplomacy::Multiply(max_value, reduction_value) > 0) reduction_value = Simulation::Diplomacy::Negate(reduction_value);
    accumulates = args.GetBooleanValue("Accumulates", false);
    update_while_dead = args.GetBooleanValue("UpdateWhileDead", true);
    return DiplomacyBaseEffect_Initialize(parameters);
}

// Linux XP2 RVA 0x2366280
bool DiplomacyBaseEffect::DiplomacyBaseEffect_Initialize(const EffectParameters&) { return true; }

// Linux XP2 RVA 0x2366290
void DiplomacyBaseEffect::BeforeUpdate(Simulation::Diplomacy::Int id) { modifier = id; }

// Linux XP2 RVA 0x23662a0
void DiplomacyBaseEffect::AfterUpdate(Simulation::Diplomacy::Int) {}

// Linux XP2 RVA 0x2423570
const PlayerReference DiplomacyBaseEffect::GetOwner() const { return owner; }

// Linux XP2 RVA 0x23667f0
Instance& DiplomacyBaseEffect::GetGameEffects() { return *game_effects; }

Simulation::Diplomacy::DiplomacyEffectContext& DiplomacyBaseEffect::Context() const {
    if (!game_effects->diplomacy()) throw std::logic_error("unbound diplomacy game state");
    return *game_effects->diplomacy();
}

// Linux XP2 RVA 0x24236f0
void DiplomacyBaseEffect::SetMaxValue(Simulation::Diplomacy::Int value) { max_value = value; }

// Linux XP2 RVA 0x24239d0
Simulation::Diplomacy::Int DiplomacyBaseEffect::GetMaxValue() const { return max_value; }

// Linux XP2 RVA 0x2423700
void DiplomacyBaseEffect::SetInitialValue(Simulation::Diplomacy::Int value) { initial_value = value; }

// Linux XP2 RVA 0x2423710
void DiplomacyBaseEffect::SetIncrementValue(Simulation::Diplomacy::Int value) { increment_value = value; }

// Linux XP2 RVA 0x2423720
void DiplomacyBaseEffect::SetIncrementTurns(Simulation::Diplomacy::Int value) { increment_turns = value; }

// Linux XP2 RVA 0x235f5b0
void DiplomacyBaseEffect::SetModifierValue(Simulation::Diplomacy::Int value) {
    override_set = true;
    override_value = value;
}

// Linux XP2 RVA 0x235f7d0
Simulation::Diplomacy::Int DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes other) const {
    return GetOwner()->GetDiplomacy()->GetBlackboard().GetDiplomaticModifierFrom(int(other), -1, modifier) >> 8;
}

// Linux XP2 RVA 0x2366500
void DiplomacyBaseEffect::AccumulateExtraValue(int amount, GameCore::PlayerTypes other) {
    override_set = true;
    override_value = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(GetCurrentValue(other)) + Simulation::Diplomacy::Id(amount));
    if (Simulation::Diplomacy::Multiply(override_value, increment_value) < 0) increment_value = Simulation::Diplomacy::Negate(increment_value);
    if (Simulation::Diplomacy::Multiply(override_value, reduction_value) > 0) reduction_value = Simulation::Diplomacy::Negate(reduction_value);
}

// Linux XP2 RVA 0x23662b0
bool DiplomacyBaseEffect::Apply(const ModifierObjectReference& subject, int id) {
    auto* player = subject ? subject->QueryInterface<IPlayerInterface>() : nullptr;
    if (!player) return false;
    const auto* view = player->GetPlayer();
    if (!view || !view->game) return false;
    if (!view->game->turn_state(view->GetID()).IsAlive() && !update_while_dead) return true;
    auto* target = player->EditPlayer();
    return target && Apply(target, id);
}

// Linux XP2 RVA 0x2366320
bool DiplomacyBaseEffect::Remove(const ModifierObjectReference& subject, int id) {
    auto* player = subject ? subject->QueryInterface<IPlayerInterface>() : nullptr;
    if (!player) return false;
    const auto* view = player->GetPlayer();
    if (!view || !view->game) return false;
    if (!view->game->turn_state(view->GetID()).IsAlive() && !update_while_dead) return true;
    auto* target = player->EditPlayer();
    return target && Remove(target, id);
}

// Linux XP2 RVA 0x2366390
bool DiplomacyBaseEffect::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    // The accumulating path adds the current value here and again in the callee.
    if (accumulates && !override_set)
        AccumulateExtraValue(Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(initial_value) + Simulation::Diplomacy::Id(GetCurrentValue(GameCore::PlayerTypes(other)))), GameCore::PlayerTypes(other));
    const Simulation::Diplomacy::Int start = override_set ? override_value : initial_value;
    const Simulation::Diplomacy::Int limit = override_set ? override_value : max_value;
    if (start != GetCurrentValue(GameCore::PlayerTypes(other))) {
        const char* label = GetEffectNameTextKey(GameCore::PlayerTypes(other));
        GetOwner()->EditDiplomacy()->EditBlackboard().Activate(other, Simulation::Diplomacy::Id(id), Simulation::Diplomacy::Fixed(start), Simulation::Diplomacy::Fixed(limit), Simulation::Diplomacy::Fixed(increment_value),
                                             increment_turns, reduction_turns, Simulation::Diplomacy::Fixed(reduction_value),
                                             label ? label : "", score_visibility);
    }
    if (accumulates) Remove(object, id);
    override_value = 0;
    override_set = false;
    return true;
}

// Linux XP2 RVA 0x2366540
bool DiplomacyBaseEffect::Remove(const PlayerReference& object, int id) {
    const int other = object->GetID();
    GetOwner()->EditDiplomacy()->EditBlackboard().Deactivate(other, Simulation::Diplomacy::Id(id));
    return true;
}

// Linux XP2 RVA 0x2366700
bool DiplomacyBaseEffect::GetMetaDataValue(const std::string& key, ModifierObjectReference subject,
                                          int id, GameCore::FixedPoint& value) const {
    if (!subject || key != "DiplomaticValue") return false;
    const auto* player = subject->QueryInterface<IPlayerInterface>();
    if (!player) return false;
    const auto& board = GetOwner()->GetDiplomacy()->GetBlackboard();
    value = board.GetDiplomaticModifierFrom(int(player->GetPlayerId()), score_visibility, unsigned(id)) >> 8;
    return true;
}

// Linux XP2 RVA 0x23667e0
bool DiplomacyBaseEffect::GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const {
    return false;
}

// Linux XP2 RVA 0x2367cd0
DiplomacySimpleEffect::DiplomacySimpleEffect() = default;

// Linux XP2 RVA 0x2367d90
bool DiplomacySimpleEffect::DiplomacyBaseEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    diplomacy_key = args.GetStringValue("DiplomacyKey", "").c_str();
    has_message = !diplomacy_key.empty();
    throttle = args.GetNumericValue("MessageThrottle", 20 * 256) >> 8;
    threshold = args.GetNumericValue("MessageThreshold", 0) >> 8;
    reason = GameCore::Utilities::MakeHash(parameters.Definition->GetId().c_str());
    statement_key = args.GetStringValue("StatementKey", "").c_str();
    has_statement = !statement_key.empty();
    hidden_agenda = args.GetBooleanValue("HiddenAgenda", false);
    description = args.GetStringValue("SimpleModifierDescription", "").c_str();
    DiplomacySimpleEffect_Initialize(parameters);
    return true;
}

// Linux XP2 RVA 0x2368030
bool DiplomacySimpleEffect::DiplomacySimpleEffect_Initialize(const EffectParameters&) { return true; }

// Linux XP2 RVA 0x2368040
void DiplomacySimpleEffect::AttachModifier(Simulation::Diplomacy::Int) {}

// Linux XP2 RVA 0x2368050
void DiplomacySimpleEffect::DetachModifier(Simulation::Diplomacy::Int) {}

// Linux XP2 RVA 0x24237f0
Simulation::Diplomacy::Int DiplomacySimpleEffect::GetMessageThrottleTurns() const { return throttle; }

// Linux XP2 RVA 0x2368060
bool DiplomacySimpleEffect::CanSendStatement(GameCore::PlayerTypes target, int id) {
    const int other = int(target);
    const auto& sender = *GetOwner()->GetDiplomacy();
    const Simulation::Diplomacy::Id last = sender.GetBlackboard().GetUnsigned(Simulation::Diplomacy::Id(id), message_sent_turn, other);
    const auto& participant = sender.manager->players.at(sender.player);
    if (!participant.ai || !participant.alive || !sender.HasMet(other, Context().relations)) return false;
    if (last && Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(Context().turn) - last) <= throttle) return false;
    const Simulation::Diplomacy::Int value = GetCurrentValue(GameCore::PlayerTypes(other));
    return (threshold >= 0 && value > threshold) || (threshold <= 0 && value < threshold);
}

// Linux XP2 RVA 0x235f5c0
bool DiplomacySimpleEffect::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int turn = Context().turn;
    const Simulation::Diplomacy::Int previous = GetCurrentValue(GameCore::PlayerTypes(other));
    DiplomacyBaseEffect::Apply(object, id);
    if (!CanSendStatement(GameCore::PlayerTypes(other), id) || Context().unserializing || Context().generating ||
        (!has_statement && !has_message)) return true;
    const Simulation::Diplomacy::Int current = GetCurrentValue(GameCore::PlayerTypes(other));
    if (previous == current) return true;
    auto& sender = *GetOwner()->EditDiplomacy();
    if (current >= 0 && current > previous) {
        if (has_statement) sender.SendKudoTo(other, reason, hidden_agenda);
    } else if (current < 0 && current < previous) {
        if (has_statement) sender.SendWarningTo(other, reason, hidden_agenda);
        else {
            const Simulation::Diplomacy::Id warning = GameCore::Utilities::MakeHash(diplomacy_key.c_str());
            if (sender.HasFavorFor(warning))
                sender.manager->RequestSession(GameCore::Diplomacy::Statement::Warning::Create(warning, sender.player, other, nullptr));
        }
    }
    sender.EditBlackboard().SetUnsigned(Simulation::Diplomacy::Id(id), message_sent_turn, other, Simulation::Diplomacy::Id(turn));
    return true;
}

// Linux XP2 RVA 0x235fda0
bool DiplomacySimpleEffect::Remove(const PlayerReference& object, int id) {
    DiplomacyBaseEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x2368150
bool DiplomacySimpleEffect::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24dc550
DiplomacyBrokenPromise::DiplomacyBrokenPromise() = default;

// Linux XP2 RVA 0x2366820
bool DiplomacyBrokenPromise::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerTransgression", -6 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23668b0
bool DiplomacyBrokenPromise::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetBlackboard().GetBrokenPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Simulation::Diplomacy::Multiply(count, amount), GameCore::PlayerTypes(other));
        GetOwner()->EditDiplomacy()->EditBlackboard().ResetBrokenPromisesOn(other);
        DiplomacySimpleEffect::Apply(object, id);
        Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x2366970
bool DiplomacyBrokenPromise::Remove(const PlayerReference& object, int id) {
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x2366980
bool DiplomacyBrokenPromise::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24de230
DiplomacyKeptPromise::DiplomacyKeptPromise() = default;

// Linux XP2 RVA 0x2367370
bool DiplomacyKeptPromise::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerKeptPromise", 4 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x2367400
bool DiplomacyKeptPromise::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetBlackboard().GetKeptPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Simulation::Diplomacy::Multiply(count, amount), GameCore::PlayerTypes(other));
        GetOwner()->EditDiplomacy()->EditBlackboard().ChangeKeptPromisesOn(other, -count);
        DiplomacySimpleEffect::Apply(object, id);
        DiplomacySimpleEffect::Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x23674c0
bool DiplomacyKeptPromise::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x23674d0
bool DiplomacyKeptPromise::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24de7f0
DiplomacyNoPromise::DiplomacyNoPromise() = default;

// Linux XP2 RVA 0x2367550
bool DiplomacyNoPromise::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerTransgression", -3 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23675e0
bool DiplomacyNoPromise::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetBlackboard().GetNoPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Simulation::Diplomacy::Multiply(count, amount), GameCore::PlayerTypes(other));
        GetOwner()->EditDiplomacy()->EditBlackboard().ChangeNoPromisesOn(other, -count);
        DiplomacySimpleEffect::Apply(object, id);
        DiplomacySimpleEffect::Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x23676a0
bool DiplomacyNoPromise::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x23676b0
bool DiplomacyNoPromise::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259cc50
DiplomacyBrokenPledge::DiplomacyBrokenPledge() = default;

// Linux XP2 RVA 0x23ac790
bool DiplomacyBrokenPledge::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerTransgression", -6 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ac820
bool DiplomacyBrokenPledge::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetBlackboard().GetBrokenPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Simulation::Diplomacy::Multiply(count, amount), GameCore::PlayerTypes(other));
        GetOwner()->EditDiplomacy()->EditBlackboard().ResetBrokenPledgesOn(other);
        DiplomacySimpleEffect::Apply(object, id);
        Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x23ac8e0
bool DiplomacyBrokenPledge::Remove(const PlayerReference& object, int id) {
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x23ac8f0
bool DiplomacyBrokenPledge::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259d210
DiplomacyKeptPledge::DiplomacyKeptPledge() = default;

// Linux XP2 RVA 0x23ac970
bool DiplomacyKeptPledge::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerKeptPledge", 4 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23aca00
bool DiplomacyKeptPledge::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetBlackboard().GetKeptPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Simulation::Diplomacy::Multiply(count, amount), GameCore::PlayerTypes(other));
        GetOwner()->EditDiplomacy()->EditBlackboard().ChangeKeptPledgesOn(other, -count);
        DiplomacySimpleEffect::Apply(object, id);
        DiplomacySimpleEffect::Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x23acac0
bool DiplomacyKeptPledge::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x23acad0
bool DiplomacyKeptPledge::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259d7d0
DiplomacyNoPledge::DiplomacyNoPledge() = default;

// Linux XP2 RVA 0x23acb50
bool DiplomacyNoPledge::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerTransgression", -3 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23acbe0
bool DiplomacyNoPledge::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetBlackboard().GetNoPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(Simulation::Diplomacy::Multiply(count, amount), GameCore::PlayerTypes(other));
        GetOwner()->EditDiplomacy()->EditBlackboard().ChangeNoPledgesOn(other, -count);
        DiplomacySimpleEffect::Apply(object, id);
        DiplomacySimpleEffect::Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x23acca0
bool DiplomacyNoPledge::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x23accb0
bool DiplomacyNoPledge::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

namespace {
constexpr Id archaeology = 0x1347b09f, espionage = 0xc298a89c, settled_cities = 0xfadf5055;

Int ProductQ8(Int a, Int b) { return Int((std::int64_t{a} * b) >> 8); }

template<class Effect>
bool CanReportIncursion(const Effect& effect, Int other, Int id, bool skip_start) {
    const auto& owner = *effect.GetOwner()->GetDiplomacy();
    const Id last = owner.GetBlackboard().GetUnsigned(Id(id), Effect::message_sent_turn, other);
    if (!owner.manager->players.at(owner.player).ai || !owner.HasMet(other, effect.Context().relations))
        return false;
    const Int turn = effect.Context().turn;
    if (skip_start && turn == effect.Context().start_turn) return false;
    if (last && Int(Id(turn) - last) <= effect.GetMessageThrottleTurns()) return false;
    return effect.HasNewIncursions(other, last);
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24dbf90
DiplomacyArchaeology::DiplomacyArchaeology() = default;

// Linux XP2 RVA 0x2365c00
bool DiplomacyArchaeology::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerTransgression", -5 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x2365c90
bool DiplomacyArchaeology::HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const {
    return GetOwner()->GetDiplomacy()->GetIncursionsSince(other, Simulation::Diplomacy::archaeology, Simulation::Diplomacy::Int(since)) > 0;
}

// Linux XP2 RVA 0x2365ce0
bool DiplomacyArchaeology::CanSendStatement(GameCore::PlayerTypes target, int id) {
    const int other = int(target);
    return Simulation::Diplomacy::CanReportIncursion(*this, other, id, false);
}

// Linux XP2 RVA 0x2365da0
bool DiplomacyArchaeology::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetIncursionsSince(other, Simulation::Diplomacy::archaeology, 0);
    if (count > 0) SetModifierValue(Simulation::Diplomacy::Multiply(count, amount));
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x2365e20
bool DiplomacyArchaeology::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x2365e30
bool DiplomacyArchaeology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24dd0d0
DiplomacyEspionage::DiplomacyEspionage() = default;

// Linux XP2 RVA 0x2366c10
bool DiplomacyEspionage::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    amount = args.GetNumericValue("ModifierPerTransgression", -5 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x2366ca0
bool DiplomacyEspionage::HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const {
    return GetOwner()->GetDiplomacy()->GetIncursionsSince(other, Simulation::Diplomacy::espionage, Simulation::Diplomacy::Int(since)) > 0;
}

// Linux XP2 RVA 0x2366cf0
bool DiplomacyEspionage::CanSendStatement(GameCore::PlayerTypes target, int id) {
    const int other = int(target);
    return Simulation::Diplomacy::CanReportIncursion(*this, other, id, false);
}

// Linux XP2 RVA 0x2366db0
bool DiplomacyEspionage::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    if (GetOwner()->GetDiplomacy()->GetIncursionsSince(other, Simulation::Diplomacy::espionage, 0) > 0) {
        AccumulateExtraValue(amount, GameCore::PlayerTypes(other));
        DiplomacySimpleEffect::Apply(object, id);
        DiplomacySimpleEffect::Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x2366e40
bool DiplomacyEspionage::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x2366e50
bool DiplomacyEspionage::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24dd6a0
DiplomacyForceIncursion::DiplomacyForceIncursion() = default;

// Linux XP2 RVA 0x2366ed0
bool DiplomacyForceIncursion::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int low = Context().first_threshold_q8(GetOwner()->GetID());
    const Simulation::Diplomacy::Int high = Context().second_threshold_q8(GetOwner()->GetID());
    const Simulation::Diplomacy::Int value = Simulation::Diplomacy::Fixed(Context().regional_strength(GetOwner()->GetID(), other));
    Simulation::Diplomacy::Int score = 0;
    if (value >= Simulation::Diplomacy::ProductQ8(128, low)) {
        if (value < low) score = -1;
        else if (value < high) score = -2;
        else score = value < Simulation::Diplomacy::ProductQ8(512, high) ? -3 : -4;
    }
    SetModifierValue(score);
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x2367030
bool DiplomacyForceIncursion::Remove(const PlayerReference& object, int id) {
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x2367040
bool DiplomacyForceIncursion::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24ddc70
DiplomacyGovernments::DiplomacyGovernments() = default;

// Linux XP2 RVA 0x23670c0
bool DiplomacyGovernments::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const auto& a = Context().governments.at(GetOwner()->GetID());
    const auto& b = Context().governments.at(other);
    const Simulation::Diplomacy::Int first = a.policies.current, second = b.policies.current;
    Simulation::Diplomacy::Int value = 0;
    if (first != -1 && second != -1) {
        const auto& rules = *Context().government_rules;
        const auto intolerance = [&](const Simulation::Diplomacy::DiplomacyGovernment& side, Simulation::Diplomacy::Int own, Simulation::Diplomacy::Int opposite) {
            const Simulation::Diplomacy::Int base = rules.governments.at(own).GetOtherGovernmentIntolerance();
            const Simulation::Diplomacy::Int scaled = Simulation::Diplomacy::ProductQ8(Simulation::Diplomacy::Fixed(base), side.culture.GetOtherGovernmentIntoleranceMultiplier()) >> 8;
            if (own == opposite) return Simulation::Diplomacy::Id(scaled);
            return Simulation::Diplomacy::Id(scaled) + Simulation::Diplomacy::Id(side.culture.GetOtherGovernmentIntoleranceModifier(rules, own, opposite));
        };
        const Simulation::Diplomacy::Id left = intolerance(a, first, second);
        const Simulation::Diplomacy::Id total = left + intolerance(b, second, first);
        value = first == second ? Simulation::Diplomacy::Int(0u - total) / 2 : Simulation::Diplomacy::Int(total);
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x23672f0
bool DiplomacyGovernments::Remove(const PlayerReference& object, int id) {
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x24dedb0
DiplomacyOneSidedTrades::DiplomacyOneSidedTrades() = default;

// Linux XP2 RVA 0x2367730
bool DiplomacyOneSidedTrades::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    trade_per_point = Simulation::Diplomacy::Id(args.GetNumericValue("TradeValuePerModifierPoint", 10 * 256) >> 8);
    return true;
}

// Linux XP2 RVA 0x23677c0
bool DiplomacyOneSidedTrades::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const auto& subject = Context().relations.player(other);
    const Simulation::Diplomacy::Int value = subject.GetBlackboard().GetOneSidedTradeValueTo(GetOwner()->GetID());
    if (value > 0 && trade_per_point) {
        const Simulation::Diplomacy::Int previous = GetOwner()->GetDiplomacy()->GetBlackboard().GetDiplomaticModifierFrom(other, -1, Simulation::Diplomacy::Id(id)) >> 8;
        SetModifierValue(std::min(Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(GetMaxValue()) - Simulation::Diplomacy::Id(previous)), Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(value) / trade_per_point)));
        DiplomacySimpleEffect::Apply(object, id);
        DiplomacySimpleEffect::Remove(object, id);
    }
    return true;
}

// Linux XP2 RVA 0x23678b0
bool DiplomacyOneSidedTrades::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x23678c0
bool DiplomacyOneSidedTrades::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24df380
DiplomacySettledCities::DiplomacySettledCities() = default;

// Linux XP2 RVA 0x2367940
bool DiplomacySettledCities::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    penalty = args.GetNumericValue("Penalty", 3 * 256) >> 8;
    include_capital = args.GetBooleanValue("IncludeCapital", false);
    const Simulation::Diplomacy::Int distance = args.GetNumericValue("Range", 8 * 256) >> 8;
    range = distance < 0 ? -distance : distance;
    return true;
}

// Linux XP2 RVA 0x2367a50
bool DiplomacySettledCities::HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const {
    return GetOwner()->GetDiplomacy()->GetIncursionsSince(other, Simulation::Diplomacy::settled_cities, Simulation::Diplomacy::Int(since)) > 0;
}

// Linux XP2 RVA 0x2367aa0
bool DiplomacySettledCities::CanSendStatement(GameCore::PlayerTypes target, int id) {
    const int other = int(target);
    return Simulation::Diplomacy::CanReportIncursion(*this, other, id, true);
}

// Linux XP2 RVA 0x2367b80
bool DiplomacySettledCities::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int count = GetOwner()->GetDiplomacy()->GetIncursionsSince(other, Simulation::Diplomacy::settled_cities, 0);
    SetModifierValue(count > 0 ? Simulation::Diplomacy::Multiply(-count, penalty) : 0);
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x2367c00
bool DiplomacySettledCities::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x2367c10
bool DiplomacySettledCities::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

namespace {
enum class Incident { war, denouncement, friendship, alliance };

Int FadedAmount(const GameEffects::Effects::DiplomacyThirdPartyEffects& effect, Int turn) {
    const Int age = std::max(0, Int(Id(effect.Context().turn) - Id(turn)));
    const Int remaining = effect.turns - std::min(effect.turns, age);
    if (!effect.turns) throw std::domain_error("zero diplomacy incident duration");
    const Int fraction = Int((std::int64_t{Fixed(remaining)} * 256) / Fixed(effect.turns));
    const Int value = ProductQ8(fraction, Fixed(effect.amount));
    return (value >> 8) + (value >= 0 && (value & 255));
}

Int Incidents(const GameEffects::Effects::DiplomacyThirdPartyEffects& effect, Int first, Int second, bool friendly, Incident kind) {
    const auto& game = effect.Context().relations;
    const auto& observer = game.player(first);
    const auto& subject = game.player(second);
    Id total = 0;
    for (Int third : effect.GetOwner()->GetDiplomacy()->alive_majors) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24dfed0
DiplomacyThirdPartyEffects::DiplomacyThirdPartyEffects() = default;

// Linux XP2 RVA 0x2368160
DiplomacyThirdPartyEffects::Type DiplomacyThirdPartyEffects::ConvertTPETNameToEnum(const char* name) const {
    static constexpr const char* names[] = {
        "DeclaredSurpriseWarOnFriend", "DenoucedFriend", "DeclaredFriendshipWithFriend", "AlliedWithFriend",
        "DeclaredSurpriseWarOnEnemy", "DenouncedEnemy", "DeclaredFriendshipWithEnemy", "AlliedWithEnemy"
    };
    for (Simulation::Diplomacy::Int i = 0; i < 8; ++i)
        if (!std::strcmp(name, names[i])) return Type(i + 1);
    return Type::none;
}

// Linux XP2 RVA 0x2368280
bool DiplomacyThirdPartyEffects::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    type = ConvertTPETNameToEnum(args.GetStringValue("EffectType", "NONE").c_str());
    max_magnitude = args.GetNumericValue("MaxEffectMagnitude", 10 * 256) >> 8;
    amount = args.GetNumericValue("AmountPerIncident", 5 * 256) >> 8;
    turns = args.GetNumericValue("TurnsForIncidentToFadeOut", 30 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x2368400
bool DiplomacyThirdPartyEffects::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int first = GetOwner()->GetID();
    Simulation::Diplomacy::Int value = 0;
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
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x23684f0
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateDeclaredSurpriseWarOnFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, true, Simulation::Diplomacy::Incident::war);
}

// Linux XP2 RVA 0x2368710
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateDenoucedFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, true, Simulation::Diplomacy::Incident::denouncement);
}

// Linux XP2 RVA 0x23688d0
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateDeclaredFriendshipWithFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, true, Simulation::Diplomacy::Incident::friendship);
}

// Linux XP2 RVA 0x2368aa0
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateAlliedWithFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, true, Simulation::Diplomacy::Incident::alliance);
}

// Linux XP2 RVA 0x2368c70
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateDeclaredSurpriseWarOnEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, false, Simulation::Diplomacy::Incident::war);
}

// Linux XP2 RVA 0x2368e90
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateDenouncedEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, false, Simulation::Diplomacy::Incident::denouncement);
}

// Linux XP2 RVA 0x2369050
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateDeclaredFriendshipWithEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, false, Simulation::Diplomacy::Incident::friendship);
}

// Linux XP2 RVA 0x2369220
Simulation::Diplomacy::Int DiplomacyThirdPartyEffects::CalculateAlliedWithEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    return Simulation::Diplomacy::Incidents(*this, first, second, false, Simulation::Diplomacy::Incident::alliance);
}

// Linux XP2 RVA 0x23693f0
bool DiplomacyThirdPartyEffects::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x2369400
bool DiplomacyThirdPartyEffects::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259dd90
DiplomacyRandomEffect::DiplomacyRandomEffect() = default;

// Linux XP2 RVA 0x23acd30
bool DiplomacyRandomEffect::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    range = args.GetNumericValue("RandomRange", 3 * 256) >> 8;
    difficulty_offset = args.GetNumericValue("DifficultyOffset", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ace00
bool DiplomacyRandomEffect::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    auto& set = GetOwner()->EditDiplomacy()->EditBlackboard().GetBool(Simulation::Diplomacy::Id(id), relationship_set, other);
    if (!set) {
        set = true;
        const float roll = float(GetOwner()->GetDiplomacy()->GetBlackboard().GetFirstImpression(other)) * 0.01f;
        const Simulation::Diplomacy::Int fraction = Simulation::Diplomacy::Int(std::floor(roll * 256.0f));
        const Simulation::Diplomacy::Int scaled = Simulation::Diplomacy::ProductQ8(fraction, Simulation::Diplomacy::Fixed(2 * range + 1));
        Simulation::Diplomacy::Int value = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(scaled) - Simulation::Diplomacy::Id(Simulation::Diplomacy::Fixed(range))) >> 8;
        if (!GetOwner()->GetDiplomacy()->manager->players.at(other).ai) value = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(value) + Simulation::Diplomacy::Id(difficulty_offset));
        SetModifierValue(value);
    }
    DiplomacySimpleEffect::Apply(object, id);
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x23acf30
bool DiplomacyRandomEffect::Remove(const PlayerReference&, int) { return true; }

// Linux XP2 RVA 0x23acf40
bool DiplomacyRandomEffect::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x259e360
DiplomacyTradeRelations::DiplomacyTradeRelations() = default;

// Linux XP2 RVA 0x23acfc0
bool DiplomacyTradeRelations::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    bonus = args.GetNumericValue("TradeBonus", 2 * 256) >> 8;
    penalty = args.GetNumericValue("NoTradePenalty", 0) >> 8;
    per_route = args.GetBooleanValue("BonusPerRoute", false);
    only_inbound = args.GetBooleanValue("OnlyInboundTrade", false);
    return true;
}

// Linux XP2 RVA 0x23ad0f0
bool DiplomacyTradeRelations::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const auto& trade = *Context().relations.trade;
    const Simulation::Diplomacy::Int first = GetOwner()->GetID();
    const Simulation::Diplomacy::Int out = Simulation::Diplomacy::CountOutgoingRoutesTo(trade, first, other);
    const Simulation::Diplomacy::Int in = Simulation::Diplomacy::CountOutgoingRoutesTo(trade, other, first);
    Simulation::Diplomacy::Id value = in > 0 ? Simulation::Diplomacy::Id(Simulation::Diplomacy::Multiply(per_route ? in : 1, bonus)) : 0;
    if (!only_inbound && out > 0 && (per_route || !in))
        value += Simulation::Diplomacy::Id(Simulation::Diplomacy::Multiply(per_route ? out : 1, bonus));
    const bool waiting = HasTraderWaitingToRenew(other, first);
    const Simulation::Diplomacy::Int routes = trade.CountOutgoingRoutes(other);
    if ((only_inbound ? routes > 0 && !in : !out && !in) && !waiting) value -= Simulation::Diplomacy::Id(penalty);
    SetModifierValue(Simulation::Diplomacy::Int(value));
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x23ad280
bool DiplomacyTradeRelations::HasTraderWaitingToRenew(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    const auto* game = Context().relations.trade;
    return game->players.at(first).AnyUnit([&](const GameCore::Unit::Trade& unit) {
        return unit.type_hash == 0xe2be9ece /* UNIT_TRADER */ && !unit.IsOnActiveRoute(game) &&
            unit.GetLastDestinationTradeCity().owner == second;
    });
}

// Linux XP2 RVA 0x23ad380
bool DiplomacyTradeRelations::Remove(const PlayerReference& object, int id) {
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x23ad390
bool DiplomacyTradeRelations::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x261c410
DiplomacyNewWarmonger::DiplomacyNewWarmonger() = default;

// Linux XP2 RVA 0x23dc190
bool DiplomacyNewWarmonger::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    lower_limit = args.GetNumericValue("LowerLimit", -60 * 256) >> 8;
    percent = args.GetNumericValue("PercentOfGrievances", 10 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23dc260
bool DiplomacyNewWarmonger::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int grievances = GetOwner()->GetDiplomacy()->GetGrievancesFromPlayer(other, Context().relations);
    SetModifierValue(grievances > 0 ? std::max(lower_limit, Simulation::Diplomacy::Multiply(grievances, percent) / -100) : 0);
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x23dc2e0
bool DiplomacyNewWarmonger::Remove(const PlayerReference& object, int id) {
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x23dc2f0
bool DiplomacyNewWarmonger::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x261cfa0
DiplomacyThirdPartyWarmonger::DiplomacyThirdPartyWarmonger() = default;

// Linux XP2 RVA 0x23dc480
bool DiplomacyThirdPartyWarmonger::DiplomacySimpleEffect_Initialize(const EffectParameters& parameters) {
    const ArgumentProcessor args(parameters);
    lower_limit = args.GetNumericValue("LowerLimit", -40 * 256) >> 8;
    percent = args.GetNumericValue("PercentOfGrievancesDelta", 30 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23dc550
bool DiplomacyThirdPartyWarmonger::Apply(const PlayerReference& object, int id) {
    const int other = object->GetID();
    const Simulation::Diplomacy::Int first = GetOwner()->GetID();
    const Simulation::Diplomacy::Int ours = GetTotalGrievancesAgainst(first, other);
    const Simulation::Diplomacy::Int theirs = GetTotalGrievancesAgainst(other, first);
    const Simulation::Diplomacy::Int delta = Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(ours) - Simulation::Diplomacy::Id(theirs));
    SetModifierValue(delta < 0 ? std::max(lower_limit, Simulation::Diplomacy::Multiply(delta, percent) / 100) : 0);
    DiplomacySimpleEffect::Apply(object, id);
    return true;
}

// Linux XP2 RVA 0x23dc600
Simulation::Diplomacy::Int DiplomacyThirdPartyWarmonger::GetTotalGrievancesAgainst(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const {
    const auto& game = Context().relations;
    Simulation::Diplomacy::Id result = 0;
    for (Simulation::Diplomacy::Int third : GetOwner()->GetDiplomacy()->alive_majors)
        if (third != first && third != second)
            result += Simulation::Diplomacy::Id(game.player(third).GetGrievancesFromPlayer(first, game));
    return std::max(0, Simulation::Diplomacy::Int(result));
}

// Linux XP2 RVA 0x23dc6a0
bool DiplomacyThirdPartyWarmonger::Remove(const PlayerReference& object, int id) {
    DiplomacySimpleEffect::Remove(object, id);
    return true;
}

// Linux XP2 RVA 0x23dc6b0
bool DiplomacyThirdPartyWarmonger::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2365be0
const char* DiplomacyArchaeology::GetTypeName() { return "EFFECT_DIPLOMACY_ARCHAEOLOGY"; }

// Linux XP2 RVA 0x2365bf0
void DiplomacyArchaeology::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2365e40
void DiplomacyArchaeology::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2365e40);
}

// Linux XP2 RVA 0x2434040
const char* DiplomacyArchaeology::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHAEOLOGY";
}

// XP2 pending 0x2366580
void DiplomacyBaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2366580);
}

// Linux XP2 RVA 0x23ac770
const char* DiplomacyBrokenPledge::GetTypeName() { return "EFFECT_DIPLOMACY_BROKEN_PLEDGE"; }

// Linux XP2 RVA 0x23ac780
void DiplomacyBrokenPledge::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23ac900
void DiplomacyBrokenPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23ac900);
}

// Linux XP2 RVA 0x2436b10
const char* DiplomacyBrokenPledge::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BROKEN_PLEDGE";
}

// Linux XP2 RVA 0x2366800
const char* DiplomacyBrokenPromise::GetTypeName() { return "EFFECT_DIPLOMACY_BROKEN_PROMISE"; }

// Linux XP2 RVA 0x2366810
void DiplomacyBrokenPromise::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2366990
void DiplomacyBrokenPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2366990);
}

// Linux XP2 RVA 0x2434090
const char* DiplomacyBrokenPromise::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BROKEN_PROMISE";
}

// Linux XP2 RVA 0x2366bf0
const char* DiplomacyEspionage::GetTypeName() { return "EFFECT_DIPLOMACY_ESPIONAGE"; }

// Linux XP2 RVA 0x2366c00
void DiplomacyEspionage::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2366e60
void DiplomacyEspionage::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2366e60);
}

// Linux XP2 RVA 0x24340f0
const char* DiplomacyEspionage::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ESPIONAGE";
}

// Linux XP2 RVA 0x2366eb0
const char* DiplomacyForceIncursion::GetTypeName() { return "EFFECT_DIPLOMACY_FORCE_INCURSION"; }

// Linux XP2 RVA 0x2366ec0
void DiplomacyForceIncursion::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2367050
void DiplomacyForceIncursion::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2367050);
}

// Linux XP2 RVA 0x2434120
const char* DiplomacyForceIncursion::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_INCURSION";
}

// Linux XP2 RVA 0x23670a0
const char* DiplomacyGovernments::GetTypeName() { return "EFFECT_DIPLOMACY_GOVERNMENTS"; }

// Linux XP2 RVA 0x23670b0
void DiplomacyGovernments::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2367300
void DiplomacyGovernments::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2367300);
}

// Linux XP2 RVA 0x23ac950
const char* DiplomacyKeptPledge::GetTypeName() { return "EFFECT_DIPLOMACY_KEPT_PLEDGE"; }

// Linux XP2 RVA 0x23ac960
void DiplomacyKeptPledge::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23acae0
void DiplomacyKeptPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23acae0);
}

// Linux XP2 RVA 0x2436b40
const char* DiplomacyKeptPledge::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KEPT_PLEDGE";
}

// Linux XP2 RVA 0x2367350
const char* DiplomacyKeptPromise::GetTypeName() { return "EFFECT_DIPLOMACY_KEPT_PROMISE"; }

// Linux XP2 RVA 0x2367360
void DiplomacyKeptPromise::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23674e0
void DiplomacyKeptPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23674e0);
}

// Linux XP2 RVA 0x2434180
const char* DiplomacyKeptPromise::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KEPT_PROMISE";
}

// Linux XP2 RVA 0x23dc170
const char* DiplomacyNewWarmonger::GetTypeName() { return "EFFECT_DIPLOMACY_NEW_WARMONGER"; }

// Linux XP2 RVA 0x23dc180
void DiplomacyNewWarmonger::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23dc300
void DiplomacyNewWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23dc300);
}

// Linux XP2 RVA 0x2438a70
const char* DiplomacyNewWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_GRIEVANCES";
}

// Linux XP2 RVA 0x23acb30
const char* DiplomacyNoPledge::GetTypeName() { return "EFFECT_DIPLOMACY_NO_PLEDGE"; }

// Linux XP2 RVA 0x23acb40
void DiplomacyNoPledge::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23accc0
void DiplomacyNoPledge::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23accc0);
}

// Linux XP2 RVA 0x2436b70
const char* DiplomacyNoPledge::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_NO_PLEDGE";
}

// Linux XP2 RVA 0x2367530
const char* DiplomacyNoPromise::GetTypeName() { return "EFFECT_DIPLOMACY_NO_PROMISE"; }

// Linux XP2 RVA 0x2367540
void DiplomacyNoPromise::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23676c0
void DiplomacyNoPromise::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23676c0);
}

// Linux XP2 RVA 0x24341b0
const char* DiplomacyNoPromise::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_NO_PROMISE";
}

// Linux XP2 RVA 0x2367710
const char* DiplomacyOneSidedTrades::GetTypeName() { return "EFFECT_DIPLOMACY_ONE_SIDED_TRADES"; }

// Linux XP2 RVA 0x2367720
void DiplomacyOneSidedTrades::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23678d0
void DiplomacyOneSidedTrades::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23678d0);
}

// Linux XP2 RVA 0x24341e0
const char* DiplomacyOneSidedTrades::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ONE_SIDED_TRADES";
}

// Linux XP2 RVA 0x23acd10
const char* DiplomacyRandomEffect::GetTypeName() { return "EFFECT_DIPLOMACY_RANDOM"; }

// Linux XP2 RVA 0x23acd20
void DiplomacyRandomEffect::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23acf50
void DiplomacyRandomEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23acf50);
}

// Linux XP2 RVA 0x2436ba0
const char* DiplomacyRandomEffect::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_RANDOM";
}

// Linux XP2 RVA 0x2367920
const char* DiplomacySettledCities::GetTypeName() { return "EFFECT_DIPLOMACY_SETTLED_CITIES"; }

// Linux XP2 RVA 0x2367930
void DiplomacySettledCities::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2367c20
void DiplomacySettledCities::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2367c20);
}

// Linux XP2 RVA 0x2434210
const char* DiplomacySettledCities::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SETTLED_CITIES";
}

// XP2 pending 0x235f870
void DiplomacySimpleEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x235f870);
}

// Linux XP2 RVA 0x2367d70
const char* DiplomacySimpleEffect::GetTypeName() { return "EFFECT_DIPLOMACY_SIMPLE_EFFECT"; }

// Linux XP2 RVA 0x2367d80
void DiplomacySimpleEffect::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2434150
const char* DiplomacySimpleEffect::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return description.c_str();
}

// Linux XP2 RVA 0x2368240
const char* DiplomacyThirdPartyEffects::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    static constexpr const char* keys[] = {
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDHIP_With_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_ENEMY",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_ENEMY",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDSHIP_WITH_ENEMY",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_ENEMY",
    };
    const auto index = unsigned(type) - 1;
    return index < std::size(keys) ? keys[index] : nullptr;
}

// Linux XP2 RVA 0x2368260
const char* DiplomacyThirdPartyEffects::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_EFFECTS"; }

// Linux XP2 RVA 0x2368270
void DiplomacyThirdPartyEffects::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2369410
void DiplomacyThirdPartyEffects::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x2369410);
}

// Linux XP2 RVA 0x23dc460
const char* DiplomacyThirdPartyWarmonger::GetTypeName() { return "EFFECT_DIPLOMACY_THIRD_PARTY_WARMONGER"; }

// Linux XP2 RVA 0x23dc470
void DiplomacyThirdPartyWarmonger::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23dc6c0
void DiplomacyThirdPartyWarmonger::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    ::xp2::unimplemented(0x23dc6c0);
}

// Linux XP2 RVA 0x2438ad0
const char* DiplomacyThirdPartyWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_THIRD_PARTY_WARMONGER";
}

// Linux XP2 RVA 0x23acfa0
const char* DiplomacyTradeRelations::GetTypeName() { return "EFFECT_DIPLOMACY_TRADE_RELATIONS"; }

// Linux XP2 RVA 0x23acfb0
void DiplomacyTradeRelations::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2436bd0
const char* DiplomacyTradeRelations::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRADE_RELATIONS";
}

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {
namespace {

void parse_source(std::string_view name, Int& source) {
    static constexpr std::string_view names[] = {
        "LIBERATION", "WAR_DECLARATION_INITIATED", "WAR_DECLARATION_RECEIVED", "SURPRISE_WAR_INITIATED",
        "LIBERATION_WAR_INITIATED", "TERRITORIAL_EXPANSION_WAR_INITIATED", "CITY_CAPTURED",
        "PROTECTORATE_WAR_INITIATED"
    };
    for (Int i = 0; i < 8; ++i) if (name == names[i]) source = i + 1;
}

} // namespace
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343be0
bool AddDiploVisibility::Initialize(Simulation::Diplomacy::Int amount_q8, Simulation::Diplomacy::Int source_index, const char* source_type) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    source = source_index;
    origin = Simulation::Diplomacy::NameToDiplomaticSourceType(GameCore::Utilities::MakeHash(source_type));
    return true;
}

// Linux XP2 RVA 0x2343d10
bool AddDiploVisibility::Apply(GameCore::Player::Diplomacy& p, const Simulation::Contact::Manager& contacts) const {
    p.AddDynamicVisibility(amount, source, origin);
    p.RecheckVisibilityOnAll(contacts);
    return true;
}

// Linux XP2 RVA 0x2343d50
bool AddDiploVisibility::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x2343d60
bool AddDiploVisibility::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a0b60
bool AddDiploCombatModifier::Initialize(std::string_view name, Simulation::Diplomacy::Int turns_q8, Simulation::Diplomacy::Int amount_q8, bool only) {
    Simulation::Diplomacy::parse_source(name, source);
    turns = Simulation::PlayerEffects::AsInt(turns_q8);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    religious = only;
    return true;
}

// Linux XP2 RVA 0x23a0e00
bool AddDiploCombatModifier::Apply(GameCore::Player::Diplomacy& p) const {
    p.AddDiplomaticCombatModifier(source, turns, amount, religious);
    return true;
}

// Linux XP2 RVA 0x23a0e30
bool AddDiploCombatModifier::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x23a0e40
bool AddDiploCombatModifier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a0e70
bool AddDiploMovementModifier::Initialize(std::string_view name, Simulation::Diplomacy::Int turns_q8, Simulation::Diplomacy::Int amount_q8) {
    Simulation::Diplomacy::parse_source(name, source);
    turns = Simulation::PlayerEffects::AsInt(turns_q8);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a10e0
bool AddDiploMovementModifier::Apply(GameCore::Player::Diplomacy& p) const {
    p.AddDiplomaticMovementModifier(source, turns, amount);
    return true;
}

// Linux XP2 RVA 0x23a1110
bool AddDiploMovementModifier::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x23a1120
bool AddDiploMovementModifier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a1150
bool AddDiploYieldModifier::Initialize(std::string_view name, Simulation::Diplomacy::Int index, Simulation::Diplomacy::Int turns_q8, Simulation::Diplomacy::Int amount_q8, bool stacking) {
    Simulation::Diplomacy::parse_source(name, source);
    yield = index;
    turns = Simulation::PlayerEffects::AsInt(turns_q8);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    stack = stacking;
    return true;
}

// Linux XP2 RVA 0x23a1430
bool AddDiploYieldModifier::Apply(GameCore::Player::Diplomacy& p) const {
    p.AddDiplomaticYieldModifier(source, turns, yield, amount, stack);
    return true;
}

// Linux XP2 RVA 0x23a1460
bool AddDiploYieldModifier::Remove(GameCore::Player::Diplomacy& p) const {
    p.RemoveDiplomaticYieldModifier(source, turns, yield, amount, stack);
    return true;
}

// Linux XP2 RVA 0x23a1490
bool AddDiploYieldModifier::SupportsRemove() const { return true; }

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0b40
const char* AddDiploCombatModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a0b50
void AddDiploCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2572160
void AddDiploCombatModifier::Construct() {
    /* XP2 assembly
    0x2572160: push   rbx
    0x2572161: mov    rbx,rdi
    0x2572164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2572169: mov    rax,QWORD PTR [rip+0x159d060]        # 3b0f1d0 <vtable for GameEffects::Effects::AddDiploCombatModifier+0xbf678>
    0x2572170: add    rax,0x10
    0x2572174: mov    QWORD PTR [rbx],rax
    0x2572177: pop    rbx
    0x2572178: ret
    */
    ::xp2::unimplemented(0x2572160);
}

// Linux XP2 RVA 0x23a0e50
const char* AddDiploMovementModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_MOVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a0e60
void AddDiploMovementModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25726c0
void AddDiploMovementModifier::Construct() {
    /* XP2 assembly
    0x25726c0: push   rbx
    0x25726c1: mov    rbx,rdi
    0x25726c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25726c9: mov    rax,QWORD PTR [rip+0x159ef80]        # 3b11650 <vtable for GameEffects::Effects::AddDiploMovementModifier+0xc1a58>
    0x25726d0: add    rax,0x10
    0x25726d4: mov    QWORD PTR [rbx],rax
    0x25726d7: pop    rbx
    0x25726d8: ret
    */
    ::xp2::unimplemented(0x25726c0);
}

// Linux XP2 RVA 0x2343bc0
const char* AddDiploVisibility::GetTypeName() { return "EFFECT_ADD_DIPLO_VISIBILITY"; }

// Linux XP2 RVA 0x2343bd0
void AddDiploVisibility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2469550
void AddDiploVisibility::Construct() {
    /* XP2 assembly
    0x2469550: push   rbx
    0x2469551: mov    rbx,rdi
    0x2469554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2469559: mov    rax,QWORD PTR [rip+0x16a1458]        # 3b0a9b8 <vtable for GameEffects::Effects::AddDiploVisibility+0xd0f80>
    0x2469560: add    rax,0x10
    0x2469564: mov    QWORD PTR [rbx],rax
    0x2469567: pop    rbx
    0x2469568: ret
    */
    ::xp2::unimplemented(0x2469550);
}

// Linux XP2 RVA 0x23a1130
const char* AddDiploYieldModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23a1140
void AddDiploYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2572c10
void AddDiploYieldModifier::Construct() {
    /* XP2 assembly
    0x2572c10: push   rbx
    0x2572c11: mov    rbx,rdi
    0x2572c14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2572c19: mov    rax,QWORD PTR [rip+0x1593770]        # 3b06390 <vtable for GameEffects::Effects::AddDiploYieldModifier+0xb66f8>
    0x2572c20: add    rax,0x10
    0x2572c24: mov    QWORD PTR [rbx],rax
    0x2572c27: pop    rbx
    0x2572c28: ret
    */
    ::xp2::unimplemented(0x2572c10);
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0a10
bool AddDiploActionOverride::Initialize(Simulation::Diplomacy::Int action_index, Simulation::Diplomacy::Int civic_index, Simulation::Diplomacy::Int tech_index) {
    action = action_index;
    civic = civic_index;
    tech = tech_index;
    return true;
}

// Linux XP2 RVA 0x23a0af0
bool AddDiploActionOverride::Apply(GameCore::Player::Diplomacy& owner) const {
    owner.AddDiploActionPrereqOverride(action, civic, tech);
    return true;
}

// Linux XP2 RVA 0x23a0b20
bool AddDiploActionOverride::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x23a0b30
bool AddDiploActionOverride::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cde50
bool AdjustBannedDiplomaticActions::Initialize(Simulation::Diplomacy::Int action_index, bool value) {
    action = action_index;
    banned = value;
    return true;
}

// Linux XP2 RVA 0x23cdef0
bool AdjustBannedDiplomaticActions::Apply(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.ChangeBannedDiploActions(action, banned ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23cdf30
bool AdjustBannedDiplomaticActions::Remove(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.ChangeBannedDiploActions(action, banned ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdf90
bool AdjustBannedDiplomaticActionsSpecificCivilization::Initialize(Simulation::Diplomacy::Int action_index, Simulation::Diplomacy::Int civilization_index) {
    action = action_index;
    civilization = civilization_index;
    return true;
}

// Linux XP2 RVA 0x23ce040
bool AdjustBannedDiplomaticActionsSpecificCivilization::Apply(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.AddBannedDiploActionsSpecificCivilizations(action, civilization);
    return true;
}

// Linux XP2 RVA 0x23ce060
bool AdjustBannedDiplomaticActionsSpecificCivilization::Remove(Simulation::Diplomacy::WarPlayer& owner) const {
    owner.RemoveBannedDiploActionsSpecificCivilizations(action, civilization);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a09f0
const char* AddDiploActionOverride::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_ACTION_OVERRIDE"; }

// Linux XP2 RVA 0x23a0a00
void AddDiploActionOverride::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2571c00
void AddDiploActionOverride::Construct() {
    /* XP2 assembly
    0x2571c00: push   rbx
    0x2571c01: mov    rbx,rdi
    0x2571c04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2571c09: mov    rax,QWORD PTR [rip+0x15a0328]        # 3b11f38 <vtable for GameEffects::Effects::AddDiploActionOverride+0xc2480>
    0x2571c10: add    rax,0x10
    0x2571c14: mov    QWORD PTR [rbx],rax
    0x2571c17: pop    rbx
    0x2571c18: ret
    */
    ::xp2::unimplemented(0x2571c00);
}

// Linux XP2 RVA 0x23cde30
const char* AdjustBannedDiplomaticActions::GetTypeName() { return "EFFECT_ADJUST_BANNED_DIPLOMATIC_ACTIONS"; }

// Linux XP2 RVA 0x23cde40
void AdjustBannedDiplomaticActions::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e69b0
void AdjustBannedDiplomaticActions::Construct() {
    /* XP2 assembly
    0x25e69b0: push   rbx
    0x25e69b1: mov    rbx,rdi
    0x25e69b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e69b9: mov    rax,QWORD PTR [rip+0x151fe28]        # 3b067e8 <vtable for GameEffects::Effects::AdjustBannedDiplomaticActions+0xae440>
    0x25e69c0: add    rax,0x10
    0x25e69c4: mov    QWORD PTR [rbx],rax
    0x25e69c7: pop    rbx
    0x25e69c8: ret
    */
    ::xp2::unimplemented(0x25e69b0);
}

// Linux XP2 RVA 0x23cdf70
const char* AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeName() { return "EFFECT_ADJUST_BANNED_DIPLOMATIC_ACTIONS_SPECIFIC_CIVILIZATION"; }

// Linux XP2 RVA 0x23cdf80
void AdjustBannedDiplomaticActionsSpecificCivilization::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e6f10
void AdjustBannedDiplomaticActionsSpecificCivilization::Construct() {
    /* XP2 assembly
    0x25e6f10: push   rbx
    0x25e6f11: mov    rbx,rdi
    0x25e6f14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e6f19: mov    rax,QWORD PTR [rip+0x1524288]        # 3b0b1a8 <vtable for GameEffects::Effects::AdjustBannedDiplomaticActionsSpecificCivilization+0xb2d60>
    0x25e6f20: add    rax,0x10
    0x25e6f24: mov    QWORD PTR [rbx],rax
    0x25e6f27: pop    rbx
    0x25e6f28: ret
    */
    ::xp2::unimplemented(0x25e6f10);
}

} // namespace GameEffects::Effects
