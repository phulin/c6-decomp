#include "c6/envoy_orders.hpp"

#include "c6/congress.hpp"
#include "c6/deals.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/policies.hpp"
#include "c6/relations.hpp"
#include "c6/religion.hpp"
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
    o.religion_rules[1].pressure = 30;
    check(o.religion_rules[1].GetAwardsEnvoyReligiousPressure() == 30 &&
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
    o.religion_rules[1].pressure = -10;
    p.minor_bonus = none;
    o.ChangeTokensReceived(city, sender, 1);
    check(capital.entries.front().pressure == 60 * 256 && congress.favor == 12,
          "no pressure for nonpositive award and no favor without bonus");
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
    auto& record = target.cities.try_emplace(77, c6::WorkerCityID{city, 77}, faith).first->second;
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
    o.signals.game = [&](Id a, Id b, Id delta, Id, bool) {
        o.OnCityToken(f.cities, record, a, b, delta);
    };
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
