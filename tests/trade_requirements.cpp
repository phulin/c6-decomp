#include "c6/trade_requirements.hpp"
#include "c6/congress.hpp"
#include "c6/requirement_system.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::trade;
namespace req = c6::requirements;
namespace mods = c6::modifiers;
constexpr CityID home{0, 4}, other{1, 4}, third{2, 5};

void check(bool value, const char* msg) {
    if (!value) throw std::runtime_error(msg);
}

struct Fixture {
    c6::Map map{5, 1, false, false};
    Manager game{map};
    RouteSignals signals;
    Route route{};
    c6::congress::Emergency emergency{};
    std::optional<RouteQueries::Alliance> pair{{1, 0}};
    mods::Object context = std::make_shared<mods::ModifierObject>(1);
    mods::Object subject = std::make_shared<mods::ModifierObject>(2);
    req::Parameters args{std::make_shared<req::Definition>(), context, subject};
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
        game.effects.started = [&](const Route& r) { signals.started.Emit(r.origin, r.destination); };
        game.effects.ended = [&](const Route& r, bool) { signals.ended.Emit(r.destination.owner, r.origin); };
        game.base_range = 4;
        route.origin = home;
        route.destination = other;
        emergency.target = 1;
        emergency.members = {0, 2};
    }
};

void constants() {
    Fixture f;
    TradeRouteBetweenAllianceMembers alliance{f.query};
    TradeRouteBetweenEmergencyMemberAndTarget target{f.query};
    TradeRouteBetweenEmergencyMembers members{f.query};
    TradeRouteDestinationIsCityState minor{f.query};
    check(alliance.OnInitialize(f.args) && alliance.Test() == req::AlwaysMet &&
          target.OnInitialize(f.args) && target.Test() == req::AlwaysMet &&
          members.OnInitialize(f.args) && members.Test() == req::NeverMet &&
          minor.OnInitialize(f.args) && minor.Test() == req::AlwaysMet, "member and target");
    auto inverse = std::make_shared<req::Definition>();
    inverse->inverse = true;
    req::Leaf captured = std::make_shared<TradeRouteDestinationIsCityState>(f.query);
    check(captured->Initialize({inverse, f.context, f.subject}) && !captured->IsActive() &&
          captured->GetState() == req::NeverMet, "constant route evaluated with inversion");
    std::swap(f.route.origin, f.route.destination);
    captured->Invalidate();
    check(captured->GetState() == req::NeverMet && captured->Initialize({inverse, f.context, f.subject}) &&
          captured->GetState() == req::AlwaysMet, "registry holds result until reinitialized");
    check(minor.Test() == req::AlwaysMet && minor.OnInitialize(f.args) && minor.Test() == req::NeverMet,
          "destination snapshot only taken on initialization");
    check(alliance.OnInitialize(f.args) && alliance.Test() == req::AlwaysMet &&
          target.OnInitialize(f.args) && target.Test() == req::AlwaysMet, "reverse direction");
    f.route.origin = third;
    check(members.OnInitialize(f.args) && members.Test() == req::AlwaysMet &&
          target.OnInitialize(f.args) && target.Test() == req::NeverMet &&
          alliance.OnInitialize(f.args) && alliance.Test() == req::NeverMet, "members excluding target");
    f.route.destination = {2, 6};
    check(members.OnInitialize(f.args) && members.Test() == req::NeverMet &&
          minor.OnInitialize(f.args) && minor.Test() == req::NeverMet, "domestic and missing player");
    f.route.origin = {3, 7};
    f.route.destination = other;
    check(target.OnInitialize(f.args) && target.Test() == req::NeverMet, "nonparticipant");
    check(alliance.OnInitialize({}) && alliance.Test() == req::NeverMet &&
          members.OnInitialize({}) && members.Test() == req::NeverMet &&
          target.OnInitialize({}) && target.Test() == req::NeverMet &&
          minor.OnInitialize({}) && minor.Test() == req::NeverMet, "missing interfaces");
}

void alliance_city() {
    Fixture f;
    auto& g = f.game;
    AllianceCityHasRouteBetweenAllies leaf{f.query};
    check(!leaf.IsActive() && leaf.GetInstanceId() == -1 && f.signals.started.Empty() && f.signals.ended.Empty(),
          "fresh requirement has no route subscriptions");
    check(leaf.OnInitialize(f.args) && leaf.Initialize(f.args) && !leaf.IsMet(), "empty city");
    auto result = req::NotMet;
    leaf.CheckDestination(f.route, 0, result);
    check(result == req::NotMet, "wrong partner");
    leaf.CheckDestination(f.route, 1, result);
    check(result == req::Met, "matching destination");
    f.route.destination = {1, 999};
    result = req::NotMet;
    leaf.CheckDestination(f.route, 1, result);
    check(result == req::NotMet, "lost city");
    check(g.StartRoute(g.players[0].units.front(), home, other, -1) && leaf.IsMet() &&
          leaf.Test() == req::Met, "start signal reads active outgoing edge");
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
    check(leaf.Test() == req::NotMet, "missing alliance");
}

void registration() {
    Fixture f;
    mods::RequirementSystem registry;
    std::uint32_t type = 1;
    for (const auto name : {AllianceCityHasRouteBetweenAllies::GetTypeName(),
                            TradeRouteBetweenAllianceMembers::GetTypeName(),
                            TradeRouteBetweenEmergencyMemberAndTarget::GetTypeName(),
                            TradeRouteBetweenEmergencyMembers::GetTypeName(),
                            TradeRouteDestinationIsCityState::GetTypeName()}) {
        check(f.query.Register(registry, type, name), "register stock type");
        auto definition = std::make_shared<req::Definition>();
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

#if 0 // XP2 scaffold
// GameEffects::Requirements::AllianceCityHasRouteBetweenAllies
// XP2 test 0x23afb30
void test_0x23afb30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23afb30";
}
// XP2 test 0x23afbb0
void test_0x23afbb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23afbb0";
}
// XP2 test 0x23af9e0
void test_0x23af9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23af9e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenAllianceMembers
// XP2 test 0x24371d0
void test_0x24371d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24371d0";
}
// XP2 test 0x25dc2b0
void test_0x25dc2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25dc2b0";
}
// XP2 test 0x23c9880
void test_0x23c9880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c9880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMemberAndTarget
// XP2 test 0x24371f0
void test_0x24371f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24371f0";
}
// XP2 test 0x25dca90
void test_0x25dca90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25dca90";
}
// XP2 test 0x23c99b0
void test_0x23c99b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c99b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteBetweenEmergencyMembers
// XP2 test 0x2437210
void test_0x2437210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437210";
}
// XP2 test 0x25dd270
void test_0x25dd270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25dd270";
}
// XP2 test 0x23c9ad0
void test_0x23c9ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c9ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::TradeRouteDestinationIsCityState
// XP2 test 0x2437230
void test_0x2437230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437230";
}
// XP2 test 0x25dda50
void test_0x25dda50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25dda50";
}
// XP2 test 0x23c9bf0
void test_0x23c9bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23c9bf0";
}
#endif // XP2 scaffold
