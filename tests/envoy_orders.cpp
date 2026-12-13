#include "c6/envoy_orders.hpp"

#include "c6/congress.hpp"
#include "c6/deals.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/policies.hpp"
#include "c6/relations.hpp"
#include "c6/religion.hpp"
#include "c6/religion_effects.hpp"
#include "c6/trade.hpp"
#include "c6/visibility.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
using namespace c6::influence;
constexpr Id city = 3, sender = 0, rival = 1;
constexpr Player owner{sender, true, CivilizationLevel{true, false}};

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Game {
    c6::diplomacy::DiplomaticRelations relations{7};
    std::array<c6::diplomacy::PlayerDiplomacy, 7> diplomacy{};
    std::array<PlayerInfluence, 7> influence{};
    std::array<c6::dismissal_commands::Player, 7> levy{};
    EnvoyOrders orders{relations};

    Game() {
        for (Id i = 0; i < 7; ++i) {
            diplomacy[i].player = i;
            relations.players[i] = &diplomacy[i];
            auto kind = i == city ? Kind::minor : Kind::major;
            levy[i].level = CivilizationLevel{i != city, i == city};
            orders.players.emplace(i, EnvoyPlayer{influence[i], levy[i], kind});
        }
        orders.alive = {sender, rival, city};
        orders.turn = 17;
    }
};

void lifecycle() {
    Game g;
    auto& p = g.orders.players.at(city);
    auto& a = p.influence;
    check(!a.initialized && a.IsGivingTokensConsidered() && p.levy.suzerain == none &&
          p.levy.counter == none && p.yield_per_given_token.empty(), "fresh components");
    a.tokens_to_give = 7;
    a.giving_tokens_considered = false;
    int calls = 0;
    p.observe = [&](const auto&, Signal) { ++calls; };
    p.Initialize(city, 3, [&] {
        check(a.GetPlayer() == city && !a.initialized && a.tokens_to_give == 7, "owner before log and reset");
        ++calls;
    });
    a.points_earned_q8 = 5;
    p.Initialize(sender, 6, [&] { ++calls; });
    check(a.initialized && a.GetPlayer() == city && a.points_earned_q8 == 5 && !a.tokens_to_give &&
          !a.IsGivingTokensConsidered() && p.yield_per_given_token.size() == 3 && calls == 1,
          "initialization is idempotent and silent");
    a.base_points_per_turn_q8 = a.points_threshold = a.tokens_per_threshold = a.tokens_to_give = 1;
    a.not_earning_points = true;
    a.duplicate_first_tokens = a.tokens_on_first_to_meet = a.tokens_on_trade_route_started = 2;
    a.duplicate_tokens_when_rival_government = a.duplicate_tokens_when_same_religion = 3;
    a.duplicate_tokens_when_trade_route_to = 4;
    p.received[63] = p.virtual_tokens[1] = p.modifier[2] = p.maximum[3] = p.open_borders[4] = 4;
    p.copy_luxuries[5] = p.copy_strategics[6] = 1;
    p.blocked_from.set();
    p.levy.discounts = {30};
    p.levy.suzerain = p.levy.counter = p.levy.capital_sight = 2;
    p.suzerain_changes = p.unique_bonus_disabled = p.levy_discount_percent = 1;
    p.yield_per_given_token[0] = p.yield_per_tributary[1] = p.yield_modifier_per_tributary[2] = 23;
    p.Reset(2);
    check(!a.points_earned_q8 && !a.base_points_per_turn_q8 && !a.not_earning_points &&
          !a.points_threshold && !a.tokens_per_threshold && !a.tokens_to_give &&
          !a.duplicate_first_tokens && !a.tokens_on_first_to_meet && !a.tokens_on_trade_route_started &&
          !a.duplicate_tokens_when_rival_government && !a.duplicate_tokens_when_trade_route_to &&
          !a.duplicate_tokens_when_same_religion && !a.IsGivingTokensConsidered() &&
          a.initialized && a.GetPlayer() == city, "reset preserves parent, initialization and consideration");
    check(!p.received[63] && !p.virtual_tokens[1] && !p.modifier[2] && !p.maximum[3] &&
          !p.open_borders[4] && !p.copy_luxuries[5] && !p.copy_strategics[6] &&
          p.blocked_from.none() && p.levy.discounts.empty() && p.levy.suzerain == none &&
          p.levy.counter == none && !p.levy.capital_sight && !p.suzerain_changes &&
          !p.unique_bonus_disabled && !p.levy_discount_percent && p.levy.level->can_receive &&
          p.yield_per_given_token == std::vector<Id>{0, 0} && p.yield_per_tributary == p.yield_per_given_token &&
          p.yield_modifier_per_tributary == p.yield_per_given_token && calls == 1, "reset shared state");
    p.received[2] = p.virtual_tokens[3] = p.modifier[4] = p.maximum[5] = 1;
    p.blocked_from.set();
    p.levy.discounts = {20};
    p.open_borders[4] = p.copy_luxuries[1] = p.yield_per_tributary[1] = a.tokens_to_give = 9;
    p.Uninitialize();
    check(!a.initialized && a.GetPlayer() == city && a.tokens_to_give == 9 && !p.received[2] &&
          !p.virtual_tokens[3] && !p.modifier[4] && !p.maximum[5] && p.blocked_from.none() &&
          p.open_borders[4] == 9 && p.copy_luxuries[1] == 9 && p.yield_per_tributary[1] == 9 &&
          p.levy.discounts.size() == 1, "teardown clears only receipt and block vectors");
    p.received[1] = 5;
    p.Uninitialize();
    check(p.received[1] == 5, "teardown guard");
    p.Initialize(sender, 0);
    check(a.GetPlayer() == sender && !p.received[1] && p.yield_per_tributary.empty() &&
          !a.IsGivingTokensConsidered() && calls == 1, "reinitialize without reconstructing");
}

void meeting() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    auto& from = o.players.at(sender);
    o.ever_alive = {none, city, sender, rival, 2};
    o.free_first_meet = 1;
    from.influence.tokens_to_give = 2;
    from.influence.SetTokensOnFirstToMeet(owner, 1);
    g.relations.SetHasMet(sender, city, 1);
    g.relations.SetHasMet(2, city, 1); // Dead former giver.
    c6::test::ConstructionFixture f;
    c6::visibility::Manager sight{f.game};
    f.game.map = &f.map;
    f.game.allocation = {sender, city};
    f.game.lists.alive = f.game.lists.ever_alive = f.game.allocation;
    sight.Initialize(16, 12, true, false);
    g.relations.effects.sight = &sight;
    p.capital_plot = f.p->index;
    std::string events;
    from.observe = [&](const auto&, Signal signal) {
        events += signal == Signal::SendTokenNotification ? "notice " : "block ";
    };
    o.signals.log = [&](Id a, Id b, bool) {
        check(a == sender && b == city && sight.GetVisibility(sender).IsRevealed(f.neighbor(0)->index) &&
              !sight.GetVisibility(sender).IsVisible(f.p->index), "reveal without sight before awards");
        from.influence.SetTokensOnFirstToMeet(owner, 0);
        events += "token ";
    };
    o.signals.first_meet = [&](auto hash, Id a, Id b, Id amount) {
        check(hash == 0x651da64a && a == sender && b == city && amount == 2,
              "meeting notice uses fixed initial award");
        events += "first ";
    };
    o.OnPlayersMet(rival, sender, city);
    o.OnPlayersMet(sender, sender, none);
    o.OnPlayersMet(sender, sender, rival);
    check(events.empty() && !sight.GetVisibility(sender).IsRevealed(f.p->index), "invalid or major pair");
    o.OnPlayersMet(sender, sender, city);
    o.OnPlayersMet(city, city, sender);
    check(events == "notice block notice token token first notice " && p.received[sender] == 2 &&
          from.influence.tokens_to_give == 2 && !from.influence.IsGivingTokensConsidered(),
          "both listeners notify, only first awards");
    events.clear();
    from.influence.tokens_to_give = 0;
    p.received[sender] = 0;
    p.levy.suzerain = rival;
    g.relations.SetHasMet(rival, city, 1);
    g.relations.war_types[g.relations.index(sender, rival)] = 1;
    o.declare_war = [&](Id a, Id b, auto type, bool x, bool y, bool z) {
        check(a == city && b == sender && type == 0x5064ce64 && !x && !y && !z, "follow existing war");
        events += "war ";
    };
    o.OnPlayersMet(city, city, sender);
    check(events == "war " && !p.received[sender], "prior living contact suppresses award only");
    o.ever_alive.clear();
    p.influence.tokens_on_first_to_meet = 1;
    p.blocked_from.set(sender);
    o.OnPlayersMet(city, city, sender);
    check(events == "war first war " && !p.received[sender], "listener bonus, rejected grants still notify");
}

