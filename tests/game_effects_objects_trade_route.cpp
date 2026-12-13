#include "c6/game_effects_objects_trade_route.hpp"
#include "effect_owner_fixture.hpp"

int main() {
    OwnerFixture f;
    trade::Manager routes(f.map);
    const trade::CityID start{0, 7}, end{1, 9};
    trade::Route route;
    route.Initialize(4, 12, {}, start, end, 6);
    routes.graph.AddPath(start, end, {0, 1});
    routes.graph.AddRoute(start, end, route);
    auto& preview = routes.CreateTempRoute(start, end, -1);
    auto* active = routes.EditRoute(start, end);
    check(active && active != &preview, "distinct active and preview stores");
    using Owner = ev::TradeRouteObject;
    Owner object(f.objects, routes, start, end);
    check(object.GetOriginCity() == start && object.GetDestinationCity() == end &&
          object.GetPlayerId() == 0 && object.EditPlayer() == &f.game.players[0] &&
          object.GetPlayer() == &f.game.players[0], "directed endpoints and origin player");
    check(object.Equal(Owner(f.objects, routes, start, end)) &&
          !object.Equal(Owner(f.objects, routes, end, start)) &&
          !object.Equal(Owner(f.objects, routes, start, start)), "directed owner identity");
    f.processor.players[0].valid = false;
    check(!object.GetPlayer() && !object.EditPlayer(), "origin player no longer valid");
    Owner snapshot(f.objects, routes, route);
    route.origin = end;
    check(object.Equal(snapshot) && snapshot.GetRoute() == active && object.EditRoute() == active,
          "copy endpoints from route and resolve current edge");
    trade::CityRouteInfo removed;
    routes.graph.RemoveRouteByCityPair(start, end, removed);
    check(!object.EditRoute() && !object.GetRoute(), "removed route has no fallback");
    check(object.GetGame() == &f.game && object.EditGame() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0x84 && !object.Equal(ev::TeamObject(f.objects, 0)) &&
          object.IsTemporary() == false && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(ev::ITradeRouteInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::TradeRouteInterface*>(&object), "TradeRoute interface");
    check(object.QueryInterface(ev::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::GameInterface*>(&object), "Game interface");
    check(object.QueryInterface(ev::IPlayerInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::PlayerInterface*>(&object), "Player interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported type diagnostic");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
}

#if 0 // XP2 scaffold
// GameEffects::Objects::TradeRoute
// XP2 test 0x23f0150
void test_0x23f0150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0150";
}
// XP2 test 0x23f0460
void test_0x23f0460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0460";
}
// XP2 test 0x23f0190
void test_0x23f0190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0190";
}
// XP2 test 0x23f01d0
void test_0x23f01d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f01d0";
}
// XP2 test 0x23f0650
void test_0x23f0650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23f0650";
}
#endif // XP2 scaffold
