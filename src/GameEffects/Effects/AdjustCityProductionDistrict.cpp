#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityProductionDistrict.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityProductionDistrict.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23474f0
const char * AdjustCityProductionDistrict::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_DISTRICT"; }

// Linux XP2 RVA 0x2347500
void AdjustCityProductionDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347510
bool AdjustCityProductionDistrict::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2347590
bool AdjustCityProductionDistrict::Apply(GameEffects::CityReference object) {
    if (object) object->ChangeDistrictProductionBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23475b0
bool AdjustCityProductionDistrict::Remove(GameEffects::CityReference object) {
    if (object) object->ChangeDistrictProductionBonus(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityProductionDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionDistrict>> autoregAdjustCityProductionDistrict;
}