void route() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    auto& from = o.players.at(sender).influence;
    constexpr c6::WorkerCityID a{sender, 4}, b{city, 5};
    from.SetTokensOnTradeRouteStarted(owner, 3);
    o.OnTradeRouteStarted(sender, a, b);
    g.relations.SetHasMet(sender, city, 1);
    o.OnTradeRouteStarted(city, a, b);
    o.OnTradeRouteStarted(sender, {sender, UINT32_MAX}, b);
    o.OnTradeRouteStarted(sender, a, {city, UINT32_MAX});
    p.blocked_from.set(sender);
    o.OnTradeRouteStarted(sender, a, b);
    check(!p.received[sender], "invalid, unmet, blocked or non-origin listener");
    p.blocked_from.reset();
    o.signals.log = [&](Id, Id, bool) { from.SetTokensOnTradeRouteStarted(owner, 1); };
    o.OnTradeRouteStarted(sender, a, b);
    check(p.received[sender] == 1 && !from.tokens_to_give, "route rereads bonus after each free grant");
}

void conflict() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    p.levy.suzerain = sender;
    std::vector<Id> events;
    o.declare_war = [&](Id a, Id b, auto type, bool x, bool y, bool z) {
        check(a == city && type == 0x5064ce64 && !x && !y && !z, "city-state war type");
        events.push_back(b);
        p.levy.suzerain = rival;
    };
    o.make_peace = [&](Id a, Id b, bool flag) {
        check(a == city && !flag, "city-state peace");
        events.push_back(b);
        p.levy.suzerain = sender;
    };
    o.players.at(2).kind = Kind::free_cities;
    o.OnWarDeclared(city, 2, sender, 9);
    o.OnWarDeclared(city, sender, city, 9);
    o.OnPeaceDeclared(city, sender, 2);
    o.OnPeaceDeclared(city, city, sender);
    check(events.empty(), "participants and free cities excluded");
    o.OnWarDeclared(city, sender, rival, 9);
    o.OnPeaceDeclared(city, rival, sender);
    check(events == std::vector<Id>{rival, sender, sender, rival}, "recheck control after each call");
    std::vector<bool> disabled;
    o.signals.unique_bonus = [&](Id id, bool value) {
        check(id == city && value == o.IsSuzerainUniqueBonusDisabled(city), "current bonus state");
        disabled.push_back(value);
    };
    o.ChangeSuzerainUniqueBonusDisabledCount(city, 0);
    o.ChangeSuzerainUniqueBonusDisabledCount(city, 1);
    o.ChangeSuzerainUniqueBonusDisabledCount(city, 1);
    o.ChangeSuzerainUniqueBonusDisabledCount(city, -3);
    o.game_present = false;
    o.ChangeSuzerainUniqueBonusDisabledCount(city, 1);
    check(disabled == std::vector<bool>{true, true, false} && !p.unique_bonus_disabled &&
          !o.IsSuzerainUniqueBonusDisabled(city), "signed disable count dispatches every nonzero game change");
}

void destruction() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    o.ever_alive = {2, city, sender, rival};
    p.received[sender] = p.received[rival] = p.received[city] = p.received[2] = p.received[4] = 1;
    p.virtual_tokens[sender] = p.maximum[sender] = 1;
    std::vector<Id> removed;
    o.signals.received = [&](Id, Id id, Id) { removed.push_back(id); };
    o.OnPlayerDestroyed(city, none);
    o.game_present = false;
    o.OnPlayerDestroyed(city, sender);
    o.game_present = true;
    o.uninitializing = true;
    o.OnPlayerDestroyed(city, city);
    check(removed.empty(), "destruction guards");
    o.uninitializing = false;
    o.OnPlayerDestroyed(city, sender);
    check(removed == std::vector<Id>{sender} && p.received[rival], "remove destroyed sender only");
    p.received[sender] = 1;
    o.OnPlayerDestroyed(city, city);
    check(removed == std::vector<Id>{sender, 2, sender, rival} && p.received[city] && p.received[4] &&
          p.maximum[sender] && p.virtual_tokens[sender], "clear historical real grants in roster order");
    p.received[rival] = 1;
    o.ClearAllTokensReceived(city);
    check(!p.received[rival] && removed.size() == 5, "explicit clear");
}

void liberation() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    o.ever_alive = o.alive;
    c6::religion::PlayerReligion faith{city};
    c6::found_city::Record record{{city, 1}, faith};
    p.received[rival] = 2;
    o.OnCityLiberated(city, sender, nullptr);
    o.OnCityLiberated(city, sender, &record);
    record.original_capital = true;
    record.identity.original_owner = rival;
    o.OnCityLiberated(city, sender, &record);
    record.identity.original_owner = city;
    o.OnCityLiberated(rival, sender, &record);
    check(p.received[rival] == 2, "liberation requires original owner and original capital");
    o.OnCityLiberated(city, 2, &record);
    check(!p.received[rival], "clear before liberator eligibility");
    p.received[rival] = 2;
    o.liberated_envoys = [&]() -> std::optional<Id> {
        check(!p.received[rival], "era after clear");
        return 4;
    };
    int calls = 0;
    o.make_peace = [&](Id a, Id b, bool forced) {
        check(!forced && a == city && b == sender && p.received[sender] == 4 &&
              p.levy.suzerain == sender, "peace after era grant");
        ++calls;
    };
    o.OnCityLiberated(city, sender, &record);
    check(calls == 1, "liberation grants directly without prior contact");
}

void control_grant() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    o.ever_alive = {2, city, sender, rival};
    int calls = 0;
    o.make_peace = [&](Id a, Id b, bool forced) {
        check(a == sender && b == city && forced, "peace before grant");
        ++calls;
    };
    o.GrantPlayerSuzerainship(city, none);
    o.GrantPlayerSuzerainship(city, sender);
    check(calls == 1 && !p.received[sender], "valid sender makes peace even without any eligible target");
    g.relations.SetHasMet(sender, city, 1);
    o.GrantPlayerSuzerainship(city, sender);
    check(p.received[sender] == 3 && p.levy.suzerain == sender, "minimum grant");
    p.blocked_from.set(sender);
    g.levy[2].level = CivilizationLevel{false, true};
    o.alive.push_back(2);
    g.relations.SetHasMet(sender, 2, 1);
    p.received[rival] = 5;
    p.virtual_tokens[rival] = 1;
    o.GrantPlayerSuzerainship(city, sender);
    check(p.received[sender] == 7 && calls == 3, "other target qualifies, top effective total plus one");
    p.received[2] = 1;
    p.received[city] = 1;
    o.signals.received = [&](Id, Id, Id) { p.levy.suzerain = rival; };
    o.RemoveNonSuzerainTokens(city);
    check(!p.received[2] && !p.received[rival] && p.received[sender] == 7 && p.received[city] &&
          p.virtual_tokens[rival] == 1, "preserve initial suzerain and self across changes");
}

