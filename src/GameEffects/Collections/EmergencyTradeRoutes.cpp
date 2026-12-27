#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Collections/EmergencyTradeRoutes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/EmergencyTradeRoutes.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239d0b0
void EmergencyTradeRoutes::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239d0a0
const char* EmergencyTradeRoutes::GetTypeName() { return "COLLECTION_EMERGENCY_TRADE_ROUTES"; }

// Linux XP2 RVA 0x239cf90
// Linux XP2 RVA 0x239d080
EmergencyTradeRoutes::~EmergencyTradeRoutes() {
    m_OnTradeRouteAddedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteAddedEventHandle.Unsubscribe();
    m_OnTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRoutesClearedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239d0c0
bool EmergencyTradeRoutes::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnTradeRouteAddedEventHandle = signals.OnTradeRouteStarted.Subscribe(
        // Linux XP2 RVA 0x240cbf0
        [this](const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
            OnTradeRouteAdded(start, end);
        });
    m_OnFakeTradeRouteAddedEventHandle = signals.OnPotentialTradeRouteStarted.Subscribe(
        // Linux XP2 RVA 0x240ccd0
        [this](const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
            OnPotentialTradeRouteAdded(start, end);
        });
    m_OnTradeRouteRemovedEventHandle = signals.OnTradeRouteEnded.Subscribe(
        // Linux XP2 RVA 0x240cdf0
        [this](GameCore::Player::Instance*, GameCore::Player::Instance*,
               GameCore::Player::CityID start, GameCore::Player::CityID end, bool) {
            OnTradeRouteRemoved(start, end);
        });
    m_OnFakeTradeRouteRemovedEventHandle = signals.OnPotentialTradeRouteEnded.Subscribe(
        // Linux XP2 RVA 0x240cf10
        [this](GameCore::Player::Instance*, GameCore::Player::Instance*,
               GameCore::Player::CityID start, GameCore::Player::CityID end) {
            OnPotentialTradeRouteRemoved(start, end);
        });
    m_OnFakeTradeRoutesClearedEventHandle = signals.OnPotentialTradeRoutesCleared.Subscribe(
        // Linux XP2 RVA 0x240cff0
        [this]() {
            SimpleCollection::Invalidate();
        });
    return true;
}

// Linux XP2 RVA 0x239d3a0
bool EmergencyTradeRoutes::GetItems(ModifierObjectReferenceList& items) {
    auto& manager = GameCore::Emergency::Manager::Edit();
    auto& players = GameCore::Player::Manager::GetInstance();
    const auto& trade = GameCore::Trade::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return true;
    auto* emergency = manager.EditEmergency(owner->GetEmergency());
    if (!emergency) return true;
    if (emergency->GetTarget() == GameCore::PlayerTypes::NO_PLAYER) return true;
    auto* target = players.EditValidPlayer(emergency->GetTarget());
    uint count = target ? target->GetTrade().CountOutgoingRoutes() : 0;
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it)
        if (auto* member = players.EditValidPlayer(*it)) count += member->GetTrade().CountOutgoingRoutes();
    count += trade.CountTempRoutes();
    items.reserve(count);
    if (target) {
        const auto& cities = target->GetCities();
        for (auto it = cities.begin(); it != cities.end(); it++) {
            it->GetTrade().IterateOutgoingRoutes(
                // Linux XP2 RVA 0x240d0d0
                [&items](const GameCore::Trade::Route& route) { items.emplace_back(MakeObject(&route)); });
        }
    }
    for (auto it = emergency->GetMemberPlayers(); it != emergency->GetMemberPlayersEnd(); ++it) {
        auto* member = players.EditValidPlayer(*it);
        if (!member) continue;
        const auto& cities = member->GetCities();
        for (auto city = cities.begin(); city != cities.end(); city++) {
            city->GetTrade().IterateOutgoingRoutes(
                // Linux XP2 RVA 0x240d200
                [&items](const GameCore::Trade::Route& route) { items.emplace_back(MakeObject(&route)); });
        }
    }
    trade.IterateTempRoutes(
        // Linux XP2 RVA 0x240d330
        [&](const GameCore::Trade::Route& route) {
            const auto origin = route.GetOriginCity();
            if (emergency->ContainsPlayerID(origin.GetOwner()))
                items.emplace_back(MakePotentialTradeRouteObject(route.GetOriginCity(), route.GetDestinationCity()));
        });
    return true;
}

// Linux XP2 RVA 0x239d700
void EmergencyTradeRoutes::OnTradeRouteAdded(const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto* emergency = manager.GetEmergency(owner->GetEmergency());
    if (emergency && (emergency->ContainsPlayerID(origin.GetOwner()) ||
                      emergency->ContainsPlayerID(destination.GetOwner())))
        SimpleCollection::AddItem(MakeTradeRouteObject(origin, destination));
}

// Linux XP2 RVA 0x239d7d0
void EmergencyTradeRoutes::OnTradeRouteRemoved(const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto* emergency = manager.GetEmergency(owner->GetEmergency());
    if (emergency && (emergency->ContainsPlayerID(origin.GetOwner()) ||
                      emergency->ContainsPlayerID(destination.GetOwner())))
        SimpleCollection::RemoveItem(MakeTradeRouteObject(origin, destination));
}

// Linux XP2 RVA 0x239d8a0
void EmergencyTradeRoutes::OnPotentialTradeRouteAdded(const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto* emergency = manager.GetEmergency(owner->GetEmergency());
    if (emergency && (emergency->ContainsPlayerID(origin.GetOwner()) ||
                      emergency->ContainsPlayerID(destination.GetOwner())))
        SimpleCollection::AddItem(MakePotentialTradeRouteObject(origin, destination));
}

// Linux XP2 RVA 0x239d970
void EmergencyTradeRoutes::OnPotentialTradeRouteRemoved(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto* emergency = manager.GetEmergency(owner->GetEmergency());
    if (emergency && (emergency->ContainsPlayerID(start.GetOwner()) ||
                      emergency->ContainsPlayerID(end.GetOwner())))
        SimpleCollection::RemoveItem(MakePotentialTradeRouteObject(start, end));
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/EmergencyTradeRoutes.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>> autoregEmergencyTradeRoutes;
}
