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
    /* XP2 assembly
    0x25642e0: push   rbp
    0x25642e1: push   r15
    0x25642e3: push   r14
    0x25642e5: push   r13
    0x25642e7: push   r12
    0x25642e9: push   rbx
    0x25642ea: push   rax
    0x25642eb: mov    rbx,rdi
    0x25642ee: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25642f3: mov    rax,QWORD PTR [rip+0x15aac5e]        # 3b0ef58 <vtable for GameEffects::Collections::AllianceTradeRoutes+0xde598>
    0x25642fa: add    rax,0x10
    0x25642fe: mov    QWORD PTR [rbx],rax
    0x2564301: lea    r14,[rbx+0x58]
    0x2564305: mov    rdi,r14
    0x2564308: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256430d: lea    r15,[rbx+0x68]
    0x2564311: mov    rdi,r15
    0x2564314: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564319: lea    r13,[rbx+0x78]
    0x256431d: mov    rdi,r13
    0x2564320: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564325: lea    rbp,[rbx+0x88]
    0x256432c: mov    rdi,rbp
    0x256432f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564334: lea    rdi,[rbx+0x98]
    0x256433b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564340: add    rsp,0x8
    0x2564344: pop    rbx
    0x2564345: pop    r12
    0x2564347: pop    r13
    0x2564349: pop    r14
    0x256434b: pop    r15
    0x256434d: pop    rbp
    0x256434e: ret
    0x256434f: mov    r12,rax
    0x2564352: mov    rdi,rbp
    0x2564355: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256435a: jmp    256435f
    0x256435c: mov    r12,rax
    0x256435f: mov    rdi,r13
    0x2564362: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2564367: jmp    256436c
    0x2564369: mov    r12,rax
    0x256436c: mov    rdi,r15
    0x256436f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2564374: jmp    2564379
    0x2564376: mov    r12,rax
    0x2564379: mov    rdi,r14
    0x256437c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2564381: jmp    2564386
    0x2564383: mov    r12,rax
    0x2564386: mov    rdi,rbx
    0x2564389: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256438e: mov    rdi,r12
    0x2564391: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x25642e0";
}
// XP2 pending 0x239a210
c6::modifiers::collections::AllianceTradeRoutes::~AllianceTradeRoutes() {
    /* XP2 assembly
    0x239a210: push   rbp
    0x239a211: push   r15
    0x239a213: push   r14
    0x239a215: push   r13
    0x239a217: push   r12
    0x239a219: push   rbx
    0x239a21a: push   rax
    0x239a21b: mov    rbx,rdi
    0x239a21e: mov    rax,QWORD PTR [rip+0x1774d33]        # 3b0ef58 <vtable for GameEffects::Collections::AllianceTradeRoutes+0xde598>
    0x239a225: add    rax,0x10
    0x239a229: mov    QWORD PTR [rbx],rax
    0x239a22c: lea    r14,[rbx+0x58]
    0x239a230: mov    rdi,r14
    0x239a233: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a238: lea    r15,[rbx+0x78]
    0x239a23c: mov    rdi,r15
    0x239a23f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a244: lea    r12,[rbx+0x68]
    0x239a248: mov    rdi,r12
    0x239a24b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a250: lea    r13,[rbx+0x88]
    0x239a257: mov    rdi,r13
    0x239a25a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a25f: lea    rbp,[rbx+0x98]
    0x239a266: mov    rdi,rbp
    0x239a269: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a26e: mov    rdi,rbp
    0x239a271: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a276: mov    rdi,r13
    0x239a279: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a27e: mov    rdi,r15
    0x239a281: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a286: mov    rdi,r12
    0x239a289: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a28e: mov    rdi,r14
    0x239a291: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a296: mov    rdi,rbx
    0x239a299: add    rsp,0x8
    0x239a29d: pop    rbx
    0x239a29e: pop    r12
    0x239a2a0: pop    r13
    0x239a2a2: pop    r14
    0x239a2a4: pop    r15
    0x239a2a6: pop    rbp
    0x239a2a7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239a2ac: mov    rbp,rax
    0x239a2af: lea    rdi,[rbx+0x98]
    0x239a2b6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2bb: lea    rdi,[rbx+0x88]
    0x239a2c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2c7: lea    rdi,[rbx+0x78]
    0x239a2cb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2d0: lea    rdi,[rbx+0x68]
    0x239a2d4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2d9: mov    rdi,r14
    0x239a2dc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2e1: mov    rdi,rbx
    0x239a2e4: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239a2e9: mov    rdi,rbp
    0x239a2ec: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x239a210";
}
// XP2 pending 0x239a300
c6::modifiers::collections::AllianceTradeRoutes::~AllianceTradeRoutes() {
    /* XP2 assembly
    0x239a300: push   rbx
    0x239a301: mov    rbx,rdi
    0x239a304: call   1eb1530 <GameEffects::Collections::AllianceTradeRoutes::~AllianceTradeRoutes()@plt>
    0x239a309: mov    rdi,rbx
    0x239a30c: pop    rbx
    0x239a30d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239a300";
}
// XP2 pending 0x239a330
void c6::modifiers::collections::AllianceTradeRoutes::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239a330: ret
    */
    throw "TODO: reconstruct 0x239a330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Collections::EmergencyTradeRoutes
// XP2 pending 0x2569e60
c6::modifiers::collections::EmergencyTradeRoutes::EmergencyTradeRoutes() {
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
    throw "TODO: reconstruct 0x2569e60";
}
// XP2 pending 0x239cf90
c6::modifiers::collections::EmergencyTradeRoutes::~EmergencyTradeRoutes() {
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
    throw "TODO: reconstruct 0x239cf90";
}
// XP2 pending 0x239d080
c6::modifiers::collections::EmergencyTradeRoutes::~EmergencyTradeRoutes() {
    /* XP2 assembly
    0x239d080: push   rbx
    0x239d081: mov    rbx,rdi
    0x239d084: call   1e58900 <GameEffects::Collections::EmergencyTradeRoutes::~EmergencyTradeRoutes()@plt>
    0x239d089: mov    rdi,rbx
    0x239d08c: pop    rbx
    0x239d08d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x239d080";
}
// XP2 pending 0x239d0b0
void c6::modifiers::collections::EmergencyTradeRoutes::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239d0b0: ret
    */
    throw "TODO: reconstruct 0x239d0b0";
}
#endif // XP2 scaffold
