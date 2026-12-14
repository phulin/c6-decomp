#include "GameEffects/Effects/AssignUnitProperty.hpp"

#include "c6/modifiers/property_effects.hpp"
#include "c6/found_city/found_city.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235df80
const char* AssignUnitProperty::GetTypeName() { return "EFFECT_ASSIGN_UNIT_PROPERTY"; }

// Linux XP2 RVA 0x235df90
void AssignUnitProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24d0750
AssignUnitProperty::AssignUnitProperty(c6::modifiers::AttachmentBindings& bindings) : UnitEffect(bindings) {}

// Linux XP2 RVA 0x2433aa0
// Linux XP2 RVA 0x2433ad0
AssignUnitProperty::~AssignUnitProperty() = default;

// Linux XP2 RVA 0x235dfa0
bool AssignUnitProperty::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor arguments(definition, context);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = c6::initialization::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// The simulator's typed UnitEffect receives a const view. Resolve the live
// mutable slot through the grant player that owns this unit.
static c6::initialization::StartingUnit* edit_unit(
        const c6::initialization::StartingGrants& grants, const c6::initialization::StartingUnit& object) {
    const auto owner = grants.players.find(object.GetOwner());
    if (owner == grants.players.end() || owner->second.grants != &grants) return nullptr;
    auto& player = owner->second.grants->players.at(object.GetOwner());
    auto* unit = player.FindByID(object.GetID());
    return unit == &object ? unit : nullptr;
}

// Linux XP2 RVA 0x235e1b0
bool AssignUnitProperty::Apply(const Unit& object) {
    auto* unit = edit_unit(data_.grants, object);
    if (!unit) return false;
    auto& properties = unit->EditDynamicProperties();
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235e280
bool AssignUnitProperty::Remove(const Unit& object) {
    auto* unit = edit_unit(data_.grants, object);
    if (!unit) return false;
    auto& properties = unit->EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
