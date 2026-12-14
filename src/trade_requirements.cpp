#include "c6/trade_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/requirement_system.hpp"

namespace c6::trade {
namespace req = requirements;

bool RouteQueries::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) const {
    const auto install = [&]<typename Leaf>() {
        if (Leaf::GetTypeName() != name) return false;
        system.leaf_types[type].create = [q = *this] { return std::make_shared<Leaf>(q); };
        return true;
    };
    return install.operator()<AllianceCityHasRouteBetweenAllies>() ||
           install.operator()<TradeRouteBetweenAllianceMembers>() ||
           install.operator()<TradeRouteBetweenEmergencyMemberAndTarget>() ||
           install.operator()<TradeRouteBetweenEmergencyMembers>() ||
           install.operator()<TradeRouteDestinationIsCityState>();
}

// Linux XP2 RVA 0x23af9d0
std::string_view AllianceCityHasRouteBetweenAllies::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_CITY_HAS_TRADE_ROUTE_WITH_ALLY";
}

AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    if (started_) started_();
    if (ended_) ended_();
}

// Linux XP2 RVA 0x23af9f0
bool AllianceCityHasRouteBetweenAllies::OnInitialize(const req::Parameters&) {
    if (started_) started_();
    started_ = queries_.signals.started.Subscribe([this](CityID a, CityID b) { OnRouteAdded(a, b); });
    if (ended_) ended_();
    ended_ = queries_.signals.ended.Subscribe([this](Int to, CityID from) { OnRouteEnded(to, from); });
    return true;
}

// Linux XP2 RVA 0x240eee0
void AllianceCityHasRouteBetweenAllies::OnRouteAdded(CityID from, CityID to) {
    OnRouteChanged(from, to.owner);
}

// Linux XP2 RVA 0x240f030
void AllianceCityHasRouteBetweenAllies::OnRouteEnded(Int destination, CityID from) {
    OnRouteChanged(from, destination);
}

// Linux XP2 RVA 0x23afcd0
void AllianceCityHasRouteBetweenAllies::OnRouteChanged(CityID from, Int to) {
    const auto* city = queries_.city(GetSubject());
    if (!city) return;
    const auto pair = queries_.alliance(GetContext());
    if (pair && city->key == from && (city->key.owner == pair->first ? pair->second : pair->first) == to)
        Invalidate();
}

// Linux XP2 RVA 0x240f140
void AllianceCityHasRouteBetweenAllies::CheckDestination(const Route& route, Int ally, req::State& state) const {
    const auto& cities = queries_.game.cities;
    const auto it = std::ranges::find(cities, route.destination, &CityTrade::key);
    if (it != cities.end() && it->key.owner == ally) state = req::Met;
}

// Linux XP2 RVA 0x23afbd0
req::State AllianceCityHasRouteBetweenAllies::Test() {
    auto result = req::NotMet;
    const auto pair = queries_.alliance(GetContext());
    if (!pair) return result;
    const auto* city = queries_.city(GetSubject());
    if (!city) return result;
    const Int ally = city->key.owner == pair->first ? pair->second : pair->first;
    for (const auto& edge : queries_.game.graph.edges) {
        if (edge.active && edge.origin == Vertex(city->key)) CheckDestination(edge.route, ally, result);
    }
    return result;
}

// Linux XP2 RVA 0x23c9870
std::string_view TradeRouteBetweenAllianceMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS";
}

// Linux XP2 RVA 0x23c9890
bool TradeRouteBetweenAllianceMembers::OnInitialize(const req::Parameters& parameters) {
    const auto pair = queries_.alliance(parameters.context);
    const auto* route = pair ? queries_.route(parameters.subject) : nullptr;
    SetState(route && ((route->origin.owner == pair->first && route->destination.owner == pair->second) ||
                       (route->origin.owner == pair->second && route->destination.owner == pair->first))
        ? req::AlwaysMet : req::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23c99a0
std::string_view TradeRouteBetweenEmergencyMemberAndTarget::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBER_AND_TARGET";
}

// Linux XP2 RVA 0x23c99c0
bool TradeRouteBetweenEmergencyMemberAndTarget::OnInitialize(const req::Parameters& parameters) {
    const auto* emergency = queries_.emergency(parameters.context);
    const auto* route = queries_.route(parameters.subject);
    SetState(req::NeverMet);
    if (emergency && route) {
        const auto a = route->origin.owner, b = route->destination.owner;
        if (a != b && emergency->ContainsPlayerID(a) && emergency->ContainsPlayerID(b) &&
            (emergency->target == a || emergency->target == b)) SetState(req::AlwaysMet);
    }
    return true;
}

// Linux XP2 RVA 0x23c9ac0
std::string_view TradeRouteBetweenEmergencyMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBERS";
}

