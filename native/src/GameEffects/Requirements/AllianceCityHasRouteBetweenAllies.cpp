#include "GameEffects/Requirements/AllianceCityHasRouteBetweenAllies.hpp"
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
               const GameCore::Player::CityID& from, const GameCore::Player::CityID&, bool) {
            OnRouteChanged(from, destination->GetID());
        });
    return true;
}

} // namespace GameEffects::Requirements
