#include "GameEffects/Requirements/TradeRouteBetweenEmergencyMembers.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITradeRouteInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/TradeRouteBetweenEmergencyMembers.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9ac0
const char * TradeRouteBetweenEmergencyMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBERS";
}

// Linux XP2 RVA 0x23c9ad0
void TradeRouteBetweenEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9ae0
bool TradeRouteBetweenEmergencyMembers::OnInitialize(const GameEffects::RequirementParameters &) {
    auto & manager = GameCore::Emergency::Manager::Edit();
    const auto * emergencyInterface = GetContext()->QueryInterface<GameEffects::IEmergencyInterface>();
    const auto * tradeRoute = GetSubject()->QueryInterface<GameEffects::ITradeRouteInterface>();
    auto state = GameEffects::RequirementState::NeverMet;
    if (emergencyInterface && tradeRoute) {
        const auto * emergency = manager.EditEmergency(emergencyInterface->GetEmergency());
        const auto origin = tradeRoute->GetOriginCity().GetOwner();
        const auto destination = tradeRoute->GetDestinationCity().GetOwner();
        if (origin != destination && emergency->GetTarget() != origin &&
            emergency->GetTarget() != destination && emergency->ContainsPlayerID(origin)) {
            state = emergency->ContainsPlayerID(destination)
                ? GameEffects::RequirementState::AlwaysMet
                : GameEffects::RequirementState::NeverMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TradeRouteBetweenEmergencyMembers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>> autoregTradeRouteBetweenEmergencyMembers;
}
