#include "c6/modifiers/collections/trade.hpp"
#include "c6/modifiers/events/objects/alliance.hpp"
#include "c6/modifiers/events/objects/emergency.hpp"
#include "c6/diplomacy/relations.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6::modifiers;
namespace col = c6::modifiers::collections;
namespace tr = c6::trade;
using tr::CityID;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

Object object(Id id) { return std::make_shared<ModifierObject>(id); }

struct AllianceSubject final : ModifierObject, c6::modifiers::events::AllianceInterface {
    AllianceSubject(Id instance, col::AllianceReference alliance) : ModifierObject{instance}, alliance{alliance} {}
    col::AllianceReference GetAlliance() const override { return alliance; }
    col::AllianceReference alliance;
};

struct EmergencySubject final : ModifierObject, c6::modifiers::events::EmergencyInterface {
    EmergencySubject(Id instance, c6::congress::EmergencyStore::Key key) : ModifierObject{instance}, key{key} {}
    c6::congress::EmergencyStore::Key GetEmergency() const override { return key; }
    c6::congress::EmergencyStore::Key key;
};

struct Fixture {
    c6::Map map{9, 5, true, false};
    tr::Manager game{map};
    col::Roster data;
    c6::congress::EmergencyStore store;
    c6::diplomacy::DiplomaticRelations diplomacy{4};
    col::DiplomaticRoster groups{data, store, diplomacy};
    col::TradeRoster routes{groups, game};
    col::Player p{object(1), 1}, q{object(2), 2};
    col::City a{object(3), {1, 1}}, b{object(4), {2, 1}}, c{object(5), {1, 2}};
    CityID x{3, 3}, y{3, 4};
    Object alliance = std::make_shared<AllianceSubject>(6, col::AllianceReference{1, 2, 0});
    Object emergency = std::make_shared<EmergencySubject>(7, c6::congress::EmergencyStore::Key{2, 5, 10});
    col::AllianceTradeRoutes allies{routes};
    col::EmergencyTradeRoutes members{routes};

    Fixture() {
        p.cities = {&c, &a};
        q.cities = {&b};
        data.player = [this](Id id) { return id == 1 ? &p : id == 2 ? &q : nullptr; };
        auto& e = store.entries.emplace_back();
        e.target = 2;
        e.type = 5;
        e.start = 10;
        e.members = {9, 1};
        routes.active = [](const tr::Route& route) { return object(route.id); };
        routes.by_city = [](CityID from, CityID to) { return object(100 + 10 * from.owner + to.owner); };
        routes.potential = [](CityID from, CityID to) { return object(200 + 10 * from.owner + to.owner); };
        game.cities = {{a.key, 0}, {b.key, 1}, {c.key, 2}, {x, 3}, {y, 4}};
        check(allies.Initialize(alliance) && members.Initialize(emergency), "route collections");
    }

    void add(Id id, CityID from, CityID to) {
        tr::Route route;
        route.Initialize(id, 1, {}, from, to, 6);
        game.graph.AddPath(from, to, {0, 1});
        game.graph.AddRoute(from, to, route);
    }
};

void queries() {
    Fixture f;
    f.add(10, f.a.key, f.x);
    f.add(11, f.x, f.a.key);
    f.add(12, f.a.key, f.b.key);
    f.game.graph.AddPath(f.a.key, f.y, {0, 1});
    std::vector<Id> ids;
    auto collect = [&](const tr::Route& route) { ids.push_back(route.id); };
    f.game.graph.IterateOutgoingRoutes(f.a.key, collect);
    f.game.IterateOutgoingRoutes(f.x, collect);
    f.game.cities[0].IterateOutgoingRoutes(nullptr, collect);
    f.game.cities[0].IterateOutgoingRoutes(&f.game, collect);
    f.game.IterateOutgoingRoutes(f.y, collect);
    check(ids == std::vector<Id>{10,12,11,10,12}, "active outgoing edges only");
    check(!f.game.CountTempRoutes(), "empty previews");
    f.game.CreateTempRoute(f.b.key, f.a.key, -1);
    f.game.CreateTempRoute(f.x, f.b.key, -1);
    std::vector<CityID> from, to;
    f.game.IterateTempRoutes([&](const tr::Route& route) {
        from.push_back(route.GetOriginCity());
        to.push_back(route.GetDestinationCity());
    });
    check(f.game.CountTempRoutes() == 2 && from == std::vector<CityID>{f.b.key,f.x} &&
          to == std::vector<CityID>{f.a.key,f.b.key}, "ordered preview copies");
}

std::vector<Id> items(SimpleCollection& c) {
    Objects out;
    check(c.Items(out), "snapshot available");
    std::vector<Id> result;
    for (const auto& o : out) result.push_back(o->GetInstanceId());
    return result;
}

