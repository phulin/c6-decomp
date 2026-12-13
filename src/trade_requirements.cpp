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
// XP2 pending 0x25a4fe0
c6::trade::AllianceCityHasRouteBetweenAllies::AllianceCityHasRouteBetweenAllies() {
    throw "TODO: reconstruct 0x25a4fe0";
}
// XP2 pending 0x23afb30
c6::trade::AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    throw "TODO: reconstruct 0x23afb30";
}
// XP2 pending 0x23afbb0
c6::trade::AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    throw "TODO: reconstruct 0x23afbb0";
}
// XP2 pending 0x23af9e0
void c6::trade::AllianceCityHasRouteBetweenAllies::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23af9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenAllianceMembers
// XP2 pending 0x24371d0
c6::trade::TradeRouteBetweenAllianceMembers::~TradeRouteBetweenAllianceMembers() {
    throw "TODO: reconstruct 0x24371d0";
}
// XP2 pending 0x25dc2b0
c6::trade::TradeRouteBetweenAllianceMembers::TradeRouteBetweenAllianceMembers() {
    throw "TODO: reconstruct 0x25dc2b0";
}
// XP2 pending 0x23c9880
void c6::trade::TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c9880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget
// XP2 pending 0x24371f0
c6::trade::TradeRouteBetweenEmergencyMemberAndTarget::~TradeRouteBetweenEmergencyMemberAndTarget() {
    throw "TODO: reconstruct 0x24371f0";
}
// XP2 pending 0x25dca90
c6::trade::TradeRouteBetweenEmergencyMemberAndTarget::TradeRouteBetweenEmergencyMemberAndTarget() {
    throw "TODO: reconstruct 0x25dca90";
}
// XP2 pending 0x23c99b0
void c6::trade::TradeRouteBetweenEmergencyMemberAndTarget::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c99b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMembers
// XP2 pending 0x2437210
c6::trade::TradeRouteBetweenEmergencyMembers::~TradeRouteBetweenEmergencyMembers() {
    throw "TODO: reconstruct 0x2437210";
}
// XP2 pending 0x25dd270
c6::trade::TradeRouteBetweenEmergencyMembers::TradeRouteBetweenEmergencyMembers() {
    throw "TODO: reconstruct 0x25dd270";
}
// XP2 pending 0x23c9ad0
void c6::trade::TradeRouteBetweenEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c9ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteDestinationIsCityState
// XP2 pending 0x2437230
c6::trade::TradeRouteDestinationIsCityState::~TradeRouteDestinationIsCityState() {
    throw "TODO: reconstruct 0x2437230";
}
// XP2 pending 0x25dda50
c6::trade::TradeRouteDestinationIsCityState::TradeRouteDestinationIsCityState() {
    throw "TODO: reconstruct 0x25dda50";
}
// XP2 pending 0x23c9bf0
void c6::trade::TradeRouteDestinationIsCityState::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c9bf0";
}
#endif // XP2 scaffold