void yields() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(sender);
    p.Initialize(sender, 3);
    p.SetYieldPerGivenToken(0, 130);
    p.ChangeYieldPerGivenToken(0, -1);
    p.SetYieldPerTributary(1, 257);
    p.ChangeYieldPerTributary(1, 256);
    p.SetYieldModifierPerTributary(2, 1);
    p.ChangeYieldModifierPerTributary(2, 300);
    check(p.GetYieldPerGivenToken(0) == 129 && p.GetYieldPerTributary(1) == 513 &&
          p.GetYieldModifierPerTributary(2) == 301 && !o.GetYieldFromTributaries(sender, 1) &&
          !o.GetYieldModifierFromTributaries(sender, 2) && !o.GetYieldFromGivenTokens(sender, 0),
          "independent Q8 rates without tokens");
    auto& target = o.players.at(city);
    target.received[sender] = 3;
    target.virtual_tokens[sender] = 1;
    target.modifier[sender] = 50;
    target.levy.suzerain = sender;
    g.levy[rival].suzerain = g.levy[2].suzerain = sender;
    check(o.GetYieldFromGivenTokens(sender, 0) == 774 && o.GetYieldFromTributaries(sender, 1) == 1026 &&
          o.GetYieldModifierFromTributaries(sender, 2) == 602, "effective tokens and live tributaries");
    p.SetYieldPerGivenToken(3, 5);
    p.ChangeYieldPerTributary(none, 5);
    p.SetYieldModifierPerTributary(none, 5);
    check(!p.GetYieldPerGivenToken(3) && !p.GetYieldPerTributary(none) &&
          !p.GetYieldModifierPerTributary(none), "out-of-range yield queries");
    p.ChangeYieldPerTributary(1, std::numeric_limits<Id>::max());
    p.SetYieldModifierPerTributary(2, -1);
    target.modifier[sender] = 0;
    target.received[sender] = -2;
    check(p.GetYieldPerTributary(1) < 0 && !o.GetYieldFromTributaries(sender, 1) &&
          !o.GetYieldModifierFromTributaries(sender, 2) && !o.GetYieldFromGivenTokens(sender, 0),
          "nonpositive rates and counts give zero");
    target.received[sender] = 0x7fffff;
    check(o.GetYieldFromGivenTokens(sender, 0) == -1082130432, "count wraps in Q8 before multiply");
}

void resources() {
    using enum c6::ResourceOwnership;
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    c6::plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    defs.resources = {{1, 0, "RESOURCECLASS_LUXURY"}, {2, 0, "RESOURCECLASS_STRATEGIC"},
                      {3, 0, "RESOURCECLASS_STRATEGIC"}, {4, 0, "RESOURCECLASS_LUXURY"}};
    std::vector<std::optional<c6::ResourceConsumption>> rules{
        std::nullopt, c6::ResourceConsumption{true, 0, 0, 100},
        c6::ResourceConsumption{false, 0, 0, 0}, std::nullopt};
    c6::PlayerResources a{c6::Economic{100}, rules}, b{c6::Economic{100}, rules}, stock{c6::Economic{100}, rules};
    c6::Treasury treasury{0};
    c6::TreasuryInputs gold;
    c6::deals::Context deals;
    deals.players.emplace(city, c6::deals::Player{treasury, gold, stock});
    deals.players.emplace(sender, c6::deals::Player{treasury, gold, a});
    deals.players.emplace(rival, c6::deals::Player{treasury, gold, b});
    deals.consumption = rules;
    deals.definitions = &defs;
    constexpr Id rows[]{0, 1, 2, 3};
    o.resources = rows;
    o.deals = &deals;
    check(!o.IsResourceLuxury(none) && !o.IsResourceStrategic(none) && o.IsResourceLuxury(0) &&
          !o.IsResourceLuxury(1) && o.IsResourceStrategic(1) && !o.IsResourceStrategic(0),
          "resource class from definition");
    stock.ChangeResourceAmount(0, Owned, 4);
    stock.ChangeReservedResourceAmount(0, 1);
    stock.ChangeResourceAmount(1, Owned, 2);
    o.IncrementCopyStrategicsCount(city, city);
    o.IncrementCopyStrategicsCount(city, 64);
    o.DecrementCopyStrategicsCount(none, rival);
    o.IncrementCopyStrategicsCount(city, rival);
    o.IncrementCopyStrategicsCount(city, rival);
    o.DecrementCopyStrategicsCount(city, rival);
    check(o.GetCopyStrategicsCount(city, rival) == 1 && !o.GetCopyStrategicsCount(city, none) &&
          !o.GetCopyStrategicsCount(city, city) && !b.GetResourceAmount(1, Owned), "no retroactive stock");
    o.IncrementCopyLuxuriesCount(city, city);
    o.DecrementCopyLuxuriesCount(city, 64);
    o.IncrementCopyLuxuriesCount(city, rival);
    o.IncrementCopyLuxuriesCount(city, rival);
    o.DecrementCopyLuxuriesCount(city, rival);
    check(!p.copy_luxuries[city] && b.GetResourceAmount(0, Imported) == 3 &&
          !b.GetResourceAmount(1, Owned) && !b.GetResourceAmount(3, Imported), "first copy uses net luxury");
    p.levy.suzerain = sender;
    o.OnPlayerResourcesChanged(city, rival, 1, Owned, 5);
    o.OnPlayerResourcesChanged(city, city, 1, Imported, 5);
    o.OnPlayerResourcesChanged(city, city, 1, Owned, 0);
    std::vector<Id> order;
    deals.players.at(sender).effects.amount_changed = [&](Id, auto, Id) { order.push_back(sender); };
    deals.players.at(rival).effects.amount_changed = [&](Id, auto, Id) { order.push_back(rival); };
    auto& effects = deals.players.at(city).effects;
    effects.amount_changed = [&](Id id, auto kind, Id amount) {
        order.push_back(city);
        o.OnPlayerResourcesChanged(city, city, id, kind, amount);
    };
    stock.ChangeResourceAmount(1, Owned, 4, effects);
    check(order == std::vector<Id>{city, sender, city, rival} && stock.GetResourceAmount(1, Owned) == 2 &&
          a.GetResourceAmount(1, Owned) == 4 && b.GetResourceAmount(1, Owned) == 4,
          "transfer before copy, nested negative delta does not recurse");
    stock.ChangeResourceAmount(2, Owned, 2, effects);
    check(a.GetResourceAmount(2, Imported) == 2 && !b.GetResourceAmount(2, Imported),
          "nonaccumulating strategic only imports to suzerain");
    stock.ChangeResourceAmount(0, Owned, 3, effects);
    stock.ChangeResourceAmount(0, Owned, -1, effects);
    check(a.GetResourceAmount(0, Imported) == 2 && b.GetResourceAmount(0, Imported) == 5,
          "both suzerain and positive luxury copy track signed deltas");
    o.DecrementCopyLuxuriesCount(city, rival);
    o.DecrementCopyLuxuriesCount(city, rival);
    o.DecrementCopyStrategicsCount(city, rival);
    o.DecrementCopyStrategicsCount(city, rival);
    check(!b.GetResourceAmount(0, Imported) && p.copy_luxuries[rival] == -1 &&
          o.GetCopyStrategicsCount(city, rival) == -1, "last luxury removal and signed counters");
}

