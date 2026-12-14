#include "c6/modifiers/attachment_effects.hpp"
#include "c6/modifiers/events/objects/alliance.hpp"
#include "c6/modifiers/events/objects/trade_route.hpp"
#include "c6/governors/governor_effects.hpp"
#include "effect_owner_fixture.hpp"

namespace {
using namespace c6::modifiers;

struct Belief final : BeliefEffect {
    bool Apply(Reference value) override { return value == Reference{2, {0, 3}}; }
};

struct District final : DistrictEffect {
    DistrictWork* expected{};
    bool Apply(DistrictWork& district) override { return &district == expected; }
};

struct Alliance final : AllianceEffect {
    using AllianceEffect::AllianceEffect;
    bool Apply(init::Player& a, init::Player& b) override {
        return &a == &game.players[0] && &b == &game.players[1];
    }
    bool Remove(init::Player& a, init::Player& b) override { return Apply(a, b); }
};

struct Route final : TradeRouteEffect {
    trade::Route* expected{};
    bool Apply(trade::Route& route) override { return &route == expected; }
    bool Remove(trade::Route& route) override { return &route == expected; }
};

struct Governor final : GovernorEffect {
    governors::Instance* expected{};
    bool Apply(governors::Instance& governor) override { return &governor == expected; }
    bool Remove(governors::Instance& governor) override { return &governor == expected; }
};

void dispatch(BaseEffect& effect, const modifiers::Object& owner, bool removable = true) {
    check(effect.Apply(owner) && effect.Remove(owner) == removable, "dispatch to typed owner");
    auto wrong = std::make_shared<modifiers::ModifierObject>(7);
    check(!effect.Apply(wrong) && !effect.Remove(wrong), "unsupported owner");
}

void missing(BaseEffect& effect, const modifiers::Object& owner) {
    check(!effect.Apply(owner) && !effect.Remove(owner), "owner no longer present");
}
}

int main() {
    OwnerFixture f;
    Belief belief;
    dispatch(belief, f.objects.MakeObject(2, 0, 3), false);
    District district;
    district.expected = &f.district;
    auto district_owner = f.objects.MakeObject(&f.district);
    dispatch(district, district_owner, false);
    f.objects.district = {};
    missing(district, district_owner);

    Alliance alliance(f.game);
    f.processor.players[1].valid = true;
    f.game.player_to_index[1] = 1;
    auto pair = std::make_shared<ev::AllianceObject>(f.objects, modifiers::collections::AllianceReference{1, 0, 4});
    dispatch(alliance, pair);
    f.processor.players[1].valid = false;
    missing(alliance, pair);

    Route route;
    trade::Manager routes(f.map);
    const trade::CityID start{0, 7}, end{1, 9};
    trade::Route entry;
    entry.Initialize(4, 12, {}, start, end, 6);
    routes.graph.AddPath(start, end, {0, 1});
    routes.graph.AddRoute(start, end, entry);
    route.expected = routes.EditRoute(start, end);
    auto link = std::make_shared<ev::TradeRouteObject>(f.objects, routes, start, end);
    dispatch(route, link);
    trade::CityRouteInfo removed;
    routes.graph.RemoveRouteByCityPair(start, end, removed);
    missing(route, link);

    Governor governor;
    identity::Player player{.id = 0};
    identity::Context world{.map = &f.map};
    governors::Rules rules;
    governors::Governors manager{player, world, rules, {}};
    governor.expected = manager.Add();
    governor.expected->owner = 0;
    auto official = std::make_shared<governors::GovernorObject>(manager, governor.expected, 0, 0);
    dispatch(governor, official);
    player.id = 1;
    missing(governor, official);
}
