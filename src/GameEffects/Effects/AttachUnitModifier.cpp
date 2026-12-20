#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameCore/Combat/Ranged.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ab6f0
const char* AttachUnitModifier::GetTypeName() { return "EFFECT_ATTACH_UNIT_MODIFIER"; }

// Linux XP2 RVA 0x23ab700
void AttachUnitModifier::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Attach Unit Modifier");
    info.Description("Attach a modifier of the specified ID to the object.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
}

// Linux XP2 RVA 0x259b510
AttachUnitModifier::AttachUnitModifier(Simulation::Modifiers::AttachmentBindings& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2436a20
// Linux XP2 RVA 0x2436a50
AttachUnitModifier::~AttachUnitModifier() = default;

// Linux XP2 RVA 0x23ab750
bool AttachUnitModifier::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    system_ = data_.system;
    m_Owner = context;
    m_ModifierId = args.GetStringValue("ModifierId", "");
    return true;
}

Simulation::Modifiers::Object AttachUnitModifier::Target(const Simulation::Modifiers::Object& object) const {
    using namespace Simulation::Modifiers::Events;
    using Simulation::RangedOperations::Slot;
    if (const auto* view = dynamic_cast<const UnitInterface*>(object.get())) {
        const auto* unit = view->GetUnit();
        return unit ? data_.unit_object(*unit) : nullptr;
    }
    const auto* owner = dynamic_cast<const PlayerInterface*>(m_Owner.get());
    const auto* view = object ? object->TryQueryInterface<GameEffects::ICombatResultsInterface>() : nullptr;
    if (!owner || !view) return {};
    const auto player = int(owner->GetPlayerId());
    const auto* result = view->GetCombatResults();
    if (!result) return {};
    const auto* attacker = result->GetUnit(Slot::attacker);
    const auto* defender = result->GetUnit(Slot::defender);
    for (const auto* actor : {attacker, defender}) {
        if (actor && actor->xp.state.unit.GetOwner() == player)
            return data_.unit_object(actor->xp.state.unit);
    }
    return {};
}

// Linux XP2 RVA 0x23ab8a0
bool AttachUnitModifier::Apply(const Simulation::Modifiers::Object& object) {
    if (!system_) return false;
    const auto target = Target(object);
    return target && system_->AttachModifier(target, m_ModifierId, true).code == 0;
}

// Linux XP2 RVA 0x23aba50
bool AttachUnitModifier::Remove(const Simulation::Modifiers::Object& object) {
    if (!system_) return false;
    const auto target = Target(object);
    if (!target) return false;
    const auto owned = system_->GetModifiersOwnedBy(target);
    const auto first = std::find_if(owned.begin(), owned.end(),
        // Linux XP2 RVA 0x240ed50
        [this](const Simulation::Modifiers::Modifier& m) { return m->GetDefinition()->GetId() == m_ModifierId; });
    if (first == owned.end()) return false;
    system_->ClearModifier(*first);
    return true;
}

} // namespace GameEffects::Effects
