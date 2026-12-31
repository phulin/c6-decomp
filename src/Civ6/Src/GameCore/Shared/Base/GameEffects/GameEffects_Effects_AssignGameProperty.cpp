#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AssignGameProperty.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235d780
const char * AssignGameProperty::GetTypeName() { return "EFFECT_ASSIGN_GAME_PROPERTY"; }

// Linux XP2 RVA 0x235d790
void AssignGameProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235d7a0
bool AssignGameProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Value = arguments.GetStringValue("Value", "");
    m_RemoveValue = arguments.GetStringValue("RemoveValue", "");
    m_Key = GameCore::Utilities::MakeHash(arguments.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235d9b0
bool AssignGameProperty::Apply(GameEffects::GameReference object) {
    auto& properties = object->EditDynamicProperties();
    switch (GameEffects::LexicalConversion::GetLexicalType(m_Value)) {
    case GameEffects::LexicalConversion::LexicalType::Integer: {
        int value = 0;
        GameEffects::LexicalConversion::Convert(m_Value, value);
        properties.SetVariant(m_Key, value);
        return true;
    }
    case GameEffects::LexicalConversion::LexicalType::Real: {
        float value = 0;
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

// Linux XP2 RVA 0x235da80
bool AssignGameProperty::Remove(GameEffects::GameReference object) {
    auto& properties = object->EditDynamicProperties();
    if (m_RemoveValue.size() > 0) {
        switch (GameEffects::LexicalConversion::GetLexicalType(m_Value)) {
        case GameEffects::LexicalConversion::LexicalType::Integer: {
            int value = 0;
            GameEffects::LexicalConversion::Convert(m_RemoveValue, value);
            properties.SetVariant(m_Key, value);
            return true;
        }
        case GameEffects::LexicalConversion::LexicalType::Real: {
            float value = 0;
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
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AssignGameProperty>> autoregAssignGameProperty;
}
