#include "GameEffects/Effects/AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic.hpp"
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

// Linux XP2 RVA 0x23487b0
const char * AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName() { return "EFFECT_ADJUST_CITY_TRADE_ROUTE_YIELD_PER_LOCAL_BONUS_RESOURCE_FOR_DOMESTIC"; }

// Linux XP2 RVA 0x23487c0
void AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
