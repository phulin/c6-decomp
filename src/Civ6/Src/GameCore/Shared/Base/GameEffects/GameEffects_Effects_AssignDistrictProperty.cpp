#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AssignDistrictProperty.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235d390
const char * AssignDistrictProperty::GetTypeName() { return "EFFECT_ASSIGN_DISTRICT_PROPERTY"; }

// Linux XP2 RVA 0x235d3a0
void AssignDistrictProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235d3b0
bool AssignDistrictProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235d5c0
bool AssignDistrictProperty::Apply(GameEffects::DistrictReference object) {
    auto & properties = object->EditDynamicProperties();
    switch (GameEffects::LexicalConversion::GetLexicalType(m_Value)) {
    case GameEffects::LexicalConversion::LexicalType::Integer: {
        int value = 0;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant(m_Key, value);
        return true;
    }
    case GameEffects::LexicalConversion::LexicalType::Real: {
        float value = 0.0f;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant(m_Key, value);
        return true;
    }
    case GameEffects::LexicalConversion::LexicalType::Text:
        properties.SetVariant(m_Key, m_Value.c_str());
        return true;
    default:
        return false;
    }
}

// Linux XP2 RVA 0x235d690
bool AssignDistrictProperty::Remove(GameEffects::DistrictReference object) {
    auto & properties = object->EditDynamicProperties();
    if (m_RemoveValue.size() > 0) {
        switch (GameEffects::LexicalConversion::GetLexicalType(m_Value)) {
        case GameEffects::LexicalConversion::LexicalType::Integer: {
            int value = 0;
            GameEffects::LexicalConversion::Convert(m_RemoveValue, value);
            properties.SetVariant(m_Key, value);
            return true;
        }
        case GameEffects::LexicalConversion::LexicalType::Real: {
            float value = 0.0f;
            GameEffects::LexicalConversion::Convert(m_RemoveValue, value);
            properties.SetVariant(m_Key, value);
            return true;
        }
        case GameEffects::LexicalConversion::LexicalType::Text:
            properties.SetVariant(m_Key, m_RemoveValue.c_str());
            return true;
        default:
            return false;
        }
    }
    properties.RemoveVariant(m_Key);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignDistrictProperty>> autoregAssignDistrictProperty;
}
