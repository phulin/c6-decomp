#include "GameEffects/Effects/AssignUnitProperty.hpp"

#include "GameEffects/Effects/Property.hpp"
#include "GameCore/City/Founding.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235df80
const char* AssignUnitProperty::GetTypeName() { return "EFFECT_ASSIGN_UNIT_PROPERTY"; }

// Linux XP2 RVA 0x235df90
void AssignUnitProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24d0750
AssignUnitProperty::AssignUnitProperty(Simulation::Modifiers::AttachmentBindings& bindings) : GameEffects::Effects::UnitEffect(bindings) {}

// Linux XP2 RVA 0x2433aa0
// Linux XP2 RVA 0x2433ad0
AssignUnitProperty::~AssignUnitProperty() = default;

// Linux XP2 RVA 0x235dfa0
bool AssignUnitProperty::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235e1b0
bool AssignUnitProperty::Apply(const Unit& object) {
    auto* unit = data_.EditSubject(object);
    if (!unit) return false;
    auto& properties = unit->EditDynamicProperties();
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235e280
bool AssignUnitProperty::Remove(const Unit& object) {
    auto* unit = data_.EditSubject(object);
    if (!unit) return false;
    auto& properties = unit->EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
