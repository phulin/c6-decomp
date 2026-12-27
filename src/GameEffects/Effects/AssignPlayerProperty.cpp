#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Data/VariantValueType.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AssignPlayerProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235db70
const char * AssignPlayerProperty::GetTypeName() { return "EFFECT_ASSIGN_PLAYER_PROPERTY"; }

// Linux XP2 RVA 0x235db80
void AssignPlayerProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235db90
bool AssignPlayerProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235dda0
bool AssignPlayerProperty::Apply(GameEffects::PlayerReference object) {
    auto & properties = object->EditDynamicProperties();
    const auto type = GameEffects::LexicalConversion::GetLexicalType(m_Value);
    if (type == GameEffects::LexicalConversion::LexicalType::Integer) {
        int value = 0;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant<int>(m_Key, value, Data::VariantValueType::dvt_Int32, 0x1000000u);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Real) {
        float value = 0;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant<float>(m_Key, value, Data::VariantValueType::dvt_Float, 0x1000000u);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Text) {
        properties.SetVariant(m_Key, m_Value.c_str());
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x235de80
bool AssignPlayerProperty::Remove(GameEffects::PlayerReference object) {
    auto & properties = object->EditDynamicProperties();
    if (m_RemoveValue.empty()) {
        properties.RemoveVariant(m_Key);
        return true;
    }

    const auto type = GameEffects::LexicalConversion::GetLexicalType(m_Value);
    if (type == GameEffects::LexicalConversion::LexicalType::Integer) {
        int value = 0;
        GameEffects::LexicalConversion::Convert(m_RemoveValue, value);
        properties.SetVariant<int>(m_Key, value, Data::VariantValueType::dvt_Int32, 0x1000000u);
    } else if (type == GameEffects::LexicalConversion::LexicalType::Real) {
        float value = 0;
        GameEffects::LexicalConversion::Convert(m_RemoveValue, value);
        properties.SetVariant<float>(m_Key, value, Data::VariantValueType::dvt_Float, 0x1000000u);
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
#include "GameEffects/Effects/AssignPlayerProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignPlayerProperty>> autoregAssignPlayerProperty;
}
