#include "GameCore/Formation/Instance.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "ConstructionFixture.hpp"

#include <array>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::FormationCommands;
namespace ops = SkipTurn;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture : Test::ConstructionFixture, ops::Effects, Combat::HealthEffects {
    GameCore::Unit::Manager lifetime{cities};
    Initialization::GrantPlayer& player = grants.State(0);
    Simulation::Movement::Player& roster = player.movement;
    GameCore::Player::Congress congress;
    std::array<Stats::UnitDefinition, 5> stats_types{};
    GameCore::Player::Stats stats{player.treasury, congress, {}, {}, stats_types};
    CityTraining live{grants, stats, 0, 42, p->location};
    PlayerUnitProduction costs;
    std::array<TrainingDefinition, 5> training_types{};
    UnitTraining training{training_types, costs, nullptr};
    ResourceClimate climate;
    std::array<PromotionUnitType, 5> classes{};
    std::array<PromotionType, 5> promotions{};
    PlayerPromotions pool{gameplay, 5, classes, promotions};
    std::map<Hash, std::pair<bool, bool>> flags;
    std::map<Hash, GameCore::Unit::Experience> experience;
    std::map<Hash, GameCore::Unit::Operations::Manager> managers;
    std::map<Hash, ops::Context> contexts;
    std::map<Hash, ops::FormationState> views;
    GameCore::Unit::Upgrade::Manager military{lifetime, training, live, climate, *this, *this,
        [this](Unit& u) -> GameCore::Unit::Experience& { return xp(u); }};
    Int slots = 0;
    State state{lifetime,
        [this](Int owner) -> GameCore::Unit::Upgrade::Manager& { check(owner == 0, "owner"); return military; },
        [this](Unit& unit) -> GameCore::Unit::Operations::Manager& { return managers.at(unit.id); },
        [this](const Unit&) { return slots; },
        [this](Unit& u) { return view(u); }};
    GameCore::XP2::Unit::Commands::Manager commands;
    std::vector<Hash> order;
    std::vector<std::pair<Hash, ops::Event>> events;

    Fixture() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 0x1234, 0xabcd, Initialization::major};
        grants.plot = [](const auto&, const auto&) { return Initialization::PlacementPlot{}; };
        constexpr Hash formation_classes[]{0x9ad485f8, 0xf1c32241, 0xc2510aa7, 0xfeeb5b2f, 0x31b700cb};
        grants.types.resize(5);
        for (Hash i = 0; i < 5; ++i) {
            auto& row = grants.types[i];
            row.hash = 100 + i;
            row.base_moves = 2;
            row.combat = i == 0 ? 20 : 0;
            row.formation_class = formation_classes[i];
        }
        commands.worlds.formation = &state;
        commands.Initialize();
        gameplay.Initialize(123);
    }

    GameCore::Unit::Experience& xp(Unit& unit) {
        auto& [can, notify] = flags[unit.id];
        return experience.try_emplace(unit.id, unit, unit.health, pool, can, notify).first->second;
    }

    ops::FormationState* view(Unit& u) {
        const auto group = *roster.units.at(u.id).formation;
        return &views.try_emplace(group, roster.formations.at(group), u.operations.location,
            [this](Hash id) { return &managers.at(id); }).first->second;
    }

    Actor add(Int type, Int direction = -1) {
        auto& unit = *grants.InitUnit(0, type, direction == -1 ? p->location : neighbor(direction)->location);
        auto& context = contexts[unit.id];
        context = {0, unit.id, 0, -1, 1, 8, 10, true, true, true, false,
                   false, true, true, 1, 1};
        auto& moving = roster.units.at(unit.id);
        moving.activity = ops::sleep;
        auto& ops = managers.try_emplace(unit.id, moving, unit.operations, nullptr,
                                        context, *this, view(unit)).first->second;
        return {ops, unit};
    }

    void Send(Simulation::Movement::Event event) override {
        if (event.type == Simulation::Movement::EventType::unit_exhausted) order.push_back(5);
    }
    void Send(Int, Hash id, ops::Event event) override {
        events.emplace_back(id, event);
        if (event.type == UnitCommands::command_started) order.push_back(event.subtype);
    }
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
    void Kill(Combat::MeleeUnit&, bool, Int) override { throw std::runtime_error("unexpected kill"); }
    void DamageChanged(const Combat::MeleeUnit&, Int, Int, Int) override { order.push_back(2); }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Int, Int) override {}
};

