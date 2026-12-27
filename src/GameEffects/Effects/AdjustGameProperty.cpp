#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustGameProperty.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Game/Archaeology.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGameProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cb70
const char * AdjustGameProperty::GetTypeName() { return "EFFECT_ADJUST_GAME_PROPERTY"; }

// Linux XP2 RVA 0x234cb80
void AdjustGameProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234cb90
bool AdjustGameProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234cc80
bool AdjustGameProperty::Apply(GameEffects::GameReference object) {
    auto& properties = object->EditDynamicProperties();
    int value = properties.GetVariant(m_Key);
    value += m_Amount;
    properties.SetVariant(m_Key, value);
    return true;
}

// Linux XP2 RVA 0x234ccd0
bool AdjustGameProperty::Remove(GameEffects::GameReference object) {
    auto& properties = object->EditDynamicProperties();
    int value = properties.GetVariant(m_Key);
    value -= m_Amount;
    properties.SetVariant(m_Key, value);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGameProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGameProperty>> autoregAdjustGameProperty;
}
