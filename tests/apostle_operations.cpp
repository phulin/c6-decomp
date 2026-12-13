#include "c6/apostle_operations.hpp"
#include "unit_owner_fixture.hpp"

#include <algorithm>

namespace {
using namespace owner_tests;
using namespace c6::apostle_operations;
namespace registry = unit_operations;

constexpr Hash convert = 0x4cab9003, evangelize = 0xa4a61aed, launch = 0xbcc1d2a7;
constexpr auto changed = ops::EventType(0xb2176dc4), depleted = ops::EventType(0xc1300ee7);

// linux-operation-registry/native-1.json. Other slots use synthetic hashes.
registry::Definitions slots() {
    std::vector<registry::Definition> rows;
    for (Hash i = 0; i < 63; ++i) rows.push_back({0xbe000000u + i});
    rows[5].hash = convert;
    rows[10].hash = evangelize;
    rows[17].hash = launch;
    return registry::Definitions(std::move(rows));
}

struct Scenario : Fixture {
    Unit& unit = *grants.InitUnit(0, apostle, center);
    rel::PlayerReligion& player = grants.State(0).religion;
    Definition flags[2]{{true, true}, {}};
    Rules rules{cities, *this, flags, {}, &transfer};
    std::vector<Failure> failures;
    registry::Definitions rows = slots();
    Registry handlers{rows};
    ops::Context context{0, unit.id, 0, -1, 31, -1, -1, true, true, true, false, false, true, true, 1, 1};
    ops::PathCache cache;
    ops::FormationState formation{grants.State(0).movement.formations.at(*moving(unit).formation),
        center, [this](Hash id) { return id == unit.id ? &manager : nullptr; }};
    ops::Manager manager{moving(unit), unit.operations, &cache, context, *this, &formation};
    ops::Result result = ops::Result::empty;
    registry::Cache requests{handlers, [](Id owner) { return owner == 0; },
        [this](const ops::UnitOperation& msg) {
            result = msg.Execute(requests.turn_active, requests.find);
        },
        [this](Id owner, Hash id) { return owner == unit.owner && id == unit.id ? &manager : nullptr; }};
    registry::UnitOperations api{requests};

    Scenario() {
        religions.religions.Edit().push_back({1, 0, center});
        religions.beliefs.class_count = 4;
        player.beliefs_earned = 2;
        rules.failures = &failures;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        handlers.Initialize();
        check(EvangelizeBelief::Register(handlers, rules) && LaunchInquisition::Register(handlers, rules) &&
              ConvertBarbarians::Register(handlers, rules), "register handlers");
        handlers.Uninitialize();
        handlers.Initialize();
        const registry::Worlds worlds{.apostles = &rules};
        game.operations = &handlers;
        game.operation_worlds = &worlds;
        game.InitializeComponents();
        game.operation_worlds = nullptr;
        handlers.Bind(context);
    }

