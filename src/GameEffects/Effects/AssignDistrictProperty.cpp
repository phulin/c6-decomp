#include "GameEffects/Effects/AssignDistrictProperty.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/District/Instance.hpp"

#include "GameEffects/Effects/Property.hpp"
#include "GameCore/City/Founding.hpp"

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
bool AssignDistrictProperty::Initialize(const EffectParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235d5c0
bool AssignDistrictProperty::Apply(DistrictReference district) {
    if (!district) return false;
    auto& properties = district->EditDynamicProperties();
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_Value);
}

// Linux XP2 RVA 0x235d690
bool AssignDistrictProperty::Remove(DistrictReference district) {
    if (!district) return false;
    auto& properties = district->EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }
    return Simulation::Modifiers::Property::write(properties, m_Key, m_Value, m_RemoveValue);
}

} // namespace GameEffects::Effects
