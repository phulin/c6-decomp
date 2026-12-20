#include "GameEffects/Effects/AdjustTradeRouteCapacityOnMeeting.hpp"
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

// Linux XP2 RVA 0x2354990
bool GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23548b0
const char * AdjustTradeRouteCapacityOnMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_CAPACITY_ON_MEETING"; }

// Linux XP2 RVA 0x23548c0
void AdjustTradeRouteCapacityOnMeeting::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
