#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_TradeRouteDestinationIsCityState.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::TradeRouteDestinationIsCityState>> autoregTradeRouteDestinationIsCityState;
}