void formationNode() {
    namespace BT = GameCore::AI::BehaviorTree;
    Fixture f;
    f.game.grants = &f.grants;
    f.game.commands = &f.commands;
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 0};
    CityTransfer::Roster roster{owner};
    auto& player = f.game.players[0];
    player.id = 0;
    player.game = &f.game;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::AI::Military military;
    player.military_ai = &military;
    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&player);
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    tree.m_controlId = 18;
    auto& node = tree.m_definitions.front();
    node = {BT::NODE_SHAPE::NS_LEAF, BT::NODE_TYPE::NT_MAKE_FORMATION, {BT::MakeFormationData{}}};
    auto& op = military.install(0x10003, player);
    op.m_teams.resize(1);
    tree.AssignOperation(&op);

    auto a = f.add(0);
    auto b = f.add(1);
    Simulation::NpcUnit view{tree.GetControlId()};
    view.record = &a.unit;
    control.units.push_back(&view);
    auto joined = [&] { return a.operations.unit.formation == b.operations.unit.formation; };
    auto execute = [&] { BT::MakeFormationNode::Execute(node.Data, tree, manager, player); };
    f.processor.players[0].active = true;
    execute();
    check(!joined(), "unpaired unit");
    op.m_teams.front().m_formationPairs.push_back({a.unit.id, b.unit.id, a.unit.GetLocation()});
    execute();
    check(!joined(), "human player");
    f.config.slots[0].status = 1;
    f.processor.players[0].active = false;
    execute();
    check(!joined(), "inactive player command rejected");
    f.processor.players[0].active = true;
    tree.m_actionStates[0] = BT::ACTION_STATE::BT_RUNNING;
    tree.m_markForDestroy = true; // Isolate execution from ReleaseUnusedUnits.
    tree.DoGameCoreActions(tree.m_requestPriority);
    check(joined() && !a.unit.processed_turn && !b.unit.processed_turn, "running leaf enters formation");
    auto* flags = manager.EditBlackboard().GetList<bool>(BT::DataTypes::BOOL_DATA);
    node.Data.get<BT::MakeFormationData>().DestroyFormation.Initialize(
        flags, int(BT::DataTypes::BOOL_DATA), flags->emplace(true));
    execute();
    check(!joined(), "exit formation");
    const auto events = f.events.size();
    execute();
    check(f.events.size() == events && f.gameplay.calls == 0, "single unit exit leaves state unchanged");

    // Missing movement handlers reject each request. Both processed flags still commit.
    UnitOperations::Definitions rows{{}};
    UnitOperations::Registry registry{rows};
    auto c = f.add(1, 0);
    registry.Bind(f.contexts.at(a.unit.id));
    registry.Bind(f.contexts.at(c.unit.id));
    flags->at(node.Data.get<BT::MakeFormationData>().DestroyFormation.Index()) = false;
    op.m_teams.front().m_formationPairs.front() = {a.unit.id, c.unit.id, c.unit.GetLocation()};
    execute();
    check(a.unit.processed_turn && c.unit.processed_turn && !b.unit.processed_turn &&
          a.unit.operations.queue.empty() && c.unit.operations.queue.empty() &&
          a.unit.GetLocation() != c.unit.GetLocation() && !f.gameplay.calls, "failed approach and swap");
}

