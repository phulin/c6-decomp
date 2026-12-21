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

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9870
const char * TradeRouteBetweenAllianceMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS";
}

// Linux XP2 RVA 0x23c9880
void TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9890
bool TradeRouteBetweenAllianceMembers::OnInitialize(const GameEffects::RequirementParameters &) {
    auto state = GameEffects::RequirementState::NeverMet;
    const auto * alliance = GetContext()->QueryInterface<GameEffects::IAllianceInterface>();
    if (alliance) {
        const auto [first, second, type] = alliance->GetAlliance();
        const auto * route = GetSubject()->QueryInterface<GameEffects::ITradeRouteInterface>();
        if (route) {
            state = (route->GetOriginCity().GetOwner() == first && route->GetDestinationCity().GetOwner() == second) ||
                            (route->GetOriginCity().GetOwner() == second && route->GetDestinationCity().GetOwner() == first)
                        ? GameEffects::RequirementState::AlwaysMet
                        : GameEffects::RequirementState::NeverMet;
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