void effects() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(sender);
    p.Initialize(sender, 3);
    AdjustInfluencePointsPerTurn rate;
    int reports = 0;
    p.observe = [&](const auto&, Signal signal) {
        check(signal == Signal::InfluenceChanged, "rate observer");
        ++reports;
    };
    check(rate.Initialize(511) && rate.Apply(p) && p.influence.base_points_per_turn_q8 == 256 &&
          rate.Remove(p) && !p.influence.base_points_per_turn_q8 && reports == 2,
          "floor amount to whole points before granting");
    AdjustDisableInfluence pause;
    check(pause.Initialize(std::nullopt) && pause.SupportsRemove() && pause.Apply(p) &&
          !p.influence.not_earning_points && pause.Remove(p) && p.influence.not_earning_points,
          "removal writes inverse of default");
    check(pause.Initialize(true) && pause.Apply(p) && p.influence.not_earning_points &&
          pause.Remove(p) && !p.influence.not_earning_points, "disable and restore");
    AdjustPlayerLevyDiscount discount;
    auto& buyer = g.levy[sender];
    buyer.AddLevyDiscountPercent(10);
    buyer.AddLevyDiscountPercent(25);
    check(discount.Initialize(10 * 256 + 255) && discount.Apply(p) && discount.Remove(p) &&
          buyer.discounts == std::vector<Id>{25, 10} && buyer.GetLevyDiscountPercent(25 * 256) == 4312,
          "levy modifier appends, removes the first equal discount and updates live cost");
    check(discount.Initialize(-1) && discount.Remove(p) && discount.Apply(p) &&
          buyer.discounts == std::vector<Id>{25, 10, -1} && discount.Initialize() && !discount.percent,
          "signed percent floors, missing removal succeeds and absent percent defaults to zero");
    AdjustPlayerOpenBordersFromInfluence borders;
    check(!borders.Initialize(std::nullopt) && borders.Initialize(sender) && borders.Apply(o, city) &&
          g.diplomacy[sender].open_borders_from[city] && borders.Remove(o, city) &&
          !g.diplomacy[sender].open_borders_from[city], "player interface required for borders");
    const Player minor{city, true, CivilizationLevel{false, true}};
    auto& city_state = o.players.at(city).influence;
    AdjustDuplicateFirstInfluenceToken first;
    check(first.Initialize(513) && !first.Apply(city_state, minor) &&
          !city_state.GetDuplicateFirstTokens() && !first.Remove(city_state, minor) &&
          first.Apply(p.influence, owner) && p.influence.GetDuplicateFirstTokens() == 2 &&
          first.Remove(p.influence, owner) && !p.influence.GetDuplicateFirstTokens(),
          "first modifier eligibility and removal");
    AdjustPlayerTokenOnFirstMeeting meeting;
    check(meeting.Initialize(513) && !meeting.Apply(city_state, minor) &&
          !city_state.GetTokensOnFirstToMeet() && !meeting.Remove(city_state, minor) &&
          meeting.Apply(p.influence, owner) && p.influence.GetTokensOnFirstToMeet() == 2 &&
          meeting.Remove(p.influence, owner) && !p.influence.GetTokensOnFirstToMeet(),
          "meeting modifier eligibility and removal");
    AdjustPlayerTokenOnTradeRouteStarted route;
    check(route.Initialize(513) && !route.Apply(city_state, minor) &&
          !city_state.GetTokensOnTradeRouteStarted() && !route.Remove(city_state, minor) &&
          route.Apply(p.influence, owner) && p.influence.GetTokensOnTradeRouteStarted() == 2 &&
          route.Remove(p.influence, owner) && !p.influence.GetTokensOnTradeRouteStarted(),
          "route modifier eligibility and removal");
    AdjustDuplicateInfluenceTokenWhenRivalGovernment rival_bonus;
    check(rival_bonus.Initialize(513) && rival_bonus.Apply(city_state, minor) &&
          !city_state.GetDuplicateTokensWhenRivalGovernment() && rival_bonus.Remove(city_state, minor) &&
          rival_bonus.Apply(p.influence, owner) && p.influence.GetDuplicateTokensWhenRivalGovernment() == 2 &&
          rival_bonus.Remove(p.influence, owner) && !p.influence.GetDuplicateTokensWhenRivalGovernment(),
          "rival_bonus modifier eligibility and removal");
    AdjustDuplicateInfluenceTokenWhenTradeRouteTo trade;
    check(trade.Initialize(513) && trade.Apply(city_state, minor) &&
          !city_state.GetDuplicateTokensWhenTradeRouteTo() && trade.Remove(city_state, minor) &&
          trade.Apply(p.influence, owner) && p.influence.GetDuplicateTokensWhenTradeRouteTo() == 2 &&
          trade.Remove(p.influence, owner) && !p.influence.GetDuplicateTokensWhenTradeRouteTo(),
          "trade modifier eligibility and removal");
    AdjustDuplicateInfluenceTokenWhenSameReligion religion;
    check(religion.Initialize(513) && religion.Apply(city_state, minor) &&
          !city_state.GetDuplicateTokensWhenSameReligion() && religion.Remove(city_state, minor) &&
          religion.Apply(p.influence, owner) && p.influence.GetDuplicateTokensWhenSameReligion() == 2 &&
          religion.Remove(p.influence, owner) && !p.influence.GetDuplicateTokensWhenSameReligion(),
          "religion modifier eligibility and removal");
    AdjustPlayerYieldChangePerTributary tributary;
    check(tributary.Initialize(2, -1) && tributary.Apply(p) && p.GetYieldPerTributary(2) == -256 &&
          tributary.Remove(p) && !p.GetYieldPerTributary(2), "tributary effect signed floor");
    AdjustPlayerYieldChangePerUsedInfluenceToken used;
    check(used.Initialize(2, -1) && used.Apply(p) && p.GetYieldPerGivenToken(2) == -256 &&
          used.Remove(p) && !p.GetYieldPerGivenToken(2), "used effect signed floor");
    AdjustPlayerYieldModifierPerTributary modifier;
    check(modifier.Initialize(2, -1) && modifier.Apply(p) && p.GetYieldModifierPerTributary(2) == -256 &&
          modifier.Remove(p) && !p.GetYieldModifierPerTributary(2), "modifier effect signed floor");
    check(used.Initialize(std::nullopt, std::nullopt) && !used.yield && !used.amount,
          "absent definition and amount both default to zero");
}

