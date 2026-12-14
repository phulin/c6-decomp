#include "GameEffects/Effects/AssignCityProperty.hpp"

#include "c6/modifiers/property_effects.hpp"
#include "c6/found_city/found_city.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235cfa0
const char* AssignCityProperty::GetTypeName() { return "EFFECT_ASSIGN_CITY_PROPERTY"; }

// Linux XP2 RVA 0x235cfb0
void AssignCityProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24cf150
AssignCityProperty::AssignCityProperty() = default;

// Linux XP2 RVA 0x2433960
// Linux XP2 RVA 0x2433990
AssignCityProperty::~AssignCityProperty() = default;

// Linux XP2 RVA 0x235cfc0
bool AssignCityProperty::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor arguments(definition, context);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = c6::initialization::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235d1d0
bool AssignCityProperty::Apply(c6::found_city::Record& object) {
    auto& properties = object.EditDynamicProperties();
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235d2a0
bool AssignCityProperty::Remove(c6::found_city::Record& object) {
    auto& properties = object.EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
