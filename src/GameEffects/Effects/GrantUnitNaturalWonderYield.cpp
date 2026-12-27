#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantUnitNaturalWonderYield.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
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
#include "au/GameEffects/Effects/GrantUnitNaturalWonderYield.cpp.h"

// Linux XP2 RVA 0x236e580
bool GameEffects::Effects::GrantUnitNaturalWonderYield::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e390
const char * GrantUnitNaturalWonderYield::GetTypeName() { return "EFFECT_GRANT_UNIT_YIELD_ADJACENT_NATURAL_WONDERS"; }

// Linux XP2 RVA 0x236e3a0
void GrantUnitNaturalWonderYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236e3b0
bool GrantUnitNaturalWonderYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_YieldType = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236e470
bool GrantUnitNaturalWonderYield::Apply(GameEffects::UnitReference object) {
    if (object->GetOwner() == GameCore::PlayerTypes(-1)) return false;
    const auto * plot = object->GetPlot();
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto owner = object->GetOwner();
    auto & player = GameCore::Context::Globals::GetPlayer(owner);
    if (plot->IsNaturalWonder()) {
        player.GrantYield(m_YieldType, FixedPointT<8u>(m_Amount));
    }
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(
            plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && adjacent->IsNaturalWonder()) {
            player.GrantYield(m_YieldType, FixedPointT<8u>(m_Amount));
        }
    }
    return false;
}

// Linux XP2 RVA 0x236e570
bool GrantUnitNaturalWonderYield::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantUnitNaturalWonderYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitNaturalWonderYield>> autoregGrantUnitNaturalWonderYield;
}
