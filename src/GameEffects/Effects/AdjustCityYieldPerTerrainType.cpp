#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityYieldPerTerrainType.hpp"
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
#include "au/GameEffects/Effects/AdjustCityYieldPerTerrainType.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349840
const char * AdjustCityYieldPerTerrainType::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_TERRAIN_TYPE"; }

// Linux XP2 RVA 0x2349850
void AdjustCityYieldPerTerrainType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2349860
bool AdjustCityYieldPerTerrainType::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Terrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2349950
bool AdjustCityYieldPerTerrainType::Apply(GameEffects::CityReference object) {
    object->AddYieldPerTerrainType(m_Terrain, m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2349990
bool AdjustCityYieldPerTerrainType::Remove(GameEffects::CityReference object) {
    object->RemoveYieldPerTerrainType(m_Terrain, m_Yield, m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldPerTerrainType.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerTerrainType>> autoregAdjustCityYieldPerTerrainType;
}
