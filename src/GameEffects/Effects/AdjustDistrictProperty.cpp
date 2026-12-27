#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustDistrictProperty.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234aa20
const char * AdjustDistrictProperty::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_PROPERTY"; }

// Linux XP2 RVA 0x234aa30
void AdjustDistrictProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234aa40
bool AdjustDistrictProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234ab30
bool AdjustDistrictProperty::Apply(GameEffects::DistrictReference object) {
    auto & properties = object->EditDynamicProperties();
    const int currentValue = properties.GetVariant(m_Key);
    const uint32_t adjustedValue = currentValue + static_cast<uint32_t>(m_Amount);
    properties.SetVariant(m_Key, static_cast<int32_t>(adjustedValue));
    return true;
}

// Linux XP2 RVA 0x234ab80
bool AdjustDistrictProperty::Remove(GameEffects::DistrictReference object) {
    auto & properties = object->EditDynamicProperties();
    const int currentValue = properties.GetVariant(m_Key);
    const uint32_t adjustedValue = currentValue - static_cast<uint32_t>(m_Amount);
    properties.SetVariant(m_Key, static_cast<int32_t>(adjustedValue));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>> autoregAdjustDistrictProperty;
}
