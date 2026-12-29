#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_TradeRouteBetweenEmergencyMemberAndTarget.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>> autoregTradeRouteBetweenEmergencyMemberAndTarget;
}
