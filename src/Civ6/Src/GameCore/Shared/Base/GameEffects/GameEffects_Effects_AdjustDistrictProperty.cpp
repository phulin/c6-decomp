#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustDistrictProperty.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictProperty>> autoregAdjustDistrictProperty;
}
