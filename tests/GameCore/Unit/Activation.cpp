#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "UnitOwnerFixture.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {

using namespace Simulation;
namespace ops = Simulation::SkipTurn;
using Id = Simulation::Movement::Id;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void climate_accounting() {
    ResourceClimate climate{};
    climate.speed_percent = 150;
    climate.definitions = {{1, {4, 3}}, {2, {4, 0}}, {3, {0, 3}}};
    climate.reductions[8] = {0, -1, 125, 25};
    check(climate.GetCO2GenerationReduction(8, 3) == 25 &&
          climate.GetCO2GenerationReduction(8, 1) == -1 &&
          !climate.GetCO2GenerationReduction(8, -1) &&
          !climate.GetCO2GenerationReduction(8, 4) &&
          !climate.GetCO2GenerationReduction(2, 1), "per-player reduction bounds");
    int reports = 0;
    climate.report = [&](int owner, int resource, int amount) {
        check(owner == 8 && resource == 1 && amount == 3, "report uses unweighted amount");
        check(climate.consumed.front().weighted_q8 == 288 * (reports + 1) &&
              climate.co2_by_usage[3] == 9 * reports, "report between consumption and CO2");
        ++reports;
    };
    climate.ConsumeResource(8, 1, -1, 3, true);
    climate.ConsumeResource(8, 1, 0, 3, true);
    climate.ConsumeResource(8, 2, 1, 3, true);
    climate.ConsumeResource(8, 4, 1, 3, true);
    climate.ConsumeResource(8, 1, 1, 3, false);
    check(climate.consumed.empty() && !reports, "resource, amount and major gates");

    climate.ConsumeResource(8, 1, 3, 3, true);
    check(climate.consumed.front() == GameCore::Game::Climate::ResourceConsumed{8, 1, 288, 288, 576, 576},
          "unit scaling precedes player reduction");
    climate.ConsumeResource(8, 1, 3, 3, true);
    check(reports == 2 && climate.co2_by_usage[3] == 18 && climate.consumed.size() == 1,
          "merge existing row and use inverse speed");
    climate.generating = true;
    climate.ConsumeResource(9, 1, 2, 3, true);
    climate.ConsumeResource(8, 3, 1, 1, true);
    climate.ResetPlayerTurnResourceConsumption(8);
    check(climate.consumed == std::vector<GameCore::Game::Climate::ResourceConsumed>{
        {8, 1, 576, 0, 1152, 0}, {9, 1, 256, 256, 512, 512}, {8, 3, 256, 0, 256, 0}},
        "reset skips other owners, totals and accumulated CO2");
    climate.ConsumeResource(8, 1, 1, 2, true);
    climate.ConsumeResource(8, 1, 3, 4, true);
    check(climate.consumed[0] == GameCore::Game::Climate::ResourceConsumed{8, 1, 1280, 704, 1856, 704} &&
          climate.co2_by_usage == std::array<int, 4>{0, 0, 0, 26} && reports == 2,
          "negative power and unknown usage retain consumption, generation suppresses report");
    climate.unit_percent = 33;
    climate.ConsumeResource(8, 3, 1, 3, true);
    check(climate.consumed[2].turn_weighted_q8 == 63, "truncate fixed point at each division");
}

struct Actor {
    Simulation::Movement::Unit movement;
    Combat::MeleeUnit health;
    ops::Operations queue;
    TurnUnit unit{movement, health, queue};

    Actor(Id id, int type) {
        health.id = id;
        health.owner = 4;
        movement.type = type;
        movement.owner = 4;
    }
};

struct Roster : ActivationEffects {
    std::vector<Id> order{9, 3, 8, 2};
    std::span<const Id> UnitOrder() const override { return order; }
    void Run(ActivationStep) override { throw std::logic_error("unexpected activation"); }
    void CalculateScore(bool) override {}
    void ActivateAIControl(bool) override {}
    std::span<const Id> CityOrder() const override { return {}; }
    ActivationCity* FindCity(Id) override { return nullptr; }
    void ActivateCity(Id) override {}
    void TransferCityByCulturalIdentity(Id, int) override {}
    void TurnStartCheck(Id) override {}
    void CheckPromoteNotification(Id) override {}
    bool& ProcessedTurn(Id) override { throw std::logic_error("unexpected processed query"); }
    void ReportAttacksRemaining(Id, int) override {}
    void ReportProcessedTurn(Id) override {}
    std::span<const Id> FormationOrder() const override { return {}; }
    void Send(Simulation::Movement::Event) override {}
};