void counts() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    for (Id id : {-2, none, 64}) {
        check(o.GetTokensReceived(city, id) == 0 && o.GetVirtualTokensReceived(city, id) == 0 &&
              o.GetMaxTokensReceived(city, id) == 0, "out of range");
    }
    p.received[sender] = 3;
    p.virtual_tokens[sender] = 2;
    p.modifier[sender] = 55;
    p.maximum[sender] = 6;
    check(o.GetVirtualTokensReceived(city, sender) == 4 && o.GetTokensReceived(city, sender) == 7 &&
          o.GetMaxTokensReceived(city, sender) == 9, "modifier applies to raw sum, maximum excludes virtual");
    p.received[2] = 99; // Dead player.
    p.received[rival] = 2;
    p.virtual_tokens[rival] = 1;
    p.modifier[rival] = -75;
    o.players.at(rival).received[sender] = 1;
    check(o.GetMostTokensReceived(city) == 7 && o.GetTotalTokensReceived(city) == 10 &&
          o.GetEnemyNonVirtualTokensReceived(city, rival) == 3 &&
          o.GetEnemyNonVirtualTokensReceived(city, sender) == 2 &&
          o.CountTokensGivenToAnyPlayer(sender) == 8, "ordered live roster, no negative bonus");
    p.received[63] = -5;
    p.modifier[63] = 55;
    check(o.GetVirtualTokensReceived(city, 63) == -2, "signed product truncates toward zero");
    p.received[63] = std::numeric_limits<Id>::max();
    p.modifier[63] = 2;
    check(o.GetVirtualTokensReceived(city, 63) == 0, "32-bit product wraps before division");
    o.alive = {};
    check(o.GetMostTokensReceived(city) == 0 && o.GetTotalTokensReceived(city) == 0 &&
          o.CountTokensGivenToAnyPlayer(sender) == 0, "empty roster");
}

void borders() {
    Game g;
    auto& o = g.orders;
    auto& count = o.players.at(city).open_borders[sender];
    auto& open = g.diplomacy[sender].open_borders_from[city];
    o.IncrementOpenBordersCount(city, sender);
    o.IncrementOpenBordersCount(city, sender);
    check(count == 2 && open == 1, "two sources, one diplomatic grant");
    o.DecrementOpenBordersCount(city, sender);
    check(count == 1 && open == 1, "still open");
    o.DecrementOpenBordersCount(city, sender);
    check(count == 0 && open == 0 && g.diplomacy[sender].borders_closed_turn[city] == 17,
          "last grant closes borders");
    o.DecrementOpenBordersCount(city, sender);
    o.IncrementOpenBordersCount(city, sender);
    check(count == 0 && open == 0, "unclamped decrement");
    g.relations.alliance_types[g.relations.index(city, sender)] = 1;
    o.IncrementOpenBordersCount(city, sender);
    check(count == 1 && open == 0, "alliance already grants access");
    o.DecrementOpenBordersCount(city, 64);
    o.IncrementOpenBordersCount(none, sender);
    o.IncrementOpenBordersCount(sender, city);
    check(o.players.at(sender).open_borders[city] == 1 && !g.diplomacy[city].open_borders_from[sender],
          "nonreceiver counts without changing diplomacy");
}

void selection() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    o.UpdateSuzerain(city);
    p.received[sender] = 2;
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == none && !p.suzerain_changes, "below threshold");
    p.virtual_tokens[sender] = 1;
    o.UpdateSuzerain(city);
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == sender && p.suzerain_changes == 1, "threshold and unchanged leader");
    p.received[rival] = 3;
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == none && p.suzerain_changes == 2, "tie removes control");
    o.alive.push_back(2);
    p.received[2] = 4;
    o.players.erase(2);
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == none, "invalid candidate stops transfer");
    o.players.emplace(2, EnvoyPlayer{g.influence[2], g.levy[2], Kind::major});
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == 2, "later higher total after tie");
    g.levy[city].level->can_receive = false;
    p.received[2] = 0;
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == 2, "live ineligible owner retains control");
    o.alive = {sender, rival};
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == none && p.suzerain_changes == 4 &&
          !p.open_borders[2] && g.diplomacy[2].open_borders_from[city] == 1,
          "dead owner clears control and decrements only its count");
    p.levy.suzerain = 31;
    o.UpdateSuzerain(city);
    check(o.GetSuzerain(city) == 31, "invalid former suzerain");
}

void takeover() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    auto& r = g.relations;
    o.alive = {sender, rival, city, 2, 4, 5, 6};
    o.players.at(4).kind = Kind::barbarian;
    o.players.at(5).kind = Kind::free_cities;
    o.players.at(6).kind = Kind::minor;
    p.levy.suzerain = rival;
    p.levy.counter = 0;
    p.received[sender] = 5;
    p.received[rival] = 4;
    o.IncrementOpenBordersCount(city, rival);
    for (Id id : {sender, rival, 2, 4, 5, 6}) {
        const auto i = r.index(city, id);
        r.war_types[i] = 7;
        r.pairs[i].war_turn = 3;
        if (id != sender) r.pairs[i].aggressor = id;
    }
    for (Id id : {rival, 4, 5}) r.war_types[r.index(sender, id)] = 8;
    std::string events;
    o.make_peace = [&](Id a, Id b, bool flag) {
        check(a == city && (b == sender || b == 6) && !flag && r.GetWarChangedTurn(a, b) == 3,
              "skip old suzerain and major aggressors");
        events += "peace" + std::to_string(b) + " ";
        r.war_types[r.index(a, b)] = none;
    };
    r.effects.visibility = [&](Id from, Id to, bool grant) {
        check(from == city && to == o.GetSuzerain(city) && r.GetWarChangedTurn(city, sender) == none &&
              r.GetWarChangedTurn(city, 6) == none, "one-way visibility after clearing war turns");
        events += grant ? "grant " : "remove ";
    };
    r.effects.signal = [&](auto type, Id first, Id second, Id open) {
        check(type == c6::diplomacy::RelationSignal::borders && first == p.levy.suzerain &&
              second == city, "diplomatic direction");
        events += open ? "open " : "close ";
    };
    o.return_levied = [&](Id a, Id b) {
        check(a == rival && b == city && p.levy.suzerain == rival, "old controller returns levy");
        p.levy.counter = none;
        events += "return ";
    };
    r.effects.notify = [&](auto hash, Id a, Id b) {
        check(hash == 0x167aade4 && a == rival && b == city && p.levy.suzerain == rival,
              "loss notification before change");
        events += "notify ";
    };
    o.declare_war = [&](Id a, Id b, auto war, bool x, bool y, bool z) {
        check(a == city && b == rival && war == 0x5064ce64 && !x && !y && !z &&
              o.GetSuzerain(city) == sender && p.suzerain_changes == 1, "follow new controller's war");
        events += "war ";
    };
    c6::congress::Minor minor{rival, 0};
    p.congress_minor = &minor;
    std::vector<std::optional<c6::ResourceConsumption>> rules{
        std::nullopt, c6::ResourceConsumption{true, 0, 0, 0},
        c6::ResourceConsumption{false, 0, 0, 0}};
    const Id resources[] = {0, 1, 2};
    c6::PlayerResources old{c6::Economic{100}, rules}, next{c6::Economic{100}, rules}, stock{c6::Economic{100}, rules};
    c6::Treasury treasury{0};
    c6::TreasuryInputs gold;
    c6::deals::Context deals;
    deals.players.emplace(city, c6::deals::Player{treasury, gold, stock});
    deals.players.emplace(sender, c6::deals::Player{treasury, gold, next});
    deals.players.emplace(rival, c6::deals::Player{treasury, gold, old});
    deals.consumption = rules;
    o.deals = &deals;
    o.resources = resources;
    using c6::ResourceOwnership;
    stock.ChangeResourceAmount(0, ResourceOwnership::Owned, 3);
    stock.ChangeReservedResourceAmount(0, 1);
    old.ChangeResourceAmount(0, ResourceOwnership::Imported, 2);
    stock.ChangeResourceAmount(1, ResourceOwnership::Owned, 1);
    stock.ChangeResourceAmount(2, ResourceOwnership::Owned, 1);
    old.ChangeResourceAmount(2, ResourceOwnership::Imported, 1);
    deals.players.at(rival).effects.amount_changed = [&](Id resource, auto kind, Id) {
        check(kind == ResourceOwnership::Imported, "import side only");
        if (resource == 0) stock.ChangeResourceAmount(0, ResourceOwnership::Owned, 1);
        events += "end ";
    };
    deals.players.at(sender).import_started = [&](Id, Id) { events += "begin "; };
    o.UpdateSuzerain(city);
    check(events == "peace0 peace6 remove close return notify war grant open end begin end begin " &&
          minor.suzerain == sender && deals.players.at(city).suzerain == sender &&
          r.GetWarChangedTurn(city, 2) == 3, "ordered transfer and views");
    check(old.GetResourceAmount(0, ResourceOwnership::Imported) == 0 &&
          next.GetResourceAmount(0, ResourceOwnership::Imported) == 3 &&
          next.GetResourceAmount(1, ResourceOwnership::Imported) == 0 &&
          next.GetResourceAmount(2, ResourceOwnership::Imported) == 1,
          "reread owned less reserved, skip accumulating resources");
}