void factories() {
    Fixture f;
    GameCore::XP2::Unit::Commands::Manager registry;
    check(GameCore::Unit::Commands::EnterFormation::Create(f.state)->GetHash() == enter, "EnterFormation factory");
    GameCore::Unit::Commands::EnterFormation::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::EnterFormation*>(registry.GetHandlerFromHash(enter)), "EnterFormation registration");
    check(GameCore::Unit::Commands::ExitFormation::Create(f.state)->GetHash() == exit_formation, "ExitFormation factory");
    GameCore::Unit::Commands::ExitFormation::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::ExitFormation*>(registry.GetHandlerFromHash(exit_formation)), "ExitFormation registration");
    check(GameCore::Unit::Commands::FormCorps::Create(f.state)->GetHash() == form_corps, "FormCorps factory");
    GameCore::Unit::Commands::FormCorps::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::FormCorps*>(registry.GetHandlerFromHash(form_corps)), "FormCorps registration");
    check(GameCore::Unit::Commands::FormArmy::Create(f.state)->GetHash() == form_army, "FormArmy factory");
    GameCore::Unit::Commands::FormArmy::Register(registry, f.state);
    check(dynamic_cast<GameCore::Unit::Commands::FormArmy*>(registry.GetHandlerFromHash(form_army)), "FormArmy registration");
}

void requests() {
    Unit0 key;
    check(key.AsUnitID() == no_unit, "default UnitID");
    key.SetAsUnitID(65538, 0x80000001);
    check(key.AsUnitID() == Component{2, 1, 0x80000001}, "owner narrowing and unsigned ID");
    key.SetAsUnitID({1, 1, 42});
    check(key.AsUnitID() == Component{1, 1, 42}, "UnitID copy");
    GameCore::SharedParameters::SingleUnit read;
    Values input;
    input.scalars = {{0xd6ee6f87, 2}, {0x438a2440, -3}, {0x97b20a17, 17}};
    check(read.Read(input) && read.target == Component{2, 1, UINT32_MAX - 2}, "shared keys");
    check(GameCore::SharedParameters::SingleUnit::Read(input, 0xd6ee6f87, 7, read.target) && read.target == no_unit,
          "missing field resets both");
    check(GameCore::SharedParameters::SingleUnit::Read(input, 0x438a2440, 0xd6ee6f87, read.target) &&
          read.target == Component{-3, 1, 2}, "explicit keys");
    Fixture f;
    auto& m = f.commands;
    GameCore::Unit::Commands::Request r;
    check(m.MakeRequest(enter, input, r) && r.parameters->modifiers == 17 &&
          dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*r.parameters).target == Component{2, 1, UINT32_MAX - 2},
          "typed map dispatch");
    const auto verify = [&]<typename Handler>(Int id, Hash hash) {
        Handler h(f.state);
        check(h.GetHash() == hash && h.GetCommandType(m) == id &&
              dynamic_cast<Handler*>(m.GetHandler(id)), "replacement slot");
        const auto param = std::dynamic_pointer_cast<GameCore::SharedParameters::SingleUnit>(h.MakeParameters());
        check(param && param->target == no_unit, "fresh parameters");
        check(h.MakeRequests(m, key.target, r) && r.runtime_id == id &&
              dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*r.parameters).target == key.target, "component request");
        check(h.MakeRequests(m, 7, 32, r) && r.runtime_id == id &&
              dynamic_cast<GameCore::SharedParameters::SingleUnit&>(*r.parameters).target == Component{7, 1, 32}, "scalar request");
    };
    verify.operator()<GameCore::Unit::Commands::FormArmy>(8, form_army);
    verify.operator()<GameCore::Unit::Commands::FormCorps>(7, form_corps);
    verify.operator()<GameCore::Unit::Commands::EnterFormation>(3, enter);
    GameCore::Unit::Commands::ExitFormation exit(f.state);
    r.flags = 8;
    check(exit.GetHash() == exit_formation && exit.GetCommandType(m) == 4 &&
          exit.MakeRequests(m, r) && r.runtime_id == 4 && !r.parameters && r.flags == 8,
          "exit discards target");
}