void maintenance() {
    Simulation::Movement::Player player;
    Roster roster;
    GameCore::Player::TurnManager turn{player, roster};
    GameCore::Player::Resources stock{Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(
        3, GameCore::Definition::Resource_Consumption{true, 0, 0, 100})};
    ResourceEffects effects{};
    ResourceClimate climate{};
    climate.definitions[0] = {4, 3};
    UnitActivation manager{4, climate};
    Actor exempt{9, 5}, fuel{3, 6}, other{8, 7}, absent{2, 9};
    manager.units = {{9, {exempt.unit, true, true}}, {3, {fuel.unit, false, true}},
                     {8, {other.unit}}, {2, {absent.unit, false, true}}};
    manager.definitions = {{5, {0, 50, 10}}, {6, {0, 10, 20}}, {7, {2, 2}}};
    auto& first = manager.units.at(9);
    check(first.GetIgnoreResourceMaintenance() &&
          !manager.units.at(3).GetIgnoreResourceMaintenance(), "per-unit exemption");
    first.SetFuelStrengthReductionModifier(-8);
    check(exempt.health.fuel_reduction == -8 && first.GetFuelStrengthReductionModifier() == -8,
          "direct signed combat modifier");
    auto& concealed = manager.units.at(8);
    check(!concealed.HasHiddenVisibility(), "no hidden ability");
    concealed.SetHiddenVisibility(true);
    check(concealed.HasHiddenVisibility() && other.movement.hidden_visibility, "hidden ability");
    concealed.SetForfeitHiddenVisibility();
    check(!concealed.HasHiddenVisibility() && !other.movement.hidden_visibility, "temporary forfeit");
    first.SetHiddenVisibility(true);
    check(!first.HasHiddenVisibility(), "gaining ability does not undo forfeit");
    other.health.fuel_reduction = 11;
    stock.Stock()[0].amounts = {11, 40, 0};
    stock.Stock()[0].reserved = 2;
    stock.Stock()[2].amounts[0] = 3;
    stock.ChangeAccumulatedResourcesPerTurn(0, 5);
    manager.demand = {77};
    std::vector<std::string> trace;
    effects.begin_change_block = [&] {
        check(manager.demand == std::vector<int>{10, 0, 2} &&
              !first.hidden_visibility_forfeited && !manager.units.at(3).hidden_visibility_forfeited &&
              !manager.units.at(2).hidden_visibility_forfeited, "reset before reporting block");
        trace.emplace_back("begin");
    };
    effects.end_change_block = [&] { trace.emplace_back("end"); };
    effects.amount_changed = [&](int type, ResourceOwnership ownership, int delta) {
        check(ownership == ResourceOwnership::Owned, "owned maintenance only");
        trace.push_back(std::to_string(type) + "/" + std::to_string(delta));
    };
    manager.DoTurnActivate(turn, stock, effects);
    check(trace == std::vector<std::string>{"begin", "end"} && exempt.health.fuel_reduction == -8 &&
          stock.Stock()[0].amounts[0] == 11, "minor totals demand but skips payments");
    check(manager.GetResourceDemandPerTurn(0) == 10 && manager.GetResourceDemandPerTurn(1) == 0 &&
          first.HasHiddenVisibility() && concealed.HasHiddenVisibility() &&
          other.movement.hidden_visibility && exempt.movement.hidden_visibility,
          "restored concealment also applies to exempt units");
    trace.clear();
    player.civilization_level = 0x253718b0;
    climate.report = [&](int owner, int type, int paid) {
        check(owner == 4 && type == 0 && paid == 9 && stock.Stock()[0].amounts[0] == 2 &&
              exempt.health.fuel_reduction == -8, "climate after stock change before modifier");
        trace.emplace_back("climate");
    };
    manager.observer_can_see = [](int owner) { return owner == 4; };
    manager.report_shortage = [&](TurnUnit& unit, int reference) {
        check(unit.health.fuel_reduction == 1, "ten percent of twenty truncates through raw Q8");
        trace.push_back(std::to_string(unit.health.id) + "/" + std::to_string(reference));
    };
    manager.DoTurnActivate(turn, stock, effects);
    check(trace == std::vector<std::string>{"begin", "0/-9", "climate", "9/10", "3/20", "2/-2", "end"} &&
          stock.Stock()[2].amounts[0] == 1 && stock.GetResourceAccumulationPerTurn(0) == 1280 &&
          climate.co2_by_usage[3] == 54 && other.health.fuel_reduction == 0,
          "resource index order, exempt penalty, iterator order and sufficient reset");

    effects.begin_change_block = {};
    manager.observer_can_see = [](int) { return false; };
    manager.units.at(3).SetIgnoreResourceMaintenance(true);
    manager.DoTurnActivate(turn, stock, effects);
    check(manager.demand[0] == 0 && fuel.health.fuel_reduction == 1 &&
          other.health.fuel_reduction == 10, "zero demand preserves old modifier");
    manager.units.at(3).SetIgnoreResourceMaintenance(false);
    stock.Stock()[0].amounts[0] = 1;
    trace.clear();
    manager.DoTurnActivate(turn, stock, effects);
    check(stock.Stock()[0].amounts[0] == 2 && fuel.health.fuel_reduction == 21 &&
          other.health.fuel_reduction == 20 &&
          trace == std::vector<std::string>{"0/1", "2/0", "end"},
          "negative available and zero still call ChangeResourceAmount");
    manager.definitions.at(5).amount = INT32_MAX;
    manager.units.at(9).ignore = false;
    manager.DoTurnActivate(turn, stock, effects);
    check(manager.demand[0] == INT32_MIN + 9 && fuel.health.fuel_reduction == 21,
          "wrapped nonpositive demand skips correction");

    // Changing the roster between passes is safe. The new unit contributes
    // no demand until next turn, but receives this turn's reduction.
    Actor added{1, 6};
    manager.units.emplace(1, UnitMaintenance{added.unit});
    manager.units.at(9).SetIgnoreResourceMaintenance(true);
    effects.amount_changed = [&](int, ResourceOwnership, int) {
        roster.order.insert(roster.order.begin(), 1);
    };
    effects.end_change_block = [] { throw std::logic_error("unexpected end after failure"); };
    manager.observer_can_see = [](int) { return true; };
    manager.report_shortage = [](TurnUnit& unit, int) {
        check(unit.health.id == 1, "fresh second-pass order");
        throw std::invalid_argument("interrupted");
    };
    try {
        manager.DoTurnActivate(turn, stock, effects);
        check(false, "missing interruption");
    } catch (const std::invalid_argument&) {}
    check(manager.demand[0] == 10 && added.health.fuel_reduction == 20 &&
          exempt.health.fuel_reduction == 21, "preserve mutations before subscriber failure");
}

