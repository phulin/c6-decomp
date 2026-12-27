#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AssignCityProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235cfa0
const char * AssignCityProperty::GetTypeName() { return "EFFECT_ASSIGN_CITY_PROPERTY"; }

// Linux XP2 RVA 0x235cfb0
void AssignCityProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235cfc0
bool AssignCityProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235d1d0
bool AssignCityProperty::Apply(GameEffects::CityReference object) {
    auto & properties = object->EditDynamicProperties();
    const auto type = GameEffects::LexicalConversion::GetLexicalType(m_Value);
    if (type == GameEffects::LexicalConversion::LexicalType::Integer) {
        int value = 0;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant(m_Key, value);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Real) {
        float value = 0;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant(m_Key, value);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Text) {
        properties.SetVariant(m_Key, m_Value.c_str());
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x235d2a0
bool AssignCityProperty::Remove(GameEffects::CityReference object) {
    auto & properties = object->EditDynamicProperties();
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
        float value = 0;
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
#include "GameEffects/Effects/AssignCityProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignCityProperty>> autoregAssignCityProperty;
}
