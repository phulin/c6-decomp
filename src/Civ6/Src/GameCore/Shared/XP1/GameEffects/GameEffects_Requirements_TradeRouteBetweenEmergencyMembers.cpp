#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_TradeRouteBetweenEmergencyMembers.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>> autoregTradeRouteBetweenEmergencyMembers;
}
