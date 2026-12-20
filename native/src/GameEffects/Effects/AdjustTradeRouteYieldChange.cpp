#include "GameEffects/Effects/AdjustTradeRouteYieldChange.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a88e0
const char * AdjustTradeRouteYieldChange::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_YIELD_CHANGE"; }

// Linux XP2 RVA 0x23a88f0
void AdjustTradeRouteYieldChange::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("AffectDestination")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("AffectOrigin")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("YieldType")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
}

} // namespace GameEffects::Effects
