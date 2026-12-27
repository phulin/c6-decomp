#include "FixedPointT.inl"
#include "GameCore/City/Religion.hpp"
#include "GameEffects/Effects/AdjustCityReligiousHeal.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityReligiousHeal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a38c0
const char * AdjustCityReligiousHeal::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_HEAL"; }

// Linux XP2 RVA 0x23a38d0
void AdjustCityReligiousHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a38e0
bool AdjustCityReligiousHeal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a3960
bool AdjustCityReligiousHeal::Apply(GameEffects::CityReference object) {
    object->EditReligion().ChangeExtraReligiousHeal(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3980
bool AdjustCityReligiousHeal::Remove(GameEffects::CityReference object) {
    object->EditReligion().ChangeExtraReligiousHeal(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityReligiousHeal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligiousHeal>> autoregAdjustCityReligiousHeal;
}
