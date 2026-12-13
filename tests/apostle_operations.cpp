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
// GameCore::Definition::Unit
// XP2 test 0x2273330
void test_0x2273330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273330";
}
// XP2 test 0x22811d0
void test_0x22811d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22811d0";
}
// XP2 test 0x2281360
void test_0x2281360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2281360";
}
// XP2 test 0x2114a70
void test_0x2114a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2114a70";
}
// XP2 test 0x22736f0
void test_0x22736f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22736f0";
}
// XP2 test 0x1fcccb0
void test_0x1fcccb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcccb0";
}
// XP2 test 0x230f6e0
void test_0x230f6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x230f6e0";
}
// XP2 test 0x1fe52c0
void test_0x1fe52c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe52c0";
}
// XP2 test 0x20e2c00
void test_0x20e2c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20e2c00";
}
// XP2 test 0x221af40
void test_0x221af40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221af40";
}
// XP2 test 0x2c2c580
void test_0x2c2c580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c2c580";
}
// XP2 test 0x2273700
void test_0x2273700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273700";
}
// XP2 test 0x2bab600
void test_0x2bab600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bab600";
}
// XP2 test 0x2273710
void test_0x2273710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273710";
}
// XP2 test 0x21c1010
void test_0x21c1010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c1010";
}
// XP2 test 0x2273730
void test_0x2273730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273730";
}
// XP2 test 0x2273740
void test_0x2273740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273740";
}
// XP2 test 0x2c2c110
void test_0x2c2c110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c2c110";
}
// XP2 test 0x2273750
void test_0x2273750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273750";
}
// XP2 test 0x1fe4c30
void test_0x1fe4c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4c30";
}
// XP2 test 0x2273760
void test_0x2273760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273760";
}
// XP2 test 0x2273770
void test_0x2273770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273770";
}
// XP2 test 0x293eb10
void test_0x293eb10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x293eb10";
}
// XP2 test 0x2273780
void test_0x2273780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273780";
}
// XP2 test 0x2c19270
void test_0x2c19270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c19270";
}
// XP2 test 0x22737a0
void test_0x22737a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22737a0";
}
// XP2 test 0x28e1420
void test_0x28e1420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e1420";
}
// XP2 test 0x22737c0
void test_0x22737c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22737c0";
}
// XP2 test 0x2be2470
void test_0x2be2470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2be2470";
}
// XP2 test 0x22737e0
void test_0x22737e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22737e0";
}
// XP2 test 0x2bab5e0
void test_0x2bab5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bab5e0";
}
// XP2 test 0x2273800
void test_0x2273800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273800";
}
// XP2 test 0x1fe4c20
void test_0x1fe4c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4c20";
}
// XP2 test 0x2273820
void test_0x2273820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273820";
}
// XP2 test 0x20037d0
void test_0x20037d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20037d0";
}
// XP2 test 0x2273830
void test_0x2273830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273830";
}
// XP2 test 0x2baaa30
void test_0x2baaa30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baaa30";
}
// XP2 test 0x221afb0
void test_0x221afb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221afb0";
}
// XP2 test 0x2baaa40
void test_0x2baaa40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baaa40";
}
// XP2 test 0x2273840
void test_0x2273840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273840";
}
// XP2 test 0x221aff0
void test_0x221aff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221aff0";
}
// XP2 test 0x2c2c120
void test_0x2c2c120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c2c120";
}
// XP2 test 0x2273850
void test_0x2273850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273850";
}
// XP2 test 0x1fcd140
void test_0x1fcd140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcd140";
}
// XP2 test 0x1fe5870
void test_0x1fe5870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe5870";
}
// XP2 test 0x221b060
void test_0x221b060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b060";
}
// XP2 test 0x285fa40
void test_0x285fa40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285fa40";
}
// XP2 test 0x2273860
void test_0x2273860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273860";
}
// XP2 test 0x206dff0
void test_0x206dff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x206dff0";
}
// XP2 test 0x22738a0
void test_0x22738a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22738a0";
}
// XP2 test 0x221b0a0
void test_0x221b0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b0a0";
}
// XP2 test 0x241ff50
void test_0x241ff50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x241ff50";
}
// XP2 test 0x2429d80
void test_0x2429d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2429d80";
}
// XP2 test 0x221b110
void test_0x221b110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b110";
}
// XP2 test 0x1fe5270
void test_0x1fe5270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe5270";
}
// XP2 test 0x22738c0
void test_0x22738c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22738c0";
}
// XP2 test 0x22738e0
void test_0x22738e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22738e0";
}
// XP2 test 0x2273900
void test_0x2273900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273900";
}
// XP2 test 0x2d8ce50
void test_0x2d8ce50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d8ce50";
}
// XP2 test 0x2273920
void test_0x2273920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273920";
}
// XP2 test 0x2273940
void test_0x2273940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273940";
}
// XP2 test 0x221b150
void test_0x221b150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b150";
}
// XP2 test 0x20a8e30
void test_0x20a8e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a8e30";
}
// XP2 test 0x2273970
void test_0x2273970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273970";
}
// XP2 test 0x2273980
void test_0x2273980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273980";
}
// XP2 test 0x221b1c0
void test_0x221b1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b1c0";
}
// XP2 test 0x221b230
void test_0x221b230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b230";
}
// XP2 test 0x1fe2730
void test_0x1fe2730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2730";
}
// XP2 test 0x22739a0
void test_0x22739a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22739a0";
}
// XP2 test 0x21e3aa0
void test_0x21e3aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21e3aa0";
}
// XP2 test 0x221b2a0
void test_0x221b2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b2a0";
}
// XP2 test 0x2baa480
void test_0x2baa480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2baa480";
}
// XP2 test 0x22739c0
void test_0x22739c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22739c0";
}
// XP2 test 0x221b2c0
void test_0x221b2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b2c0";
}
// XP2 test 0x221b330
void test_0x221b330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b330";
}
// XP2 test 0x203b6f0
void test_0x203b6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203b6f0";
}
// XP2 test 0x22739d0
void test_0x22739d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22739d0";
}
// XP2 test 0x281db00
void test_0x281db00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x281db00";
}
// XP2 test 0x22739e0
void test_0x22739e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22739e0";
}
// XP2 test 0x2a811f0
void test_0x2a811f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a811f0";
}
// XP2 test 0x221b3a0
void test_0x221b3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b3a0";
}
// XP2 test 0x221b410
void test_0x221b410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b410";
}
// XP2 test 0x285fa90
void test_0x285fa90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285fa90";
}
// XP2 test 0x22739f0
void test_0x22739f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22739f0";
}
// XP2 test 0x2b8e7d0
void test_0x2b8e7d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b8e7d0";
}
// XP2 test 0x221b480
void test_0x221b480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b480";
}
// XP2 test 0x242d1e0
void test_0x242d1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x242d1e0";
}
// XP2 test 0x221b4f0
void test_0x221b4f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b4f0";
}
// XP2 test 0x221b570
void test_0x221b570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b570";
}
// XP2 test 0x200dd30
void test_0x200dd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dd30";
}
// XP2 test 0x221b5e0
void test_0x221b5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b5e0";
}
// XP2 test 0x21c1000
void test_0x21c1000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c1000";
}
// XP2 test 0x2273a00
void test_0x2273a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a00";
}
// XP2 test 0x1fe56b0
void test_0x1fe56b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe56b0";
}
// XP2 test 0x2273a10
void test_0x2273a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a10";
}
// XP2 test 0x21d6420
void test_0x21d6420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6420";
}
// XP2 test 0x2273a20
void test_0x2273a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a20";
}
// XP2 test 0x21d63f0
void test_0x21d63f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d63f0";
}
// XP2 test 0x2273a30
void test_0x2273a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a30";
}
// XP2 test 0x2179f40
void test_0x2179f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2179f40";
}
// XP2 test 0x2273a40
void test_0x2273a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a40";
}
// XP2 test 0x21d6400
void test_0x21d6400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6400";
}
// XP2 test 0x2273a50
void test_0x2273a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a50";
}
// XP2 test 0x21d63e0
void test_0x21d63e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d63e0";
}
// XP2 test 0x2273a70
void test_0x2273a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a70";
}
// XP2 test 0x2273a80
void test_0x2273a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273a80";
}
// XP2 test 0x2889800
void test_0x2889800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2889800";
}
// XP2 test 0x2273aa0
void test_0x2273aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273aa0";
}
// XP2 test 0x285f7f0
void test_0x285f7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285f7f0";
}
// XP2 test 0x221b660
void test_0x221b660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b660";
}
// XP2 test 0x27f5320
void test_0x27f5320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x27f5320";
}
// XP2 test 0x2273ac0
void test_0x2273ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273ac0";
}
// XP2 test 0x2889820
void test_0x2889820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2889820";
}
// XP2 test 0x2273ae0
void test_0x2273ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273ae0";
}
// XP2 test 0x29c75d0
void test_0x29c75d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29c75d0";
}
// XP2 test 0x221b6d0
void test_0x221b6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b6d0";
}
// XP2 test 0x1fe4b00
void test_0x1fe4b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4b00";
}
// XP2 test 0x1fe5a70
void test_0x1fe5a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe5a70";
}
// XP2 test 0x221b740
void test_0x221b740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221b740";
}
// XP2 test 0x21a3b60
void test_0x21a3b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21a3b60";
}
// XP2 test 0x2273b00
void test_0x2273b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273b00";
}
// XP2 test 0x21d64f0
void test_0x21d64f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d64f0";
}
// XP2 test 0x2273b20
void test_0x2273b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273b20";
}
// XP2 test 0x21c1180
void test_0x21c1180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c1180";
}
// XP2 test 0x2273b40
void test_0x2273b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273b40";
}
// XP2 test 0x2166960
void test_0x2166960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2166960";
}
// XP2 test 0x2323b40
void test_0x2323b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2323b40";
}
// XP2 test 0x21d55e0
void test_0x21d55e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d55e0";
}
// XP2 test 0x2323ec0
void test_0x2323ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2323ec0";
}
// XP2 test 0x2323f80
void test_0x2323f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2323f80";
}
// XP2 test 0x21d65b0
void test_0x21d65b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d65b0";
}
// XP2 test 0x2324270
void test_0x2324270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324270";
}
// XP2 test 0x2324330
void test_0x2324330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324330";
}
// XP2 test 0x2bf54b0
void test_0x2bf54b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf54b0";
}
// XP2 test 0x2324360
void test_0x2324360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324360";
}
// XP2 test 0x2bf54a0
void test_0x2bf54a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf54a0";
}
// XP2 test 0x2324390
void test_0x2324390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324390";
}
// XP2 test 0x2bf54d0
void test_0x2bf54d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf54d0";
}
// XP2 test 0x23243c0
void test_0x23243c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23243c0";
}
// XP2 test 0x2bf54c0
void test_0x2bf54c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bf54c0";
}
// XP2 test 0x23243f0
void test_0x23243f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23243f0";
}
// XP2 test 0x1fe26a0
void test_0x1fe26a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe26a0";
}
// XP2 test 0x2324420
void test_0x2324420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324420";
}
// XP2 test 0x1fe2690
void test_0x1fe2690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2690";
}
// XP2 test 0x2324450
void test_0x2324450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324450";
}
// XP2 test 0x21d63c0
void test_0x21d63c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d63c0";
}
// XP2 test 0x2324480
void test_0x2324480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324480";
}
// XP2 test 0x1fe2680
void test_0x1fe2680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2680";
}
// XP2 test 0x23244b0
void test_0x23244b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23244b0";
}
// XP2 test 0x20a1110
void test_0x20a1110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a1110";
}
// XP2 test 0x23244e0
void test_0x23244e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23244e0";
}
// XP2 test 0x1fe4c90
void test_0x1fe4c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4c90";
}
// XP2 test 0x2324510
void test_0x2324510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324510";
}
// XP2 test 0x26aeb50
void test_0x26aeb50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26aeb50";
}
// XP2 test 0x2324800
void test_0x2324800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324800";
}
// XP2 test 0x294d1e0
void test_0x294d1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x294d1e0";
}
// XP2 test 0x23248c0
void test_0x23248c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23248c0";
}
// XP2 test 0x21c11a0
void test_0x21c11a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c11a0";
}
// XP2 test 0x23248f0
void test_0x23248f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23248f0";
}
// XP2 test 0x21c1190
void test_0x21c1190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c1190";
}
// XP2 test 0x2324920
void test_0x2324920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324920";
}
// XP2 test 0x285fa20
void test_0x285fa20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x285fa20";
}
// XP2 test 0x2324950
void test_0x2324950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324950";
}
// XP2 test 0x2324980
void test_0x2324980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2324980";
}
// XP2 test 0x231eca0
void test_0x231eca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231eca0";
}
#endif // XP2 scaffold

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
