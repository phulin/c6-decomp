#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerFollower.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteYieldPerFollower.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23514d0
const char * AdjustPlayerTradeRouteYieldPerFollower::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_FOLLOWER"; }

// Linux XP2 RVA 0x23514e0
void AdjustPlayerTradeRouteYieldPerFollower::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23514f0
bool AdjustPlayerTradeRouteYieldPerFollower::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23515b0
bool AdjustPlayerTradeRouteYieldPerFollower::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeYieldPerFollower(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2351600
bool AdjustPlayerTradeRouteYieldPerFollower::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeYieldPerFollower(m_YieldType, m_Amount * GameCore::FixedPoint(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteYieldPerFollower.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower>> autoregAdjustPlayerTradeRouteYieldPerFollower;
}