struct Registered : GameCore::Unit::Operations::BaseHandler {
    using GameCore::Unit::Operations::BaseHandler::BaseHandler;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const ops::Operation&, std::optional<PlotCoord>, bool) const override {
        throw std::logic_error("unexpected operation admission");
    }
};

struct StartFixture : ops::Effects {
    Actor actor{6, 2};
    ops::Context context{};
    GameCore::Pathfinder::ResultNodeArray path{};
    GameCore::Unit::Operations::Manager operations{actor.movement, actor.queue, &path, context, *this};
    Registered heal{0x7eb896fb}, repair{0x7d63187b}, fort{Fortify::fortify_hash},
               alert{0xe547bc17}, custom{0x1199};
    UnitStart start{};
    std::vector<ops::EventType> reports;
    StartFixture() {
        context.owner = 4;
        context.unit_id = 6;
        context.skip_id = 0;
        context.move_to_id = 1;
        context.handlers = {{2, &heal}, {3, &repair}, {4, &fort}, {5, &alert}, {6, &custom}};
        actor.movement.formation = 1;
        start.actors.emplace(6, UnitStartActor{actor.unit, operations});
    }
    std::optional<bool> CanStartOperation(int, int, int) override {
        throw std::logic_error("unexpected script");
    }
    void Send(int owner, Id id, ops::Event event) override {
        check(owner == 4 && id == 6, "wrong operation owner");
        reports.push_back(event.type);
    }
    void ProcessPending() override { throw std::logic_error("unexpected diplomacy"); }
    void UpdateEndTurnBlockingState(int) override { throw std::logic_error("unexpected blocking"); }
};

