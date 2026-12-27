#include "FixedPointT.inl"
#include "GameCore/City/Religion.hpp"
#include "GameEffects/Effects/AdjustCityReligionExtraPromotions.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityReligionExtraPromotions.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347980
const char * AdjustCityReligionExtraPromotions::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_EXTRA_PROMOTIONS"; }

// Linux XP2 RVA 0x2347990
void AdjustCityReligionExtraPromotions::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23479a0
bool AdjustCityReligionExtraPromotions::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2347a20
bool AdjustCityReligionExtraPromotions::Apply(GameEffects::CityReference object) {
    object->EditReligion().ChangeNumExtraPromotions(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347a40
bool AdjustCityReligionExtraPromotions::Remove(GameEffects::CityReference object) {
    object->EditReligion().ChangeNumExtraPromotions(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityReligionExtraPromotions.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionExtraPromotions>> autoregAdjustCityReligionExtraPromotions;
}
