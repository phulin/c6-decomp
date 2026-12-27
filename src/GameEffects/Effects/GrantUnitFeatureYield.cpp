#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantUnitFeatureYield.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantUnitFeatureYield.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236dd80
const char * GrantUnitFeatureYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_FEATURES"; }

// Linux XP2 RVA 0x236dd90
void GrantUnitFeatureYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236dda0
bool GrantUnitFeatureYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_FeatureType = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236de90
bool GrantUnitFeatureYield::Apply(GameEffects::UnitReference object) {
    if (object->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) return false;

    const auto * plot = object->GetPlot();
    const auto * map = GameCore::Context::Globals::GetMap();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());

    if (plot->GetFeatureType() == m_FeatureType)
        player.GrantYield(m_YieldType, GameCore::FixedPoint(m_Amount));

    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(
            plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent != nullptr && adjacent->GetFeatureType() == m_FeatureType)
            player.GrantYield(m_YieldType, GameCore::FixedPoint(m_Amount));
    }

    return false;
}

// Linux XP2 RVA 0x236df90
bool GrantUnitFeatureYield::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantUnitFeatureYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitFeatureYield>> autoregGrantUnitFeatureYield;
}
