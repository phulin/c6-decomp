#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantUnitTerrainYield.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantUnitTerrainYield.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e590
const char * GrantUnitTerrainYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_TERRAINS"; }

// Linux XP2 RVA 0x236e5a0
void GrantUnitTerrainYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236e5b0
bool GrantUnitTerrainYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_TerrainType = GameCore::TerrainTypes(
        args.GetDefinitionIndex("TerrainType", GameCore::Definitions::GetTerrainDefinitions(), UINT32_MAX));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236e6a0
bool GrantUnitTerrainYield::Apply(GameEffects::UnitReference object) {
    if (object->GetOwner() == GameCore::PlayerTypes(-1)) return false;
    const auto * plot = object->GetPlot();
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto owner = object->GetOwner();
    auto & player = GameCore::Context::Globals::GetPlayer(owner);
    if (plot->GetTerrainType() == m_TerrainType) {
        player.GrantYield(m_YieldType, FixedPointT<8u>(m_Amount));
    }
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(
            plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && adjacent->GetTerrainType() == m_TerrainType) {
            player.GrantYield(m_YieldType, FixedPointT<8u>(m_Amount));
        }
    }
    return false;
}

// Linux XP2 RVA 0x236e7a0
bool GrantUnitTerrainYield::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantUnitTerrainYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTerrainYield>> autoregGrantUnitTerrainYield;
}
