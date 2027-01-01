#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Collections_AllianceTradeRoutes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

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

// Linux XP2 RVA 0x239a210
// Linux XP2 RVA 0x239a300
AllianceTradeRoutes::~AllianceTradeRoutes() {
    m_OnTradeRouteAddedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteAddedEventHandle.Unsubscribe();
    m_OnTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRoutesClearedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239a320
const char* AllianceTradeRoutes::GetTypeName() { return "COLLECTION_ALLIANCE_TRADEROUTES"; }

// Linux XP2 RVA 0x239a330
void AllianceTradeRoutes::GetTypeInfo(TypeInfo&) {}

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

// Linux XP2 RVA 0x239a620
bool AllianceTradeRoutes::GetItems(ModifierObjectReferenceList& items) {
    auto& playerManager = GameCore::Player::Manager::GetInstance();
    const auto& tradeManager = GameCore::Trade::Manager::Get();

    auto* allianceInterface = GetOwner()->QueryInterface<IAllianceInterface>();
    if (allianceInterface != nullptr) {
        const auto alliance = allianceInterface->GetAlliance();

        auto* player1 = playerManager.EditValidPlayer(std::get<0>(alliance));
        auto* player2 = playerManager.EditValidPlayer(std::get<1>(alliance));

        unsigned int count = 0;

        if (player1 != nullptr && player1->IsAlive() && player2 != nullptr && player2->IsAlive()) {
            count += player1->GetTrade().CountOutgoingRoutes();
            count += player2->GetTrade().CountOutgoingRoutes();
            count += tradeManager.CountTempRoutes();

            items.reserve(count);

            const auto& playerCities = player1->GetCities();
            for (auto singleCity = playerCities.begin(); singleCity != playerCities.end(); singleCity++) {
                singleCity->GetTrade().IterateOutgoingRoutes(
                    // Linux XP2 RVA 0x240ba80
                    [&items](const GameCore::Trade::Route& route) { items.emplace_back(MakeObject(&route)); });
            }

            const auto& playerCities2 = player2->GetCities();
            for (auto singleCity = playerCities2.begin(); singleCity != playerCities2.end(); singleCity++) {
                singleCity->GetTrade().IterateOutgoingRoutes(
                    // Linux XP2 RVA 0x240bbb0
                    [&items](const GameCore::Trade::Route& route) { items.emplace_back(MakeObject(&route)); });
            }

            tradeManager.IterateTempRoutes(
                // Linux XP2 RVA 0x240bce0
                [&](const GameCore::Trade::Route& route) {
                    const auto origin = route.GetOriginCity();
                    if (origin.GetOwner() == player1->GetID() || origin.GetOwner() == player2->GetID())
                        items.emplace_back(MakePotentialTradeRouteObject(route.GetOriginCity(), route.GetDestinationCity()));
                });
        }
    }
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

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllianceTradeRoutes>> autoregAllianceTradeRoutes;

} // namespace
