#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "ConstructionFixture.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::TradeOperations;
namespace init = Initialization;
constexpr Hash id = 262147;
constexpr Trade::CityID home{0, 7}, local{0, 9}, foreign{1, 7};
constexpr PlotCoord from{18,11}, mid{18,10}, to{16,7}, abroad{20,11};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture, ops::Effects {
    Simulation::Map::LiveCityMap geometry{44, 26, true, false};
    GameCore::Trade::Manager routes{geometry};
    GameCore::Congress::Manager congress;
    TradeOperations::World state{routes, cities, congress, defs};
    UnitOperations::Definitions operations{{{ops::skip_hash}, {make_route, true}}};
    Registry registry{operations};
    GameCore::XP2::Unit::Commands::Manager commands;
    init::GrantPlayer& player = grants.State(0);
    GameCore::Unit::Instance& unit = player.units.emplace(id, GameCore::Unit::Instance{0, 0, id}).first->second;
    Simulation::Movement::Unit& mover = player.movement.units[id];
    ops::Context context{0, id, 0, -1, 1, -1, -1, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    ops::FormationState group{player.movement.formations[id], from, {}};
    GameCore::Unit::Operations::Manager actor{mover, unit.operations, &cache, context, *this, &group};
    commands::Actor command_actor{actor, unit};
    GameCore::Player::Trade& source = routes.players[0];
    GameCore::Player::Trade& other_player = routes.players[1];
    std::vector<ops::Event> events;
    std::vector<int> order;
    Trade::Path path;

    Fixture() {
        gameplay.Initialize(403);
        game.map = &geometry;
        cities.plots.resize(geometry.GetPlotCount());
        grants.types.resize(2);
        grants.types[0].trader = true;
        grants.types[0].layer = 1;
        grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
        group.find = [&](Hash key) -> GameCore::Unit::Operations::Manager* { return key == id ? &actor : nullptr; };
        group.formation.members = {id};
        mover.formation = id;
        mover.base_moves = 1;
        mover.domain = 2;
        mover.activity = ops::awake;
        restore();
        grants.Set(unit, from, false);
        context.map = &geometry;
        context.makes_trade_routes = true;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        routes.gold = defs.types.gold;
        routes.base_duration = 20;
        routes.era_change = 0;
        for (auto point : {from, mid, PlotCoord{17,9}, PlotCoord{17,8}, to})
            path.push_back(geometry.GetPlotIndex(point));
        for (const auto& [key, location] : {std::pair{home, from}, std::pair{local, to}, std::pair{foreign, abroad}}) {
            auto& roster = cities.players[key.owner].cities;
            auto& record = roster.try_emplace(key.id, key, grants.State(key.owner).religion).first->second;
            record.identity.location = location;
            record.EditTrade().plot = geometry.GetPlotIndex(location);
        }
        source.capacity = other_player.capacity = 1;
        for (unsigned i = 0; i < geometry.GetPlotCount(); ++i) {
            source.revealed.insert(i);
            other_player.revealed.insert(i);
        }
        routes.base_range = 8;
        source.met = {1};
        other_player.met = {0};
        source.roster = &player;
        congress.players[0].id = 0;
        registry.Initialize();
        registry.RegisterAvailable({.trade = &state});
        check(dynamic_cast<GameCore::Unit::Operations::XP2::MakeTradeRoute*>(registry.GetHandler(1)), "automatic trade registration");
        commands.worlds.trade = &state;
        commands.Initialize();
        check(dynamic_cast<GameCore::Unit::Commands::XP2::PlunderTradeRoute*>(commands.GetHandlerFromHash(plunder_route)),
              "automatic XP2 plunder command");
        check(state.Register(registry, commands), "live XP2 registration");
        registry.Bind(context);
    }

    void restore() { mover.remaining_q8 = group.formation.remaining_q8 = 256; }
    void soldier() {
        unit.type = 1;
        mover.combat = 20;
        grants.occupants.RemoveUnit({PlayerTypes(0), id, ComponentID::UNIT}, from, 1);
        grants.Set(unit, from, false);
    }
    GameCore::Unit::Instance& target(int owner, Hash key) {
        auto& resident = grants.State(owner);
        auto& trader = resident.units.emplace(key, GameCore::Unit::Instance{owner, 0, key}).first->second;
        resident.movement.units[key].base_moves = 1;
        grants.Set(trader, from, false);
        routes.players[owner].roster = &resident;
        return trader;
    }
    void Send(int owner, Hash unit_id, ops::Event event) override {
        check(owner == 0 && unit_id == id, "event actor");
        events.push_back(event);
        if (event.type == ops::EventType::started) order.push_back(3);
        if (event.type == commands::command_started) order.push_back(9);
    }
    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
    ops::Request request(PlotCoord destination = to) {
        ops::Request request;
        check(GameCore::Unit::Operations::MakeTradeRoute::MakeRequest(registry, from, destination, -1, request), "typed request");
        return request;
    }
    GameCore::Unit::Operations::XP2::MakeTradeRoute& handler() {
        return dynamic_cast<GameCore::Unit::Operations::XP2::MakeTradeRoute&>(*registry.GetHandlerFromHash(make_route));
    }
    GameCore::Unit::Commands::XP2::PlunderTradeRoute& plunder() {
        return dynamic_cast<GameCore::Unit::Commands::XP2::PlunderTradeRoute&>(*commands.GetHandlerFromHash(plunder_route));
    }
};

void registration() {
    Fixture f;
    auto& state = f.state;
    const auto& context = f.context;
    check(GameCore::Unit::Operations::MakeTradeRoute::GetOperationHash() == make_route && GameCore::Unit::Operations::XP2::MakeTradeRoute::GetOperationHash() == make_route &&
          GameCore::Unit::Operations::MakeTradeRoute::GetOperationType(context) == 1 && GameCore::Unit::Operations::XP2::MakeTradeRoute::GetOperationType(context) == 1,
          "base and XP2 share the definition index");
    GameCore::Unit::Operations::MakeTradeRoute base(state);
    GameCore::Unit::Operations::XP2::MakeTradeRoute xp2(state);
    check(base.GetHash() == xp2.GetHash() && base.GetType() == -1 &&
          GameCore::Unit::Operations::MakeTradeRoute::Create(state)->hash == make_route && GameCore::Unit::Operations::XP2::MakeTradeRoute::Create(state)->hash == make_route,
          "operation factories");
    UnitOperations::Definitions absent{{{ops::skip_hash}}};
    Registry empty{absent};
    ops::Request unchanged{{3}};
    check(!GameCore::Unit::Operations::XP2::MakeTradeRoute::Register(empty, state) && !GameCore::Unit::Operations::MakeTradeRoute::MakeRequest(empty, from, to, 4, unchanged)
          && unchanged.runtime_id == 3, "requires loaded operation row");
    check(GameCore::Unit::Operations::MakeTradeRoute::Register(f.registry, state) &&
          !dynamic_cast<GameCore::Unit::Operations::XP2::MakeTradeRoute*>(f.registry.GetHandler(1)) &&
          GameCore::Unit::Operations::XP2::MakeTradeRoute::Register(f.registry, state) && f.handler().GetType() == 1, "operation replacement");
    f.registry.Bind(f.context);
    GameCore::Unit::Commands::PlunderTradeRoute basic(state);
    GameCore::Unit::Commands::XP2::PlunderTradeRoute expanded(state);
    check(GameCore::Unit::Commands::PlunderTradeRoute::Create(state)->hash == plunder_route &&
          GameCore::Unit::Commands::XP2::PlunderTradeRoute::Create(state)->hash == plunder_route && basic.hash == expanded.hash &&
          expanded.runtime_id == -1, "command factories");
    GameCore::XP2::Unit::Commands::Manager missing;
    check(GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest(missing).runtime_id == -1, "absent command");
    GameCore::Unit::Commands::PlunderTradeRoute::Register(f.commands, state);
    check(!dynamic_cast<GameCore::Unit::Commands::XP2::PlunderTradeRoute*>(f.commands.GetHandler(39)), "base command registration");
    GameCore::Unit::Commands::XP2::PlunderTradeRoute::Register(f.commands, state);
    auto cmd = GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest(f.commands);
    check(cmd.runtime_id == 39 && !cmd.parameters && !cmd.from_user && f.plunder().runtime_id == 39,
          "XP2 replaces command in place");
    check(f.commands.MakeRequest(plunder_route, {}, cmd) && !cmd.parameters, "untyped command packet");
}

void parameters() {
    Fixture f;
    f.defs.resources[1].hash = 0xf0001234;
    Resources rows{f.defs};
    check(rows.GetTypeIndex(1) == 1 && rows.GetIndex(0xf0001234) == 1 && rows.GetIndex(400) == -1 &&
          rows.GetTypeIndex(0xbeef) == -1, "resource index, hash, short and unknown values");
    auto& handler = f.handler();
    GameCore::Unit::Operations::MakeTradeRoute::ClassParameters params(rows);
    check(!params.AsLocation0().IsValid() && !params.AsLocation1().IsValid() && params.GetResource() == -1,
          "empty route parameters");
    params.SetAsLocation0(to);
    params.SetAsLocation1(from);
    params.SetResource(9);
    check(params.AsLocation0() == to && params.AsLocation1() == from && params.GetResource() == 9,
          "parameter accessors");
    check(params.Read({{UnitOperations::Key::x, 1}}) && params.GetResource() == -1 &&
          !params.target.IsValid() && !params.origin.IsValid(), "missing coordinate pairs");
    auto made = handler.MakeParameters();
    std::weak_ptr<ops::Parameters> lifetime = made;
    made.reset();
    check(lifetime.expired(), "release trade payload through shared base");
    made = handler.MakeParameters();
    check(handler.GetParameters(made.get()) && handler.EditParameters(made.get()) == handler.GetParameters(made.get())
          && !handler.GetParameters(nullptr), "typed shared parameters");
    ops::Request request;
    request.flags = 12;
    request.append = true;
    check(GameCore::Unit::Operations::MakeTradeRoute::MakeRequest(f.registry, from, to, 3, request), "typed factory");
    const auto* first = handler.GetParameters(request.parameters.get());
    check(first->origin == from && first->target == to && first->attached == 3 &&
          request.flags == 12 && request.append, "origin first, destination stored in location zero");
    namespace key = UnitOperations::Key;
    check(f.registry.MakeRequest(make_route, {{key::x, 16}, {key::y, 7}, {origin_x, 18}, {origin_y, 11},
          {resource, 0xf0001234}, {key::modifiers, 42}}, request), "typed map dispatch");
    const auto* next = handler.GetParameters(request.parameters.get());
    check(next->origin == from && next->target == to && next->GetResource() == 1 && next->modifiers == 42,
          "both coordinates and resolved resource");
    std::stringstream saved;
    const UnitOperations::Codec codec{f.registry};
    codec.WriteQueue(saved, {{request, 25, ops::awake, -1}});
    std::vector<GameCore::Unit::Operations::Node> restored;
    codec.ReadQueue(saved, restored);
    const auto* loaded = handler.GetParameters(restored.at(0).parameters.get());
    check(saved.str().size() == 64 && saved.str().substr(60) == std::string("\x34\x12\0\xf0", 4) &&
          loaded->origin == from && loaded->target == to && loaded->attached == 1 && loaded->modifiers == 42,
          "saved trade operation resolves resource hash after both coordinates");
}

void admission() {
    Fixture f;
    auto& handler = f.handler();
    auto request = f.request();
    auto& params = *handler.EditParameters(request.parameters.get());
    params.SetAsLocation1(abroad);
    check(handler.CanStart(f.actor, request, abroad, false), "uses live origin regardless of supplied plots");
    params.SetResource(0);
    check(!f.actor.CanStart(request) && f.actor.CanStart(request, {}, true), "preview stops before resource");
    f.mover.remaining_q8 = 0;
    check(!f.actor.CanStart(request, {}, true), "preview still requires movement");
    f.restore();
    f.unit.type = -1;
    check(!f.actor.CanStart(request, {}, true), "missing definition");
    f.unit.type = 1;
    check(!f.actor.CanStart(request, {}, true), "nontrader");
    f.unit.type = 0;
    params.SetResource(-1);
    f.unit.operations.queue.emplace_back(request);
    check(f.actor.CanStart(f.unit.operations.queue.front()) && !f.actor.CanStart(request, {}, true) &&
          !handler.CanBeInterrupted() && !f.actor.CanCurrentOperationBeInterrupted(0), "node identity and lock");
    f.unit.operations.queue.clear();
    auto& trader = f.unit.trade;
    std::vector<Hash> plots{999};
    check(!f.routes.FindPotentialRouteDestinations(trader, &plots) &&
          plots == std::vector<Hash>{Hash(f.path.back()), Hash(f.geometry.GetPlotIndex(abroad))},
          "collector returns false after filling plots in city order");
    f.other_player.barbarian = true;
    check(!f.routes.FindPotentialRouteDestinations(trader, &plots) && plots.size() == 1, "skip barbarian cities");
    trader.plot = f.geometry.GetPlotIndex(abroad);
    check(!f.routes.FindPotentialRouteDestinations(trader, &plots) && plots.empty(), "foreign origin clears list");
    trader.plot = f.path.front();
    const ops::Operation query{1};
    check(f.actor.CanStart(query) && !f.registry.HoldCycling(f.actor), "cycling uses a fresh result map");
    UnitOperations::Results results;
    check(!f.actor.CanStart(query, {}, false, &results) && results.arrays.empty(),
          "results branch follows collector return");
    results.scalars[result_mode] = 2;
    check(f.actor.CanStart(query, {}, false, &results) && !f.registry.HoldCycling(f.actor),
          "mode two uses early exit only for the caller");
    f.source.capacity = 0;
    check(!f.actor.CanStart(query) && f.actor.CanStart(query, {}, true) && !f.actor.CanStart(request) &&
          !f.unit.GetTrade().IsOnActiveRoute(&f.routes) && f.gameplay.GetCallCount() == 0, "capacity veto");
}

void starts() {
    Components::Context context;
    Components::Game components{context, {}};
    Fixture f;
    f.game.components = &components;
    auto& manager = components.CreatePlayerManager();
    manager.congress_index = 0;
    manager.roster[0].AddComponent(GameCore::Player::Congress::Create());
    auto& target = f.other_player;
    target.city_state = true;
    target.major = false;
    target.minor_bonus = 3;
    target.ChangeAnyoneTradeToFavor(-1);
    auto& bonus = *GameCore::Player::Congress::Edit(manager, 0);
    bonus.id = 0;
    bonus.ResetTables(4, 0);
    bonus.ChangeSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes(3), 5);
    check(bonus.GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes(3)) == 5 && !bonus.GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes(2))
          && target.GetAnyoneTradeToFavor() == -1, "bonus scoped to origin and minor type");
    f.routes.effects.started = [&](const auto&) { f.order.push_back(1); };
    bonus.favor_changed = [&](int owner, int value, int reason) {
        check(owner == 0 && value == 4 && reason == -1, "XP2 favor");
        f.order.push_back(2);
    };
    ops::StartData data;
    f.handler().Start(f.actor, GameCore::Unit::Operations::Node(f.request(mid)), data);
    check(!data.action && f.order.empty(), "missing city");
    GameCore::Unit::Operations::Node node(f.request(abroad), 1);
    f.handler().Start(f.actor, node, data);
    check(data.action && !data.remove && f.routes.HasOutgoingRoute(home, foreign) &&
          f.order == std::vector{1,2,3}, "route before favor before event");
    f.order.clear();
    f.handler().Start(f.actor, node, data);
    check(f.order == std::vector{2,3} && bonus.favor == 8, "void start recheck");
    target.minor_bonus = -1;
    f.handler().Start(f.actor, node, data);
    check(bonus.favor == 8 && f.congress.players[0].favor == 0, "nonpositive favor ignored, awards stay on live player");
    Fixture base;
    base.other_player.ChangeAnyoneTradeToFavor(20);
    GameCore::Unit::Operations::MakeTradeRoute(base.state).Start(base.actor, GameCore::Unit::Operations::Node(base.request(abroad)), data);
    check(base.routes.HasOutgoingRoute(home, foreign) && base.congress.players[0].favor == 0 &&
          base.events.back() == ops::Event{ops::EventType::started, make_route, 0}, "base start omits XP2 favor");
}

