#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityIdentityPressure.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityIdentityPressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3250
const char * AdjustCityIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a3260
void AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3270
bool AdjustCityIdentityPressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a32f0
bool AdjustCityIdentityPressure::Apply(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeIdentityPressureFromModifiers(GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3330
bool AdjustCityIdentityPressure::Remove(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeIdentityPressureFromModifiers(GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityIdentityPressure.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressure>> autoregAdjustCityIdentityPressure;
}
