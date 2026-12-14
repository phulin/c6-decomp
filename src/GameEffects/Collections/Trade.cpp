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
        GameCore::City::Trade{city->key}.IterateOutgoingRoutes(&game,
            // Linux XP2 RVA 0x240ba80
            [&](const GameCore::Trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
    }
    for (const auto* city : b->cities) {
        GameCore::City::Trade{city->key}.IterateOutgoingRoutes(&game,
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
    handles_[0] = routes_.started.Subscribe(
        // Linux XP2 RVA 0x240cbf0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnTradeRouteAdded(from, to); });
    handles_[1] = routes_.preview.Subscribe(
        // Linux XP2 RVA 0x240ccd0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnPotentialTradeRouteAdded(from, to); });
    handles_[2] = routes_.ended.Subscribe(
        // Linux XP2 RVA 0x240cdf0
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnTradeRouteRemoved(from, to); });
    handles_[3] = routes_.finalized.Subscribe(
        // Linux XP2 RVA 0x240cf10
        [this](Simulation::WorkerCityID from, Simulation::WorkerCityID to) { OnPotentialTradeRouteRemoved(from, to); });
    handles_[4] = routes_.cleared.Subscribe(
        // Linux XP2 RVA 0x240cff0
        [this] { Invalidate(); });
    return true;
}

// Linux XP2 RVA 0x239d3a0
bool EmergencyTradeRoutes::GetItems(Simulation::Modifiers::Objects& out) {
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
            GameCore::City::Trade{city->key}.IterateOutgoingRoutes(&game,
                // Linux XP2 RVA 0x240d0d0
                [&](const GameCore::Trade::Route& route) { out.push_back(routes_.MakeObject(route)); });
        }
    }
    for (auto id : event->members) {
        const auto* player = data_.player(id);
        if (!player) continue;
        for (const auto* city : player->cities) {
            GameCore::City::Trade{city->key}.IterateOutgoingRoutes(&game,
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
    const auto* event = Event();
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        AddItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d7d0
void EmergencyTradeRoutes::OnTradeRouteRemoved(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto* event = Event();
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        RemoveItem(routes_.MakeTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d8a0
void EmergencyTradeRoutes::OnPotentialTradeRouteAdded(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto* event = Event();
    if (event && (event->ContainsPlayerID(from.owner) || event->ContainsPlayerID(to.owner)))
        AddItem(routes_.MakePotentialTradeRouteObject(from, to));
}

// Linux XP2 RVA 0x239d970
void EmergencyTradeRoutes::OnPotentialTradeRouteRemoved(Simulation::WorkerCityID from, Simulation::WorkerCityID to) {
    const auto* event = Event();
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

// XP2 pending 0x239cf90
// XP2 pending 0x239d080
void EmergencyTradeRoutes::Destruct() {
    /* XP2 assembly
    0x239cf90: push   rbp
    0x239cf91: push   r15
    0x239cf93: push   r14
    0x239cf95: push   r13
    0x239cf97: push   r12
    0x239cf99: push   rbx
    0x239cf9a: push   rax
    0x239cf9b: mov    rbx,rdi
    0x239cf9e: mov    rax,QWORD PTR [rip+0x1768ebb]        # 3b05e60 <vtable for GameEffects::Collections::EmergencyTradeRoutes+0xd4f00>
    0x239cfa5: add    rax,0x10
    0x239cfa9: mov    QWORD PTR [rbx],rax
    0x239cfac: lea    r14,[rbx+0x58]
    0x239cfb0: mov    rdi,r14
    0x239cfb3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cfb8: lea    r15,[rbx+0x78]
    0x239cfbc: mov    rdi,r15
    0x239cfbf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cfc4: lea    r12,[rbx+0x68]
    0x239cfc8: mov    rdi,r12
    0x239cfcb: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cfd0: lea    r13,[rbx+0x88]
    0x239cfd7: mov    rdi,r13
    0x239cfda: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cfdf: lea    rbp,[rbx+0x98]
    0x239cfe6: mov    rdi,rbp
    0x239cfe9: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239cfee: mov    rdi,rbp
    0x239cff1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cff6: mov    rdi,r13
    0x239cff9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239cffe: mov    rdi,r15
    0x239d001: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d006: mov    rdi,r12
    0x239d009: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d00e: mov    rdi,r14
    0x239d011: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d016: mov    rdi,rbx
    0x239d019: add    rsp,0x8
    0x239d01d: pop    rbx
    0x239d01e: pop    r12
    0x239d020: pop    r13
    0x239d022: pop    r14
    0x239d024: pop    r15
    0x239d026: pop    rbp
    0x239d027: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239d02c: mov    rbp,rax
    0x239d02f: lea    rdi,[rbx+0x98]
    0x239d036: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d03b: lea    rdi,[rbx+0x88]
    0x239d042: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d047: lea    rdi,[rbx+0x78]
    0x239d04b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d050: lea    rdi,[rbx+0x68]
    0x239d054: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d059: mov    rdi,r14
    0x239d05c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239d061: mov    rdi,rbx
    0x239d064: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239d069: mov    rdi,rbp
    0x239d06c: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239d080: push   rbx
    0x239d081: mov    rbx,rdi
    0x239d084: call   1e58900 <GameEffects::Collections::EmergencyTradeRoutes::~EmergencyTradeRoutes()@plt>
    0x239d089: mov    rdi,rbx
    0x239d08c: pop    rbx
    0x239d08d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x239cf90);
}

// Linux XP2 RVA 0x239d0b0
void EmergencyTradeRoutes::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2569e60
void EmergencyTradeRoutes::Construct() {
    /* XP2 assembly
    0x2569e60: push   rbp
    0x2569e61: push   r15
    0x2569e63: push   r14
    0x2569e65: push   r13
    0x2569e67: push   r12
    0x2569e69: push   rbx
    0x2569e6a: push   rax
    0x2569e6b: mov    rbx,rdi
    0x2569e6e: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x2569e73: mov    rax,QWORD PTR [rip+0x159bfe6]        # 3b05e60 <vtable for GameEffects::Collections::EmergencyTradeRoutes+0xd4f00>
    0x2569e7a: add    rax,0x10
    0x2569e7e: mov    QWORD PTR [rbx],rax
    0x2569e81: lea    r14,[rbx+0x58]
    0x2569e85: mov    rdi,r14
    0x2569e88: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2569e8d: lea    r15,[rbx+0x68]
    0x2569e91: mov    rdi,r15
    0x2569e94: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2569e99: lea    r13,[rbx+0x78]
    0x2569e9d: mov    rdi,r13
    0x2569ea0: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2569ea5: lea    rbp,[rbx+0x88]
    0x2569eac: mov    rdi,rbp
    0x2569eaf: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2569eb4: lea    rdi,[rbx+0x98]
    0x2569ebb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2569ec0: add    rsp,0x8
    0x2569ec4: pop    rbx
    0x2569ec5: pop    r12
    0x2569ec7: pop    r13
    0x2569ec9: pop    r14
    0x2569ecb: pop    r15
    0x2569ecd: pop    rbp
    0x2569ece: ret
    0x2569ecf: mov    r12,rax
    0x2569ed2: mov    rdi,rbp
    0x2569ed5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2569eda: jmp    2569edf
    0x2569edc: mov    r12,rax
    0x2569edf: mov    rdi,r13
    0x2569ee2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2569ee7: jmp    2569eec
    0x2569ee9: mov    r12,rax
    0x2569eec: mov    rdi,r15
    0x2569eef: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2569ef4: jmp    2569ef9
    0x2569ef6: mov    r12,rax
    0x2569ef9: mov    rdi,r14
    0x2569efc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2569f01: jmp    2569f06
    0x2569f03: mov    r12,rax
    0x2569f06: mov    rdi,rbx
    0x2569f09: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2569f0e: mov    rdi,r12
    0x2569f11: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2569e60);
}

} // namespace GameEffects::Collections
