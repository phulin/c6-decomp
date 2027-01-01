#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_EmergencyTradeRoutes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239cf90
// Linux XP2 RVA 0x239d080
EmergencyTradeRoutes::~EmergencyTradeRoutes() {
    m_OnTradeRouteAddedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteAddedEventHandle.Unsubscribe();
    m_OnTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRoutesClearedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239d0a0
const char* EmergencyTradeRoutes::GetTypeName() { return "COLLECTION_EMERGENCY_TRADE_ROUTES"; }

// Linux XP2 RVA 0x239d0b0
void EmergencyTradeRoutes::GetTypeInfo(TypeInfo&) {}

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
    if (owner) {
        const auto emergencyID = owner->GetEmergency();
        auto* emergency = manager.EditEmergency(emergencyID);
        if (emergency) {
            uint count = 0;
            if (emergency->GetTarget() != GameCore::PlayerTypes::NO_PLAYER) {
                auto* target = players.EditValidPlayer(emergency->GetTarget());
                if (target) count = target->GetTrade().CountOutgoingRoutes();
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
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x239d700
void EmergencyTradeRoutes::OnTradeRouteAdded(const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto emergencyId = owner->GetEmergency();
    const auto* emergency = manager.GetEmergency(emergencyId);
    if (emergency && (emergency->ContainsPlayerID(origin.GetOwner()) ||
                      emergency->ContainsPlayerID(destination.GetOwner())))
        SimpleCollection::AddItem(MakeTradeRouteObject(origin, destination));
}

// Linux XP2 RVA 0x239d7d0
void EmergencyTradeRoutes::OnTradeRouteRemoved(const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto emergencyId = owner->GetEmergency();
    const auto* emergency = manager.GetEmergency(emergencyId);
    if (emergency && (emergency->ContainsPlayerID(origin.GetOwner()) ||
                      emergency->ContainsPlayerID(destination.GetOwner())))
        SimpleCollection::RemoveItem(MakeTradeRouteObject(origin, destination));
}

// Linux XP2 RVA 0x239d8a0
void EmergencyTradeRoutes::OnPotentialTradeRouteAdded(const GameCore::Player::CityID& origin, const GameCore::Player::CityID& destination) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto emergencyId = owner->GetEmergency();
    const auto* emergency = manager.GetEmergency(emergencyId);
    if (emergency && (emergency->ContainsPlayerID(origin.GetOwner()) ||
                      emergency->ContainsPlayerID(destination.GetOwner())))
        SimpleCollection::AddItem(MakePotentialTradeRouteObject(origin, destination));
}

// Linux XP2 RVA 0x239d970
void EmergencyTradeRoutes::OnPotentialTradeRouteRemoved(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    const auto& manager = GameCore::Emergency::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IEmergencyInterface>();
    if (!owner) return;
    const auto emergencyId = owner->GetEmergency();
    const auto* emergency = manager.GetEmergency(emergencyId);
    if (emergency && (emergency->ContainsPlayerID(start.GetOwner()) ||
                      emergency->ContainsPlayerID(end.GetOwner())))
        SimpleCollection::RemoveItem(MakePotentialTradeRouteObject(start, end));
}

} // namespace GameEffects::Collections

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::EmergencyTradeRoutes>> autoregEmergencyTradeRoutes;

} // namespace
