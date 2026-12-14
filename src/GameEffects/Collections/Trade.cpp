#include "GameEffects/Collections/Trade.hpp"

namespace Simulation::Modifiers::Collections {

// Linux XP2 RVA 0x23ddb50
Object TradeRoster::MakeObject(const GameCore::Trade::Route& route) const {
    return active(route);
}

// Linux XP2 RVA 0x239a9d0
Object TradeRoster::MakeTradeRouteObject(WorkerCityID from, WorkerCityID to) const {
    return by_city(from, to);
}

// Linux XP2 RVA 0x239ab20
Object TradeRoster::MakePotentialTradeRouteObject(WorkerCityID from, WorkerCityID to) const {
    return potential(from, to);
}

}

namespace GameEffects::Collections {

// Linux XP2 RVA 0x239a320
std::string_view AllianceTradeRoutes::GetTypeName() { return "COLLECTION_ALLIANCE_TRADEROUTES"; }

// Linux XP2 RVA 0x239a340
bool AllianceTradeRoutes::OnInitialize() {
    Disconnect();
    handles_[0] = routes_.started.Subscribe(
        // Linux XP2 RVA 0x240b5a0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnTradeRouteAdded(from, to); });
    handles_[1] = routes_.preview.Subscribe(
        // Linux XP2 RVA 0x240b680
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnPotentialTradeRouteAdded(from, to); });
    handles_[2] = routes_.ended.Subscribe(
        // Linux XP2 RVA 0x240b7a0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnTradeRouteRemoved(from, to); });
    handles_[3] = routes_.finalized.Subscribe(
        // Linux XP2 RVA 0x240b8c0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnPotentialTradeRouteRemoved(from, to); });
    handles_[4] = routes_.cleared.Subscribe(
        // Linux XP2 RVA 0x240b9a0
        [this] { Invalidate(); });
    return true;
}

// Linux XP2 RVA 0x239a620
bool AllianceTradeRoutes::GetItems(Simulation::Modifiers::Objects& out) {
    const auto& game = routes_.game;
    const auto [a, b] = Allies();
    if (!a || !a->alive || !b || !b->alive) return true;
    out.reserve(game.CountOutgoingRoutes(a->id) + game.CountOutgoingRoutes(b->id) + game.CountTempRoutes());
    for (const auto* city : a->cities) {
        if (const auto* component = game.FindCityTrade(city->key)) component->IterateOutgoingRoutes(&game,
            // Linux XP2 RVA 0x240ba80
            [&](const GameCore::Trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
    }
    for (const auto* city : b->cities) {
        if (const auto* component = game.FindCityTrade(city->key)) component->IterateOutgoingRoutes(&game,
            // Linux XP2 RVA 0x240bbb0
            [&](const GameCore::Trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
    }
    game.IterateTempRoutes(
        // Linux XP2 RVA 0x240bce0
        [&](const GameCore::Trade::Route& route) {
            const auto from = route.GetOriginCity();
            if (from.owner == a->id || from.owner == b->id)
                out.push_back(routes_.MakePotentialTradeRouteObject(from, route.GetDestinationCity()));
        });
    return true;
}

// Linux XP2 RVA 0x239a930
void AllianceTradeRoutes::OnTradeRouteAdded(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto pair = groups_.AllianceFor(GetOwner());
    if (pair && pair->Contains(from.owner))
        AddItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239a9e0
void AllianceTradeRoutes::OnTradeRouteRemoved(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto pair = groups_.AllianceFor(GetOwner());
    if (pair && pair->Contains(from.owner))
        RemoveItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239aa80
void AllianceTradeRoutes::OnPotentialTradeRouteAdded(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto pair = groups_.AllianceFor(GetOwner());
    if (pair && pair->Contains(from.owner))
        AddItem(routes_.MakePotentialTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239ab30
void AllianceTradeRoutes::OnPotentialTradeRouteRemoved(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto pair = groups_.AllianceFor(GetOwner());
    if (pair && pair->Contains(from.owner))
        RemoveItem(routes_.MakePotentialTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d0a0
std::string_view EmergencyTradeRoutes::GetTypeName() { return "COLLECTION_EMERGENCY_TRADE_ROUTES"; }

// Linux XP2 RVA 0x239d0c0
bool EmergencyTradeRoutes::OnInitialize() {
    Disconnect();
    m_OnTradeRouteAddedEventHandle = routes_.started.SubscribeHandle(
        // Linux XP2 RVA 0x240cbf0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnTradeRouteAdded(from, to); });
    m_OnFakeTradeRouteAddedEventHandle = routes_.preview.SubscribeHandle(
        // Linux XP2 RVA 0x240ccd0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnPotentialTradeRouteAdded(from, to); });
    m_OnTradeRouteRemovedEventHandle = routes_.ended.SubscribeHandle(
        // Linux XP2 RVA 0x240cdf0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnTradeRouteRemoved(from, to); });
    m_OnFakeTradeRouteRemovedEventHandle = routes_.finalized.SubscribeHandle(
        // Linux XP2 RVA 0x240cf10
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnPotentialTradeRouteRemoved(from, to); });
    m_OnFakeTradeRoutesClearedEventHandle = routes_.cleared.SubscribeHandle(
        // Linux XP2 RVA 0x240cff0
        [this] { Invalidate(); });
    return true;
}

// Linux XP2 RVA 0x239d3a0
bool EmergencyTradeRoutes::GetItems(Simulation::Modifiers::Objects& out) {
    const auto& game = routes_.game;
    const auto* event = routes_.groups.EditEvent(GetOwner());
    if (!event || event->target == -1) return true;
    const auto* target = routes_.groups.roster.player(event->target);
    std::size_t count = target ? game.CountOutgoingRoutes(target->id) : 0;
    for (auto id : event->members)
        if (const auto* p = routes_.groups.roster.player(id)) count += game.CountOutgoingRoutes(p->id);
    out.reserve(count + game.CountTempRoutes());
    if (target) {
        for (const auto* city : target->cities) {
            if (const auto* component = game.FindCityTrade(city->key)) component->IterateOutgoingRoutes(&game,
                // Linux XP2 RVA 0x240d0d0
                [&](const GameCore::Trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
        }
    }
    for (auto id : event->members) {
        const auto* player = routes_.groups.roster.player(id);
        if (!player) continue;
        for (const auto* city : player->cities) {
            if (const auto* component = game.FindCityTrade(city->key)) component->IterateOutgoingRoutes(&game,
                // Linux XP2 RVA 0x240d200
                [&](const GameCore::Trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
        }
    }
    game.IterateTempRoutes(
        // Linux XP2 RVA 0x240d330
        [&](const GameCore::Trade::Route& route) {
            const auto from = route.GetOriginCity();
            if (event->ContainsPlayerID(from.owner))
                out.push_back(routes_.MakePotentialTradeRouteObject(from, route.GetDestinationCity()));
        });
    return true;
}

// Linux XP2 RVA 0x239d700
void EmergencyTradeRoutes::OnTradeRouteAdded(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto* event = routes_.groups.Event(GetOwner());
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        AddItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d7d0
void EmergencyTradeRoutes::OnTradeRouteRemoved(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto* event = routes_.groups.Event(GetOwner());
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        RemoveItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d8a0
void EmergencyTradeRoutes::OnPotentialTradeRouteAdded(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto* event = routes_.groups.Event(GetOwner());
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        AddItem(routes_.MakePotentialTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d970
void EmergencyTradeRoutes::OnPotentialTradeRouteRemoved(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto* event = routes_.groups.Event(GetOwner());
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        RemoveItem(routes_.MakePotentialTradeRouteObject(from, to));
}

} // namespace GameEffects::Collections

namespace Simulation::Modifiers::Collections {

std::optional<CollectionFactory> TradeRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name != GameEffects::Collections::AllianceTradeRoutes::GetTypeName() && name != GameEffects::Collections::EmergencyTradeRoutes::GetTypeName()) return {};
    const bool alliance = name == GameEffects::Collections::AllianceTradeRoutes::GetTypeName();
    return CollectionFactory{type, [this, alliance](const Object& owner) {
        std::shared_ptr<GameEffects::Collections::SimpleCollection> result;
        if (alliance) result = std::make_shared<GameEffects::Collections::AllianceTradeRoutes>(*this);
        else result = std::make_shared<GameEffects::Collections::EmergencyTradeRoutes>(*this);
        return result->Initialize(owner) ? result : nullptr;
    }};
}

} // namespace Simulation::Modifiers::Collections

namespace GameEffects::Collections {

// Linux XP2 RVA 0x25642e0
AllianceTradeRoutes::AllianceTradeRoutes(Simulation::Modifiers::Collections::TradeRoster& roster) : Simulation::Modifiers::Collections::DiplomaticCollection(roster.groups), routes_(roster) {}

// Linux XP2 RVA 0x239a210
// Linux XP2 RVA 0x239a300
AllianceTradeRoutes::~AllianceTradeRoutes() = default;

// Linux XP2 RVA 0x239a330
void AllianceTradeRoutes::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2569e60
EmergencyTradeRoutes::EmergencyTradeRoutes(Simulation::Modifiers::Collections::TradeRoster& roster) : routes_(roster) {}

// Linux XP2 RVA 0x239cf90
// Linux XP2 RVA 0x239d080
EmergencyTradeRoutes::~EmergencyTradeRoutes() { Disconnect(); }

void EmergencyTradeRoutes::Disconnect() {
    m_OnTradeRouteAddedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteAddedEventHandle.Unsubscribe();
    m_OnTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRouteRemovedEventHandle.Unsubscribe();
    m_OnFakeTradeRoutesClearedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x239d0b0
void EmergencyTradeRoutes::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Collections