void operations() {
    StartFixture f;
    auto& actor = f.start.actors.at(6);
    auto& queue = f.actor.queue;
    auto& unit = f.actor.unit;
    queue.timer = 7;
    f.start.TurnStartCheck(6);
    check(queue.timer == 0 && queue.queue.empty(), "reset timer even when empty");
    unit.health.delayed_death = true;
    queue.timer = 5;
    queue.queue.emplace_back(ops::Operation{99});
    f.start.TurnStartCheck(6);
    check(!queue.timer && queue.queue.size() == 1, "death checked before handler lookup");
    unit.health.delayed_death = false;
    queue.timer = 5;
    try {
        f.start.TurnStartCheck(6);
        check(false, "missing handler accepted");
    } catch (const std::invalid_argument&) {}
    check(!queue.timer && queue.queue.size() == 1, "handler failure preserves timer reset");
    check(!actor.BaseTurnStartCheck(), "base handler retains order");
    for (const int runtime : {0, 1, 4}) {
        queue.queue.front().runtime_id = runtime;
        queue.timer = 2;
        f.start.TurnStartCheck(6);
        check(!queue.timer && queue.queue.size() == 1 && f.reports.empty(), "base binding");
    }

    unit.health.damage = 10;
    unit.movement.activity = Fortify::heal;
    unit.healing.no_foreign_heal = true;
    unit.healing.territory = Combat::Territory::neutral;
    check(!actor.HealCannotHealThisTerritory() && !actor.RestRepairCannotHealThisTerritory() &&
          !actor.HealTurnStartCheck() && !actor.RestRepairTurnStartCheck(), "unrestricted heal");
    unit.healing.no_neutral_heal = true;
    check(actor.HealCannotHealThisTerritory() && actor.RestRepairCannotHealThisTerritory() &&
          actor.RestRepairTurnStartCheck() && unit.movement.activity == ops::awake, "neutral restriction");
    unit.healing.territory = Combat::Territory::enemy;
    check(actor.HealCannotHealThisTerritory() && actor.RestRepairCannotHealThisTerritory() &&
          actor.HealTurnStartCheck(), "enemy restriction");
    unit.healing.territory = Combat::Territory::friendly;
    check(!actor.HealCannotHealThisTerritory() && !actor.RestRepairCannotHealThisTerritory(),
          "both restrictions bypassed in friendly territory");
    queue.queue.front().runtime_id = 2;
    queue.queue.emplace_back(ops::Operation{3});
    unit.movement.activity = Fortify::heal;
    f.path.location = {1, 1};
    f.reports.clear();
    f.start.TurnStartCheck(6);
    check(queue.queue.size() == 2 && f.reports.empty(), "damaged unit stays asleep");
    unit.health.damage = 0;
    f.start.TurnStartCheck(6);
    using enum ops::EventType;
    check(queue.queue.size() == 1 && queue.queue.front().runtime_id == 3 &&
          f.reports == std::vector{activity, deactivated} && f.path.location == PlotCoord{1, 1},
          "wake precedes pop of one order");
    unit.health.damage = -1;
    f.start.TurnStartCheck(6);
    check(queue.queue.empty() && f.path.location == PlotCoord{-9999, -9999} &&
          f.reports == std::vector{activity, deactivated, deactivated, emptied},
          "last order clears path and reports");
    queue.queue.emplace_back(ops::Operation{6});
    f.start.other_handler = [](UnitStartActor& actor, std::uint32_t hash) {
        check(hash == 0x1199, "external handler hash");
        auto& orders = actor.unit.operations.queue;
        orders.insert(orders.begin(), GameCore::Unit::Operations::Node{ops::Operation{2}});
        return true;
    };
    f.start.TurnStartCheck(6);
    check(queue.queue.size() == 1 && queue.queue.front().runtime_id == 6, "pop current front");
}

