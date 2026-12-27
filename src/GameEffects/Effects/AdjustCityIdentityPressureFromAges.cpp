#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityIdentityPressureFromAges.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityIdentityPressureFromAges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3370
const char * AdjustCityIdentityPressureFromAges::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE_FROM_AGES"; }

// Linux XP2 RVA 0x23a3380
void AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3390
bool AdjustCityIdentityPressureFromAges::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a3410
bool AdjustCityIdentityPressureFromAges::Apply(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeIdentityPressureFromAges(GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3450
bool AdjustCityIdentityPressureFromAges::Remove(GameEffects::CityReference object) {
    object->EditCulturalIdentity().ChangeIdentityPressureFromAges(GameCore::FixedPoint(static_cast<int>(0u - m_Amount)));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityIdentityPressureFromAges.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIdentityPressureFromAges>> autoregAdjustCityIdentityPressureFromAges;
}
