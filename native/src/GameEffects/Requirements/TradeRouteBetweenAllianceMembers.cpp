#include "GameEffects/Requirements/TradeRouteBetweenAllianceMembers.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9870
const char * TradeRouteBetweenAllianceMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS";
}

// Linux XP2 RVA 0x23c9880
void TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
