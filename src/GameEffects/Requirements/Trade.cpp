#include "GameEffects/Requirements/Trade.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/RequirementSystem.hpp"

namespace Simulation::Trade {

RouteCondition::RouteCondition(RouteQueries queries) : queries_(std::move(queries)) {}

namespace req = Requirements;

bool RouteQueries::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) const {
    const auto install = [&]<typename Leaf>() {
        if (Leaf::GetTypeName() != name) return false;
        system.leaf_types[type].create = [q = *this] { return std::make_shared<Leaf>(q); };
        return true;
    };
    return install.operator()<GameEffects::Requirements::AllianceCityHasRouteBetweenAllies>() ||
           install.operator()<GameEffects::Requirements::TradeRouteBetweenAllianceMembers>() ||
           install.operator()<GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget>() ||
           install.operator()<GameEffects::Requirements::TradeRouteBetweenEmergencyMembers>() ||
           install.operator()<GameEffects::Requirements::TradeRouteDestinationIsCityState>();
}

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25a4fe0
AllianceCityHasRouteBetweenAllies::AllianceCityHasRouteBetweenAllies(Simulation::Trade::RouteQueries queries)
    : queries_(std::move(queries)) {}

// Linux XP2 RVA 0x23af9d0
std::string_view AllianceCityHasRouteBetweenAllies::GetTypeName() {
    return "REQUIREMENT_ALLIANCE_CITY_HAS_TRADE_ROUTE_WITH_ALLY";
}

// Linux XP2 RVA 0x23afb30
// Linux XP2 RVA 0x23afbb0
AllianceCityHasRouteBetweenAllies::~AllianceCityHasRouteBetweenAllies() {
    if (started_) started_();
    if (ended_) ended_();
}

// Linux XP2 RVA 0x23af9f0
bool AllianceCityHasRouteBetweenAllies::OnInitialize(const Simulation::Requirements::Parameters&) {
    if (started_) started_();
    started_ = queries_.signals.started.Subscribe([this](Simulation::Trade::CityID a, Simulation::Trade::CityID b) { OnRouteAdded(a, b); });
    if (ended_) ended_();
    ended_ = queries_.signals.ended.Subscribe([this](Simulation::Trade::Int to, Simulation::Trade::CityID from) { OnRouteEnded(to, from); });
    return true;
}

// Linux XP2 RVA 0x240eee0
void AllianceCityHasRouteBetweenAllies::OnRouteAdded(Simulation::Trade::CityID from, Simulation::Trade::CityID to) {
    OnRouteChanged(from, to.owner);
}

// Linux XP2 RVA 0x240f030
void AllianceCityHasRouteBetweenAllies::OnRouteEnded(Simulation::Trade::Int destination, Simulation::Trade::CityID from) {
    OnRouteChanged(from, destination);
}

// Linux XP2 RVA 0x23afcd0
void AllianceCityHasRouteBetweenAllies::OnRouteChanged(Simulation::Trade::CityID from, Simulation::Trade::Int to) {
    const auto* city = queries_.city(GetSubject());
    if (!city) return;
    const auto pair = queries_.alliance(GetContext());
    if (pair && city->key == from && (city->key.owner == pair->first ? pair->second : pair->first) == to)
        Invalidate();
}

// Linux XP2 RVA 0x240f140
void AllianceCityHasRouteBetweenAllies::CheckDestination(const GameCore::Trade::Route& route, Simulation::Trade::Int ally, GameEffects::RequirementState& state) const {
    const auto* city = queries_.game.FindCityTrade(route.destination);
    if (city && city->key.owner == ally) state = GameEffects::RequirementState::Met;
}

// Linux XP2 RVA 0x23afbd0
GameEffects::RequirementState AllianceCityHasRouteBetweenAllies::Test() {
    auto result = GameEffects::RequirementState::NotMet;
    const auto pair = queries_.alliance(GetContext());
    if (!pair) return result;
    const auto* city = queries_.city(GetSubject());
    if (!city) return result;
    const Simulation::Trade::Int ally = city->key.owner == pair->first ? pair->second : pair->first;
    for (const auto& edge : queries_.game.graph.edges) {
        if (edge.active && edge.origin == GameCore::Trade::Vertex(city->key)) CheckDestination(edge.route, ally, result);
    }
    return result;
}