void membership() {
    Fixture f;
    auto soldier = f.add(0), support = f.add(1), civilian = f.add(2), exclusive = f.add(4);
    auto& s = f.state;
    const auto group = *soldier.operations.unit.formation;
    const auto one = *support.operations.unit.formation;
    const auto two = *civilian.operations.unit.formation;
    const auto id = support.unit.id;
    check(!s.CanAddUnit(0, group, nullptr) && !s.CanAddUnit(0, group, 567u) &&
          !s.CanAddUnit(0, group, soldier.unit.id) && !s.CanAddUnit(0, group, exclusive.unit.id) &&
          !s.CanAddUnit(0, one, &civilian.unit) && !s.CanAddUnit(0, two, &support.unit),
          "null, stale, self, class four and singleton conflicts");
    auto& row = f.grants.types[1];
    auto& moving = support.operations.unit;
    moving.domain = 1;
    check(!s.CanAddUnit(0, group, id), "air candidate");
    f.roster.formations[77] = {};
    check(s.CanAddUnit(0, 77, &support.unit), "empty formation accepts first");
    f.roster.formations.erase(77);
    moving.domain = 2;
    support.unit.health.damage = 100;
    check(!s.CanAddUnit(0, group, id), "dead candidate");
    support.unit.health.damage = 0;
    support.unit.operations.delayed_death = true;
    check(!s.CanAddUnit(0, group, id), "delayed");
    support.unit.operations.delayed_death = false;
    row.spy = true;
    check(!s.CanAddUnit(0, group, id), "spy");
    row.spy = false;
    row.trader = true;
    check(!s.CanAddUnit(0, group, id), "trader");
    row.trader = false;
    check(!s.CanAddUnit(0, group, f.add(1, 0).unit.id), "different plot");
    SetFormation(moving, {});
    check(!moving.formation, "clear formation");
    check(s.CanAddUnit(0, *exclusive.operations.unit.formation, id), "absent comparison group");
    SetFormation(moving, one);
    check(moving.formation == one, "assign formation");

    std::vector<Component> first;
    s.report = [&](Hash event, Component joined, Component initial) {
        check(event == 0x7222312b && joined.type == 1, "join event");
        first.push_back(initial);
    };
    moving.remaining_q8 = 17;
    s.AddUnit(0, group, id);
    auto& peers = f.roster.formations.at(group);
    check(GetUnitCount(peers) == 2 && peers.members == std::vector<Hash>{soldier.unit.id, id} &&
          peers.remaining_q8 == 17 && !f.roster.formations.contains(one) &&
          moving.formation == group,
          "attachment, destruction and movement");
    check(GetUnitID(peers, 0) == soldier.unit.id && GetUnitID(peers, 1) == id &&
          GetUnitID(peers, 2) == UINT32_MAX && GetUnitID(peers, UINT32_MAX) == UINT32_MAX &&
          support.operations.formation == soldier.operations.formation, "IDs and member view");
    s.AddUnit(0, group, id);
    check(!s.CanAddUnit(0, *f.add(1).operations.unit.formation, soldier.unit.id),
          "non-leading member of source group conflicts");
    s.AddUnit(0, group, civilian.unit.id);
    check(GetUnitCount(peers) == 3 && first == std::vector<Component>{
          UnitLifetime::GetComponentID(soldier.unit), no_unit}, "duplicate rejected, third joins");
}