void alert_sight() {
    StartFixture f;
    auto& actor = f.start.actors.at(6);
    Actor dead{4, 0}, hidden{1, 1}, foreign{2, 1}, neutral{3, 1};
    dead.health.delayed_death = true;
    dead.health.owner = hidden.health.owner = foreign.health.owner = 8;
    neutral.health.owner = 7;
    Simulation::Map::LiveCityMap map{4, 4, false, false};
    std::vector<TurnUnit*> first{nullptr, &dead.unit, &hidden.unit, &f.actor.unit, &neutral.unit};
    std::vector<TurnUnit*> second{&foreign.unit};
    std::vector<int> rivals;
    bool at_war = false;
    AlertSight sight{map, [&](PlotCoord coord) -> std::span<TurnUnit* const> {
        actor.sight_plots.clear();
        return coord == PlotCoord{0, 0} ? first : second;
    }, [&](int player, const TurnUnit& unit) {
        check(player == 4, "wrong visibility player");
        return &unit != &hidden.unit;
    }, [&](int player, int other) {
        check(player == 4, "wrong war query");
        rivals.push_back(other);
        return at_war && other == 8;
    }};
    check(!UnitStartActor::AlertTurnStartCheck(nullptr, sight), "no alert actor");
    actor.sight_plots = {-1, 0, 1};
    check(!actor.IsEnemyVisible(sight) && rivals == std::vector{7, 8}, "visibility gates in sight order");
    f.actor.movement.activity = Fortify::sentry;
    check(!UnitStartActor::AlertTurnStartCheck(&actor, sight) && f.reports.empty(), "empty sight remains sentry");
    at_war = true;
    actor.sight_plots = {1, 0};
    check(UnitStartActor::AlertTurnStartCheck(&actor, sight) && rivals == std::vector{7, 8, 8} &&
          f.actor.movement.activity == ops::awake, "first visible enemy wakes alert");
    actor.sight_plots = {1};
    f.start.sight = &sight;
    f.actor.queue.queue.emplace_back(ops::Operation{5});
    f.start.TurnStartCheck(6);
    check(f.actor.queue.queue.empty(), "alert dispatch");
}

void promotions() {
    StartFixture f;
    auto& actor = f.start.actors.at(6);
    GameCore::Reporting::Notification::PromoteUnit record;
    record.SetTarget({PlayerTypes(7), 9, ComponentID::UNIT});
    check(record.GetTarget() == ComponentID{PlayerTypes(7), 9, ComponentID::UNIT}, "component target round trip");
    record.SetTarget({PlayerTypes(-1), UINT32_MAX, ComponentID::CITY});
    record.AddPromotableUnit({});
    check(record.units.empty(), "invalid component");
    actor.notify_needed = true;
    f.start.CheckPromoteNotification(6);
    check(!actor.can_promote && actor.notify_needed, "unavailable promotion retains request");
    actor.can_promote = true;
    f.start.CheckPromoteNotification(6);
    check(actor.can_promote && !actor.notify_needed, "nonhuman clears request");
    actor.unit.human = true;
    f.start.CheckPromoteNotification(6);
    bool exists = false;
    int calls = 0;
    f.start.find_promotion = [&](int owner) -> GameCore::Reporting::Notification::PromoteUnit* {
        check(owner == 4 && !actor.notify_needed, "promotion lookup after clear");
        if (exists) return &record;
        actor.unit.health.owner = 5;
        return nullptr;
    };
    f.start.create_promotion = [&](int owner) -> GameCore::Reporting::Notification::PromoteUnit* {
        check(owner == 5, "create rereads owner");
        actor.unit.health.owner = 4;
        return ++calls == 1 ? nullptr : &record;
    };
    f.start.send_promotion = [&](int owner, GameCore::Reporting::Notification::PromoteUnit& current) {
        check(owner == 4 && &record == &current && record.target == ComponentID{PlayerTypes(4), 6, ComponentID::UNIT},
              "send follows add with current identity");
        exists = true;
    };
    for (int i = 0; i < 3; ++i) {
        actor.notify_needed = true;
        f.start.CheckPromoteNotification(6);
        check(!actor.notify_needed && exists == (i != 0), "new, null or existing promotion");
    }
    check(calls == 2 && record.units.size() == 1, "existing notification reused, duplicate ignored");
    record.AddPromotableUnit({PlayerTypes(4), 6, ComponentID::CITY});
    record.AddPromotableUnit({PlayerTypes(4), 7, ComponentID::UNIT});
    record.AddPromotableUnit({PlayerTypes(4), 7, ComponentID::UNIT});
    check(record.units.size() == 3 && record.target == ComponentID{PlayerTypes(4), 6, ComponentID::UNIT},
          "unique full component identity and stable first target");
}

