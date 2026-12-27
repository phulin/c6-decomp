#include "FixedPointT.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitProperty.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a930
const char * AdjustUnitProperty::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROPERTY"; }

// Linux XP2 RVA 0x235a940
void AdjustUnitProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a950
bool AdjustUnitProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x235aa40
bool AdjustUnitProperty::Apply(GameEffects::UnitReference object) {
    auto& properties = object->EditDynamicProperties();
    int value = properties.GetVariant(m_Key);
    value += m_Amount;
    properties.SetVariant(m_Key, value);
    return true;
}

// Linux XP2 RVA 0x235aa90
bool AdjustUnitProperty::Remove(GameEffects::UnitReference object) {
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
#include "GameEffects/Effects/AdjustUnitProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProperty>> autoregAdjustUnitProperty;
}
