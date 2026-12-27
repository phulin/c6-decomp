#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerTerrainWorkImpassableModifier.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTerrainWorkImpassableModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d53f0
const char * AdjustPlayerTerrainWorkImpassableModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TERRAIN_WORK_IMPASSABLE_MODIFIER"; }

// Linux XP2 RVA 0x23d5400
void AdjustPlayerTerrainWorkImpassableModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d5410
bool AdjustPlayerTerrainWorkImpassableModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bValid = args.GetBooleanValue("Ignore", false);
    m_eTerrain = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTerrainWorkImpassableModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier>> autoregAdjustPlayerTerrainWorkImpassableModifier;
}
