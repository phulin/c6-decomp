#include "c6/history_climate_trade.hpp"

#include "c6/builder_operations.hpp"
#include "c6/capabilities.hpp"
#include "c6/contact.hpp"
#include "c6/eras.hpp"
#include "c6/player_events.hpp"
#include "c6/power.hpp"
#include "c6/random_events.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/terrain.hpp"
#include "c6/unit_pillage.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::history;
namespace init = initialization;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : test::ConstructionFixture, combat::HealthEffects {
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    capabilities::Manager caps;
    TrainingDistricts districts{map, {}};
    teleport_operations::World lookup{world, districts};
    diplomacy::DiplomaticRelations relations{5};
    requirements::RelationQueries queries{relations, processor.turn, {},
        [this](Id id) { return processor.players.at(id).alive; }};
    ResourceClimate fuel;
    climate::Manager climate{fuel, &yields};
    unit_pillage::World roads{builder, *this};
    builder::Routes routes{roads, fuel};
    trade::Manager trade{map};
    init::GameSignals& signals = game.GetSignals();
    plot_yield::DistrictState center{0, true};
    Manager history{ages, lookup, queries};
    const std::vector<Moment>& list = history.GetMomentList();

    void Kill(combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override {}
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override {}

    Fixture() {
        config.eras = {{1001, 0}};
        config.start_era = 1001;
        game.allocation = {2, 1, 3, 0, 4};
        for (Id id : game.allocation) {
            game.players[id].id = id;
            game.players[id].ever_alive = true;
            config.slots[id].level = id == 3 ? contact::minor : init::major;
            processor.players[id].valid = true;
            processor.players[id].alive = id != 4;
            yields.players.slots[id] = {id, &viewer};
            trade.players[id].owner = id;
        }
        game.InitializeLists();
        ages.Reset();
        people.current_era = 0;
        caps.Initialize(capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        gameplay.Initialize(1717);
        map_rng.Initialize(9191);
        fuel.roster = &game;
        signals.routes = &routes;
        signals.trade = &trade;
        trade.game_signals = &signals;
        trade.gameplay = &gameplay;
        bind(city, "West");
    }

    void bind(found_city::Record& record, const char* name) {
        record.name = name;
        const auto index = map.GetPlotIndex(record.GetLocation());
        auto& tile = yields.plots.at(index);
        tile.owner = record.GetOwner();
        tile.city_id = record.GetID();
        tile.district = &center;
        trade.cities.emplace_back(record.key, index);
    }
    found_city::Record& add(Id owner, Hash id, PlotCoord location, const char* name) {
        auto& record = cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
            grants.State(owner).religion).first->second;
        record.identity.location = location;
        bind(record, name);
        return record;
    }
    void subscribe(auto& dispatcher, const auto& signal) {
        game.game_attached = false;
        check(dispatcher.Initialize() && signal.Empty(), "detached initialization");
        game.game_attached = true;
        check(dispatcher.Initialize() && !signal.Empty(), "attached initialization");
    }
    void define(std::initializer_list<Hash> types) {
        for (auto type : types) history.definitions[type].era_score = 2;
    }
    void verify_rng() const {
        check(gameplay.calls == 0 && gameplay.seed == 1717 && map_rng.calls == 0 &&
              map_rng.seed == 9191, "unexpected draw from gameplay or map RNG");
    }
};

void coastal() {
    Fixture f;
    CoastalFloodMitigated dispatcher{{f.history}};
    f.subscribe(dispatcher, f.signals.coastal_flood_mitigated);
    f.define({0xa2307f6a});
    dispatcher.OnSignal({-1, 42}, 0);
    dispatcher.OnSignal({0, UINT32_MAX}, 0);
    dispatcher.OnSignal({0, 13}, 0);
    dispatcher.OnSignal(f.city.key, -1);
    check(f.list.empty(), "invalid component, missing city or lowland");

    f.climate.lowlands = {{1, f.p->index}};
    visibility::Manager visibility{f.game};
    harvest::World harvest{f.builder, visibility};
    terrain::Builder terrain{harvest, f.world};
    f.climate.effects.terrain = &terrain;
    f.climate.flood_protection_buildings = {0};
    f.city.buildings.entries[0] = {3};
    f.climate.FloodCoast(1, 9);
    dispatcher.OnSignal(f.add(0, 60, {2, 3}, "South").key, 2);
    dispatcher.OnSignal(f.add(1, 61, {3, 4}, "North").key, 2);
    check(!f.climate.IsFlooded(f.p->index) && f.list.size() == 2 &&
          f.list[0].type == 0xa2307f6a && f.list[0].actor == 0 &&
          f.list[0].location == f.city.GetLocation() && f.list[0].city_name == "West" &&
          f.list[0].extra.empty() && f.list[1].actor == 1 && f.list[1].city_name == "North",
          "protected tile awards once per owner at the city center");
    f.verify_rng();
}

void river() {
    Fixture f;
    RiverFloodMitigated dispatcher{{f.history}};
    f.subscribe(dispatcher, f.signals.river_flood_mitigated);
    f.define({0x978039a6});
    dispatcher.OnSignal(-1, 4, 2);
    dispatcher.OnSignal(0, -1, 2);
    check(f.list.empty(), "invalid river or player");
    dispatcher.OnSignal(0, 8, -1);
    dispatcher.OnSignal(0, 10, 9);
    check(f.list.size() == 1 && f.list[0].GetExtraData(0x26009007) == 8 &&
          f.list[0].extra.size() == 1 && f.list[0].location == init::invalid, "event ignored, one per player");

    map_turn::RiverManager rivers{f.yields};
    plot_yield::River site{4, {f.p->index}};
    site.custom_name = "Test River";
    rivers.rivers = {&site};
    random_events::Manager events{f.climate};
    events.rivers = &rivers;
    rivers.districts = {{1, true}};
    plot_yield::DistrictState dam{1, true, false, false, 1};
    f.plot.district = &dam;
    f.plot.feature = 2;
    f.defs.yields = {{1}};
    events.definitions = {{9, random_events::floodplain, 2}};
    events.definitions.front().yields = {{0, 2, 100}};
    random_events::HistoricalEvent record;
    record.start_turn = 3;
    f.history.report = [&](Hash, Id, Hash) {
        check(record.name == "Test River" && record.start_plot == f.p->index,
              "river history written before moment");
    };
    f.verify_rng();
    events.TriggerRiverEvent({9, 0, 4}, record, f.gameplay);
    check(site.GetFloods(2) == 1 && f.list.size() == 2 && f.list[1].actor == 1 &&
          f.list[1].GetExtraData(0x26009007) == 4, "live river protection and named river payload");
    check(record.fertility_added == 1 && f.gameplay.seed == 0x270c314a && f.gameplay.calls == 1 &&
          f.map_rng.calls == 0 && f.map_rng.seed == 9191, "only river fertility consumes a draw");
}

void sea_level() {
    Fixture f;
    RandomEventSeaLevelDispatcher dispatcher{{f.history}};
    f.subscribe(dispatcher, f.signals.random_event_sea_level);
    f.define({0xb1d48314});
    dispatcher.OnSignal(-1);
    check(f.list.empty(), "sea-level event sentinel");
    dispatcher.OnSignal(7);
    dispatcher.OnSignal(7);
    check(f.list.size() == 6 && f.list[0].actor == 2 && f.list[1].actor == 1 && f.list[2].actor == 0 &&
          f.list[3].actor == 2 && f.list[4].actor == 1 && f.list[5].actor == 0 &&
          f.list[5].GetExtraData(0x35283dd0) == 7 && f.list[5].location == init::invalid,
          "repeat for each living major in allocation order");
    f.processor.players[1].alive = false;
    f.game.InitializeLists();
    f.climate.events = {{8, 2000, 50, 0, 3}};
    f.climate.ice = {{f.p->index, 8}};
    f.plot.feature = 2;
    f.history.report = [&](Hash, Id, Hash) {
        check(f.plot.feature == -1 && f.climate.last_severity == 3, "after ice loss and severity");
    };
    check(f.climate.TriggerEvent({8}) && f.list.size() == 8 && f.list[6].actor == 2 &&
          f.list[7].actor == 0 && f.list[7].GetExtraData(0x35283dd0) == 8 &&
          f.scores.GetPlayerCurrentScore(0) == 6 && f.scores.GetPlayerCurrentScore(1) == 4,
          "live sea-level event uses current survivors");
    f.verify_rng();
}

void power() {
    Fixture f;
    CityPowerGeneratedFromResource dispatcher{{f.history}};
    f.subscribe(dispatcher, f.signals.city_power_generated_from_resource);
    f.define({0x302c8cfb, 0x91e2bb8c});
    dispatcher.OnSignal(nullptr, 0);
    dispatcher.OnSignal(&f.city, -1);
    dispatcher.OnSignal(&f.city, 37);
    check(f.list.empty(), "missing city, resource or definition");
    auto& other = f.add(1, 30, {5, 9}, "Harbor");
    auto& recipient = f.add(0, 31, {7, 6}, "East");
    PowerRules rules;
    PowerCity cities[] = {
        {f.city.key, f.map.GetPlotIndex(f.city.GetLocation()), f.city.turn.power, {f.city.buildings, f.queue, rules}},
        {recipient.key, f.map.GetPlotIndex(recipient.GetLocation()), recipient.turn.power,
         {recipient.buildings, recipient.queue, rules}}
    };
    PowerNetwork network{0, f.fuel, cities};
    rules.signal = [](bool first) { check(first, "first power supplied"); };
    f.history.report = [&](Hash, Id, Hash) {
        check(recipient.turn.power.ever_powered && !f.city.turn.power.generated_sources.empty(),
              "power recalculated before moment");
    };
    recipient.turn.power.ChangeTemporaryPower(256, 1, 64, f.city.key, f.p->location, cities[1], network);
    check(f.list.size() == 1 && f.list[0].type == 0x302c8cfb && f.list[0].actor == 0 &&
          f.list[0].location == recipient.GetLocation() && f.list[0].city_name == "East" &&
          f.list[0].GetExtraData(0x3bda8bb9) == 1 && f.city.turn.power.generated_sources.size() == 1,
          "recipient city receives the world first after generation");
    f.history.report = {};
    dispatcher.OnSignal(&f.city, 0);
    f.defs.resources[1].hash = 0x87766554;
    dispatcher.OnSignal(&other, Id(0x87766554));
    dispatcher.OnSignal(&other, 1);
    check(f.list.size() == 2 && f.list[1].type == 0x91e2bb8c && f.list[1].actor == 1 &&
          f.list[1].city_name == "Harbor" && f.list[1].GetExtraData(0x3bda8bb9) == Id(0x87766554),
          "resource hash preserved, no duplicate across cities or fuels");
    f.verify_rng();
}

void trading_post() {
    Fixture f;
    TradingPostChangedDispatcher dispatcher{{f.history}};
    f.subscribe(dispatcher, f.signals.trading_post_changed);
    f.define({0x8c22ce24, 0x1859a943, 0x53fd2135});
    auto& north = f.add(1, 7, {4, 8}, "North");
    auto& port = f.add(1, 8, {8, 8}, "Port");
    auto& south = f.add(2, 9, {3, 1}, "South");
    auto& minor = f.add(3, 6, {10, 3}, "Minor");
    dispatcher.OnSignal(north, 0, false);
    dispatcher.OnSignal(f.city, 0, true);
    dispatcher.OnSignal(minor, 0, true);
    port.trade.SetHasConstructedTradingPost(0, true, nullptr);
    f.trade.cities[2].posts[0] = true;
    dispatcher.OnSignal(north, 0, true);
    f.trade.players[1].war.insert(0);
    dispatcher.OnSignal(north, 0, true);
    check(f.list.empty(), "reject removal, domestic, minor, and other active or inactive posts");

    port.trade.SetHasConstructedTradingPost(0, false, &f.trade);
    north.trade.SetHasConstructedTradingPost(0, true, &f.trade);
    check(f.list.size() == 1, "live post signal");
    dispatcher.OnSignal(north, 0, true);
    check(f.list.size() == 1 && f.list[0].type == 0x8c22ce24 && f.list[0].actor == 0 &&
          f.list[0].location == north.GetLocation() && f.list[0].city_name == "North" &&
          f.list[0].GetExtraData(other_player) == 1 && f.trade.cities[1].HasInactiveTradingPost(0, f.trade),
          "first post is stored before dispatch, one ordinary award per opponent");
    south.trade.SetHasConstructedTradingPost(0, true, &f.trade);
    check(f.list.size() == 2, "live final post signal");
    dispatcher.OnSignal(south, 0, true);
    check(f.list.size() == 2 && f.list[1].type == 0x1859a943 && f.list[1].actor == 0 &&
          f.list[1].location == south.GetLocation() && f.list[1].extra.empty(),
          "inactive posts count toward world first, last opponent gives only completion");

    f.city.trade.SetHasConstructedTradingPost(1, true, &f.trade);
    south.trade.SetHasConstructedTradingPost(1, true, &f.trade);
    dispatcher.OnSignal(south, 1, true);
    check(f.list.size() == 4 && f.list[2].type == 0x8c22ce24 && f.list[2].GetExtraData(other_player) == 0 &&
          f.list[3].type == 0x53fd2135 && f.list[3].actor == 1 && f.list[3].city_name == "South" &&
          f.scores.GetPlayerCurrentScore(1) == 4, "another player's complete network and duplicate suppression");
    f.verify_rng();
}

void railroad() {
    Fixture f;
    RouteChangedDispatched dispatcher{{f.history}};
    f.define({0x7dbce35d, 0x435e2210});
    f.routes.definitions = {{123, 1}};
    check(dispatcher.Initialize() && dispatcher.railroad == -1 && f.signals.route_changed.Empty(),
          "missing railroad definition");
    f.routes.definitions.push_back({init::MakeHash("ROUTE_RAILROAD"), 2});
    f.subscribe(dispatcher, f.signals.route_changed);
    check(dispatcher.railroad == 1, "resolved railroad index");
    const auto site = f.p->location;
    auto& east = f.add(0, 45, {7, 6}, "East");
    dispatcher.OnSignal(site, 1, 0);
    f.routes.world_builder_active = true;
    f.routes.SetRouteType(site, 1, 0);
    f.routes.world_builder_active = false;
    dispatcher.OnSignal(init::invalid, 1, 0);
    dispatcher.OnSignal(site, -1, 0);
    dispatcher.OnSignal(site, 1, -1);
    f.game.map = nullptr;
    dispatcher.OnSignal(site, 1, 0);
    f.game.map = &f.map;
    auto& tile = f.yields.plots[f.map.GetPlotIndex(east.GetLocation())];
    tile.city_id = 777;
    dispatcher.OnSignal(site, 1, 0);
    tile.city_id = east.GetID();
    check(f.list.empty(), "no path, world builder, invalid signal, missing map or missing endpoint");

    dispatcher.OnSignal(site, 0, 0);
    dispatcher.OnSignal(site, 1, 0);
    check(f.list.size() == 1 && f.list[0].type == 0x7dbce35d && f.list[0].actor == 0 &&
          f.list[0].city_name == "West" && f.list[0].other_city_name == "East" &&
          f.list[0].location == site, "captured railroad used even for a different non-removal route");

    f.add(1, 4, {4, 2}, "Left");
    f.add(1, 5, {6, 2}, "Right");
    f.routes.SetRouteType(5, 2, 0, 1);
    check(f.list.size() == 1, "ordinary road does not connect rail endpoints");
    f.routes.SetRouteType(5, 2, 1, 1);
    check(f.list.size() == 2, "live rail signal sees the new route");
    dispatcher.OnSignal({5, 2}, 1, 1);
    check(f.list.size() == 2 && f.list[1].type == 0x435e2210 && f.list[1].actor == 1 &&
          f.list[1].location == PlotCoord{5, 2} && f.list[1].city_name == "Left" &&
          f.list[1].other_city_name == "Right", "live route change, later player and no duplicate");
    f.verify_rng();
}

void connections() {
    Fixture f;
    f.routes.definitions = {{init::MakeHash("ROUTE_RAILROAD"), 1}};
    auto& signals = f.signals;
    const auto connected = [&](bool expected) {
        return signals.random_event_sea_level.Empty() != expected &&
               signals.coastal_flood_mitigated.Empty() != expected &&
               signals.river_flood_mitigated.Empty() != expected &&
               signals.city_power_generated_from_resource.Empty() != expected &&
               signals.route_changed.Empty() != expected && signals.trading_post_changed.Empty() != expected;
    };
    f.history.SubscribeToSignals();
    check(connected(true), "manager subscribes all six dispatchers");
    f.define({0xa2307f6a, 0xb1d48314});
    f.climate.events = {{12, 500, 40, 0}};
    f.climate.coastal_types = {{1, 500, 501}};
    f.climate.lowlands = {{1, f.p->index}};
    f.climate.effects.has_flood_protection = [](WorkerCityID) { return true; };
    check(f.climate.TriggerEvent({12}) && f.list.size() == 4 && f.list[0].type == 0xa2307f6a &&
          f.list[1].type == 0xb1d48314 && f.list[3].actor == 0 && f.list[3].id == 3 &&
          f.scores.GetPlayerCurrentScore(0) == 4, "protection precedes sea-level awards");
    f.history.UnsubscribeFromSignals();
    check(connected(false) && f.climate.TriggerEvent({12}) && f.list.size() == 4,
          "all six connections released");
    f.verify_rng();
}
} // namespace

