#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerPathTile.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerPathTile.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2351910
const char * AdjustPlayerTradeRouteYieldPerPathTile::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_PATH_TILE"; }

// Linux XP2 RVA 0x2351920
void AdjustPlayerTradeRouteYieldPerPathTile::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2351930
bool AdjustPlayerTradeRouteYieldPerPathTile::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23519f0
bool AdjustPlayerTradeRouteYieldPerPathTile::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeYieldPerPathTile(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2351a40
bool AdjustPlayerTradeRouteYieldPerPathTile::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeYieldPerPathTile(m_YieldType, m_Amount * GameCore::FixedPoint(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerPathTile.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile>> autoregAdjustPlayerTradeRouteYieldPerPathTile;
}