// Linux XP2 RVA 0x23c9ae0
bool TradeRouteBetweenEmergencyMembers::OnInitialize(const req::Parameters& parameters) {
    const auto* emergency = queries_.emergency(parameters.context);
    const auto* route = queries_.route(parameters.subject);
    SetState(req::NeverMet);
    if (emergency && route) {
        const auto a = route->origin.owner, b = route->destination.owner;
        if (a != b && emergency->target != a && emergency->target != b &&
            emergency->ContainsPlayerID(a) && emergency->ContainsPlayerID(b)) SetState(req::AlwaysMet);
    }
    return true;
}

// Linux XP2 RVA 0x23c9be0
std::string_view TradeRouteDestinationIsCityState::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_DESTINATION_IS_CITY_STATE";
}

// Linux XP2 RVA 0x23c9c00
bool TradeRouteDestinationIsCityState::OnInitialize(const req::Parameters& parameters) {
    SetState(req::NeverMet);
    if (const auto* route = queries_.route(parameters.subject)) {
        const auto& players = queries_.game.players;
        const auto it = players.find(route->destination.owner);
        if (it != players.end() && it->second.city_state) SetState(req::AlwaysMet);
    }
    return true;
}

} // namespace c6::trade

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceCityHasRouteBetweenAllies
// XP2 pending 0x23afb30
c6::trade::AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    /* XP2 assembly
    0x23afb30: push   r15
    0x23afb32: push   r14
    0x23afb34: push   rbx
    0x23afb35: mov    r15,rdi
    0x23afb38: mov    rax,QWORD PTR [rip+0x176e409]        # 3b1df48 <vtable for GameEffects::Requirements::AllianceCityHasRouteBetweenAllies+0xec808>
    0x23afb3f: add    rax,0x10
    0x23afb43: mov    QWORD PTR [r15],rax
    0x23afb46: lea    r14,[r15+0x88]
    0x23afb4d: mov    rdi,r14
    0x23afb50: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23afb55: lea    rbx,[r15+0x98]
    0x23afb5c: mov    rdi,rbx
    0x23afb5f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23afb64: mov    rdi,rbx
    0x23afb67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb6c: mov    rdi,r14
    0x23afb6f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb74: mov    rdi,r15
    0x23afb77: pop    rbx
    0x23afb78: pop    r14
    0x23afb7a: pop    r15
    0x23afb7c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23afb81: mov    rbx,rax
    0x23afb84: lea    rdi,[r15+0x98]
    0x23afb8b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb90: mov    rdi,r14
    0x23afb93: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23afb98: mov    rdi,r15
    0x23afb9b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23afba0: mov    rdi,rbx
    0x23afba3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23afb30";
}
// XP2 pending 0x23afbb0
c6::trade::AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    /* XP2 assembly
    0x23afbb0: push   rbx
    0x23afbb1: mov    rbx,rdi
    0x23afbb4: call   1e48500 <GameEffects::Requirements::AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies()@plt>
    0x23afbb9: mov    rdi,rbx
    0x23afbbc: pop    rbx
    0x23afbbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23afbb0";
}
// XP2 pending 0x23af9e0
void c6::trade::AllianceCityHasRouteBetweenAllies::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23af9e0: ret
    */
    throw "TODO: reconstruct 0x23af9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenAllianceMembers
// XP2 pending 0x24371d0
c6::trade::TradeRouteBetweenAllianceMembers::~TradeRouteBetweenAllianceMembers() {
    /* XP2 assembly
    0x24371d0: push   rbx
    0x24371d1: mov    rbx,rdi
    0x24371d4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24371d9: mov    rdi,rbx
    0x24371dc: pop    rbx
    0x24371dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24371d0";
}
// XP2 pending 0x25dc2b0
c6::trade::TradeRouteBetweenAllianceMembers::TradeRouteBetweenAllianceMembers() {
    /* XP2 assembly
    0x25dc2b0: push   rbx
    0x25dc2b1: mov    rbx,rdi
    0x25dc2b4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dc2b9: mov    rax,QWORD PTR [rip+0x1537bd0]        # 3b13e90 <vtable for GameEffects::Requirements::TradeRouteBetweenAllianceMembers+0xbc888>
    0x25dc2c0: add    rax,0x10
    0x25dc2c4: mov    QWORD PTR [rbx],rax
    0x25dc2c7: pop    rbx
    0x25dc2c8: ret
    */
    throw "TODO: reconstruct 0x25dc2b0";
}
// XP2 pending 0x23c9880
void c6::trade::TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9880: ret
    */
    throw "TODO: reconstruct 0x23c9880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget
