#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityYieldPerTerrainClassCities.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityYieldPerTerrainClassCities.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf810
const char * AdjustCityYieldPerTerrainClassCities::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_CLASS_CITIES"; }

// Linux XP2 RVA 0x23cf820
void AdjustCityYieldPerTerrainClassCities::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf830
bool AdjustCityYieldPerTerrainClassCities::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23cf8f0
bool AdjustCityYieldPerTerrainClassCities::Apply(GameEffects::CityReference object) {
    object->ChangeYieldPerTerrainClassCities(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cf910
bool AdjustCityYieldPerTerrainClassCities::Remove(GameEffects::CityReference object) {
    object->ChangeYieldPerTerrainClassCities(m_Yield, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldPerTerrainClassCities.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainClassCities>> autoregAdjustCityYieldPerTerrainClassCities;
}
