#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityYieldPerTerrainClassCitiesImprovement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityYieldPerTerrainClassCitiesImprovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf930
const char * AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES_IMPROVEMENT"; }

// Linux XP2 RVA 0x23cf940
void AdjustCityYieldPerTerrainClassCitiesImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf950
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23cfa40
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Apply(GameEffects::CityReference object) {
    object->AddYieldPerTerrainClassCitiesImprovement(m_Yield, m_Improvement, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cfa60
bool AdjustCityYieldPerTerrainClassCitiesImprovement::Remove(GameEffects::CityReference object) {
    object->RemoveYieldPerTerrainClassCitiesImprovement(m_Yield, m_Improvement, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldPerTerrainClassCitiesImprovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement>> autoregAdjustCityYieldPerTerrainClassCitiesImprovement;
}