void promotion_creation() {
    owner_tests::Fixture f;
    auto& roster = f.grants.State(0);
    UnitStart live;
    live.roster = &roster;
    const PlayerDecisions player{.player = 0, .human = true, .unit_start = &live};
    const AutoDecision def{DecisionType::PromoteUnit, 2, false};
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    manager.creators.erase(def.kind);
    check(GameCore::Reporting::Notification::PromoteUnit::Register(manager), "register the stock promotion factory");
    check(manager.Register(def.kind, [](const auto&, const auto&, const auto&) -> std::optional<GameCore::Reporting::Notification::Instance> {
        throw std::logic_error("duplicate registration replaced original");
    }), "duplicate registration reports success");

    const auto pool = std::make_shared<GameCore::Reporting::Notification::PoolType>();
    NotificationRequest request{.automatic = false, .parameters = {.target = ComponentID{PlayerTypes(2), 48, ComponentID::UNIT},
        .severity = 4}};
    auto manual = GameCore::Reporting::Notification::PromoteUnit::Create(pool, def, player, request);
    check(!manual.automatic && manual.promotion && manual.promotion->units.empty() &&
          manual.promotion->GetTarget().IsInvalid() && manual.severity == 2, "manual ignores variant");
    manual.promotion->AddPromotableUnit({PlayerTypes(0), 7, ComponentID::UNIT});
    manual.Release();
    request.automatic = true;
    auto empty = GameCore::Reporting::Notification::PromoteUnit::Create(pool, def, player, request);
    check(pool->available.empty() && empty.automatic && empty.promotion->units.empty() &&
          empty.promotion->GetTarget().IsInvalid(), "empty roster resets pooled group");

    // Recycled IDs visit the low slot first despite their creation serials.
    auto add = [&](Id key, bool ready) -> auto& {
        auto& unit = roster.units.try_emplace(key, 0, owner_tests::warrior, key).first->second;
        f.xp(unit).can_promote = ready;
        return unit;
    };
    auto& first = add(0x30000, true);
    add(1, false);
    auto& last = add(0x20002, true);
    last.health.delayed_death = true;
    f.xp(last).notify_needed = true;
    std::vector<Id> visits;
    f.grants.experience = [&](GameCore::Unit::Instance& unit) -> GameCore::Unit::Experience& {
        visits.push_back(unit.id);
        if (unit.id == first.id && !roster.units.contains(3)) add(3, true);
        return f.xp(unit);
    };
    const auto result = GameCore::Reporting::Notification::PromoteUnit::Create(pool, def, player, request);
    check(visits == std::vector<Id>{first.id, 1, last.id, 3} &&
          result.promotion->units == std::vector<ComponentID>{{PlayerTypes(0), first.id, ComponentID::UNIT},
              {PlayerTypes(0), last.id, ComponentID::UNIT}, {PlayerTypes(0), 3, ComponentID::UNIT}} && result.promotion->GetTarget().GetID() == first.id &&
          f.xp(last).notify_needed && !f.xp(first).notify_needed,
          "automatic roster order refresh, no pending or delayed-death filter");
    visits.clear();
    const auto grouped = manager.Create(def, player, {}, request);
    check(grouped && grouped->promotion == result.promotion && visits.size() == 4,
          "registered factory resolves the live XP roster");
    try {
        (void)GameCore::Reporting::Notification::PromoteUnit::Create(pool, def, {}, request);
        check(false, "unbound automatic creation accepted");
    } catch (const std::invalid_argument&) {}
    f.unchanged_rng();
}