void virtual_changes() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    p.received[sender] = 1;
    p.minor_bonus = 2; // No need for a Congress binding on these changes.
    std::vector<Id> deltas;
    std::vector<Id> controllers;
    o.signals.game = [&](Id from, Id to, Id delta, Id previous, bool levy) {
        check(from == sender && to == city && !levy, "virtual signal");
        deltas.push_back(delta);
        controllers.push_back(previous);
    };
    o.SetVirtualTokensReceived(city, sender, 1);
    o.SetVirtualTokensReceived(city, sender, 1);
    o.ChangeTokensReceivedModifier(city, sender, 49);
    check(o.GetSuzerain(city) == none && p.modifier[sender] == 49 &&
          deltas == std::vector<Id>{1}, "rounded modifier with no event");
    o.ChangeTokensReceivedModifier(city, sender, 1);
    check(o.GetSuzerain(city) == sender, "virtual bonus reaches threshold");
    o.ChangeVirtualTokensReceived(city, sender, 2);
    check(o.GetTokensReceived(city, sender) == 6 && p.virtual_tokens[sender] == 3,
          "change starts from unmodified virtual count");
    o.ChangeTokensReceivedModifier(city, sender, -50);
    o.ChangeVirtualTokensReceived(city, sender, -2);
    check(o.GetSuzerain(city) == none && !p.maximum[sender] &&
          deltas == std::vector<Id>{1, 1, 2, -2, -2} &&
          controllers == std::vector<Id>{none, none, sender, sender, sender},
          "modifier reports virtual difference and setters use truncated factor");
    o.ChangeTokensReceivedModifier(city, sender, -100);
    o.SetVirtualTokensReceived(city, sender, 8);
    o.SetTokensReceived(city, sender, 5);
    check(p.received[sender] == 1 && p.virtual_tokens[sender] == 1 && p.maximum[sender] == 5 &&
          deltas.size() == 5, "zero multiplier suppresses writes except historical maximum");
    o.ChangeTokensReceivedModifier(city, sender, 0);
    o.SetTokensReceived(city, 64, 8);
    o.ChangeTokensReceived(city, none, 7);
    o.ChangeVirtualTokensReceived(city, none, 8);
    o.SetVirtualTokensReceived(city, 64, 8);
    o.ChangeTokensReceivedModifier(city, 64, 8);
    check(deltas.size() == 5, "invalid and zero changes");
}

void blocking() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    g.relations.SetHasMet(sender, city, 4);
    p.received[sender] = 4;
    p.maximum[sender] = 4;
    p.virtual_tokens[sender] = 1;
    int calls = 0;
    o.signals.received = [&](Id to, Id from, Id delta) {
        check(to == city && from == sender && delta == -4 && !p.blocked_from[sender],
              "remove before block");
        ++calls;
    };
    o.BlockInfluenceFrom(city, sender);
    o.BlockInfluenceFrom(city, sender);
    check(calls == 1 && !CanGiveTokensToPlayer(owner, o.Target(city, sender)) &&
          o.GetTokensReceived(city, sender) == 1 && o.GetMaxTokensReceived(city, sender) == 4,
          "only real tokens removed");
    o.UnblockInfluenceFrom(city, sender);
    o.UnblockInfluenceFrom(city, 64);
    o.BlockInfluenceFrom(none, sender);
    check(CanGiveTokensToPlayer(owner, o.Target(city, sender)) && !p.received[sender] && calls == 1,
          "unblock without refund");
}

struct FaithEffects final : c6::religion::Effects {
    Id responsible = none;
    void GiveFreeTokenToPlayer(Id, Id) override { throw std::logic_error("unexpected free token"); }
    void CityChangedReligion(c6::religion::CityReligion&, Id, Id) override {}
    void ReportReligion(const c6::religion::CityReligion&, Id) override {}
    void PlayerSignal(Id from, Id, Id) override { responsible = from; }
    void SetHasCityConvertedBy(Id, Id, const c6::religion::CityReligion&) override {}
    void ReportFollowers(const c6::religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const c6::religion::CityReligion&, const c6::religion::CityReligion&, Id, bool) const override {
        return 0;
    }
};

void real_changes() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    auto& from = o.players.at(sender);
    c6::congress::Player congress{};
    congress.id = sender;
    from.congress = &congress;
    from.favor_by_bonus = {0, 3};
    p.minor_bonus = 1;
    p.modifier[sender] = 150;
    p.levy.counter = 1;
    p.levy.suzerain = rival;
    c6::Map map{6, 6, true, false};
    c6::religion::PlayerReligion founder{sender}, minor{city};
    c6::City population{2, 0};
    c6::religion::CityView view{population, minor, {2, 2}};
    c6::religion::CityReligion capital{&view};
    c6::religion::CityReligion* cities[]{&capital};
    c6::religion::ReligionData definitions[] = {{1, sender, {3, 3}}};
    FaithEffects effects;
    c6::religion::GameReligion religions{map, effects, {}, definitions, cities, cities};
    o.religions = &religions;
    p.capital = &capital;
    p.faith = &minor;
    from.faith = &founder;
    c6::religion_effects::AdjustReligionAwardsEnvoyReligiousPressure award;
    check(award.Initialize() && !award.amount && award.Initialize(15 * 256 + 255) &&
          !award.Apply(religions, 3) && award.Apply(religions, 1) && award.Apply(religions, 1) &&
          !award.Remove(religions, 1), "envoy pressure accumulates on a valid religion and persists");
    check(religions.GetReligion(1)->GetAwardsEnvoyReligiousPressure() == 30 &&
          from.GetSendInfluenceTokenFavorByBonusType(1) == 3, "rule fields");
    std::string events;
    o.return_levied = [&](Id, Id) {
        p.levy.counter = none;
        events += "return ";
    };
    congress.favor_changed = [&](Id who, Id delta, Id reason) {
        check(who == sender && delta == 12 && reason == 1 && minor.suzerain == sender &&
              capital.majority == 1 && effects.responsible == sender, "pressure before favor");
        events += "favor ";
    };
    o.signals.game = [&](Id a, Id b, Id delta, Id old, bool levy) {
        check(a == sender && b == city && delta == 4 && old == rival && levy &&
              !p.levy.HasLevyActive() && !p.maximum[sender], "previous control and levy, maximum pending");
        events += "game ";
    };
    o.signals.sent = [&](Id a, Id b, Id delta) {
        check(a == sender && b == city && delta == 4, "sender signal");
        events += "sent ";
    };
    o.signals.received = [&](Id a, Id b, Id delta) {
        check(a == city && b == sender && delta == 4, "recipient signal");
        events += "received ";
    };
    o.signals.report = [&](auto hash, Id who) {
        check(hash == 0x65c1d0a2 && who == city && p.maximum[sender] == 0, "report before maximum");
        events += "report ";
    };
    o.SetTokensReceived(city, sender, 2);
    o.SetTokensReceived(city, sender, 2);
    check(events == "return favor game sent received report " && congress.favor == 12 &&
          congress.favor_earned == 12 && o.GetTokensReceived(city, sender) == 5 &&
          o.GetMaxTokensReceived(city, sender) == 5 && capital.entries.front().pressure == 30 * 256,
          "single pressure award, event delta differs from total, equal write silent");
    o.signals = {};
    o.ChangeTokensReceived(city, sender, -1);
    check(p.received[sender] == 1 && o.GetSuzerain(city) == none && p.maximum[sender] == 2 &&
          capital.entries.front().pressure == 60 * 256 && congress.favor == 12,
          "negative delta gives pressure without favor");
    auto* data = religions.EditReligion(1);
    data->SetAwardsEnvoyReligiousPressure(-40);
    check(data->GetAwardsEnvoyReligiousPressure() == -10, "setter adds signed pressure");
    p.minor_bonus = none;
    o.ChangeTokensReceived(city, sender, 1);
    check(capital.entries.front().pressure == 60 * 256 && congress.favor == 12,
          "no pressure for nonpositive award and no favor without bonus");
    data->SetAwardsEnvoyReligiousPressure(INT32_MIN);
    check(data->GetAwardsEnvoyReligiousPressure() == INT32_MAX - 9, "envoy pressure wraps");
}

