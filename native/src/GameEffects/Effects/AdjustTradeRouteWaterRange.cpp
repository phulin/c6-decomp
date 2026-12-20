#include "GameEffects/Effects/AdjustTradeRouteWaterRange.hpp"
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

// Linux XP2 RVA 0x2354a70
bool GameEffects::Effects::AdjustTradeRouteWaterRange::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23549a0
const char * AdjustTradeRouteWaterRange::GetTypeName() { return "EFFECT_ADJUST_TRADE_ROUTE_WATER_RANGE"; }

// Linux XP2 RVA 0x23549b0
void AdjustTradeRouteWaterRange::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
