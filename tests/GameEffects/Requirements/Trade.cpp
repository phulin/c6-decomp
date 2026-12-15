#include "GameEffects/Requirements/Trade.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameEffects/RequirementSystem.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation::Trade;
namespace req = Simulation::Requirements;
namespace mods = Simulation::Modifiers;
constexpr CityID home{0, 4}, other{1, 4}, third{2, 5};

void check(bool value, const char* msg) {
    if (!value) throw std::runtime_error(msg);
}

struct Fixture {
    GameCore::Map::IInstance map{5, 1, false, false};
    GameCore::Trade::Manager game{map};
    RouteSignals signals;
    GameCore::Trade::Route route{};
    GameCore::Emergency::Instance emergency{};
    std::optional<RouteQueries::Alliance> pair{{1, 0}};
    mods::Object context = std::make_shared<GameEffects::Objects::ModifierObject>(1);
    mods::Object subject = std::make_shared<GameEffects::Objects::ModifierObject>(2);
    req::Parameters args{std::make_shared<GameEffects::SimpleRequirementDefinition>(), context, subject};
    RouteQueries query{game, signals,
        [&](auto obj) { return obj == context ? pair : std::nullopt; },
        [&](auto obj) { return obj == context ? &emergency : nullptr; },
        [&](auto obj) { return obj == subject ? &route : nullptr; },
        [&](auto obj) { return obj == subject ? &game.cities.front() : nullptr; }};

    Fixture() {
        game.cities = {{home, 0}, {other, 2}, {third, 4}};
        game.players[0].capacity = 2;
        game.players[0].met.insert(1);
        game.players[0].revealed = {0, 1, 2};
        game.players[1].city_state = true;
        game.players[1].major = false;
        game.players[0].units.push_back({{0, 8}, 0});
        game.effects.started = [&](const GameCore::Trade::Route& r) { signals.started.Emit(r.origin, r.destination); };
        game.effects.ended = [&](const GameCore::Trade::Route& r, bool) { signals.ended.Emit(r.destination.owner, r.origin); };
        game.base_range = 4;
        route.origin = home;
        route.destination = other;
        emergency.target = 1;
        emergency.members = {0, 2};
    }
};

void constants() {
    Fixture f;
    GameEffects::Requirements::TradeRouteBetweenAllianceMembers alliance{f.query};
    GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget target{f.query};
    GameEffects::Requirements::TradeRouteBetweenEmergencyMembers members{f.query};
    GameEffects::Requirements::TradeRouteDestinationIsCityState minor{f.query};
    check(alliance.OnInitialize(f.args) && alliance.Test() == GameEffects::RequirementState::AlwaysMet &&
          target.OnInitialize(f.args) && target.Test() == GameEffects::RequirementState::AlwaysMet &&
          members.OnInitialize(f.args) && members.Test() == GameEffects::RequirementState::NeverMet &&
          minor.OnInitialize(f.args) && minor.Test() == GameEffects::RequirementState::AlwaysMet, "member and target");
    auto inverse = std::make_shared<GameEffects::SimpleRequirementDefinition>();
    inverse->inverse = true;
    req::Leaf captured = std::make_shared<GameEffects::Requirements::TradeRouteDestinationIsCityState>(f.query);
    check(captured->Initialize({inverse, f.context, f.subject}) && !captured->IsActive() &&
          captured->GetState() == GameEffects::RequirementState::NeverMet, "constant route evaluated with inversion");
    std::swap(f.route.origin, f.route.destination);
    check(captured->GetState() == GameEffects::RequirementState::NeverMet && captured->Initialize({inverse, f.context, f.subject}) &&
          captured->GetState() == GameEffects::RequirementState::AlwaysMet, "registry holds result until reinitialized");
    check(minor.Test() == GameEffects::RequirementState::AlwaysMet && minor.OnInitialize(f.args) && minor.Test() == GameEffects::RequirementState::NeverMet,
          "destination snapshot only taken on initialization");
    check(alliance.OnInitialize(f.args) && alliance.Test() == GameEffects::RequirementState::AlwaysMet &&
          target.OnInitialize(f.args) && target.Test() == GameEffects::RequirementState::AlwaysMet, "reverse direction");
    f.route.origin = third;
    check(members.OnInitialize(f.args) && members.Test() == GameEffects::RequirementState::AlwaysMet &&
          target.OnInitialize(f.args) && target.Test() == GameEffects::RequirementState::NeverMet &&
          alliance.OnInitialize(f.args) && alliance.Test() == GameEffects::RequirementState::NeverMet, "members excluding target");
    f.route.destination = {2, 6};
    check(members.OnInitialize(f.args) && members.Test() == GameEffects::RequirementState::NeverMet &&
          minor.OnInitialize(f.args) && minor.Test() == GameEffects::RequirementState::NeverMet, "domestic and missing player");
    f.route.origin = {3, 7};
    f.route.destination = other;
    check(target.OnInitialize(f.args) && target.Test() == GameEffects::RequirementState::NeverMet, "nonparticipant");
    check(alliance.OnInitialize({}) && alliance.Test() == GameEffects::RequirementState::NeverMet &&
          members.OnInitialize({}) && members.Test() == GameEffects::RequirementState::NeverMet &&
          target.OnInitialize({}) && target.Test() == GameEffects::RequirementState::NeverMet &&
          minor.OnInitialize({}) && minor.Test() == GameEffects::RequirementState::NeverMet, "missing interfaces");
}

