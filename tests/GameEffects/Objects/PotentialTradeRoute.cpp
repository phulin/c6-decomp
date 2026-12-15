#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "EffectOwnerFixture.hpp"

int main() {
    OwnerFixture f;
    GameCore::Trade::Manager routes(f.map);
    const Trade::CityID start{0, 7}, end{1, 9};
    GameCore::Trade::Route route;
    route.Initialize(4, 12, {}, start, end, 6);
    routes.graph.AddPath(start, end, {0, 1});
    routes.graph.AddRoute(start, end, route);
    auto& preview = routes.CreateTempRoute(start, end, -1);
    auto* active = routes.EditRoute(start, end);
    check(active && active != &preview, "distinct active and preview stores");
    using Owner = GameEffects::Objects::PotentialTradeRoute;
    Owner object(f.objects, routes, start, end);
    check(object.GetOriginCity() == start && object.GetDestinationCity() == end &&
          int(object.GetPlayerId()) == 0 && object.EditPlayer() == &f.game.players[0] &&
          object.GetPlayer() == &f.game.players[0], "directed endpoints and origin player");
    check(object.Equal(Owner(f.objects, routes, start, end)) &&
          !object.Equal(Owner(f.objects, routes, end, start)) &&
          !object.Equal(Owner(f.objects, routes, start, start)), "directed owner identity");
    f.processor.players[0].valid = false;
    check(!object.GetPlayer() && !object.EditPlayer(), "origin player no longer valid");
    check(object.GetRoute() == &preview && object.EditRoute() == &preview, "temporary route lookup");
    routes.DestroyTempRoute(preview);
    check(!object.EditRoute() && !object.GetRoute(), "removed route has no fallback");
    check(object.GetGame() == &f.game && object.EditGame() == &f.game, "bound game");
    check(object.GetTypeId().bytes.front() == 0x2a && !object.Equal(GameEffects::Objects::Team(f.objects, 0)) &&
          object.IsTemporary() == true && object.temporary == object.IsTemporary(), "owner type and lifetime");
    check(object.QueryInterface(GameEffects::ITradeRouteInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::TradeRouteInterface*>(&object), "TradeRoute interface");
    check(object.QueryInterface(GameEffects::IGameInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::GameInterface*>(&object), "Game interface");
    check(object.QueryInterface(GameEffects::IPlayerInterface::GetInterfaceTypeId(), true) ==
          static_cast<ev::PlayerInterface*>(&object), "Player interface");
    int reports = 0;
    f.objects.unsupported_interface = [&](const auto& owner, auto type) {
        check(&owner == &object && type == object.GetTypeId(), "unsupported type diagnostic");
        ++reports;
    };
    check(!object.QueryInterface(object.GetTypeId(), false) && !reports &&
          !object.QueryInterface(object.GetTypeId(), true) && reports == 1, "optional diagnostic");
}

// XP2 test 0x23ee720 PotentialTradeRoute::~PotentialTradeRoute
// XP2 test 0x23ee760 PotentialTradeRoute::GetTypeName
// XP2 test 0x23ee7a0 PotentialTradeRoute::GetName
// XP2 test 0x23eea30 PotentialTradeRoute::ToString
// XP2 test 0x23eec20 PotentialTradeRoute::operator