// XP2 pending 0x24371f0
c6::trade::TradeRouteBetweenEmergencyMemberAndTarget::~TradeRouteBetweenEmergencyMemberAndTarget() {
    /* XP2 assembly
    0x24371f0: push   rbx
    0x24371f1: mov    rbx,rdi
    0x24371f4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24371f9: mov    rdi,rbx
    0x24371fc: pop    rbx
    0x24371fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24371f0";
}
// XP2 pending 0x25dca90
c6::trade::TradeRouteBetweenEmergencyMemberAndTarget::TradeRouteBetweenEmergencyMemberAndTarget() {
    /* XP2 assembly
    0x25dca90: push   rbx
    0x25dca91: mov    rbx,rdi
    0x25dca94: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dca99: mov    rax,QWORD PTR [rip+0x1542ed8]        # 3b1f978 <vtable for GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget+0xc8290>
    0x25dcaa0: add    rax,0x10
    0x25dcaa4: mov    QWORD PTR [rbx],rax
    0x25dcaa7: pop    rbx
    0x25dcaa8: ret
    */
    throw "TODO: reconstruct 0x25dca90";
}
// XP2 pending 0x23c99b0
void c6::trade::TradeRouteBetweenEmergencyMemberAndTarget::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c99b0: ret
    */
    throw "TODO: reconstruct 0x23c99b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMembers
// XP2 pending 0x2437210
c6::trade::TradeRouteBetweenEmergencyMembers::~TradeRouteBetweenEmergencyMembers() {
    /* XP2 assembly
    0x2437210: push   rbx
    0x2437211: mov    rbx,rdi
    0x2437214: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437219: mov    rdi,rbx
    0x243721c: pop    rbx
    0x243721d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437210";
}
// XP2 pending 0x25dd270
c6::trade::TradeRouteBetweenEmergencyMembers::TradeRouteBetweenEmergencyMembers() {
    /* XP2 assembly
    0x25dd270: push   rbx
    0x25dd271: mov    rbx,rdi
    0x25dd274: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dd279: mov    rax,QWORD PTR [rip+0x153bfa8]        # 3b19228 <vtable for GameEffects::Requirements::TradeRouteBetweenEmergencyMembers+0xc1a60>
    0x25dd280: add    rax,0x10
    0x25dd284: mov    QWORD PTR [rbx],rax
    0x25dd287: pop    rbx
    0x25dd288: ret
    */
    throw "TODO: reconstruct 0x25dd270";
}
// XP2 pending 0x23c9ad0
void c6::trade::TradeRouteBetweenEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9ad0: ret
    */
    throw "TODO: reconstruct 0x23c9ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteDestinationIsCityState
// XP2 pending 0x2437230
c6::trade::TradeRouteDestinationIsCityState::~TradeRouteDestinationIsCityState() {
    /* XP2 assembly
    0x2437230: push   rbx
    0x2437231: mov    rbx,rdi
    0x2437234: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2437239: mov    rdi,rbx
    0x243723c: pop    rbx
    0x243723d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437230";
}
// XP2 pending 0x25dda50
c6::trade::TradeRouteDestinationIsCityState::TradeRouteDestinationIsCityState() {
    /* XP2 assembly
    0x25dda50: push   rbx
    0x25dda51: mov    rbx,rdi
    0x25dda54: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x25dda59: mov    rax,QWORD PTR [rip+0x1535268]        # 3b12cc8 <vtable for GameEffects::Requirements::TradeRouteDestinationIsCityState+0xbb420>
    0x25dda60: add    rax,0x10
    0x25dda64: mov    QWORD PTR [rbx],rax
    0x25dda67: pop    rbx
    0x25dda68: ret
    */
    throw "TODO: reconstruct 0x25dda50";
}
// XP2 pending 0x23c9bf0
void c6::trade::TradeRouteDestinationIsCityState::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9bf0: ret
    */
    throw "TODO: reconstruct 0x23c9bf0";
}
#endif // XP2 scaffold
