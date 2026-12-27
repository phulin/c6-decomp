#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustImprovementValidTerrain.hpp"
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
#include "au/GameEffects/Effects/AdjustImprovementValidTerrain.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1bd0
const char * AdjustImprovementValidTerrain::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_VALID_TERRAIN"; }

// Linux XP2 RVA 0x23d1be0
void AdjustImprovementValidTerrain::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1bf0
bool AdjustImprovementValidTerrain::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d1ca0
bool AdjustImprovementValidTerrain::Apply(GameEffects::CityReference object) {
    object->AddCityValidTerrainImprovement(m_ImprovementType, m_TerrainType);
    return true;
}

// Linux XP2 RVA 0x23d1cc0
bool AdjustImprovementValidTerrain::Remove(GameEffects::CityReference object) {
    object->RemoveCityValidTerrainImprovement(m_ImprovementType, m_TerrainType);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustImprovementValidTerrain.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustImprovementValidTerrain>> autoregAdjustImprovementValidTerrain;
}