void continuation() {
    Fixture f;
    auto& handler = f.handler();
    GameCore::Unit::Operations::Node node(f.request(), 1);
    ops::StartData start;
    handler.Start(f.actor, node, start);
    ops::ProcessingData data;
    f.routes.place_roads = true;
    f.routes.plots[f.path[1]].buildable_road = 2;
    bool checked = false;
    f.routes.effects.set_road = [&](int plot, int type, int owner) {
        check(plot == f.path[1] && type == 2 && owner == 0 && !f.mover.CanMove() &&
              f.group.location == mid, "finish movement precedes road placement");
        checked = true;
    };
    check(!handler.Update(f.actor, node, data) && checked && !handler.CheckComplete(f.actor, node, data) &&
          !data.done && f.unit.operations.location == mid, "direct continuation");
    f.restore();
    check(!handler.Deactivate(f.actor, node) && !f.routes.HasOutgoingRoute(home, local) &&
          !f.mover.CanMove() && f.unit.operations.location == from && f.group.location == from &&
          !f.routes.FindCityTrade(home)->m_vbConstructedTradingPosts[0], "cancellation at a non-city");
    f.restore();
    GameCore::Unit::Trade replacement{{0, 42}, f.path.front()};
    check(f.routes.StartRoute(replacement, home, local, -1), "new trader");
    check(!handler.CheckComplete(f.actor, node, data) && data.done &&
          !handler.Deactivate(f.actor, node) && f.routes.HasOutgoingRoute(home, local, replacement.key) &&
          !f.mover.CanMove(), "stale operation cannot remove replacement");
}

