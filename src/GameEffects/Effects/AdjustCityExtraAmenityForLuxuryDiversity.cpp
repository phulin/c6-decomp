#include "FixedPointT.inl"
#include "GameCore/City/Resources.hpp"
#include "GameEffects/Effects/AdjustCityExtraAmenityForLuxuryDiversity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityExtraAmenityForLuxuryDiversity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce9d0
const char * AdjustCityExtraAmenityForLuxuryDiversity::GetTypeName() { return "EFFECT_ADJUST_CITY_EXTRA_AMENITY_FOR_LUXURY_DIVERSITY"; }

// Linux XP2 RVA 0x23ce9e0
void AdjustCityExtraAmenityForLuxuryDiversity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce9f0
bool AdjustCityExtraAmenityForLuxuryDiversity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cea70
bool AdjustCityExtraAmenityForLuxuryDiversity::Apply(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAmenityModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cea90
bool AdjustCityExtraAmenityForLuxuryDiversity::Remove(GameEffects::CityReference object) {
    object->EditResources().ChangeExtraAmenityModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityExtraAmenityForLuxuryDiversity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityExtraAmenityForLuxuryDiversity>> autoregAdjustCityExtraAmenityForLuxuryDiversity;
}