void history() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    std::vector<EnvoyMoment> moments;
    const auto handle = [&](EnvoyMoment moment) { moments.push_back(moment); };
    o.signals.game = [&](Id a, Id b, Id, Id previous, bool active) {
        o.OnHistoryToken(a, b, previous, active, handle);
    };
    o.SetTokensReceived(city, sender, 3);
    o.ChangeTokensReceived(city, sender, 1);
    check(p.GetSuzerainChangedCount() == 1 &&
          moments == std::vector<EnvoyMoment>{{0x37de0b86, sender, city}},
          "first suzerain only");
    moments.clear();
    g.relations.war_types[g.relations.index(sender, rival)] = 1;
    p.levy.counter = 2;
    o.return_levied = [&](Id, Id) { p.levy.counter = none; };
    o.SetTokensReceived(city, rival, 4);
    check(p.levy.suzerain == none && moments == std::vector<EnvoyMoment>{
            {0x1cf1771b, rival, city, sender}, {0xa3f70005, rival, city, sender}},
          "tie can end a levy and displace a wartime opponent");
    moments.clear();
    o.OnHistoryToken(none, city, sender, true, handle);
    o.OnHistoryToken(2, city, sender, true, handle);
    o.OnHistoryToken(sender, city, sender, true, handle);
    o.OnHistoryToken(rival, city, sender, true, {});
    check(moments.empty(), "missing or dead player, own levy and missing game");
}

void city_effects() {
    Game g;
    auto& o = g.orders;
    c6::test::ConstructionFixture f;
    c6::visibility::Manager sight{f.game};
    f.game.allocation = {sender, city};
    f.game.lists.alive = f.game.lists.ever_alive = f.game.allocation;
    f.game.visibility = &sight;
    sight.Initialize(16, 12, true, false);
    sight.ChangeVisibilityCount(city, 4, 2, 0);
    g.relations.effects.sight = &sight;
    auto& faith = f.grants.State(city).religion;
    faith.is_major = false;
    faith.adopts_ally_religions = true;
    o.players.at(city).faith = &faith;
    f.religions.religions.Edit().push_back({1, sender, {3, 3}});
    auto& target = f.cities.players[city];
    auto& record = *target.CreateAt(77, faith, {.world = &f.cities});
    record.identity.location = record.view.location = {6, 6};
    record.city.population = 1;
    record.faith.Initialize(record.view);
    target.annex_with_tokens = true;
    f.cities.workers = [](auto&) {
        c6::WorkerInputs in;
        in.food_surplus_q8 = [] { return 0; };
        return in;
    };
    Id index = 80;
    f.cities.buyable = [&](const auto&) {
        check(record.faith.majority == none, "culture runs before adoption");
        return std::vector<Id>{index++};
    };
    o.OnCityToken(f.cities, record, none, city, 2);
    o.OnCityToken(f.cities, record, sender, rival, 2);
    check(!f.gameplay.calls && target.tokens.empty(), "ignore null sender and foreign recipients");
    o.BindGame(f.game);
    o.SetTokensReceived(city, sender, 3);
    check(sight.GetVisibility(sender).GetVisibilityCount(4) == 2 &&
          sight.GetVisibility(city).HasOutgoingVisibilityTo(sender) &&
          !sight.GetVisibility(sender).HasOutgoingVisibilityTo(city), "city-state shares sight one way");
    check(target.tokens.at(sender) == 3 && target.most_tokens == 3 &&
          record.turn.culture.plots_acquired == 3 && record.faith.majority == 1 &&
          f.gameplay.calls == 3 && f.gameplay.seed == 0xa70427df,
          "three singleton plot draws then adoption of the new suzerain's religion");
    o.ChangeTokensReceived(city, sender, -2);
    check(!sight.GetVisibility(sender).GetVisibilityCount(4) &&
          sight.GetVisibility(sender).IsRevealed(4), "loss withdraws sight and preserves discovery");
    check(record.faith.majority == none && target.most_tokens == 1 && f.gameplay.calls == 3,
          "loss refreshes religion without further expansion");
}

struct Reports final : c6::player_operations::Effects {
    std::string events;
    void ReportOperation(Id player, std::uint32_t hash) override {
        check(player == sender && hash == 0x99ec0bce, "operation hash");
        events += "report ";
    }
    void UpdateEndTurnBlockingState(Id player) override {
        check(player == sender, "blocking");
        events += "block ";
    }
};

