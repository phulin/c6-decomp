#include "Simulation/Requirements/Factory.hpp"
#include "GameEffects/Requirements/Trade.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/RequirementSystem.hpp"

#include "GameEffects/Objects/Emergency.hpp"

namespace Simulation::Requirements {
using TradeRequirements = NativeRequirements<
    GameEffects::Requirements::TradeRouteBetweenAllianceMembers,
    GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget,
    GameEffects::Requirements::TradeRouteBetweenEmergencyMembers,
    GameEffects::Requirements::TradeRouteDestinationIsCityState>;

void RegisterTradeRequirements(GameEffects::RequirementLibrary& library) {
    TradeRequirements::Register(library);
}
}

namespace Simulation::Trade {

bool RouteQueries::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) const {
    if (Requirements::TradeRequirements::Contains(type, name)) {
        Requirements::RegisterTradeRequirements(system.library);
        return true;
    }
    using Leaf = GameEffects::Requirements::AllianceCityHasRouteBetweenAllies;
    if (name != Leaf::GetTypeName()) return false;
    system.leaf_types[type].create = [q = *this] { return std::make_shared<Leaf>(q); };
    return true;
}

namespace {
const GameCore::Emergency::Instance* FindEmergency(const GameEffects::ModifierObjectReference& context) {
    const auto* view = context ? context->QueryInterface<GameEffects::IEmergencyInterface>() : nullptr;
    const auto* event = dynamic_cast<const GameEffects::Objects::Emergency*>(view);
    if (!event) return nullptr;
    const auto [target, type, start] = view->GetEmergency();
    return event->emergencies().GetEmergency(int(target), int(type), start);
}
}
}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x25a4fe0
AllianceCityHasRouteBetweenAllies::AllianceCityHasRouteBetweenAllies(Simulation::Trade::RouteQueries queries)
    : queries_(std::move(queries)) {}

// Linux XP2 RVA 0x25dc2b0
TradeRouteBetweenAllianceMembers::TradeRouteBetweenAllianceMembers() = default;

// Linux XP2 RVA 0x25dca90
TradeRouteBetweenEmergencyMemberAndTarget::TradeRouteBetweenEmergencyMemberAndTarget() = default;

// Linux XP2 RVA 0x25dd270
TradeRouteBetweenEmergencyMembers::TradeRouteBetweenEmergencyMembers() = default;

// Linux XP2 RVA 0x25dda50
TradeRouteDestinationIsCityState::TradeRouteDestinationIsCityState() = default;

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
const char* TradeRouteBetweenAllianceMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_ALLIANCE_PARTNERS";
}

// Linux XP2 RVA 0x23c9890
bool TradeRouteBetweenAllianceMembers::OnInitialize(const RequirementParameters& parameters) {
    const auto* alliance = parameters.Context ? parameters.Context->QueryInterface<IAllianceInterface>() : nullptr;
    const auto* route = parameters.Subject ? parameters.Subject->QueryInterface<ITradeRouteInterface>() : nullptr;
    bool matched = false;
    if (alliance && route) {
        const auto [first, second, type] = alliance->GetAlliance();
        const auto from = int(route->GetOriginCity().GetOwner());
        const auto to = int(route->GetDestinationCity().GetOwner());
        matched = (from == int(first) && to == int(second)) || (from == int(second) && to == int(first));
    }
    SetState(matched ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23c99a0
const char* TradeRouteBetweenEmergencyMemberAndTarget::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBER_AND_TARGET";
}

// Linux XP2 RVA 0x23c99c0
bool TradeRouteBetweenEmergencyMemberAndTarget::OnInitialize(const RequirementParameters& parameters) {
    const auto* emergency = Simulation::Trade::FindEmergency(parameters.Context);
    const auto* route = parameters.Subject ? parameters.Subject->QueryInterface<ITradeRouteInterface>() : nullptr;
    bool matched = false;
    if (emergency && route) {
        const auto from = int(route->GetOriginCity().GetOwner());
        const auto to = int(route->GetDestinationCity().GetOwner());
        matched = from != to && emergency->ContainsPlayerID(from) && emergency->ContainsPlayerID(to) &&
                  (emergency->GetTarget() == from || emergency->GetTarget() == to);
    }
    SetState(matched ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23c9ac0
const char* TradeRouteBetweenEmergencyMembers::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_BETWEEN_EMERGENCY_MEMBERS";
}

// Linux XP2 RVA 0x23c9ae0
bool TradeRouteBetweenEmergencyMembers::OnInitialize(const RequirementParameters& parameters) {
    const auto* emergency = Simulation::Trade::FindEmergency(parameters.Context);
    const auto* route = parameters.Subject ? parameters.Subject->QueryInterface<ITradeRouteInterface>() : nullptr;
    bool matched = false;
    if (emergency && route) {
        const auto from = int(route->GetOriginCity().GetOwner());
        const auto to = int(route->GetDestinationCity().GetOwner());
        matched = from != to && emergency->ContainsPlayerID(from) && emergency->ContainsPlayerID(to) &&
                  emergency->GetTarget() != from && emergency->GetTarget() != to;
    }
    SetState(matched ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23c9be0
const char* TradeRouteDestinationIsCityState::GetTypeName() {
    return "REQUIREMENT_TRADE_ROUTE_DESTINATION_IS_CITY_STATE";
}

// Linux XP2 RVA 0x23c9c00
bool TradeRouteDestinationIsCityState::OnInitialize(const RequirementParameters& parameters) {
    const auto* route = parameters.Subject ? parameters.Subject->QueryInterface<ITradeRouteInterface>() : nullptr;
    const auto* world = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(route);
    const auto* game = world ? world->GetInitializer() : nullptr;
    const auto owner = route ? int(route->GetDestinationCity().GetOwner()) : -1;
    const bool minor = game && unsigned(owner) <= Simulation::Initialization::Initializer::scratch_id &&
        game->GetPlayerToIndex()[owner] != -1 && game->IsMinor(owner);
    SetState(minor ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23af9e0
void AllianceCityHasRouteBetweenAllies::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c9880
void TradeRouteBetweenAllianceMembers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c99b0
void TradeRouteBetweenEmergencyMemberAndTarget::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c9ad0
void TradeRouteBetweenEmergencyMembers::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23c9bf0
void TradeRouteDestinationIsCityState::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Requirements