void live_counts() {
    owner_tests::Fixture f;
    auto& roster = f.grants.State(0);
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    auto& moving = f.moving(unit);
    auto& group = roster.movement.formations.at(*moving.formation);
    ops::FormationState formation{group, unit.operations.location, {}};
    ops::Context ctx{0,unit.id,0,-1,1,0,1,true,true,true,false,false,true,true,1,1};
    GameCore::Unit::Operations::Manager manager{moving, unit.operations, &group.cache, ctx, f, &formation};
    TurnUnit turn{moving, unit.health, unit.operations};
    UnitStart live;
    live.roster = &roster;
    live.actors.emplace(unit.id, UnitStartActor{turn, manager});
    moving.activity = ops::awake;
    moving.remaining_q8 = 512;
    moving.needs_attention = true;
    group.has_moved = true;
    unit.processed_turn = true;
    UnitCounts counts{1, 2, 3, 4};
    live.GetUnitCounts(false, counts);
    check(counts == UnitCounts{2, 2, 3, 4}, "nonhuman processed unit only adds to total");
    live.GetUnitCounts(true, counts);
    check(counts == UnitCounts{3, 3, 3, 5}, "human attention overrides moved formation");
    unit.health.delayed_death = true;
    live.GetUnitCounts(true, counts);
    check(counts == UnitCounts{4, 3, 3, 5}, "delayed death excludes attention");
    unit.health.delayed_death = false;
    moving.needs_attention = false;
    ctx.map = &f.map;
    int calls = 0;
    ctx.adjacent_cost = [&](const GameCore::Map::IInstance::Plot&) { ++calls; return 1; };
    const PlayerDecisions player{.player = 0, .human = true, .unit_start = &live};
    check(player.CommandUnitCounts() == UnitCounts{1, 1, 1, 0} && calls == 1,
          "formation moved without attention");
    group.has_moved = false;
    unit.operations.queue.emplace_back(ops::Operation{0});
    check(!player.CommandUnitCount() && calls == 2, "cycling checked before pending order readiness");
    unit.operations.queue.clear();
    check(player.CommandUnitCount() == 1 && calls == 3, "unblocked after order removed");
    moving.remaining_q8 = 0;
    check(!player.CommandUnitCount() && calls == 3, "no cycling query without movement");
    moving.remaining_q8 = 512;
    ctx.unit_id += 1;
    try {
        live.GetUnitCounts(true, counts);
        check(false, "mismatched operation binding accepted");
    } catch (const std::invalid_argument&) {}
    check(counts == UnitCounts{5, 3, 3, 5} && calls == 3, "preceding writes survive failed query");
    ctx.unit_id = unit.id;

    const auto alert_hash = GameCore::Unit::Operations::Alert::GetOperationHash();
    const UnitOperations::Definitions definitions({{alert_hash}});
    UnitOperations::Registry registry(definitions);
    RestRepair::Rules rules{live};
    registry.Initialize();
    check(GameCore::Unit::Operations::Alert::Register(registry, rules), "register Alert");
    registry.Bind(ctx);
    ctx.handlers.clear();
    Actor enemy{8, 1};
    std::array<TurnUnit*, 1> occupants{&enemy.unit};
    const auto tile = f.map.GetPlotIndex(owner_tests::center);
    AlertSight sight{f.map, [&](PlotCoord plot) -> std::span<TurnUnit* const> {
        check(plot == owner_tests::center, "live sight plot");
        return occupants;
    }, [](int, const TurnUnit&) { return true; }, [](int a, int b) { return a == 0 && b == 4; }};
    live.sight = &sight;
    moving.activity = Fortify::sentry;
    unit.operations.queue.emplace_back(ops::Operation{static_cast<int>(alert_hash)});
    unit.operations.timer = 9;
    live.TurnStartCheck(unit.id);
    check(!unit.operations.timer && !unit.operations.queue.empty() && moving.activity == Fortify::sentry,
          "registry hash resolves, no enemy before sight update");
    unit.vision.plots.emplace_back(tile, 0);
    live.TurnStartCheck(unit.id);
    check(unit.operations.queue.empty() && moving.activity == ops::awake,
          "live sight wakes Alert and deactivates through the same registry");
    f.unchanged_rng();
}

}  // namespace

int main() {
    try {
        climate_accounting();
        maintenance();
        operations();
        alert_sight();
        promotions();
        promotion_creation();
        live_counts();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
