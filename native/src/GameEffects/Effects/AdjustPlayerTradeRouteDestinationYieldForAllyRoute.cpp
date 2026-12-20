#include "GameEffects/Effects/AdjustPlayerTradeRouteDestinationYieldForAllyRoute.hpp"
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350df0
const char * AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE"; }

// Linux XP2 RVA 0x2350e00
void AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