void recorded_trip() {
    Fixture f;
    f.routes.DoTurnActivate(0);
    check(f.routes.HasExistingPath(home, local) && *f.routes.GetExistingPath(home, local) == f.path,
          "idle refresh computes the archived outbound path");
    auto request = f.request();
    check(f.actor.CanStart(request) && &f.unit.GetTrade() == f.source.FindUnit({0, id}) &&
          !f.source.FindUnit({1, id}) && f.source.units.empty() &&
          f.source.AnyUnit([&](const auto& unit) { return &unit == &f.unit.GetTrade(); }),
          "archived admission with embedded trade component");
    constexpr Int positions[] = {1,1,2,3,4,3,2,1,0,1,2,3,4,3,2,1,0,1,2,3,4,3,2,1,0};
    for (int turn = 1; turn <= 25; ++turn) {
        f.routes.turn = f.context.turn = turn;
        if (turn == 1) check(f.actor.Execute(request) == ops::Result::continued, "immediate continuation");
        else if (turn != 2) {
            f.restore();
            f.actor.UpdateAutomation();
        }
        const auto plot = f.path[positions[turn - 1]];
        const auto pos = f.geometry.GetPlotXY(plot);
        check(f.unit.operations.location == pos && f.group.location == pos &&
              f.unit.GetTrade().plot == plot && f.unit.operations.HasPendingOperations() == (turn != 25),
              "archived trader location and pending operation");
        check(f.grants.occupants.IsUnitAt({PlayerTypes(0), id, ComponentID::UNIT}, pos.x, pos.y, 1) && !f.mover.CanMove() &&
              !f.group.formation.CanMove(), "placement and movement synchronization");
    }
    check(f.mover.activity == ops::awake && f.routes.FindCityTrade(local)->m_vbConstructedTradingPosts[0] &&
          !f.routes.HasOutgoingRoute(home, local) && f.gameplay.GetCallCount() == 0, "expiry and no gameplay draws");
}

