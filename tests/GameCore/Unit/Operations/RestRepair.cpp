#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/DistrictYields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace Simulation;
using namespace Simulation::RestRepair;
using Combat::Territory;
using ops::Event;
using ops::EventType;

void check(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

struct Fixture : ops::Effects, Simulation::Movement::Reporter {
    std::unique_ptr<Test::ConstructionFixture> live = std::make_unique<Test::ConstructionFixture>();
    Initialization::GrantPlayer& roster = live->grants.State(0);
    GameCore::Unit::Instance& record = roster.units.try_emplace(7, 0, 0, 7u).first->second;
    Simulation::Movement::Player& player = roster.movement;
    Simulation::Movement::Unit& unit = player.units[7];
    GameCore::Formation::Instance& group = player.formations[8];
    ops::Operations& orders = record.operations;
    GameCore::Pathfinder::ResultNodeArray cache{};
    ops::Context context{};
    ops::MoveServices moves{player, *this};
    ops::FormationState formation{group, {2, 2}, [this](auto id) {
        return id == 7 ? &manager : nullptr;
    }};
    GameCore::Unit::Operations::Manager manager{unit, orders, &cache, context, *this, &formation, &moves};
    Combat::MeleeUnit& health = record.health;
    UnitEndPlot plot{18};
    TurnUnit turn{unit, health, orders, {}, &plot};
    Combat::HealingContext& healing = turn.healing;
    UnitStart activation{};
    RestRepair::Rules rules{activation};
    GameCore::Unit::Operations::RestRepair repair{rules};
    GameCore::Unit::Operations::Heal heal{rules};
    GameCore::Unit::Operations::Alert alert{rules};
    GameCore::Unit::Operations::Fortify fortify_order{rules};
    GameCore::Unit::Operations::Sleep sleep_order{};
    GameCore::Unit::Operations::Node node{};
    ops::ProcessingData data{};
    ops::StartData start{};
    std::vector<Event> events{};
    std::vector<Simulation::Movement::Event> movement_events{};
    std::function<void(Event)> on_event{};
    std::function<void()> on_movement{};

    Fixture() {
        health.damage = 6;
        activation.roster = &roster;
        unit.formation = 8;
        unit.domain = 2;
        unit.activity = ops::awake;
        unit.base_moves = 2;
        unit.remaining_q8 = group.remaining_q8 = 512;
        unit.eligible_to_heal = unit.needs_attention = true;
        group.members = {7};
        context.owner = context.local_player = 0;
        context.unit_id = 7;
        context.skip_id = 0;
        context.move_to_id = 1;
        context.tactical_commands = context.turn_active = context.has_plot = true;
        context.player_human = context.unit_human = true;
        context.friendly_count = context.plot_unit_limit = 1;
        context.handlers = {{6, &repair}, {7, &heal}, {8, &sleep_order}, {9, &alert}, {10, &fortify_order}};
        orders.location = formation.location;
        healing.territory = Territory::friendly;
        activation.actors.emplace(7, UnitStartActor{turn, manager});
    }

    bool can(const GameCore::Unit::Operations::BaseHandler& handler, bool visible = false) {
        return handler.CanStart(manager, node, orders.location, visible);
    }

    std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(int) override {}
    void Send(int owner, Simulation::Movement::Id id, Event event) override {
        check(owner == 0 && id == 7, "wrong event component");
        events.push_back(event);
        if (on_event) on_event(event);
    }
    void Send(Simulation::Movement::Event event) override {
        movement_events.push_back(event);
        if (on_movement) on_movement();
    }
};

void registration() {
    Fixture f;
    const auto& c = f.context;
    check(GameCore::Unit::Operations::RestRepair::GetOperationHash() == 0x7d63187b && f.repair.GetHash() == 0x7d63187b &&
          GameCore::Unit::Operations::RestRepair::GetOperationType(c) == 6, "Rest/Repair registration");
    check(GameCore::Unit::Operations::Heal::GetOperationHash() == 0x7eb896fb && f.heal.GetHash() == 0x7eb896fb &&
          GameCore::Unit::Operations::Heal::GetOperationType(c) == 7, "Heal registration");
    check(GameCore::Unit::Operations::Sleep::GetOperationHash() == 0xfd89387a && f.sleep_order.GetHash() == 0xfd89387a &&
          GameCore::Unit::Operations::Sleep::GetOperationType(c) == 8, "Sleep registration");
    check(GameCore::Unit::Operations::Alert::GetOperationHash() == 0xe547bc17 && f.alert.GetHash() == 0xe547bc17 &&
          GameCore::Unit::Operations::Alert::GetOperationType(c) == 9, "Alert registration");
    check(GameCore::Unit::Operations::Fortify::GetOperationHash() == 0xd3a6f7e8 && f.fortify_order.GetHash() == 0xd3a6f7e8 &&
          GameCore::Unit::Operations::Fortify::GetOperationType(c) == 10, "Fortify registration");
    check(c.GetHandlerIDFromHash(ops::skip_hash) == 0 && c.GetHandlerIDFromHash(ops::move_to_hash) == 1 &&
          c.GetHandlerIDFromHash(1234) == -1, "registry built-ins and absent hash");
    const auto plain = [](ops::Request request, int id) {
        return request == ops::Operation{id} && !request.append && !request.from_user;
    };
    check(plain(GameCore::Unit::Operations::RestRepair::MakeRequest(c), 6) && plain(GameCore::Unit::Operations::Alert::MakeRequest(c), 9) &&
          plain(GameCore::Unit::Operations::Fortify::MakeRequest(c), 10), "parameter-free requests");
    f.context.handlers.clear();
    check(plain(GameCore::Unit::Operations::RestRepair::MakeRequest(c), -1) && GameCore::Unit::Operations::Heal::GetOperationType(c) == -1,
          "live unregistration and missing type");
}

void repair_eligibility() {
    Fixture f;
    auto& unit = f.unit;
    auto& health = f.health;
    auto& healing = f.healing;
    f.record.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(4), f.record.GetGreatPerson().GetClass(), 0);
    check(f.can(f.repair, true), "individual without class");
    f.record.EditGreatPerson().Set(f.record.GetGreatPerson().GetIndividual(), GameCore::GreatPersonClassTypes(2), 0);
    check(!f.can(f.repair, true), "Great Person");
    f.record.EditGreatPerson().Reset();
    health.damage = 0;
    check(!f.can(f.repair, true), "no damage");
    health.damage = -1;
    unit.formation.reset();
    f.manager.formation = nullptr;
    unit.ranged_combat = 10;
    check(f.can(f.repair), "nonzero damage, no formation or ranged restriction");
    health.combat_modifier = 1;
    check(!f.can(f.repair, true), "live strength modifier on unembarked land unit");
    health.combat_modifier = 0;
    health.combat = unit.combat = 1;
    check(!f.can(f.repair, true), "unembarked land melee");
    unit.embarked = true;
    check(f.can(f.repair), "friendly embarked land melee");
    healing.territory = Territory::enemy;
    health.healing.enemy = 3;
    check(!f.can(f.repair) && f.can(f.repair, true), "embarked in enemy territory");
    unit.embarked = false;
    unit.domain = 3;
    check(f.can(f.repair), "immobile combat allowed");
    unit.activity = Fortify::sentry;
    check(!f.can(f.repair, true), "waiting even in preview");
    unit.activity = ops::awake;
    healing.strategic_resource = Combat::HealingResource{false, 2, -2};
    check(!f.can(f.repair) && f.can(f.repair, true), "access needed even with positive owned stock");
    healing.strategic_resource->ignores_requirement = true;
    Combat::PlayerHealing player;
    healing.player = &player;
    player.SetNoForeignHeal(true);
    check(!f.can(f.repair) && f.can(f.repair, true), "only full check sees territory veto");
    player.SetNoForeignHeal(false);
    health.healing = {-5, -10, -15};
    healing.owned_plot = healing.city = true;
    for (auto t : {Territory::enemy, Territory::neutral, Territory::friendly, Territory::none}) {
        healing.territory = t;
        check(!f.can(f.repair), "zero rate despite city");
    }
    health.healing = {-4, -9, -14};
    for (auto t : {Territory::enemy, Territory::neutral, Territory::friendly}) {
        healing.territory = t;
        check(f.can(f.repair), "positive land rate");
        unit.domain = 0;
        check(f.can(f.repair) == (t == Territory::friendly), "naval rate");
        unit.domain = 3;
    }
    health.healing.friendly = INT32_MAX;
    check(!f.can(f.repair), "signed rate wraps negative");
    f.activation.actors.clear();
    check(!f.can(f.repair), "absent actor");
    check(f.events.empty() && f.movement_events.empty() && f.orders.queue.empty() &&
          unit.remaining_q8 == 512 && health.damage == -1, "queries preserve state");
}

