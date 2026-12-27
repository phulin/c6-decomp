#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerTradeRouteOriginYieldForSuzerainRoute.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteOriginYieldForSuzerainRoute.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2351270
const char * AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_SUZERAIN_ROUTE"; }

// Linux XP2 RVA 0x2351280
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2351290
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2351350
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeOriginYieldForSuzerainRoute(m_YieldType, m_Amount);
    return false;
}

// Linux XP2 RVA 0x23513a0
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeOriginYieldForSuzerainRoute(m_YieldType, -m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTradeRouteOriginYieldForSuzerainRoute.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>> autoregAdjustPlayerTradeRouteOriginYieldForSuzerainRoute;
}
