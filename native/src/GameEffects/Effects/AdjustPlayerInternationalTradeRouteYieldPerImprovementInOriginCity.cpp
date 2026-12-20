#include "GameEffects/Effects/AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity.hpp"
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

// Linux XP2 RVA 0x234efd0
const char * AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeName() { return "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_PER_IMPROVEMENT_IN_ORIGIN_CITY"; }

// Linux XP2 RVA 0x234efe0
void AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
