#include "GameEffects/Requirements/TradeRouteDestinationIsCityState.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ITradeRouteInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/TradeRouteDestinationIsCityState.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9be0
const char * TradeRouteDestinationIsCityState::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_DESTINATION_IS_CITY_STATE";
}

// Linux XP2 RVA 0x23c9bf0
void TradeRouteDestinationIsCityState::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9c00
bool TradeRouteDestinationIsCityState::OnInitialize(const GameEffects::RequirementParameters &) {
    GameCore::Player::Manager& playerManager = GameCore::Player::Manager::GetInstance();
    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    GameEffects::ITradeRouteInterface* routeInterface =
        GetSubject()->QueryInterface<GameEffects::ITradeRouteInterface>();
    if (routeInterface) {
        const GameCore::PlayerTypes player2 = routeInterface->GetDestinationCity().GetOwner();
        const GameCore::Player::Instance* pPlayer2 = playerManager.GetValidPlayer(player2);
        if (pPlayer2)
            state = pPlayer2->IsMinor() ? GameEffects::RequirementState::AlwaysMet
                                        : GameEffects::RequirementState::NeverMet;
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/TradeRouteDestinationIsCityState.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteDestinationIsCityState>> autoregTradeRouteDestinationIsCityState;
}
