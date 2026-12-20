#include "GameEffects/Requirements/TradeRouteDestinationIsCityState.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9be0
const char * TradeRouteDestinationIsCityState::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_DESTINATION_IS_CITY_STATE";
}

// Linux XP2 RVA 0x23c9bf0
void TradeRouteDestinationIsCityState::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