void escorts() {
    Fixture f;
    GameCore::Unit::Commands::EnterFormation enter_handler(f.state);
    GameCore::Unit::Commands::ExitFormation exit_handler(f.state);
    auto a = f.add(0), b = f.add(1);
    const auto group = *a.operations.unit.formation;
    auto& m = f.commands;
    GameCore::Unit::Commands::Request r;
    Values output;
    m.MakeRequest(enter, {}, r);
    check(!exit_handler.CanStart(a, {}, false, nullptr) &&
          enter_handler.CanStart(a, r, false, nullptr), "implicit target");
    f.grants.types[0].religious_all = true;
    check(!m.CanStart(a, r, true, &output) && output.components.empty(), "religious actor");
    f.grants.types[0].religious_all = false;
    f.grants.types[0].spy = true;
    check(!m.CanStart(a, r), "spy actor");
    f.grants.types[0].spy = false;
    f.grants.types[0].trader = true;
    check(!m.CanStart(a, r), "trader actor");
    f.grants.types[0].trader = false;
    a.operations.unit.domain = 1;
    check(!m.CanStart(a, r), "air actor");
    a.operations.unit.domain = 2;
    auto c = f.add(2);
    f.grants.occupants.AddUnit({1, b.unit.id}, f.p->location, 0, f.map);
    const auto kb = UnitLifetime::GetComponentID(b.unit);
    const auto kc = UnitLifetime::GetComponentID(c.unit);
    check(!m.CanStart(a, r), "ambiguous");
    enter_handler.MakeRequests(m, 0, 999, r);
    check(!m.CanStart(a, r) && m.CanStart(a, r, false, &output) &&
          output.components.at(candidates) == std::vector<Component>{kb, kc},
          "result query ignores selected target and preserves cell order");
    m.hold_cycling[enter] = true;
    check(m.HoldCycling(a), "hold cycling uses result branch");
    enter_handler.MakeRequests(m, kb, r);
    a.unit.operations.queue.emplace_back(8, 0, ops::awake, -1);
    b.unit.operations.queue.emplace_back(8, 0, ops::awake, -1);
    check(m.CanStart(a, r), "explicit singleton target");
    enter_handler.Start(a, r);
    check(a.operations.unit.formation == group && b.operations.unit.formation == group &&
          a.operations.formation == b.operations.formation && a.unit.operations.queue.empty() &&
          b.unit.operations.queue.empty() && a.operations.unit.activity == ops::awake &&
          b.operations.unit.activity == ops::awake && f.events.back().second.subtype == enter,
          "explicit singleton moves to actor, both queues cleared before start event");
    check(f.events.size() == 7, "two clear and wake sequences, then command");
    for (int i : {0, 3}) {
        const auto id = i == 0 ? a.unit.id : b.unit.id;
        check(f.events[i].first == id && f.events[i].second.type == ops::EventType::deactivated &&
              f.events[i+1].first == id && f.events[i+1].second.type == ops::EventType::emptied &&
              f.events[i+2].first == id && f.events[i+2].second.type == ops::EventType::activity,
              "actor clears and wakes first");
    }
    check(exit_handler.CanStart(b, r, false, nullptr), "multiple members");
    enter_handler.MakeRequests(m, kb, r);
    check(m.CanStart(c, r), "explicit multi-member target");
    m.Execute(c, r);
    check(c.operations.unit.formation == group && c.operations.formation == a.operations.formation,
          "actor joins larger target");
    exit_handler.MakeRequests(m, r);
    exit_handler.Start(b, r);
    const auto new_group = *b.operations.unit.formation;
    check(new_group != group && f.roster.formations.at(new_group).members == std::vector<Hash>{b.unit.id}
          && f.player.movement.formations.at(new_group).GetLocation() == f.p->location &&
          f.roster.formations.at(group).members == std::vector<Hash>{a.unit.id, c.unit.id} &&
          f.grants.layer_zero_counts[f.p->index] == 3 && f.events.back().second.subtype == exit_formation,
          "split, re-place and notify");
    m.MakeRequest(enter, {}, r);
    check(m.CanStart(b, r), "several peers in one group");
    m.Execute(b, r);
    check(b.operations.unit.formation == group && f.gameplay.calls == 0, "implicit join");
}

void implicit_singleton() {
    Fixture f;
    auto a = f.add(0), b = f.add(1);
    GameCore::Unit::Commands::Request r;
    f.commands.MakeRequest(enter, {}, r);
    const auto old = b.operations.unit.formation;
    f.commands.Execute(a, r);
    check(a.operations.unit.formation == old && b.operations.unit.formation == old,
          "implicit singleton keeps peer formation");
    Values out;
    check(!f.commands.CanStart(a, r, false, &out) && out.components.at(candidates).empty(),
          "empty candidate output");
}