int main() try {
    coastal();
    river();
    sea_level();
    power();
    trading_post();
    railroad();
    connections();
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

#if 0 // XP2 scaffold
// GameCore::Game::History::CityPowerGeneratedFromResource
// XP2 test 0x29f0450
void test_0x29f0450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f0450";
}
// XP2 test 0x29ed630
void test_0x29ed630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::CoastalFloodMitigated
// XP2 test 0x29f0c90
void test_0x29f0c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f0c90";
}
// XP2 test 0x29ed690
void test_0x29ed690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::RandomEventSeaLevelDispatcher
// XP2 test 0x29f2bf0
void test_0x29f2bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f2bf0";
}
// XP2 test 0x29ed870
void test_0x29ed870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed870";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::RiverFloodMitigated
// XP2 test 0x29f31c0
void test_0x29f31c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f31c0";
}
// XP2 test 0x29ed8b0
void test_0x29ed8b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed8b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::RouteChangedDispatched
// XP2 test 0x29f3520
void test_0x29f3520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f3520";
}
// XP2 test 0x29ed8d0
void test_0x29ed8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::TradingPostChangedDispatcher
// XP2 test 0x29f39f0
void test_0x29f39f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f39f0";
}
// XP2 test 0x29ed910
void test_0x29ed910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed910";
}
#endif // XP2 scaffold