void alliance_city() {
    Fixture f;
    auto& g = f.game;
    GameEffects::Requirements::AllianceCityHasRouteBetweenAllies leaf{f.query};
    check(!leaf.IsActive() && leaf.GetInstanceId() == -1 && f.signals.started.Empty() && f.signals.ended.Empty(),
          "fresh requirement has no route subscriptions");
    check(leaf.OnInitialize(f.args) && leaf.Initialize(f.args) && !leaf.IsMet(), "empty city");
    auto result = GameEffects::RequirementState::NotMet;
    leaf.CheckDestination(f.route, 0, result);
    check(result == GameEffects::RequirementState::NotMet, "wrong partner");
    leaf.CheckDestination(f.route, 1, result);
    check(result == GameEffects::RequirementState::Met, "matching destination");
    f.route.destination = {1, 999};
    result = GameEffects::RequirementState::NotMet;
    leaf.CheckDestination(f.route, 1, result);
    check(result == GameEffects::RequirementState::NotMet, "lost city");
    check(g.StartRoute(g.players[0].units.front(), home, other, -1) && leaf.IsMet() &&
          leaf.Test() == GameEffects::RequirementState::Met, "start signal reads active outgoing edge");
    f.pair = {{0, 1}};
    g.graph.EditEdge(home, other)->active = false;
    leaf.OnRouteChanged(third, 1);
    leaf.OnRouteAdded(home, third);
    check(leaf.IsMet(), "other city and player cannot invalidate");
    leaf.OnRouteEnded(1, home);
    check(!leaf.IsMet(), "matching end invalidates");
    g.graph.EditEdge(home, other)->active = true;
    leaf.OnRouteAdded(home, other);
    check(leaf.IsMet(), "matching added");
    g.CancelRoute(home, other);
    check(!leaf.IsMet(), "cancellation signal reads inactive edge");
    f.pair.reset();
    check(leaf.Test() == GameEffects::RequirementState::NotMet, "missing alliance");
}

void registration() {
    Fixture f;
    GameEffects::RequirementSystem registry;
    std::uint32_t type = 1;
    for (const auto name : {GameEffects::Requirements::AllianceCityHasRouteBetweenAllies::GetTypeName(),
                            GameEffects::Requirements::TradeRouteBetweenAllianceMembers::GetTypeName(),
                            GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget::GetTypeName(),
                            GameEffects::Requirements::TradeRouteBetweenEmergencyMembers::GetTypeName(),
                            GameEffects::Requirements::TradeRouteDestinationIsCityState::GetTypeName()}) {
        check(f.query.Register(registry, type, name), "register stock type");
        auto definition = std::make_shared<GameEffects::SimpleRequirementDefinition>();
        definition->type = type;
        definition->id = name;
        registry.AddRequirementDefinition(definition);
        auto leaf = registry.GetRequirement(f.context, f.subject, definition->id);
        check(leaf && leaf->IsMet() == (type == 2 || type == 3 || type == 5), "registry leaf evaluation");
        ++type;
    }
    check(!f.query.Register(registry, 9, "unknown") && registry.leaf_types.size() == 5, "unknown registration");
}
} // namespace

int main() {
    try {
        constants();
        alliance_city();
        registration();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x25dc2b0 TradeRouteBetweenAllianceMembers::TradeRouteBetweenAllianceMembers

// XP2 test 0x25dca90 TradeRouteBetweenEmergencyMemberAndTarget::TradeRouteBetweenEmergencyMemberAndTarget

// XP2 test 0x25dd270 TradeRouteBetweenEmergencyMembers::TradeRouteBetweenEmergencyMembers

// XP2 test 0x25dda50 TradeRouteDestinationIsCityState::TradeRouteDestinationIsCityState