void military_gates() {
    Fixture f;
    auto a = f.add(0), late = f.add(0, 5), early = f.add(0, 0), another = f.add(0, 0);
    auto wrong_type = f.add(1, 2);
    wrong_type.operations.unit.combat = 8;
    f.grants.occupants.AddUnit({0, 77}, f.neighbor(3)->location, 0, f.map);
    auto& m = f.commands;
    GameCore::Unit::Commands::FormCorps corps(f.state);
    GameCore::Unit::Commands::FormArmy army(f.state);
    GameCore::Unit::Commands::Request r;
    Values out;
    const auto kl = UnitLifetime::GetComponentID(late.unit);
    const auto ke = UnitLifetime::GetComponentID(early.unit);
    const auto ka = UnitLifetime::GetComponentID(another.unit);
    const auto selected = UnitLifetime::GetComponentID(a.unit);
    check(corps.CanStart(a, {}, false, &out) &&
          out.components.at(candidates) == std::vector<Component>{ke, ka, kl},
          "six directions then unit order with stale and wrong-type peers");
    check(!army.CanStart(a, {}, true, &out) && out.components.at(candidates).empty(),
          "no corps nearby");
    late.unit.military_formation = 1;
    check(army.CanStart(a, {}, false, &out) && out.components.at(candidates) == std::vector<Component>{kl},
          "singleton accepts adjacent corps");
    army.MakeRequests(m, ke, r);
    check(!army.CanStart(a, r, false, &out) && out.components.at(candidates) == std::vector<Component>{kl},
          "selected army target dominates even with output");
    m.Execute(a, r);
    check(f.events.empty() && f.gameplay.calls == 0 && a.unit.military_formation == 0 &&
          early.unit.operations.location.IsValid(), "rejected command untouched");
    a.unit.military_formation = 1;
    check(m.CanStart(a, r) && !corps.CanStart(a, {}, true, nullptr) &&
          army.CanStart(a, {}, false, &out) &&
          out.components.at(candidates) == std::vector<Component>{ke, ka}, "corps accepts singleton");
    a.unit.military_formation = 0;
    f.training.army_command = false;
    check(!army.CanStart(a, {}, true, nullptr), "army command definition absent");
    f.training.corps_command = false;
    check(!corps.CanStart(a, {}, true, nullptr), "corps command definition absent");
    f.training.corps_command = true;
    f.costs.SetCorpsArmyUnlockCivic(true, true, 55);
    f.training.has_civic = [](Int id) { return id != 55; };
    check(!corps.CanStart(a, {}, true, nullptr), "locked civic");
    f.costs.SetCorpsArmyUnlockCivic(true, true, -1);
    f.slots = 1;
    check(!corps.CanStart(a, {}, true, nullptr), "carrier");
    f.slots = 0;
    a.operations.unit.remaining_q8 = 0;
    check(!corps.CanStart(a, {}, true, nullptr), "immobile actor");
    a.operations.unit.remaining_q8 = 1;
    corps.MakeRequests(m, selected, r);
    check(!m.CanStart(a, r), "same cell");
    corps.MakeRequests(m, kl, r);
    check(!m.CanStart(a, r), "cannot take a corps into another corps");
    corps.MakeRequests(m, ke, r);
    early.unit.levied = true;
    check(!m.CanStart(a, r), "levied target");
    early.unit.levied = false;
    early.operations.unit.remaining_q8 = 0;
    check(m.CanStart(a, r), "target needs no moves");
    corps.MakeRequests(m, no_unit, r);
    m.Execute(a, r);
    check(f.events.size() == 1 && f.events.front().second.subtype == form_corps &&
          a.unit.military_formation == 0 && a.operations.unit.remaining_q8 == 1,
          "unselected legal query only emits base event");
}

