#include "GameEffects/Requirements/TradeRouteBetweenEmergencyMemberAndTarget.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c99a0
const char * TradeRouteBetweenEmergencyMemberAndTarget::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBER_AND_TARGET";
}

// Linux XP2 RVA 0x23c99b0
void TradeRouteBetweenEmergencyMemberAndTarget::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