    void charges(Id count) {
        unit.religion.ChangeSpreadCharges(count - unit.religion.GetSpreadCharges(), *this);
        trace.clear();
        events.clear();
    }
};

void registration() {
    Scenario f;
    check(f.handlers.SlotCount() == 63 && ConvertBarbarians::GetOperationHash() == convert &&
          EvangelizeBelief::GetOperationHash() == evangelize && LaunchInquisition::GetOperationHash() == launch,
          "hashes and slot count");
    check(ConvertBarbarians{f.rules}.GetHash() == convert && ConvertBarbarians::Create(f.rules)->hash == convert &&
          EvangelizeBelief{f.rules}.GetHash() == evangelize && EvangelizeBelief::Create(f.rules)->hash == evangelize &&
          LaunchInquisition{f.rules}.GetHash() == launch && LaunchInquisition::Create(f.rules)->hash == launch,
          "construction and factories");
    check(ConvertBarbarians::GetOperationType(f.context) == 5 && EvangelizeBelief::GetOperationType(f.context) == 10 &&
          LaunchInquisition::GetOperationType(f.context) == 17, "archived slots");
    for (Id slot : {5, 10, 17}) {
        const auto hash = f.rows.At(slot)->hash;
        const auto* handler = f.handlers.GetHandlerFromHash(hash);
        ops::Request request;
        check(handler == f.handlers.GetHandler(slot) && handler->GetType() == slot && handler->GetHash() == hash &&
              f.handlers.MakeRequest(hash, {}, request) && request.runtime_id == slot && !request.parameters,
              "reverse lookup and parameter-free request");
    }
    f.handlers.Uninitialize();
    check(EvangelizeBelief::GetOperationType(f.context) == -1 &&
          LaunchInquisition::GetOperationType(f.context) == -1 &&
          ConvertBarbarians::GetOperationType(f.context) == -1, "missing handler IDs");
}

void apostle_modifiers() {
    Scenario f;
    auto& p = f.player;
    check(!p.HasLaunchedInquisition() && p.GetStartInquisitionCharges() == -1, "inquisition defaults");
    p.SetLaunchedInquisition(true);
    check(p.HasLaunchedInquisition(), "set launch flag");
    p.SetLaunchedInquisition(false);
    p.SetStartInquisitionCharges(4);
    check(!p.HasLaunchedInquisition() && p.GetStartInquisitionCharges() == 4, "independent state");
    AdjustInquisitionStartCharges cost;
    check(cost.Initialize() && cost.Apply(p) && p.GetStartInquisitionCharges() == -1 &&
          cost.Initialize(-257) && cost.Apply(p) && p.GetStartInquisitionCharges() == -2 &&
          cost.Initialize(511) && cost.Apply(p) && p.GetStartInquisitionCharges() == 1 &&
          cost.SupportsRemove() && cost.Remove(p) && p.GetStartInquisitionCharges() == -1,
          "signed Q8 amount, overwrite and reset");
    AdjustUnitConvertsBarbarians effect;
    auto& u = f.unit;
    check(effect.Initialize() && effect.Apply(u) && !u.religion.IsConvertsBarbarians() &&
          effect.Remove(u) && u.religion.IsConvertsBarbarians() &&
          effect.Initialize(true) && effect.Apply(u) && u.religion.IsConvertsBarbarians() &&
          effect.Remove(u) && !u.religion.IsConvertsBarbarians(), "remove inverts configured value");
    auto& flags = f.flags[0];
    flags.SetIsEvangelizeBelief(false);
    check(!flags.IsEvangelizeBelief() && flags.IsLaunchInquisition(), "clear evangelize");
    flags.SetIsLaunchInquisition(false);
    flags.SetIsEvangelizeBelief(true);
    check(flags.IsEvangelizeBelief() && !flags.IsLaunchInquisition(), "clear launch");
    f.unchanged_rng();
}

void admission() {
    Scenario f;
    EvangelizeBelief belief{f.rules};
    LaunchInquisition inquiry{f.rules};
    // The passed plot is foreign. These operations read the actor's plot.
    const auto can = [&](const auto& handler, bool preview = false) {
        return handler.CanStart(f.manager, {}, PlotCoord{3, 2}, preview);
    };
    check(can(belief) && can(inquiry) && f.manager.unit.religion == -1, "player religion suffices");
    f.unit.type = -1;
    check(!can(belief, true) && !can(inquiry, true), "missing type");
    f.unit.type = warrior;
    check(!can(belief) && !can(inquiry), "missing capabilities");
    f.unit.type = apostle;
    f.manager.unit.remaining_q8 = 0;
    check(!can(belief, true) && !can(inquiry, true), "movement required on preview");
    f.manager.unit.remaining_q8 = 256;
    f.religions.religions.Edit().front().type = 0;
    check(!can(belief, true) && !can(inquiry, true), "pantheon only");
    f.religions.religions.Edit().front().type = 1;
    f.player.beliefs_earned = 3;
    check(!can(belief, true) && can(inquiry), "all belief slots earned");
    f.player.beliefs_earned = 2;
    f.player.SetLaunchedInquisition(true);
    check(can(belief) && !can(inquiry, true), "already launched");
    f.player.SetLaunchedInquisition(false);
    f.cities.plots.at(f.map.GetPlotIndex(center)).owner = 1;
    f.charges(2);
    check(can(belief, true) && can(inquiry, true) && !can(belief) && !can(inquiry) &&
          f.failures == std::vector{Failure::charges, Failure::charges}, "charge failure before territory");
    f.player.SetStartInquisitionCharges(5);
    check(!can(inquiry) && f.failures.back() == Failure::territory, "override still needs territory");
    f.charges(4);
    check(!can(belief) && f.failures.back() == Failure::territory, "territory after bonus charge");
    f.cities.plots.at(f.map.GetPlotIndex(center)).owner = 0;
    check(can(belief) && can(inquiry), "extra charges allowed");
    f.charges(0);
    check(!can(belief) && can(inquiry), "override bypasses charge threshold");
    f.unchanged_rng();
}

void evangelism() {
    Scenario f;
    f.rules.observer_can_see_player = f.rules.visible_to_local_player = true;
    ops::StartData data;
    EvangelizeBelief{f.rules}.Start(f.manager, {}, data);
    check(data.remove && !data.action && f.player.GetNumBeliefsEarned() == 3 &&
          f.religions.GetReligion(1)->beliefs.empty() && f.unit.operations.IsDelayedDeath() &&
          !f.unit.operations.location.IsValid() && f.unit.religion.GetSpreadCharges() == 3,
          "earned choice without a selected belief");
    check(f.trace == "event event event earned count choose event death sight " &&
          f.events == std::vector<ops::Event>{{ops::EventType(0xb6b48d9c), 0, center.x, center.y},
              {ops::EventType::started, evangelize, 0}, {ops::EventType(0x981a9186), 0x16f63841},
              {depleted, 0, 0}}, "ordered reports, notifications and disposal");
    f.unchanged_rng();
}

void inquisition() {
    for (Id cost : {-1, 2, 3, 4}) {
        Scenario f;
        f.charges(cost == -1 ? 3 : 2);
        f.player.SetStartInquisitionCharges(cost);
        f.rules.visible_to_local_player = true;
        f.rules.inquisition_launched = [&](Id owner, Id type) {
            check(owner == 0 && type == 1 && f.player.HasLaunchedInquisition() &&
                  !f.unit.operations.IsDelayedDeath(), "signal observes launched flag before consumption");
            f.trace += "signal ";
        };
        ops::StartData data;
        LaunchInquisition{f.rules}.Start(f.manager, {}, data);
        check(data.remove && !data.action && f.unit.operations.IsDelayedDeath() &&
              f.trace == "event event signal event death sight " &&
              f.events == std::vector<ops::Event>{{ops::EventType::started, launch, 0},
                  {ops::EventType(0x981a9186), 0x63136d46}, {depleted, 0, 0}},
              "sentinel or cost at least remaining consumes without charge report");
        f.unchanged_rng();
    }
    for (Id cost : {0, 1, -2}) {
        Scenario f;
        f.rules.inquisition_launched = [&](Id, Id) { f.player.SetStartInquisitionCharges(cost); };
        ops::StartData data;
        LaunchInquisition{f.rules}.Start(f.manager, {}, data);
        check(data.remove && !data.action && !f.manager.unit.CanMove() && !f.unit.operations.IsDelayedDeath() &&
              f.unit.religion.GetSpreadCharges() == 3 - cost && f.events.size() == (cost ? 2u : 1u) &&
              (!cost || f.events.back() == ops::Event{changed, 0, 3 - cost, 3}),
              "read cost after signal, signed decrement and finish moves");
        f.unchanged_rng();
    }
}

void conversion() {
    Scenario f;
    ConvertBarbarians handler{f.rules};
    const auto can = [&](bool preview = false) {
        return handler.CanStart(f.manager, {}, PlotCoord{6, 3}, preview);
    };
    check(!can(true), "conversion ability required");
    f.unit.religion.SetConvertsBarbarians(true);
    f.charges(0);
    check(!can(true), "charges required for preview");
    f.charges(2);
    f.manager.unit.remaining_q8 = 0;
    check(!can(true), "movement required for preview");
    f.manager.unit.remaining_q8 = 256;
    const auto a = f.map.GetAdjacentPlot(center, 0)->location;
    const auto b = f.map.GetAdjacentPlot(center, 5)->location;
    f.grants.occupants.AddUnit({barbarians, 99}, a, 1, f.map);
    f.grants.InitUnit(1, warrior, b);
    f.grants.InitUnit(barbarians, warrior, {6, 3});
    check(can(true) && !can(), "ignore other layer, foreign unit and distant barbarian");
    auto* middle = f.grants.InitUnit(barbarians, warrior, center);
    check(can(), "center only");
    auto* last = f.grants.InitUnit(barbarians, warrior, b);
    auto* first = f.grants.InitUnit(barbarians, warrior, a);
    auto* second = f.grants.InitUnit(barbarians, warrior, a);
    middle->health.damage = 4;
    last->health.damage = 3;
    first->health.damage = 1;
    second->health.damage = 2;
    std::vector<Id> converted;
    Unit* late = nullptr;
    f.transfer.unit_signal = [&](Unit& new_unit) {
        check(new_unit.owner == 0 && new_unit.processed_turn && !f.moving(new_unit).CanMove() &&
              f.unit.religion.GetSpreadCharges() == 2 && !new_unit.levied, "transfer before charge");
        converted.push_back(new_unit.health.damage);
        if (converted.size() == 1) late = f.grants.InitUnit(barbarians, warrior, b);
    };
    f.rules.visible_to_local_player = true;
    ops::StartData data;
    handler.Start(f.manager, {}, data);
    check(data.action && !data.remove && converted == std::vector<Id>{1, 2, 3, 4} && late &&
          !late->operations.IsDelayedDeath() && first->operations.IsDelayedDeath() &&
          second->operations.IsDelayedDeath() && last->operations.IsDelayedDeath() &&
          middle->operations.IsDelayedDeath(), "snapshot before changes, adjacent stacks then center");
    check(f.unit.religion.GetSpreadCharges() == 1 && !f.unit.operations.IsDelayedDeath() &&
          !f.manager.unit.CanMove() && f.events == std::vector<ops::Event>{{ops::EventType::started, convert, 0},
              {ops::EventType(0x981a9186), 0x70d07fde}, {changed, 0, 1, 2}}, "single charge for all");
    f.unchanged_rng();
}

void requests() {
    Scenario f;
    auto request = [&](Scenario& s, Hash hash, ops::Result result) {
        s.api.Request(0, s.unit.id, hash, {});
        check(s.result == result, "operation result");
    };
    f.charges(1);
    check(!f.api.CanStart(0, f.unit.id, evangelize, {}, false), "cached rejection");
    request(f, evangelize, ops::Result::rejected_removed);
    check(!f.unit.operations.IsDelayedDeath() && f.player.beliefs_earned == 2 &&
          f.unit.religion.GetSpreadCharges() == 1 && f.manager.GetQueue().empty(), "rejected queue");
    f.charges(3);
    check(f.api.CanStart(0, f.unit.id, evangelize, {}, false), "cached admission");
    request(f, evangelize, ops::Result::started);
    check(f.player.beliefs_earned == 3 && f.unit.operations.IsDelayedDeath() &&
          f.manager.GetQueue().empty(), "evangelize message");
    f.unchanged_rng();

    Scenario g;
    g.charges(2);
    AdjustInquisitionStartCharges cost;
    check(cost.Initialize(256) && cost.Apply(g.player), "custom charge cost");
    PlayerUnitProduction production;
    g.rules.inquisition_launched = [&](Id, Id) { production.launched_inquisition = g.player.HasLaunchedInquisition(); };
    request(g, launch, ops::Result::started);
    check(production.launched_inquisition && g.unit.religion.GetSpreadCharges() == 1 &&
          !g.manager.unit.CanMove() && g.manager.GetQueue().empty(), "launch signal updates training view");
    g.unchanged_rng();

    Scenario h;
    AdjustUnitConvertsBarbarians ability;
    check(ability.Initialize(true) && ability.Apply(h.unit), "grant ability");
    auto* victim = h.grants.InitUnit(barbarians, warrior, h.map.GetAdjacentPlot(center, 2)->location);
    check(h.api.CanStart(0, h.unit.id, convert, {}, false), "adjacent only");
    request(h, convert, ops::Result::continued);
    check(h.manager.GetQueue().empty() && victim->operations.IsDelayedDeath() &&
          h.grants.State(0).units.size() == 2 && h.unit.religion.GetSpreadCharges() == 2, "convert continuation");
    h.unchanged_rng();

    Scenario i;
    i.charges(1);
    ability.Apply(i.unit);
    // A stale slot resolves to null. Its owner still passes CanStart.
    i.grants.occupants.AddUnit({barbarians, 43}, center, 0, i.map);
    i.grants.State(barbarians);
    request(i, convert, ops::Result::started);
    check(i.unit.operations.IsDelayedDeath() && i.unit.religion.GetSpreadCharges() == 0 &&
          i.manager.GetQueue().size() == 1 && i.events.back().type == depleted &&
          i.events.at(i.events.size() - 2) == ops::Event{changed, 0, 0, 1},
          "last charge reports before delayed death and skips continuation");
    i.unchanged_rng();
}

} // namespace

int main() {
    registration();
    apostle_modifiers();
    admission();
    evangelism();
    inquisition();
    conversion();
    requests();
}

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ConvertBarbarians
// XP2 test 0x2d9b910
void test_0x2d9b910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d9b910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::EvangelizeBelief
// XP2 test 0x2d9d0a0
void test_0x2d9d0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d9d0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::LaunchInquisition
// XP2 test 0x2da0400
void test_0x2da0400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da0400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustInquisitionStartCharges
// XP2 test 0x2435ed0
void test_0x2435ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435ed0";
}
// XP2 test 0x2583fd0
void test_0x2583fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2583fd0";
}
// XP2 test 0x23a5500
void test_0x23a5500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5500";
}
// XP2 test 0x23a5510
void test_0x23a5510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitConvertsBarbarians
// XP2 test 0x2432d40
void test_0x2432d40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432d40";
}
// XP2 test 0x2432d70
void test_0x2432d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432d70";
}
// XP2 test 0x24b4710
void test_0x24b4710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b4710";
}
// XP2 test 0x23568b0
void test_0x23568b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23568b0";
}
// XP2 test 0x23568c0
void test_0x23568c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23568c0";
}
#endif // XP2 scaffold