// Linux XP2 RVA 0x23c9870
std::string_view TradeRouteBetweenAllianceMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS";
}

// Linux XP2 RVA 0x23c9890
bool TradeRouteBetweenAllianceMembers::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto pair = queries_.alliance(parameters.context);
    const auto* route = pair ? queries_.route(parameters.subject) : nullptr;
    SetState(route && ((route->origin.owner == pair->first && route->destination.owner == pair->second) ||
                       (route->origin.owner == pair->second && route->destination.owner == pair->first))
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23c99a0
std::string_view TradeRouteBetweenEmergencyMemberAndTarget::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBER_AND_TARGET";
}

// Linux XP2 RVA 0x23c99c0
bool TradeRouteBetweenEmergencyMemberAndTarget::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto* emergency = queries_.emergency(parameters.context);
    const auto* route = queries_.route(parameters.subject);
    SetState(GameEffects::RequirementState::NeverMet);
    if (emergency && route) {
        const auto a = route->origin.owner, b = route->destination.owner;
        if (a != b && emergency->ContainsPlayerID(a) && emergency->ContainsPlayerID(b) &&
            (emergency->target == a || emergency->target == b)) SetState(GameEffects::RequirementState::AlwaysMet);
    }
    return true;
}

// Linux XP2 RVA 0x23c9ac0
std::string_view TradeRouteBetweenEmergencyMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBERS";
}

// Linux XP2 RVA 0x23c9ae0
bool TradeRouteBetweenEmergencyMembers::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto* emergency = queries_.emergency(parameters.context);
    const auto* route = queries_.route(parameters.subject);
    SetState(GameEffects::RequirementState::NeverMet);
    if (emergency && route) {
        const auto a = route->origin.owner, b = route->destination.owner;
        if (a != b && emergency->target != a && emergency->target != b &&
            emergency->ContainsPlayerID(a) && emergency->ContainsPlayerID(b)) SetState(GameEffects::RequirementState::AlwaysMet);
    }
    return true;
}

// Linux XP2 RVA 0x23c9be0
std::string_view TradeRouteDestinationIsCityState::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_DESTINATION_IS_CITY_STATE";
}

// Linux XP2 RVA 0x23c9c00
bool TradeRouteDestinationIsCityState::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    SetState(GameEffects::RequirementState::NeverMet);
    if (const auto* route = queries_.route(parameters.subject)) {
        const auto& players = queries_.game.players;
        const auto it = players.find(route->destination.owner);
        if (it != players.end() && it->second.city_state) SetState(GameEffects::RequirementState::AlwaysMet);
    }
    return true;
}

// Linux XP2 RVA 0x23af9e0
void AllianceCityHasRouteBetweenAllies::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c9880
void TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25dc2b0
void TradeRouteBetweenAllianceMembers::Construct() {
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
    ::xp2::unimplemented(0x25dc2b0);
}

// Linux XP2 RVA 0x23c99b0
void TradeRouteBetweenEmergencyMemberAndTarget::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25dca90
void TradeRouteBetweenEmergencyMemberAndTarget::Construct() {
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
    ::xp2::unimplemented(0x25dca90);
}

// Linux XP2 RVA 0x23c9ad0
void TradeRouteBetweenEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25dd270
void TradeRouteBetweenEmergencyMembers::Construct() {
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
    ::xp2::unimplemented(0x25dd270);
}

// Linux XP2 RVA 0x23c9bf0
void TradeRouteDestinationIsCityState::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25dda50
void TradeRouteDestinationIsCityState::Construct() {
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
    ::xp2::unimplemented(0x25dda50);
}

} // namespace GameEffects::Requirements