void plunder_admission() {
    Fixture f;
    f.soldier();
    auto& handler = f.plunder();
    const auto request = GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest(f.commands);
    commands::Values out;
    const auto can = [&](bool preview = false) {
        return handler.CanStart(f.command_actor, request, preview, &out);
    };
    check(!can(true), "empty trader layer");
    f.grants.occupants.AddUnit({PlayerTypes(0), 111, ComponentID::UNIT}, from, 1, f.geometry);
    check(!can(true), "own units ignored");
    f.grants.State(1);
    f.grants.occupants.AddUnit({PlayerTypes(1), 123, ComponentID::UNIT}, from, 1, f.geometry);
    check(can(true) && !can() && out.strings.empty(), "preview accepts unresolved foreign ID");
    auto& trader = f.target(1, 11).trade;
    trader.IncrementPlunderImmunity(2);
    trader.IncrementPlunderImmunity(2);
    trader.DecrementPlunderImmunity(2);
    check(trader.IsImmuneToPlunder(2) && !trader.IsImmuneToPlunder(0) && !can() &&
          out.strings.at(failures) == std::vector<std::string_view>{
              "LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_REQUIRES_WAR_DECLARATION",
              "LOC_UNITCOMMAND_PLUNDER_TRADE_ROUTE_BLOCKED_BY_IMMUNITY"}, "ordered failure reasons");
    f.commands.Execute(f.command_actor, request);
    check(f.mover.CanMove() && !trader.delayed_death && f.player.treasury.GetGoldBalance() == 0 &&
          f.gameplay.GetCallCount() == 0, "command rejection preserves unit and treasury");
    f.source.war.insert(1);
    check(!can(), "land immunity");
    f.cities.plots.at(f.path.front()).water = true;
    check(can(), "water domain selected from plot");
    trader.DecrementPlunderImmunity(2);
    trader.DecrementPlunderImmunity(2);
    check(!trader.IsImmuneToPlunder(2) && trader.plunder_immunity[2] == 0, "immunity count floors at zero");
    f.mover.embarked = true;
    check(!can(true), "embarked without modifier");
    f.mover.fight_while_embarked = true;
    check(can() && !GameCore::Unit::Commands::PlunderTradeRoute(f.state).CanStart(f.command_actor, request, true, nullptr),
          "only XP2 supports embarked modifier");
    f.mover.domain = 1;
    check(!can(true), "air domain");
    f.mover.domain = 2;
    f.mover.combat = 0;
    check(!can(true), "noncombat actor");
    f.mover.ranged_combat = 1;
    f.mover.activity = ops::hold;
    check(!can(true), "human must be awake");
    f.context.unit_human = false;
    check(can(), "non-human activity");
    f.mover.remaining_q8 = 0;
    check(!can(true), "no moves");
    f.restore();
    f.unit.operations.delayed_death = true;
    check(!can(true), "delayed death");
}