void snapshots() {
    Fixture f;
    auto an = col::AllianceTradeRoutes::GetTypeName();
    auto en = col::EmergencyTradeRoutes::GetTypeName();
    check(an == "COLLECTION_ALLIANCE_TRADEROUTES" && en == "COLLECTION_EMERGENCY_TRADE_ROUTES" &&
          !f.routes.Factory(99, "unknown"), "registered names");
    check(std::dynamic_pointer_cast<col::AllianceTradeRoutes>(f.routes.Factory(1, an)->create(f.alliance)) &&
          std::dynamic_pointer_cast<col::EmergencyTradeRoutes>(f.routes.Factory(2, en)->create(f.emergency)),
          "factories");
    f.add(10, f.a.key, f.x);
    f.add(11, f.x, f.b.key);
    f.add(12, f.c.key, f.b.key);
    f.add(13, f.b.key, f.y);
    f.game.CreateTempRoute(f.b.key, f.c.key, -1);
    f.game.CreateTempRoute(f.x, f.a.key, -1);
    f.game.CreateTempRoute(f.a.key, f.y, -1);
    check(f.routes.MakeObject(*f.game.graph.GetRoute(f.a.key, f.x))->GetInstanceId() == 10 &&
          f.routes.MakeTradeRouteObject(f.a.key, f.x)->GetInstanceId() == 113 &&
          f.routes.MakePotentialTradeRouteObject(f.a.key, f.x)->GetInstanceId() == 213,
          "separate route wrappers");
    check(items(f.allies) == std::vector<Id>{12,10,13,221,213} &&
          items(f.members) == std::vector<Id>{13,12,10,221,213}, "player, city and temporary order");
    f.q.alive = false;
    check(items(f.allies).empty() && items(f.members).size() == 5, "alliance needs both alive");
    f.store.entries.front().target = -1;
    check(items(f.members).empty(), "no emergency target");
    check(f.allies.Initialize({}) && f.members.Initialize({}) && items(f.allies).empty() &&
          items(f.members).empty(), "missing owner interface");
}

struct Events {
    std::vector<Id> ids;
    int changes = 0;
    explicit Events(SimpleCollection& c) {
        c.GetOnChanged().Subscribe([this] { ++changes; });
        c.GetOnItemsAddedOrRemoved().Subscribe([this](const Object& o, bool add) {
            ids.push_back((add ? 1 : -1) * o->GetInstanceId());
        });
    }
};

void lifetimes() {
    Fixture f;
    col::TradeRoster routes{f.groups, f.game};
    {
        col::AllianceTradeRoutes collection{routes};
        check(routes.started.Empty() && routes.preview.Empty() && routes.ended.Empty() &&
              routes.finalized.Empty() && routes.cleared.Empty(), "no subscriptions before initialize");
        check(collection.Initialize(f.alliance) && !routes.started.Empty() && !routes.preview.Empty() &&
              !routes.ended.Empty() && !routes.finalized.Empty() && !routes.cleared.Empty(),
              "bind all five trade signals");
    }
    check(routes.started.Empty() && routes.preview.Empty() && routes.ended.Empty() &&
          routes.finalized.Empty() && routes.cleared.Empty(), "release all five trade signals");
}

void route_events() {
    Fixture f;
    Events a(f.allies), e(f.members);
    for (auto [from, to] : std::array<std::pair<CityID, CityID>, 3>{{
             {f.x, f.y}, {f.x, f.b.key}, {f.a.key, f.x}}}) {
        f.routes.started.Emit(from, to);
        f.routes.ended.Emit(from, to);
        f.routes.preview.Emit(from, to);
        f.routes.finalized.Emit(from, to);
    }
    f.routes.cleared.Emit();
    check(a.ids == std::vector<Id>{113,-113,213,-213} && a.changes == 1 &&
          e.ids == std::vector<Id>{132,-132,232,-232,113,-113,213,-213} && e.changes == 1,
          "emergency accepts destination membership for events only");
    auto direct = [&](auto& c) {
        c.OnTradeRouteAdded(f.b.key, f.a.key);
        c.OnTradeRouteRemoved(f.b.key, f.a.key);
        c.OnPotentialTradeRouteAdded(f.b.key, f.a.key);
        c.OnPotentialTradeRouteRemoved(f.b.key, f.a.key);
    };
    a.ids.clear();
    e.ids.clear();
    direct(f.allies);
    direct(f.members);
    check(a.ids == std::vector<Id>{121,-121,221,-221} && e.ids == a.ids, "direct route deltas");
}
} // namespace

int main() try {
    queries();
    snapshots();
    lifetimes();
    route_events();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

// XP2 test 0x239cf90 EmergencyTradeRoutes::~EmergencyTradeRoutes
// XP2 test 0x239d080 EmergencyTradeRoutes::~EmergencyTradeRoutes
// XP2 test 0x2569e60 EmergencyTradeRoutes::EmergencyTradeRoutes
