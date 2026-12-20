#include "GameEffects/Effects/AdjustTradeRouteCapacity.hpp"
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

// Linux XP2 RVA 0x23547d0
const char * AdjustTradeRouteCapacity::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23547e0
void AdjustTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