void plunder_gold() {
    Fixture f;
    auto& game = f.routes;
    auto& victim = f.target(1, 51).trade;
    check(game.StartRoute(victim, foreign, home, -1), "active plunder fixture");
    game.base_duration = 15;
    game.economic = Economic{150};
    game.era_change = 99;
    game.gold_equivalent_other_yields = 2;
    f.other_player.rates.flat[2].raw = 3 * 256 + 32;
    f.other_player.rates.flat[1].raw = 256;
    game.EditCityTrade(home)->ChangeFlatYieldBonusFromOthers(GameCore::YieldTypes{2}, GameCore::FixedPoint::FromRaw(256));
    game.graph.EditRoute(foreign, home)->AdjustOriginYieldAmount(2, 5000);
    game.effects.preview = [&](auto&) {
        check(!game.HasOutgoingRoute(foreign, home), "remove before calculating yields");
        f.order.push_back(1);
    };
    game.effects.ended = [&](const auto&, bool completed) {
        check(!completed && game.FindCityTrade(home)->GetNumForeignRoutesPassingThrough() == 0, "plunder cleanup");
        f.order.push_back(2);
    };
    game.effects.notify_plunder = [&](auto target, int plot, const auto& removed) {
        check(target == victim.key && plot == f.path.front() && removed.origin == foreign, "notification");
        f.order.push_back(3);
    };
    game.effects.plundered = [&](auto actor, auto target, int plot) {
        check(actor == Trade::UnitID{0, id} && target == victim.key && plot == f.path.front(),
              "plunder signal retains location");
        f.order.push_back(4);
    };
    game.effects.plunder_modifier = [&](auto) { f.order.push_back(5); return 25; };
    game.PlunderTrader({0,id}, victim, 0);
    // (3.125 + 1 + 2) * (22 / 2) = 67.375, truncated before adding 25%.
    check(f.player.treasury.GetGoldBalance() == 83 * 256 && f.order == std::vector{1,2,3,4,5} &&
          victim.plot == f.path.front() && !victim.delayed_death, "whole gold and no relocation");
    game.effects.plunder_modifier = [](auto) { return -50; };
    game.PlunderTrader({0,id}, victim, 0);
    check(f.player.treasury.GetGoldBalance() == 133 * 256 && f.order.size() == 5,
          "inactive minimum ignores negative modifier");
}