void religious_rate() {
    Fixture f;
    Simulation::Map::LiveCityMap map{8, 6, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.districts.resize(1);
    const auto faith = defs.types.faith;
    GameCore::Map::Improvement::Yields world{map, defs};
    PlotYield::DistrictState complete{0, true}, incomplete{0, false};
    DistrictYields across{world, complete, *map.GetPlot(7, 2)};
    DistrictYields distant{world, complete, *map.GetPlot(2, 2)};
    DistrictYields unbuilt{world, incomplete, *map.GetPlot(0, 1)};
    DistrictYields here{world, complete, *map.GetPlot(0, 2)};
    across.ChangeYieldChange(faith, 1);
    distant.ChangeYieldChange(faith, 90);
    unbuilt.ChangeYieldChange(faith, 70);
    here.ChangeYieldChange(faith, 2);

    City city{3, 0};
    GameCore::City::Citizens citizens{};
    GameCore::City::BuildQueue queue{};
    GameCore::City::Buildings buildings{{{23}, {23, -1, true}, {16}, {-1}}};
    PlotYield::CityState state{{1, 3}, 0, &buildings};
    CityYields city_yields{city, citizens, queue, world, state};
    city_yields.buildings.resize(4);
    for (auto& row : city_yields.buildings) {
        row.changes = {{faith, 3}, {-1, 8}, {0, 9}, {faith, -1}};
        row.powered = {{faith, 100}};
    }
    const District districts[] = {{across, true, &city_yields}, {unbuilt, true}, {distant, true},
                                  {here, true}, {across, false}};
    const PlotCoord target{0, 2};
    check(districts[0].GetYieldIncludingBuildings(faith) == 3 &&
          districts[3].GetYieldIncludingBuildings(faith) == 2, "only local intact base rows");
    check(GetReligionHealRate(map, {}, target) == 0 &&
          GetReligionHealRate(map, districts, target) == 9, "max of eligible Faith across seam");
    buildings.entries[0].pillaged = true;
    check(GetReligionHealRate(map, districts, target) == 6, "live pillage changes best district");
    buildings.entries[0].pillaged = false;
    const District large[] = {{distant, true}};
    distant.changes[faith] = INT32_MAX;
    check(GetReligionHealRate(map, large, {2, 2}, 2) == 0, "signed product wraps before max");
    across.changes[faith] = INT32_MAX;
    check(districts[0].GetYieldIncludingBuildings(faith) == INT32_MIN + 1,
          "wrapped building changes");
    across.changes[faith] = 1;
    f.unit.religious_strength = 1;
    f.unit.domain = 0;
    f.healing.territory = Territory::enemy;
    f.health.religious_healing = {-10, -100, -100};
    auto& live = *f.live;
    const int rates[]{10};
    Combat::HealingWorld healing_world{world, live.cities, {}, districts, rates};
    auto& tile = world.plots.at(map.GetPlotIndex(target));
    tile.owner = f.record.GetOwner();
    tile.city_id = live.city.key.id;
    tile.improvement = 0;
    f.healing.world = &healing_world;
    auto allowed = [&] { return f.repair.CanStart(f.manager, f.node, target, false); };
    check(f.can(f.repair, true) && !allowed(), "preview bypasses plot, full takes maximum");
    check(!f.repair.CanStart(f.manager, f.node, {}, false), "missing religious target");
    live.city.faith.ChangeExtraReligiousHeal(1);
    check(allowed(), "current enemy modifier plus target city bonus");
    tile.pillaged = true;
    check(!allowed(), "pillaged improvement excluded");
    live.city.faith.ChangeExtraReligiousHeal(1);
    check(allowed(), "district and city after pillage");
    tile.owner = 2;
    check(!allowed(), "foreign city excluded");
    f.healing.territory = Territory::none;
    check(allowed(), "unclassified territory retains religious rate");
    f.orders.location = target;
    check(f.can(f.repair), "current plot from live district yields");
}

void repair_progress() {
    Fixture f;
    f.start.action = true;
    f.repair.Start(f.manager, f.node, f.start);
    check(f.events == std::vector{Event{EventType::started, 0x7d63187b}} &&
          !f.start.remove && f.start.action, "report only");
    f.data = {5, 8, {1, 3}, true, true, true, true};
    auto expected = f.data;
    expected.done = false;
    f.health.damage = -1;
    check(!f.repair.Update(f.manager, f.node, f.data) && f.data == expected &&
          f.unit.remaining_q8 == 512, "nonpositive damage leaves moves");
    f.data.done = true;
    f.health.damage = 4;
    f.on_movement = [&] { check(f.data.done, "finish moves precedes done reset"); };
    check(!f.repair.Update(f.manager, f.node, f.data) && f.data == expected &&
          !f.unit.needs_attention && !f.group.remaining_q8 && !f.unit.remaining_q8,
          "finish actor movement and refresh formation");
    using M = Simulation::Movement::EventType;
    check(f.movement_events == std::vector<Simulation::Movement::Event>{
        {M::unit_moves, 7, 0}, {M::unit_exhausted, 7, {}}, {M::unit_moves, 7, 0}},
        "ordered movement events");
    f.data.segment_done = false;
    f.unit.activity = ops::operation;
    f.healing.strategic_resource = Combat::HealingResource{};
    check(f.repair.CheckComplete(f.manager, f.node, f.data) && !f.data.done &&
          !f.data.segment_done, "no segment write or resource retest");
    f.healing.territory = Territory::neutral;
    f.healing.no_neutral_heal = true;
    f.on_event = [&](Event) { check(f.data.done && f.unit.activity == ops::awake, "done before wake"); };
    check(!f.repair.CheckComplete(f.manager, f.node, f.data) && f.data.done &&
          !f.data.segment_done && f.health.damage == 4, "territory ends operation without healing");
}

void heal() {
    Fixture f;
    auto& unit = f.unit;
    auto& orders = f.orders;
    unit.combat = 12;
    unit.formation.reset();
    check(!f.can(f.heal, true), "Heal requires formation");
    unit.formation = 8;
    int counts = 0;
    f.moves.formation_friendly_count = [&](const GameCore::Unit::Operations::Manager& m) {
        check(&m == &f.manager, "live formation");
        ++counts;
        return UINT32_MAX;
    };
    f.health.damage = -1;
    check(!f.can(f.heal) && !counts, "positive damage before placement");
    f.health.damage = 1;
    check(!f.can(f.heal) && !f.can(f.alert) && !f.can(f.fortify_order) && counts == 3,
          "live unsigned count across combat orders");
    orders.fortify_turns = -1;
    f.healing.strategic_resource = Combat::HealingResource{};
    check(f.can(f.heal) && counts == 3, "nonzero counter skips count, no resource gate");
    f.healing.territory = Territory::neutral;
    f.healing.no_neutral_heal = true;
    check(!f.can(f.heal) && f.can(f.heal, true), "preview ignores territory prohibition");
    unit.embarked = true;
    check(!f.can(f.heal, true), "embarked");
    unit.embarked = false;
    unit.activity = ops::hold;
    check(!f.can(f.heal, true), "waiting");
    unit.activity = ops::operation;
    orders.fortify_turns = 0;
    f.context.unit_human = false;
    check(f.can(f.heal, true) && counts == 3, "nonhuman ignores count");
    f.heal.Start(f.manager, f.node, f.start);
    check(f.events.empty(), "inherited Heal start is silent");
    f.data.done = f.data.action = true;
    unit.remaining_q8 = 511;
    check(!f.heal.Update(f.manager, f.node, f.data) && !orders.fortify_turns &&
          !f.data.done && f.data.action, "partial movement prevents fortification");
    unit.remaining_q8 = 512;
    unit.combat = 0;
    check(!f.can(f.heal, true) && !f.heal.Update(f.manager, f.node, f.data) &&
          !orders.fortify_turns, "unfortifiable");
    unit.combat = 12;
    f.rules.fortify_max = 1;
    check(!f.heal.Update(f.manager, f.node, f.data) && orders.fortify_turns == 1 &&
          Combat::GetFortificationBonus(f.health) == 768, "combat sees fortification");
    check(!f.heal.Update(f.manager, f.node, f.data) && orders.fortify_turns == 1 &&
          unit.remaining_q8 == 512, "cap without spending moves");
    f.healing.no_neutral_heal = false;
    check(f.heal.CheckComplete(f.manager, f.node, f.data) && !f.data.done &&
          f.data.segment_done, "Heal requests segment end");
    f.healing.no_neutral_heal = true;
    check(!f.heal.CheckComplete(f.manager, f.node, f.data) && f.data.done &&
          f.data.segment_done && unit.activity == ops::awake, "prohibited Heal wakes");
    f.healing.no_neutral_heal = false;
    f.health.damage = 0;
    check(!f.heal.CheckComplete(f.manager, f.node, f.data) && f.data.done, "fully healed");
}

void sleep_order() {
    Fixture f;
    auto& unit = f.unit;
    unit.combat = 20;
    for (int domain : {0, 1, 2, 3, 4}) {
        unit.domain = domain;
        check(f.can(f.sleep_order) == (domain < 2), "air and naval combat can sleep");
    }
    unit.domain = 2;
    unit.embarked = true;
    check(f.can(f.sleep_order), "embarked combat can sleep");
    unit.combat = 0;
    unit.embarked = false;
    unit.formation.reset();
    check(f.can(f.sleep_order), "no explicit formation gate");
    f.context.friendly_count = 2;
    check(!f.can(f.sleep_order), "over limit");
    f.orders.fortify_turns = 1;
    check(f.can(f.sleep_order), "skip stacking");
    f.orders.espionage_operation = -2;
    check(!f.can(f.sleep_order), "any espionage operation except sentinel");
    f.orders.espionage_operation = -1;
    unit.activity = ops::hold;
    check(!f.can(f.sleep_order, true), "waiting");
    unit.activity = ops::awake;
    f.start.action = true;
    f.on_event = [&](Event event) {
        check(!f.start.remove && unit.activity == (event.type == EventType::started ? ops::awake : ops::sleep),
              "report order before removal");
    };
    f.sleep_order.Start(f.manager, f.node, f.start);
    check(f.start.remove && f.start.action && f.events == std::vector<Event>{
        {EventType::started, 0xfd89387a, 0}, {EventType::activity, 0, static_cast<int>(ops::sleep)}},
        "sleep report payloads and flags");
    Fixture live;
    check(live.manager.Execute({{8}}) == ops::Result::started && live.orders.queue.empty() &&
          live.unit.activity == ops::sleep && live.unit.remaining_q8 == 512, "Sleep removes itself");
    live.orders.queue.emplace_back(ops::Operation{8});
    live.activation.TurnStartCheck(7);
    check(live.orders.queue.size() == 1, "queued Sleep uses base turn check");
}

void alert() {
    Fixture f;
    Simulation::Map::LiveCityMap map{8, 6, true, false};
    f.unit.combat = 20;
    f.activation.actors.at(7).sight_plots = {1};
    f.record.vision.plots.emplace_back(1, 0);
    Combat::MeleeUnit enemy_health{.owner = 5};
    Simulation::Movement::Unit enemy_unit{};
    ops::Operations enemy_orders{};
    TurnUnit enemy{enemy_unit, enemy_health, enemy_orders};
    TurnUnit* occupants[] = {&enemy};
    bool visible = true;
    AlertSight sight{map, [&](PlotCoord) -> std::span<TurnUnit* const> { return occupants; },
        [&](auto, const auto&) { return visible; }, [](auto, auto) { return true; }};
    f.activation.sight = &sight;
    f.unit.activity = ops::sleep;
    check(!f.can(f.alert) && f.can(f.alert, true), "Alert ignores waiting, preview skips enemy");
    f.unit.activity = ops::intercept;
    check(!f.can(f.alert, true), "interception veto");
    visible = false;
    f.unit.activity = ops::operation;
    f.unit.embarked = true;
    check(!f.can(f.alert), "embark veto");
    f.unit.embarked = false;
    f.unit.domain = 0;
    check(f.can(f.alert) && !f.alert.Update(f.manager, f.node, f.data) &&
          !f.orders.fortify_turns, "naval Alert without fortification");
    f.unit.domain = 2;
    f.alert.Start(f.manager, f.node, f.start);
    check(f.events == std::vector{Event{EventType::started, 0xe547bc17}} &&
          !f.start.action && !f.start.remove, "Alert start event");
    f.rules.fortify_max = 1;
    f.unit.remaining_q8 = 100;
    f.data.done = true;
    check(!f.alert.Update(f.manager, f.node, f.data) && !f.data.done &&
          f.health.fortify_turns == 1 && f.unit.activity == ops::operation,
          "Alert can increment after moving, no immediate sentry");
    check(!f.alert.Update(f.manager, f.node, f.data) && f.orders.fortify_turns == 1 &&
          f.unit.activity == Fortify::sentry, "sentry on next update");
    check(!f.alert.CheckComplete(f.manager, f.node, f.data) && !f.data.done && f.data.segment_done,
          "no enemy ends segment and returns false");
    f.events.clear();
    check(!f.alert.Deactivate(f.manager, f.node) && f.events == std::vector<Event>{
        {EventType::activity, 0, static_cast<int>(ops::awake)},
        {EventType::deactivated, 0, static_cast<int>(0xe547bc17), 1}}, "wake before readiness report");
    visible = true;
    f.unit.activity = Fortify::sentry;
    check(!f.alert.CheckComplete(f.manager, f.node, f.data) && f.data.done &&
          f.data.segment_done && f.unit.activity == ops::awake, "enemy wakes sentry");
    visible = false;
    check(f.manager.Execute(GameCore::Unit::Operations::Alert::MakeRequest(f.context)) == ops::Result::continued &&
          f.unit.activity == Fortify::sentry && f.orders.queue.size() == 1, "active Alert");
    visible = true;
    f.activation.TurnStartCheck(7);
    check(f.unit.activity == ops::awake && f.orders.queue.empty(), "visible enemy on activation");
    f.activation.actors.clear();
    f.data.segment_done = false;
    check(!f.alert.CheckComplete(f.manager, f.node, f.data) && !f.data.done &&
          f.data.segment_done, "no actor");
}

void fortification() {
    Fixture f;
    f.unit.combat = 1;
    auto& handler = f.fortify_order;
    check(f.can(handler), "fortify eligible");
    handler.Start(f.manager, f.node, f.start);
    check(f.events == std::vector{Event{EventType::started, Fortify::fortify_hash}}, "fortify start");
    check(!handler.Update(f.manager, f.node, f.data) && f.health.fortify_turns == 1 &&
          handler.CheckComplete(f.manager, f.node, f.data) && f.data.segment_done, "first segment");
    f.on_event = [&](Event e) {
        if (e.type == EventType::activity && f.unit.activity == Fortify::sentry)
            check(f.health.fortify_turns == 2, "combat sees cap before activity report");
    };
    check(f.manager.Execute(GameCore::Unit::Operations::Fortify::MakeRequest(f.context)) == ops::Result::continued &&
          f.unit.activity == Fortify::sentry && f.orders.queue.empty() &&
          Combat::GetFortificationBonus(f.health) == 1536, "Fortify to Sentry through queue");
}

struct EndEffects : QueueHealth {
    using QueueHealth::QueueHealth;
    std::vector<std::size_t> sizes;
    std::function<void()> changed{};
    int requested = 0, actual = 0;
    void DamageChanged(const Combat::MeleeUnit& unit, int, int, int) override {
        sizes.push_back(FindUnit(unit.id).operations.queue.size());
        if (changed) changed();
    }
    void UnitHealed(const Combat::MeleeUnit& unit, int amount, int healed) override {
        sizes.push_back(FindUnit(unit.id).operations.queue.size());
        requested = amount;
        actual = healed;
    }
    TurnUnit& FindUnit(Id id) override { return start.actors.at(id).unit; }
    int WaterDamage() const override { return 0; }
    int FalloutDamage() const override { return 0; }
    void Kill(Combat::MeleeUnit&, bool, int) override { check(false, "unexpected death"); }
    void ReportUnit(Id, std::uint32_t, std::optional<int>) override {}
    void NotifyLoss(UnitLossNotification) override {}
    void SignalProperty(Id, std::uint32_t) override {}
    void UnitTakeMovementDamage(Id, int) override {}
    void EndHeroTurn(Id) override {}
    void ReportActivity(Id, std::uint32_t) override {}
    void Destroy(Id) override {}
};

void registered_repair() {
    using Handler = GameCore::Unit::Operations::RestRepair;
    Fixture f;
    EndEffects effects{f.activation};
    const UnitOperations::Definitions rows{{{ops::skip_hash}, {Handler::GetOperationHash()}}};
    UnitOperations::Registry registry{rows};
    registry.Initialize();
    registry.RegisterXP2({.rest = &f.rules});
    registry.Bind(f.context);
    const auto* handler = registry.GetHandlerFromHash(Handler::GetOperationHash());
    check(handler && typeid(*handler) == typeid(Handler) && Handler::GetOperationType(f.context) == 1,
          "XP2 startup keeps the base Rest/Repair handler");
    ops::Request request;
    check(registry.MakeRequest(Handler::GetOperationHash(), {}, request) && request.runtime_id == 1,
          "definition index resolved from REST_REPAIR");
    UnitUpgrade::Territory diplomacy;
    Combat::HealingWorld world{f.live->yields, f.live->cities, {}, {}, {}, &diplomacy};
    f.healing.world = &world;
    f.healing.location = f.record.GetLocation();
    auto& current = f.live->cities.plots.at(f.live->map.GetPlotIndex(f.record.GetLocation()));
    current.owner = 3;
    f.unit.domain = 0;
    f.health.naval_domain = true;
    f.context.map = &f.live->map;
    const auto draws = f.live->gameplay.GetCallCount();
    check(f.manager.CanStart(request, {}, true) && !f.manager.CanStart(request) &&
          f.manager.Execute(request) == ops::Result::rejected_removed && f.orders.queue.empty() &&
          f.unit.remaining_q8 == 512, "naval exclusion preview precedes enemy tile healing gate");
    current.owner = f.record.GetOwner();
    f.health.damage = 32;
    check(f.manager.CanStart(request) && f.manager.Execute(request) == ops::Result::continued &&
          f.orders.queue.size() == 1 && f.orders.queue.front().runtime_id == 1 &&
          !f.unit.remaining_q8 && f.health.damage == 32, "registered repair spends movement before healing");
    f.turn.Heal(effects);
    f.activation.TurnStartCheck(7);
    check(f.health.damage == 12 && effects.requested == 20 && f.orders.queue.size() == 1 &&
          f.unit.activity == ops::operation, "friendly naval heal keeps a damaged unit resting");
    f.healing.SetNoForeignHeal(true);
    current.owner = 3;
    f.turn.Heal(effects);
    f.activation.TurnStartCheck(7);
    check(f.health.damage == 12 && f.orders.queue.empty() && f.unit.activity == ops::awake &&
          f.live->gameplay.GetCallCount() == draws, "changed borders veto healing and wake without RNG");
}

void healing_queue() {
    Fixture f;
    EndEffects effects{f.activation};
    auto& queue = f.orders.queue;
    f.healing.strategic_resource = Combat::HealingResource{};
    check(f.manager.Execute(GameCore::Unit::Operations::RestRepair::MakeRequest(f.context)) == ops::Result::rejected_removed &&
          queue.empty() && f.unit.remaining_q8 == 512 && f.health.damage == 6, "rejected repair queue");
    f.healing.strategic_resource.reset();
    check(f.manager.Execute(GameCore::Unit::Operations::RestRepair::MakeRequest(f.context)) == ops::Result::continued &&
          queue.size() == 1 && f.unit.activity == ops::operation && !f.unit.remaining_q8 &&
          f.health.damage == 6 && f.unit.eligible_to_heal, "repair spends movement, healing deferred");
    f.turn.Heal(effects);
    check(!f.health.damage && effects.requested == 15 && effects.actual == 6 &&
          effects.sizes == std::vector<std::size_t>{1, 1} && !effects.HealOperationAtFront(f.health),
          "full recovery preserves Rest/Repair through healing signal");
    f.activation.TurnStartCheck(7);
    check(queue.empty() && f.unit.activity == ops::awake, "next activation removes Rest/Repair");

    f.unit.combat = 12;
    f.health.damage = 4;
    f.player.RestoreFormationMovement(8, f);
    check(f.manager.Execute({{7}}) == ops::Result::continued && f.orders.fortify_turns == 1 &&
          f.unit.remaining_q8 == 512 && effects.HealOperationAtFront(f.health), "Heal segment");
    queue.emplace_back(ops::Operation{8});
    f.cache.location = {1, 1};
    effects.sizes.clear();
    f.turn.Heal(effects);
    check(!f.health.damage && effects.sizes == std::vector<std::size_t>{2, 0} &&
          queue.empty() && f.cache.location == PlotCoord{-9999, -9999} && f.unit.activity == ops::awake,
          "full Heal clears entire live queue after damage report, before healing signal");

    f.health.damage = 1;
    queue.emplace_back(ops::Operation{7});
    effects.changed = [&] { queue.front().runtime_id = 6; };
    f.health.ChangeDamage(-1, effects);
    check(queue.size() == 1 && queue.front().runtime_id == 6, "reread front after damage callback");
    effects.ClearOperations(f.health);
    check(queue.empty(), "explicit live clear");
}

}  // namespace

void xp2_rest_repair_tests();

int main() {
    try {
        registration();
        repair_eligibility();
        religious_rate();
        repair_progress();
        heal();
        sleep_order();
        alert();
        fortification();
        registered_repair();
        healing_queue();
        xp2_rest_repair_tests();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
