#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCityProductionBuilding.hpp"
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
#include "au/GameEffects/Effects/AdjustCityProductionBuilding.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347410
const char * AdjustCityProductionBuilding::GetTypeName() { return "EFFECT_ADJUST_CITY_PRODUCTION_BUILDING"; }

// Linux XP2 RVA 0x23474a0
void AdjustCityProductionBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347420
bool AdjustCityProductionBuilding::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23474b0
bool AdjustCityProductionBuilding::Apply(GameEffects::CityReference object) {
    if (object) object->ChangeBuildingProductionBonus(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23474d0
bool AdjustCityProductionBuilding::Remove(GameEffects::CityReference object) {
    if (object) object->ChangeBuildingProductionBonus(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityProductionBuilding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProductionBuilding>> autoregAdjustCityProductionBuilding;
}
