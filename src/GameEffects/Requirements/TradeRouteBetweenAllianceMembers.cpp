#include "GameEffects/Requirements/TradeRouteBetweenAllianceMembers.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/ITradeRouteInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/CityID.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TradeRouteBetweenAllianceMembers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>> autoregTradeRouteBetweenAllianceMembers;
}
