#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustTerrainYieldFromAdjacentImprovements.hpp"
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
#include "au/GameEffects/Effects/AdjustTerrainYieldFromAdjacentImprovements.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6e10
const char * AdjustTerrainYieldFromAdjacentImprovements::GetTypeName() { return "EFFECT_ADJUST_TERRAIN_YIELD_FROM_ADJACENT_IMPROVEMENTS"; }

// Linux XP2 RVA 0x23d6e20
void AdjustTerrainYieldFromAdjacentImprovements::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6e30
bool AdjustTerrainYieldFromAdjacentImprovements::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Terrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d6f60
bool AdjustTerrainYieldFromAdjacentImprovements::Apply(GameEffects::CityReference object) {
    object->AddCityTerrainModifier(m_Terrain, m_Improvement, m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d6f80
bool AdjustTerrainYieldFromAdjacentImprovements::Remove(GameEffects::CityReference object) {
    object->RemoveCityTerrainModifier(m_Terrain, m_Improvement, m_Yield, m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustTerrainYieldFromAdjacentImprovements.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements>> autoregAdjustTerrainYieldFromAdjacentImprovements;
}
