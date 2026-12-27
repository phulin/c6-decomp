#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Requirements/AllianceCityHasRouteBetweenAllies.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/AllianceCityHasRouteBetweenAllies.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>> autoregAllianceCityHasRouteBetweenAllies;
}
