#include "FixedPointT.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/Effects/AdjustAdjacentCityRiverDistrictProduction.hpp"
#include "GameCore/City/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustAdjacentCityRiverDistrictProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ccf70
const char * AdjustAdjacentCityRiverDistrictProduction::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_CITY_RIVER_DISTRICT_PRODUCTION"; }

// Linux XP2 RVA 0x23ccf80
void AdjustAdjacentCityRiverDistrictProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ccf90
bool AdjustAdjacentCityRiverDistrictProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ProductionModifier = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cd010
bool AdjustAdjacentCityRiverDistrictProduction::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeAdjacentCityRiverDistrictProductionModifier(m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x23cd030
bool AdjustAdjacentCityRiverDistrictProduction::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeAdjacentCityRiverDistrictProductionModifier(static_cast<int>(0u - m_ProductionModifier));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAdjacentCityRiverDistrictProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdjacentCityRiverDistrictProduction>> autoregAdjustAdjacentCityRiverDistrictProduction;
}
