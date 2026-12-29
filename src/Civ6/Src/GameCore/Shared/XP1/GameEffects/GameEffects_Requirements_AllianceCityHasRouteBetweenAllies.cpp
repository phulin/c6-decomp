#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_AllianceCityHasRouteBetweenAllies.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameEffects/Requirements/AllianceCityHasRouteBetweenAllies.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23af9e0
void AllianceCityHasRouteBetweenAllies::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23afb30
// Linux XP2 RVA 0x23afbb0
AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    m_OnRouteStarted.Unsubscribe();
    m_OnRouteEnded.Unsubscribe();
}

// Linux XP2 RVA 0x23af9d0
const char* AllianceCityHasRouteBetweenAllies::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_CITY_HAS_TRADE_ROUTE_WITH_ALLY";
}

// Linux XP2 RVA 0x23af9f0
bool AllianceCityHasRouteBetweenAllies::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnRouteStarted = signals.OnTradeRouteStarted.Subscribe(
        // Linux XP2 RVA 0x240eee0
        [this](const GameCore::Player::CityID& from, const GameCore::Player::CityID& to) {
            OnRouteChanged(from, to.GetOwner());
        });
    m_OnRouteEnded = signals.OnTradeRouteEnded.Subscribe(
        // Linux XP2 RVA 0x240f030
        [this](GameCore::Player::Instance*, GameCore::Player::Instance* destination,
               GameCore::Player::CityID from, GameCore::Player::CityID, bool) {
            OnRouteChanged(from, destination->GetID());
        });
    return true;
}

// Linux XP2 RVA 0x23afbd0
RequirementState AllianceCityHasRouteBetweenAllies::Test() {
    GameCore::Context::Globals::GetGame();
    const auto* alliance = GetContext()->QueryInterface<IAllianceInterface>();
    auto state = RequirementState::NotMet;
    if (alliance) {
        const auto  c6b33 = alliance->GetAlliance(); auto& first = std::get<0>(c6b33); (void)first; auto& second = std::get<1>(c6b33); (void)second; auto& type = std::get<2>(c6b33); (void)type;
        const auto* view = GetSubject()->QueryInterface<ICityInterface>();
        const auto* city = view ? view->GetCity() : nullptr;
        if (city) {
            const auto ally = city->GetOwner() == first ? second : first;
            city->GetTrade().IterateOutgoingRoutes(
                // Linux XP2 RVA 0x240f140
                [&ally, &state](const GameCore::Trade::Route& route) {
                    const auto* destination = GameCore::City::CManager::GetCity(route.GetDestinationCity());
                    if (destination && destination->GetOwner() == ally) state = RequirementState::Met;
                });
        }
    }
    return state;
}

// Linux XP2 RVA 0x23afcd0
void AllianceCityHasRouteBetweenAllies::OnRouteChanged(GameCore::Player::CityID citya,
                                                        GameCore::PlayerTypes receivingPlayer) {
    GameCore::Context::Globals::GetGame();
    const auto* cityInterface = GetSubject()->QueryInterface<ICityInterface>();
    if (!cityInterface) return;

    const auto* city = cityInterface->GetCity();
    const auto* alliance = GetContext()->QueryInterface<IAllianceInterface>();
    if (!city || !alliance) return;

    const auto  c6b34 = alliance->GetAlliance(); auto& first = std::get<0>(c6b34); (void)first; auto& second = std::get<1>(c6b34); (void)second; auto& type = std::get<2>(c6b34); (void)type;
    const auto owner = cityInterface->GetCity()->GetOwner();
    if (citya == city->GetComponentID() &&
        receivingPlayer == (owner == first ? second : first)) {
        Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>> autoregAllianceCityHasRouteBetweenAllies;
}