void plunder_execution() {
    Fixture f;
    f.soldier();
    auto& first = f.target(1, 18);
    auto& second = f.target(1, 19);
    auto& immune = f.target(2, 20);
    auto& last = f.target(2, 21);
    f.source.war.insert(2);
    first.trade.IncrementPlunderImmunity(2);
    immune.trade.IncrementPlunderImmunity(2);
    f.other_player.ChangeAnyonePlunderFavor(-1);
    check(!f.other_player.IsAnyonePlunder() && f.other_player.GetAnyonePlunderFavor() == -1,
          "universal plunder requires positive favor");
    f.other_player.ChangeAnyonePlunderFavor(4);
    check(f.other_player.IsAnyonePlunder() && f.other_player.GetAnyonePlunderFavor() == 3,
          "positive favor enables plunder");
    const auto request = GameCore::Unit::Commands::PlunderTradeRoute::MakeRequest(f.commands);
    f.cities.dispatch = [&](auto step, auto*, auto* unit, int) {
        if (step == FoundCity::Step::delayed_death) f.order.push_back(unit->id);
    };
    f.congress.players[0].favor_changed = [&](int who, int amount, int reason) {
        check(!f.grants.occupants.IsUnitAt({PlayerTypes(1), Hash(f.order.back()), ComponentID::UNIT}, from.x, from.y, 1) &&
              who == 0 && amount == 3 && reason == 7, "favor after delayed destruction");
        f.order.push_back(7);
    };
    commands::Values out;
    check(f.commands.CanStart(f.command_actor, request, false, &out) && out.strings.empty(),
          "eligible units suppress other failures");
    f.plunder().Start(f.command_actor, request);
    check(f.order == std::vector{18,7,19,7,21,9} && !f.mover.CanMove() &&
          f.congress.players[0].favor == 6 && f.player.treasury.GetGoldBalance() == 150 * 256,
          "all eligible layer occupants processed before finish and base event");
    check(first.operations.IsDelayedDeath() && second.operations.IsDelayedDeath() &&
          !immune.operations.IsDelayedDeath() && last.operations.IsDelayedDeath() &&
          f.grants.occupants.GetUnitCount(from, 1) == 1 && f.gameplay.GetCallCount() == 0,
          "only protected enemy survives");
    Fixture xp2;
    xp2.soldier();
    auto& embargoed = xp2.target(1, 12);
    xp2.other_player.ChangeAnyonePlunderFavor(2);
    embargoed.trade.IncrementPlunderImmunity(2);
    xp2.commands.Execute(xp2.command_actor, request);
    check(embargoed.health.delayed_death && xp2.congress.players[0].favor == 2 &&
          xp2.player.treasury.GetGoldBalance() == 50 * 256, "XP2 override alone allows execution");
    Fixture base;
    base.soldier();
    auto& target = base.target(1, 17);
    base.other_player.ChangeAnyonePlunderFavor(5);
    GameCore::Unit::Commands::PlunderTradeRoute basic(base.state);
    check(!basic.CanStart(base.command_actor, request, false, nullptr), "base requires war");
    base.source.war.insert(1);
    check(basic.CanStart(base.command_actor, request, false, nullptr), "base war plunder");
    basic.Start(base.command_actor, request);
    check(target.health.delayed_death && base.congress.players[0].favor == 0 && !base.mover.CanMove(),
          "base command delayed death without favor");
}

} // namespace

int main() {
    try {
        registration();
        parameters();
        admission();
        starts();
        continuation();
        recorded_trip();
        plunder_admission();
        plunder_gold();
        plunder_execution();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2da05f0 ClassParameters::toString
