#include "GameEffects/Requirements/TradeRouteBetweenEmergencyMemberAndTarget.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/ITradeRouteInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/TradeRouteBetweenEmergencyMemberAndTarget.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c99a0
const char * TradeRouteBetweenEmergencyMemberAndTarget::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBER_AND_TARGET";
}

// Linux XP2 RVA 0x23c99b0
void TradeRouteBetweenEmergencyMemberAndTarget::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c99c0
bool TradeRouteBetweenEmergencyMemberAndTarget::OnInitialize(const GameEffects::RequirementParameters &) {
    auto & emergencies = GameCore::Emergency::Manager::Edit();
    const auto * emergencyInterface = GetContext()->QueryInterface<GameEffects::IEmergencyInterface>();
    const auto * route = GetSubject()->QueryInterface<GameEffects::ITradeRouteInterface>();
    auto state = GameEffects::RequirementState::NeverMet;
    if (emergencyInterface && route) {
        auto * emergency = emergencies.EditEmergency(emergencyInterface->GetEmergency());
        const auto originOwner = route->GetOriginCity().GetOwner();
        const auto destinationOwner = route->GetDestinationCity().GetOwner();
        if (originOwner != destinationOwner && emergency->ContainsPlayerID(originOwner) &&
            emergency->ContainsPlayerID(destinationOwner) &&
            (emergency->GetTarget() == originOwner || emergency->GetTarget() == destinationOwner)) {
            state = GameEffects::RequirementState::AlwaysMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TradeRouteBetweenEmergencyMemberAndTarget.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>> autoregTradeRouteBetweenEmergencyMemberAndTarget;
}
