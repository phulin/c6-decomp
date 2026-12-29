#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_TradeRouteBetweenAllianceMembers.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameEffects/Requirements/TradeRouteBetweenAllianceMembers.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9870
const char * TradeRouteBetweenAllianceMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS";
}

// Linux XP2 RVA 0x23c9880
void TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9890
bool TradeRouteBetweenAllianceMembers::OnInitialize(const GameEffects::RequirementParameters &) {
    RequirementState state = RequirementState::NeverMet;
    auto* allianceInterface = GetContext()->QueryInterface<IAllianceInterface>();
    if (allianceInterface) {
        auto alliance = allianceInterface->GetAlliance();
        const auto playera = std::get<0>(alliance);
        const auto playerb = std::get<1>(alliance);
        const auto alliancetype = std::get<2>(alliance);
        (void)alliancetype;

        auto* routeInterface = GetSubject()->QueryInterface<ITradeRouteInterface>();
        if (routeInterface) {
            if ((routeInterface->GetOriginCity().GetOwner() == playera &&
                 routeInterface->GetDestinationCity().GetOwner() == playerb) ||
                (routeInterface->GetOriginCity().GetOwner() == playerb &&
                 routeInterface->GetDestinationCity().GetOwner() == playera)) {
                state = RequirementState::AlwaysMet;
            }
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>> autoregTradeRouteBetweenAllianceMembers;
}
