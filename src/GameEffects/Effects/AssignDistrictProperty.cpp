#include "GameEffects/Effects/AssignDistrictProperty.hpp"

#include "c6/modifiers/property_effects.hpp"
#include "c6/found_city/found_city.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235d390
const char* AssignDistrictProperty::GetTypeName() { return "EFFECT_ASSIGN_DISTRICT_PROPERTY"; }

// Linux XP2 RVA 0x235d3a0
void AssignDistrictProperty::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24cf6d0
AssignDistrictProperty::AssignDistrictProperty() = default;

// Linux XP2 RVA 0x24339b0
// Linux XP2 RVA 0x24339e0
AssignDistrictProperty::~AssignDistrictProperty() = default;

// Linux XP2 RVA 0x235d3b0
bool AssignDistrictProperty::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor arguments(definition, context);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = c6::initialization::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235d5c0
bool AssignDistrictProperty::Apply(c6::DistrictWork& object) {
    auto& properties = object.EditDynamicProperties();
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235d690
bool AssignDistrictProperty::Remove(c6::DistrictWork& object) {
    auto& properties = object.EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return c6::modifiers::property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