void operation() {
    Game g;
    auto& o = g.orders;
    auto& p = o.players.at(city);
    auto& from = o.players.at(sender);
    c6::player_operations::Registry registry;
    registry.Initialize();
    Reports reports;
    c6::player_operations::Manager manager{registry, reports, sender, true, true, true, false};
    o.Bind(manager);
    auto send = [&](Id to) {
        using namespace c6::player_operations;
        reports.events.clear();
        Request req;
        check(manager.MakeRequest(Operation::give_influence_token, {{key::player_one, Hash(to)}}, req),
              "build envoy request");
        manager.Process(req);
    };
    from.influence.tokens_to_give = 1;
    send(36);
    send(city);
    check(reports.events == "report block " && !p.received[sender] && from.influence.tokens_to_give == 1,
          "invalid or unmet recipient");
    g.relations.SetHasMet(sender, city, 1);
    o.BlockInfluenceFrom(city, sender);
    send(city);
    check(reports.events == "report block " && !p.received[sender] && from.influence.tokens_to_give == 1,
          "blocked recipient");
    o.UnblockInfluenceFrom(city, sender);
    c6::Map map{6, 6, true, false};
    c6::trade::Manager trade{map};
    o.trade = &trade;
    trade.players[city].suzerain = rival;
    c6::trade::CityID a{sender, 1}, b{city, 2};
    trade.cities = {{a}, {b}};
    check(!o.HasAnyRoute(sender, city), "no route");
    trade.graph.AddEdge(b, a)->AddNewRoute({});
    check(o.HasAnyRoute(sender, city) && o.HasAnyRoute(city, sender), "either direction qualifies");
    c6::policies::Rules rules;
    c6::policies::PlayerPolicies government{rules};
    from.policies = &government;
    government.current = 2;
    check(o.GetCurrentGovernment(sender) == 2 && o.GetCurrentGovernment(rival) == none,
          "live government and absent government");
    p.levy.suzerain = rival;
    p.received[rival] = 3;
    o.IncrementOpenBordersCount(city, rival);
    from.influence.duplicate_first_tokens = 3;
    from.influence.duplicate_tokens_when_rival_government = 9;
    from.influence.duplicate_tokens_when_trade_route_to = 2;
    o.signals.game = [&](Id, Id, Id delta, Id, bool) {
        reports.events += std::to_string(delta) + " ";
    };
    o.signals.log = [&](Id a, Id b, bool was) {
        check(a == sender && b == city && !was && from.influence.tokens_to_give == 1,
              "log before debit");
        reports.events += "log ";
    };
    from.observe = [&](const auto& state, Signal signal) {
        check(!state.tokens_to_give, "debit before observer");
        reports.events += signal == Signal::InfluenceChanged ? "debit " : "notice ";
    };
    send(city);
    check(p.received[sender] == 6 && p.levy.suzerain == sender && p.suzerain_changes == 2 &&
          trade.players[city].suzerain == sender && !from.influence.tokens_to_give &&
          reports.events == "3 2 1 log debit notice report block ",
          "first grant ties rival, reverse route takes control, base and debit last");
    send(city);
    check(reports.events == "report block " && p.received[sender] == 6, "empty balance");
}

} // namespace

int main() {
    lifecycle();
    meeting();
    route();
    conflict();
    destruction();
    liberation();
    control_grant();
    yields();
    resources();
    effects();
    counts();
    borders();
    selection();
    takeover();
    virtual_changes();
    blocking();
    real_changes();
    operation();
    history();
    city_effects();
    std::cout << "Envoy order checks passed\n";
}

#if 0 // XP2 scaffold
// GameCore::Definition::Utility
// XP2 test 0x21f10f0
void test_0x21f10f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f10f0";
}
// XP2 test 0x21f1230
void test_0x21f1230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f1230";
}
// XP2 test 0x21f13e0
void test_0x21f13e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f13e0";
}
// XP2 test 0x21f14a0
void test_0x21f14a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f14a0";
}
// XP2 test 0x21f16d0
void test_0x21f16d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f16d0";
}
// XP2 test 0x21f1730
void test_0x21f1730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f1730";
}
// XP2 test 0x21f1750
void test_0x21f1750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f1750";
}
// XP2 test 0x21f1910
void test_0x21f1910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f1910";
}
// XP2 test 0x21f19a0
void test_0x21f19a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21f19a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisableInfluence
// XP2 test 0x2435d80
void test_0x2435d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435d80";
}
// XP2 test 0x2580e70
void test_0x2580e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2580e70";
}
// XP2 test 0x23a4730
void test_0x23a4730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4730";
}
// XP2 test 0x23a4740
void test_0x23a4740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateFirstInfluenceToken
// XP2 test 0x2431a60
void test_0x2431a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431a60";
}
// XP2 test 0x2486450
void test_0x2486450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2486450";
}
// XP2 test 0x234b200
void test_0x234b200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b200";
}
// XP2 test 0x234b210
void test_0x234b210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenRivalGovernment
// XP2 test 0x2431a80
void test_0x2431a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431a80";
}
// XP2 test 0x24869b0
void test_0x24869b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24869b0";
}
// XP2 test 0x234b320
void test_0x234b320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b320";
}
// XP2 test 0x234b330
void test_0x234b330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenSameReligion
// XP2 test 0x2435e50
void test_0x2435e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435e50";
}
// XP2 test 0x2582a10
void test_0x2582a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2582a10";
}
// XP2 test 0x23a4f60
void test_0x23a4f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4f60";
}
// XP2 test 0x23a4f70
void test_0x23a4f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDuplicateInfluenceTokenWhenTradeRouteTo
// XP2 test 0x2431aa0
void test_0x2431aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431aa0";
}
// XP2 test 0x2486f10
void test_0x2486f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2486f10";
}
// XP2 test 0x234b400
void test_0x234b400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b400";
}
// XP2 test 0x234b410
void test_0x234b410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustInfluencePointsPerTurn
// XP2 test 0x2431f00
void test_0x2431f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431f00";
}
// XP2 test 0x24910e0
void test_0x24910e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24910e0";
}
// XP2 test 0x234db00
void test_0x234db00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234db00";
}
// XP2 test 0x234db10
void test_0x234db10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234db10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerLevyDiscount
// XP2 test 0x24321d0
void test_0x24321d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24321d0";
}
// XP2 test 0x24982e0
void test_0x24982e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24982e0";
}
// XP2 test 0x234f340
void test_0x234f340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f340";
}
// XP2 test 0x234f350
void test_0x234f350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence
// XP2 test 0x2432230
void test_0x2432230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432230";
}
// XP2 test 0x2499300
void test_0x2499300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2499300";
}
// XP2 test 0x234f5e0
void test_0x234f5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f5e0";
}
// XP2 test 0x234f5f0
void test_0x234f5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234f5f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerSuzerainBonusDisabled
// XP2 test 0x2438060
void test_0x2438060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438060";
}
// XP2 test 0x26056e0
void test_0x26056e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26056e0";
}
// XP2 test 0x23d5110
void test_0x23d5110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d5110";
}
// XP2 test 0x23d5120
void test_0x23d5120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d5120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting
// XP2 test 0x2432410
void test_0x2432410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432410";
}
// XP2 test 0x249dac0
void test_0x249dac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x249dac0";
}
// XP2 test 0x2350ab0
void test_0x2350ab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350ab0";
}
// XP2 test 0x2350ac0
void test_0x2350ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted
// XP2 test 0x2432430
void test_0x2432430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432430";
}
// XP2 test 0x249e020
void test_0x249e020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x249e020";
}
// XP2 test 0x2350bd0
void test_0x2350bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350bd0";
}
// XP2 test 0x2350be0
void test_0x2350be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2350be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerTributary
// XP2 test 0x2432700
void test_0x2432700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432700";
}
// XP2 test 0x24a5610
void test_0x24a5610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a5610";
}
// XP2 test 0x23527f0
void test_0x23527f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23527f0";
}
// XP2 test 0x2352800
void test_0x2352800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerUsedInfluenceToken
// XP2 test 0x2432720
void test_0x2432720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432720";
}
// XP2 test 0x24a5b70
void test_0x24a5b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a5b70";
}
// XP2 test 0x2352970
void test_0x2352970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352970";
}
// XP2 test 0x2352980
void test_0x2352980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldModifierPerTributary
// XP2 test 0x2432760
void test_0x2432760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432760";
}
// XP2 test 0x24a6630
void test_0x24a6630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a6630";
}
// XP2 test 0x2352c70
void test_0x2352c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352c70";
}
// XP2 test 0x2352c80
void test_0x2352c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352c80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AlliancePlayersShareSuzerain
// XP2 test 0x259a430
void test_0x259a430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x259a430";
}
// XP2 test 0x2436930
void test_0x2436930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436930";
}
// XP2 test 0x2436960
void test_0x2436960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436960";
}
// XP2 test 0x23aabf0
void test_0x23aabf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aabf0";
}
// XP2 test 0x23aac00
void test_0x23aac00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aac00";
}
#endif // XP2 scaffold