void merge_corps() {
    Fixture f;
    auto a = f.add(0), b = f.add(0, 0);
    auto& xp = f.xp(a.unit);
    auto& donor = f.xp(b.unit);
    a.unit.health.damage = 33;
    b.unit.health.damage = 12;
    a.unit.build_charges = 2;
    b.unit.build_charges = 5;
    SetParkCharges(a.unit, 4);
    SetParkCharges(b.unit, 2);
    check(GetParkCharges(b.unit) == 2, "park charges");
    xp.points = 14;
    donor.level = 2;
    donor.points = 8;
    a.unit.promotions = {0};
    b.unit.promotions = {0, 1, 2, 3};
    f.promotions[2].prerequisites = {1};
    f.promotions[3].prerequisites = {4};
    b.unit.citizen_name = 7;
    f.military.abilities = {{true, true}, {false, true}, {true, true}};
    a.unit.veteran.abilities = {1};
    b.unit.veteran.abilities = {1, 2, 2};
    f.live.formation_report = [&](Hash event, const Unit& unit) {
        check(event == 0x577efb25 && unit.health.damage == 33, "rank precedes damage");
        f.order.push_back(1);
    };
    xp.promoted = [&](Int promotion) { f.order.push_back(10 + promotion); };
    f.cities.dispatch = [&](auto step, auto*, auto* unit, Int) {
        if (step != FoundCity::Step::delayed_death) return;
        check(unit == &b.unit && unit->operations.location.IsValid() &&
              a.operations.unit.remaining_q8 > 0 && a.unit.citizen_name == 7, "delay before removal");
        f.order.push_back(4);
    };
    const auto before = b.unit.operations.location;
    GameCore::Unit::Commands::Request r;
    GameCore::Unit::Commands::FormCorps handler(f.state);
    handler.MakeRequests(f.commands, 0, b.unit.id, r);
    check(handler.CanStart(a, r, false, nullptr), "formed pair");
    handler.Start(a, r);
    check(f.order == std::vector<Hash>{1, 2, 11, 12, 4, 5, form_corps}, "ordered military effects");
    check(a.unit.military_formation == 1 && a.unit.health.formation == Combat::MilitaryFormation::corps &&
          a.unit.health.damage == 22 && a.unit.build_charges == 5 && GetParkCharges(a.unit) == 4,
          "truncated mean and independent maximum charges");
    check(xp.level == 2 && xp.points == 14 && a.unit.promotions == std::set<Int>{0, 1, 2} &&
          a.unit.citizen_name == 7 && a.unit.veteran.abilities ==
          std::vector<Int>{1, 0, 1}, "XP, valid grants, name and missing permanent abilities");
    check(b.unit.operations.IsDelayedDeath() && f.grants.occupants.GetUnits(before, 0).empty() &&
          f.player.units.size() == 2 && a.operations.unit.remaining_q8 == 0 && f.gameplay.calls == 0,
          "delayed removal, actor exhausted, no ordinary draw");
    check(f.lifetime.DoDelayedDeath(b.unit) && f.player.units.size() == 1, "cleanup boundary");
}

void merge_army() {
    Fixture f;
    auto a = f.add(0), b = f.add(0, 1);
    a.unit.citizen_name = 3;
    b.unit.citizen_name = 4;
    b.unit.military_formation = 1;
    f.xp(b.unit).points = 15;
    f.classes[0].random_choices = 1;
    f.pool.selections = {{0, 0}, {1, 0}, {2, 0}};
    GameCore::Unit::Commands::Request r;
    GameCore::Unit::Commands::FormArmy handler(f.state);
    handler.MakeRequests(f.commands, UnitLifetime::GetComponentID(b.unit), r);
    check(handler.CanStart(a, r, false, nullptr), "army selected");
    handler.Start(a, r);
    check(a.unit.military_formation == 2 && a.unit.health.formation == Combat::MilitaryFormation::army &&
          a.unit.citizen_name == 3 && b.unit.health.delayed_death && a.operations.unit.remaining_q8 == 0 &&
          f.events.back().second.subtype == form_army, "army retains actor name and actor ID");
    check(f.xp(a.unit).can_promote && f.gameplay.calls == 3 && f.gameplay.seed == 1668141782u &&
          f.pool.proposed == std::vector<ProposedPromotion>{{1, a.unit.id}},
          "threshold reached during XP transfer draws for random promotion choices");
}

}

int main() {
    formationNode();
    factories();
    requests();
    membership();
    escorts();
    implicit_singleton();
    military_gates();
    merge_corps();
    merge_army();
}

// XP2 test 0x2d51f40 SingleUnit::toString
// XP2 test 0x2d52040 SingleUnit::~SingleUnit
