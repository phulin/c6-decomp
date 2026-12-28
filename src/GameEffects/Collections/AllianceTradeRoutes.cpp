#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/Collections/AllianceTradeRoutes.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Trade/Route.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllianceTradeRoutes.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239a330
void AllianceTradeRoutes::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x239a320
const char* AllianceTradeRoutes::GetTypeName() { return "COLLECTION_ALLIANCE_TRADEROUTES"; }

// Linux XP2 RVA 0x239a210
// Linux XP2 RVA 0x239a300
AllianceTradeRoutes::~AllianceTradeRoutes() {
    m_OnTradeRouteAddedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteAddedEventHandle.Unsubscribe();
    m_OnTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRoutesClearedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239a620
bool AllianceTradeRoutes::GetItems(ModifierObjectReferenceList& items) {
    auto& players = GameCore::Player::Manager::GetInstance();
    const auto& trade = GameCore::Trade::Manager::Get();
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return true;
    const auto alliance = owner->GetAlliance();
    auto* second = players.EditValidPlayer(std::get<1>(alliance));
    auto* first = players.EditValidPlayer(std::get<0>(alliance));
    if (!first || !first->IsAlive() || !second || !second->IsAlive()) return true;
    unsigned int count = static_cast<unsigned int>(first->GetTrade().CountOutgoingRoutes() +
                                                   second->GetTrade().CountOutgoingRoutes());
    count += trade.CountTempRoutes();
    items.reserve(count);
    const auto& firstCities = first->GetCities();
    for (auto city = firstCities.begin(); city != firstCities.end(); city++) {
        city->GetTrade().IterateOutgoingRoutes(
            // Linux XP2 RVA 0x240ba80
            [&items](const GameCore::Trade::Route& route) { items.emplace_back(MakeObject(&route)); });
    }
    const auto& secondCities = second->GetCities();
    for (auto city = secondCities.begin(); city != secondCities.end(); city++) {
        city->GetTrade().IterateOutgoingRoutes(
            // Linux XP2 RVA 0x240bbb0
            [&items](const GameCore::Trade::Route& route) { items.emplace_back(MakeObject(&route)); });
    }
    trade.IterateTempRoutes(
        // Linux XP2 RVA 0x240bce0
        [&](const GameCore::Trade::Route& route) {
            const auto origin = route.GetOriginCity();
            if (origin.GetOwner() == first->GetID() || origin.GetOwner() == second->GetID())
                items.emplace_back(MakePotentialTradeRouteObject(route.GetOriginCity(), route.GetDestinationCity()));
        });
    return true;
}

// Linux XP2 RVA 0x239a340
bool AllianceTradeRoutes::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnTradeRouteAddedEventHandle = signals.OnTradeRouteStarted.Subscribe(
        // Linux XP2 RVA 0x240b5a0
        [this](const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
            OnTradeRouteAdded(start, end);
        });
    m_OnFakeTradeRouteAddedEventHandle = signals.OnPotentialTradeRouteStarted.Subscribe(
        // Linux XP2 RVA 0x240b680
        [this](const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
            OnPotentialTradeRouteAdded(start, end);
        });
    m_OnTradeRouteRemovedEventHandle = signals.OnTradeRouteEnded.Subscribe(
        // Linux XP2 RVA 0x240b7a0
        [this](GameCore::Player::Instance*, GameCore::Player::Instance*,
               GameCore::Player::CityID start, GameCore::Player::CityID end, bool) {
            OnTradeRouteRemoved(start, end);
        });
    m_OnFakeTradeRouteRemovedEventHandle = signals.OnPotentialTradeRouteEnded.Subscribe(
        // Linux XP2 RVA 0x240b8c0
        [this](GameCore::Player::Instance*, GameCore::Player::Instance*,
               GameCore::Player::CityID start, GameCore::Player::CityID end) {
            OnPotentialTradeRouteRemoved(start, end);
        });
    m_OnFakeTradeRoutesClearedEventHandle = signals.OnPotentialTradeRoutesCleared.Subscribe(
        // Linux XP2 RVA 0x240b9a0
        [this]() {
            Invalidate();
        });
    return true;
}

// Linux XP2 RVA 0x239a930
void AllianceTradeRoutes::OnTradeRouteAdded(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return;
    const auto alliance = owner->GetAlliance();
    if (start.GetOwner() == std::get<0>(alliance) || start.GetOwner() == std::get<1>(alliance))
        SimpleCollection::AddItem(MakeTradeRouteObject(start, end));
}

// Linux XP2 RVA 0x239a9e0
void AllianceTradeRoutes::OnTradeRouteRemoved(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return;
    const auto alliance = owner->GetAlliance();
    if (start.GetOwner() == std::get<0>(alliance) || start.GetOwner() == std::get<1>(alliance))
        SimpleCollection::RemoveItem(MakeTradeRouteObject(start, end));
}

// Linux XP2 RVA 0x239aa80
void AllianceTradeRoutes::OnPotentialTradeRouteAdded(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return;
    const auto alliance = owner->GetAlliance();
    if (start.GetOwner() == std::get<0>(alliance) || start.GetOwner() == std::get<1>(alliance))
        SimpleCollection::AddItem(MakePotentialTradeRouteObject(start, end));
}

// Linux XP2 RVA 0x239ab30
void AllianceTradeRoutes::OnPotentialTradeRouteRemoved(const GameCore::Player::CityID& start, const GameCore::Player::CityID& end) {
    auto* owner = GetOwner()->QueryInterface<IAllianceInterface>();
    if (!owner) return;
    const auto alliance = owner->GetAlliance();
    if (start.GetOwner() == std::get<0>(alliance) || start.GetOwner() == std::get<1>(alliance))
        SimpleCollection::RemoveItem(MakePotentialTradeRouteObject(start, end));
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllianceTradeRoutes.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>> autoregAllianceTradeRoutes;
}
