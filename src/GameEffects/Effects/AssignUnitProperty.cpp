#include "GameEffects/Effects/AssignUnitProperty.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AssignUnitProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235df80
const char * AssignUnitProperty::GetTypeName() { return "EFFECT_ASSIGN_UNIT_PROPERTY"; }

// Linux XP2 RVA 0x235df90
void AssignUnitProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235dfa0
bool AssignUnitProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235e1b0
bool AssignUnitProperty::Apply(GameEffects::UnitReference object) {
    auto& properties = object->EditDynamicProperties();
    const auto type = GameEffects::LexicalConversion::GetLexicalType(m_Value);
    if (type == GameEffects::LexicalConversion::LexicalType::Integer) {
        int value = 0;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant(m_Key, value);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Real) {
        float value = 0.0f;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant(m_Key, value);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Text) {
        properties.SetVariant(m_Key, m_Value.c_str());
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x235e280
bool AssignUnitProperty::Remove(GameEffects::UnitReference object) {
    auto& properties = object->EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }

    const auto type = GameEffects::LexicalConversion::GetLexicalType(m_Value);
    if (type == GameEffects::LexicalConversion::LexicalType::Integer) {
        int value = 0;
        GameEffects::LexicalConversion::Convert(m_RemoveValue, value);
        properties.SetVariant(m_Key, value);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Real) {
        float value = 0.0f;
        GameEffects::LexicalConversion::Convert(m_RemoveValue, value);
        properties.SetVariant(m_Key, value);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Text) {
        properties.SetVariant(m_Key, m_RemoveValue.c_str());
    } else {
        return false;
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AssignUnitProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignUnitProperty>> autoregAssignUnitProperty;
}
