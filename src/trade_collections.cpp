#include "c6/trade_collections.hpp"

namespace c6::modifiers::collections {

// Linux XP2 RVA 0x23ddb50
Object TradeRoster::MakeObject(const trade::Route& route) const {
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

// Linux XP2 RVA 0x239a320
std::string_view AllianceTradeRoutes::GetTypeName() { return "COLLECTION_ALLIANCE_TRADEROUTES"; }

// Linux XP2 RVA 0x239a340
bool AllianceTradeRoutes::OnInitialize() {
    Disconnect();
    handles_[0] = routes_.started.Subscribe(
        // Linux XP2 RVA 0x240b5a0
        [this](WorkerCityID from, WorkerCityID to) { OnTradeRouteAdded(from, to); });
    handles_[1] = routes_.preview.Subscribe(
        // Linux XP2 RVA 0x240b680
        [this](WorkerCityID from, WorkerCityID to) { OnPotentialTradeRouteAdded(from, to); });
    handles_[2] = routes_.ended.Subscribe(
        // Linux XP2 RVA 0x240b7a0
        [this](WorkerCityID from, WorkerCityID to) { OnTradeRouteRemoved(from, to); });
    handles_[3] = routes_.finalized.Subscribe(
        // Linux XP2 RVA 0x240b8c0
        [this](WorkerCityID from, WorkerCityID to) { OnPotentialTradeRouteRemoved(from, to); });
    handles_[4] = routes_.cleared.Subscribe(
        // Linux XP2 RVA 0x240b9a0
        [this] { Invalidate(); });
    return true;
}

// Linux XP2 RVA 0x239a620
bool AllianceTradeRoutes::GetItems(Objects& out) {
    const auto& game = routes_.game;
    const auto [a, b] = Allies();
    if (!a || !a->alive || !b || !b->alive) return true;
    out.reserve(game.CountOutgoingRoutes(a->id) + game.CountOutgoingRoutes(b->id) + game.CountTempRoutes());
    for (const auto* city : a->cities) {
        trade::CityTrade{city->key}.IterateOutgoingRoutes(&game,
            // Linux XP2 RVA 0x240ba80
            [&](const trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
    }
    for (const auto* city : b->cities) {
        trade::CityTrade{city->key}.IterateOutgoingRoutes(&game,
            // Linux XP2 RVA 0x240bbb0
            [&](const trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
    }
    game.IterateTempRoutes(
        // Linux XP2 RVA 0x240bce0
        [&](const trade::Route& route) {
            const auto from = route.GetOriginCity();
            if (from.owner == a->id || from.owner == b->id)
                out.push_back(routes_.MakePotentialTradeRouteObject(from, route.GetDestinationCity()));
        });
    return true;
}

// Linux XP2 RVA 0x239a930
void AllianceTradeRoutes::OnTradeRouteAdded(WorkerCityID from, WorkerCityID to) {
    const auto pair = groups_.alliance(GetOwner());
    if (pair && pair->Contains(from.owner))
        AddItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239a9e0
void AllianceTradeRoutes::OnTradeRouteRemoved(WorkerCityID from, WorkerCityID to) {
    const auto pair = groups_.alliance(GetOwner());
    if (pair && pair->Contains(from.owner))
        RemoveItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239aa80
void AllianceTradeRoutes::OnPotentialTradeRouteAdded(WorkerCityID from, WorkerCityID to) {
    const auto pair = groups_.alliance(GetOwner());
    if (pair && pair->Contains(from.owner))
        AddItem(routes_.MakePotentialTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239ab30
void AllianceTradeRoutes::OnPotentialTradeRouteRemoved(WorkerCityID from, WorkerCityID to) {
    const auto pair = groups_.alliance(GetOwner());
    if (pair && pair->Contains(from.owner))
        RemoveItem(routes_.MakePotentialTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d0a0
std::string_view EmergencyTradeRoutes::GetTypeName() { return "COLLECTION_EMERGENCY_TRADE_ROUTES"; }

// Linux XP2 RVA 0x239d0c0
bool EmergencyTradeRoutes::OnInitialize() {
    Disconnect();
    handles_[0] = routes_.started.Subscribe(
        // Linux XP2 RVA 0x240cbf0
        [this](WorkerCityID from, WorkerCityID to) { OnTradeRouteAdded(from, to); });
    handles_[1] = routes_.preview.Subscribe(
        // Linux XP2 RVA 0x240ccd0
        [this](WorkerCityID from, WorkerCityID to) { OnPotentialTradeRouteAdded(from, to); });
    handles_[2] = routes_.ended.Subscribe(
        // Linux XP2 RVA 0x240cdf0
        [this](WorkerCityID from, WorkerCityID to) { OnTradeRouteRemoved(from, to); });
    handles_[3] = routes_.finalized.Subscribe(
        // Linux XP2 RVA 0x240cf10
        [this](WorkerCityID from, WorkerCityID to) { OnPotentialTradeRouteRemoved(from, to); });
    handles_[4] = routes_.cleared.Subscribe(
        // Linux XP2 RVA 0x240cff0
        [this] { Invalidate(); });
    return true;
}

// Linux XP2 RVA 0x239d3a0
bool EmergencyTradeRoutes::GetItems(Objects& out) {
    const auto& game = routes_.game;
    const auto* event = EditEvent();
    if (!event || event->target == -1) return true;
    const auto* target = data_.player(event->target);
    std::size_t count = target ? game.CountOutgoingRoutes(target->id) : 0;
    for (auto id : event->members)
        if (const auto* p = data_.player(id)) count += game.CountOutgoingRoutes(p->id);
    out.reserve(count + game.CountTempRoutes());
    if (target) {
        for (const auto* city : target->cities) {
            trade::CityTrade{city->key}.IterateOutgoingRoutes(&game,
                // Linux XP2 RVA 0x240d0d0
                [&](const trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
        }
    }
    for (auto id : event->members) {
        const auto* player = data_.player(id);
        if (!player) continue;
        for (const auto* city : player->cities) {
            trade::CityTrade{city->key}.IterateOutgoingRoutes(&game,
                // Linux XP2 RVA 0x240d200
                [&](const trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
        }
    }
    game.IterateTempRoutes(
        // Linux XP2 RVA 0x240d330
        [&](const trade::Route& route) {
            const auto from = route.GetOriginCity();
            if (event->ContainsPlayerID(from.owner))
                out.push_back(routes_.MakePotentialTradeRouteObject(from, route.GetDestinationCity()));
        });
    return true;
}

// Linux XP2 RVA 0x239d700
void EmergencyTradeRoutes::OnTradeRouteAdded(WorkerCityID from, WorkerCityID to) {
    const auto* event = Event();
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        AddItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d7d0
void EmergencyTradeRoutes::OnTradeRouteRemoved(WorkerCityID from, WorkerCityID to) {
    const auto* event = Event();
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        RemoveItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d8a0
void EmergencyTradeRoutes::OnPotentialTradeRouteAdded(WorkerCityID from, WorkerCityID to) {
    const auto* event = Event();
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        AddItem(routes_.MakePotentialTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d970
void EmergencyTradeRoutes::OnPotentialTradeRouteRemoved(WorkerCityID from, WorkerCityID to) {
    const auto* event = Event();
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        RemoveItem(routes_.MakePotentialTradeRouteObject(from, to));
}

std::optional<CollectionFactory> TradeRoster::Factory(std::uint32_t type, std::string_view name) {
    if (name != AllianceTradeRoutes::GetTypeName() && name != EmergencyTradeRoutes::GetTypeName()) return {};
    const bool alliance = name == AllianceTradeRoutes::GetTypeName();
    return CollectionFactory{type, [this, alliance](const Object& owner) {
        std::shared_ptr<SimpleCollection> result;
        if (alliance) result = std::make_shared<AllianceTradeRoutes>(*this);
        else result = std::make_shared<EmergencyTradeRoutes>(*this);
        return result->Initialize(owner) ? result : nullptr;
    }};
}

} // namespace c6::modifiers::collections

#if 0 // XP2 scaffold
// GameEffects::Collections::AllianceTradeRoutes
// XP2 pending 0x25642e0
c6::modifiers::collections::AllianceTradeRoutes::AllianceTradeRoutes() {
    throw "TODO: reconstruct 0x25642e0";
}
// XP2 pending 0x239a210
c6::modifiers::collections::AllianceTradeRoutes::~AllianceTradeRoutes() {
    throw "TODO: reconstruct 0x239a210";
}
// XP2 pending 0x239a300
c6::modifiers::collections::AllianceTradeRoutes::~AllianceTradeRoutes() {
    throw "TODO: reconstruct 0x239a300";
}
// XP2 pending 0x239a330
void c6::modifiers::collections::AllianceTradeRoutes::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239a330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyTradeRoutes
// XP2 pending 0x2569e60
c6::modifiers::collections::EmergencyTradeRoutes::EmergencyTradeRoutes() {
    throw "TODO: reconstruct 0x2569e60";
}
// XP2 pending 0x239cf90
c6::modifiers::collections::EmergencyTradeRoutes::~EmergencyTradeRoutes() {
    throw "TODO: reconstruct 0x239cf90";
}
// XP2 pending 0x239d080
c6::modifiers::collections::EmergencyTradeRoutes::~EmergencyTradeRoutes() {
    throw "TODO: reconstruct 0x239d080";
}
// XP2 pending 0x239d0b0
void c6::modifiers::collections::EmergencyTradeRoutes::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x239d0b0";
}
#endif // XP2 scaffold
