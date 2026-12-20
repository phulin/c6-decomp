#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Reporting/Notification/Decisions.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "ConstructionFixture.hpp"
#include "BehaviorTreeGame.hpp"
#include "CampAttackRules.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsNode.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
using namespace Simulation::CityRangeAttack;
namespace req = CityCommandRequests;
namespace key = req::Key;

const req::Target actor{PlayerTypes(0), 65536, req::Target::CITY}, district_id{PlayerTypes(0), 97, ComponentID::DISTRICT};
constexpr PlotCoord center{18, 11}, target{19, 12}, invalid{-9999, -9999};
constexpr auto hash = CityCommand::range_attack;
const req::Arguments args{{key::x, 19}, {key::y, 12}};

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture, Combat::HealthEffects, SkipTurn::Effects {
    Simulation::Map::LiveCityMap field{44, 26, true, false};
    GameCore::Map::Improvement::Yields tiles{field, defs};
    GameCore::Map::Player::Visibility::Manager visibility{game};
    GameCore::Unit::Sight::Manager sight{grants, tiles, visibility};
    CityTransfer::World transfers{cities};
    req::World live{transfers};
    GameCore::Messages::CityCommand sent;
    req::Cache cache{live, {grants}, [](Int) { return true; }, [&](auto& m) { sent.Init(m.target, m.request); }};
    GameCore::Exports::CityCommands api{cache};
    GameCore::City::Instance& town = cities.players[0].cities.try_emplace(actor.GetID(), WorkerCityID{0, actor.GetID()},
        grants.State(0).religion).first->second;
    std::optional<Int> buildings[7]{};
    Hash district_keys[1]{97};
    GameCore::District::Combat state{200};
    CityDefenses defenses{false, {}, 0, 3, buildings, district_keys,
        [&](Hash key) { return key == 97 ? &state : nullptr; }};
    District source{{0, 97}, center, town, state, defenses, 2, true};
    GameCore::Formation::Instance formation{};
    Simulation::Movement::Plot destination{};
    GameCore::Rules::Players::Shared::Instance placement{field, formation, grants.State(0).movement.units, 0, 0};
    Unit& warrior = grants.State(63).units.try_emplace(65536, Unit{63, 0, 65536}).first->second;
    Simulation::Movement::Unit& moves = grants.State(63).movement.units[warrior.id];
    SkipTurn::Context context{};
    GameCore::Unit::Operations::Manager ops{moves, warrior.operations, nullptr, context, *this};
    bool promotion = false, notify = false;
    PromotionUnitType types[1]{{0, 0}};
    PlayerPromotions promotions{gameplay, 15, types, {}};
    GameCore::Unit::Experience xp{warrior, warrior.health, promotions, promotion, notify};
    Manager attacks{sight, placement, *this,
        [&](WorkerCityID key) { return key == source.key ? &source : nullptr; },
        [&](Unit& u) -> GameCore::Unit::Operations::Manager& { check(&u == &warrior, "operations actor"); return ops; },
        [&](Unit& u) { check(&u == &warrior, "experience actor"); return Village::Experience{xp}; }};
    std::string log;
    std::vector<Step> steps;

    Fixture() {
        game.map = &field;
        game.allocation = game.lists.alive = game.lists.ever_alive = {0, 63};
        for (Int id : game.allocation) processor.players[id].valid = processor.players[id].alive = true;
        processor.phase = processor.local_player = 0;
        processor.phases[0].segment->strategic = true;
        processor.players[0].active = processor.players[0].human = true;
        visibility.Initialize(44, 26, true, false);
        visibility.effects.team_visibility = [](const TurnUnit&) { return false; };
        visible(true);
        placement.players[0] = {&grants.State(0).movement, true, true};
        placement.relations.player_count = 64;
        placement.relations.war_types.assign(2016, 0);
        placement.plot = [&](PlotCoord) -> const Simulation::Movement::Plot& { return destination; };
        grants.occupants.Initialize(44, 26);
        grants.occupants.AddUnit({PlayerTypes(63), warrior.id, ComponentID::UNIT}, target, 0, field);
        warrior.operations.location = target;
        warrior.health.barbarian = true;
        warrior.health.combat = moves.combat = 20;
        context.owner = moves.owner = 63;
        context.unit_id = warrior.id;
        town.identity.location = center;
        town.buildings.entries.resize(7);
        buildings[6] = 100;
        town.buildings.SetBuildingLocation(6, field.GetPlotIndex(center));
        town.turn.combat.Restore(defenses, town.buildings);
        attacks.propose = [&](const Results&) {
            log += 'P';
            CityRangeAttack::Modifiers mods;
            mods.terrain.plot_defense = 3;
            return mods;
        };
        attacks.forget = [&] { log += 'F'; };
        attacks.effect = [&](Step step, const Results&) { steps.push_back(step); };
        live.district_city = [&](WorkerCityID key) -> std::optional<Hash> {
            if (key == source.key) return town.key.id;
            return {};
        };
        live.context = [&](GameCore::City::Instance& record) {
            CityCommandContext ctx{transfers, record};
            ctx.center_district = source.key;
            ctx.range_attack = &attacks;
            ctx.report_command = [&](WorkerCityID city, WorkerCityID district, Hash command, Int value) {
                check(city == town.key && district == source.key && command == hash && !value, "base report");
                log += 'C';
            };
            return ctx;
        };
        transfers.effects.update_blocking = [&](Int owner) {
            check(!owner, "blocker owner");
            log += 'B';
        };
        gameplay.seed = 3017048674u;
        gameplay.calls = 601;
        gameplay.resets = 0;
        gameplay.sync = 1;
    }
    void visible(bool value) {
        visibility.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, field.GetPlotIndex(target), value);
    }
    void unchanged() const {
        check(gameplay.calls == 601 && gameplay.seed == 3017048674u && !warrior.health.damage &&
            state.attacks_remaining == 1 && log.empty() && steps.empty(), "rejection changed state or RNG");
    }
    void Kill(Combat::MeleeUnit& unit, bool delay, Int owner) override {
        check(&unit == &warrior.health && delay && owner == 0, "delayed kill credit");
        unit.delayed_death = true;
        log += 'K';
    }
    void DamageChanged(const Combat::MeleeUnit&, Int, Int, Int) override {
        check(!state.attacks_remaining, "attack consumed before damage");
        log += 'D';
    }
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Int, Int) override {}
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void Send(Int, Simulation::Movement::Id, SkipTurn::Event event) override {
        if (event.type == SkipTurn::EventType::activity) log += 'A';
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
};

void simple_city_tree() {
    namespace bt = GameCore::AI::BehaviorTree;
    namespace def = GameCore::Definition;
    using enum bt::ACTION_STATE;
    using GameCore::UnitTypes;
    Fixture f;
    auto* before = GameCore::Context::Globals::GetContext();
    Test::DefinitionContext catalog(f.game);
    Test::BehaviorTreeGame active(&catalog.global_ai);
    auto& repo = *(catalog.context.m_pkDefinitions = std::make_unique<def::Repository>());
    auto& types = const_cast<def::UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions());
    auto& infos = const_cast<def::UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions());
    auto& units = const_cast<def::UnitCollection&>(repo.GetUnitDefinitions());
    for (auto name : {"UNITAI_COMBAT", "UNITTYPE_SIEGE"}) {
        auto row = std::make_unique<def::UnitAiType>();
        row->SetCollectionIndex(types.size());
        row->SetAiType(name);
        auto info = std::make_unique<def::UnitAiInfo>();
        info->SetAiType(name);
        info->SetUnitAiTypeReference(row.get());
        def::UnitAiInfoReferenceCollection refs;
        refs.push_back(info.get());
        auto unit = std::make_unique<def::Unit>();
        unit->SetCollectionIndex(units.size());
        unit->SetUnitType(units.size() ? "UNIT_CATAPULT" : "UNIT_WARRIOR");
        unit->SetAiInfoCollection(std::move(refs));
        units.push_back(std::move(unit));
        types.push_back(std::move(row));
        infos.push_back(std::move(info));
    }
    def::TargetTypeCollection priorities;
    for (auto name : {"TARGET_CIVILIAN_UNIT", "TARGET_LOW_PRIORITY_UNIT", "TARGET_MEDIUM_PRIORITY_UNIT",
                      "TARGET_HIGH_PRIORITY_UNIT", "TARGET_ENEMY_COMBAT_DISTRICT"}) {
        auto row = std::make_unique<def::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(priorities.size());
        priorities.push_back(std::move(row));
    }
    catalog.global_ai.Initialize();
    Test::CampAttackRules rules(false, false, R"(
        INSERT INTO BehaviorTrees VALUES ('Simple City Tree');
        INSERT INTO NodeDefinitions(NodeType,NodeId,ShapeId) VALUES ('City Attack',34,1);
        INSERT INTO NodeDataDefinitions VALUES ('City Attack',0,'string');
        INSERT INTO BehaviorTreeNodes VALUES
            ('Simple City Tree',0,2,'Concurrent'), ('Simple City Tree',1,0,'City Attack');
        INSERT INTO TreeData VALUES
            (0,0,'Simple City Tree',NULL,'3',NULL), (0,1,'Simple City Tree',NULL,'UNITTYPE_SIEGE',NULL);
    )");
    bt::Factory::Edit().Initialize();
    bt::BehaviorTree::InitializeUpdateFunctions();
    auto& owner = f.game.players[0];
    GameCore::AI::Targets targets;
    targets.targetTypes = &priorities;
    GameCore::AI::GrandStrategic strategy;
    GameCore::AI::Control::Manager control;
    GameCore::Unit::Manager lifetime{f.cities};
    f.transfers.lifetime = &lifetime;
    CityTransfer::Player player{f.transfers, 0};
    CityTransfer::Roster roster{player};
    GameCore::Player::Districts districts;
    PlotYield::DistrictState centerState{0, true};
    DistrictWork centerWork{centerState, f.field.GetPlotIndex(center)};
    centerWork.id = f.source.key.id;
    centerWork.defenses = &f.state;
    districts.districts.emplace(centerWork.id, &centerWork);
    f.town.EditDistricts().Initialize(f.town, f.cities);
    f.town.EditDistricts().ids = {99, 0x10061};
    f.config.slots[0].status = 2;
    f.config.slots[0].level = Religion::minor_level;
    f.processor.players[0].human = f.processor.players[0].major = false;
    f.game.grants = &f.grants;
    owner.id = 0;
    owner.game = &f.game;
    owner.grand_strategic_ai = &strategy;
    owner.external_targets = &targets;
    owner.roster = &roster;
    owner.districts = &districts;
    owner.ai_control = &control;
    owner.player_signals = std::make_unique<GameCore::Player::Signals>();
    control.initialized = true;
    bt::Manager trees;
    owner.behavior_trees = &trees;
    trees.Initialize(&owner);
    trees.cityCommands = &f.live;
    auto* tree = trees.CreateBehaviorTree("Simple City Tree", "City Geneva", nullptr, nullptr);
    check(tree && tree->definitions().size() == 2, "stock city tree copied");
    tree->AddToAiControl(owner, GameCore::AI::Control::ControlPriority{2});
    auto& data = tree->editDefinitions()[1].Data;
    auto& state = data.get<bt::CityAttackUnitsData>();
    check(*state.PreferredTag.Get() == "UNITTYPE_SIEGE" &&
          *tree->editDefinitions()[0].Data.get<bt::ConcurrentNodeData>().MaxFailures.Get() == 3,
          "stock city tree defaults");
    const auto update = [&] { return bt::CityAttackUnitsNode::Update(data, owner, *tree); };
    const auto execute = [&] { bt::CityAttackUnitsNode::Execute(data, *tree, trees, owner); };
    check(update() == BT_FAILURE && state.TagHash == 1 && state.AttackedUnit == UnitTypes{-1}, "no city");
    auto& tag = tree->EditBlackboard().GetList<String::Basic>(bt::DataTypes::STRING_DATA)->at(state.PreferredTag.Index());
    tag = "UNITAI_COMBAT";
    check(update() == BT_FAILURE && state.TagHash == 1, "nonzero preferred index is cached");
    state.TagHash = 0;
    check(update() == BT_FAILURE && !state.TagHash, "index zero remains uncached");
    tag = "";
    check(update() == BT_FAILURE && state.TagHash == UINT32_MAX, "empty preference disables screening");
    tag = "UNITTYPE_SIEGE";
    state.TagHash = 0;
    control.AssignCity(f.town.GetID(), tree->GetControlId());
    control.AssignCity(f.city.GetID(), tree->GetControlId());
    check(update() == BT_ERROR, "ambiguous controller");
    control.AssignCity(f.city.GetID(), UINT32_MAX);
    f.town.queue.effects.delayed_death = true;
    check(update() == BT_FAILURE, "delayed city");
    f.town.queue.effects.delayed_death = false;
    trees.cityCommands = nullptr;
    check(update() == BT_FAILURE, "unarmed city during setup needs no command world");
    trees.cityCommands = &f.live;
    f.state.outer_damage = 100;
    check(update() == BT_FAILURE, "collapsed walls");
    f.state.outer_damage = 0;
    centerWork.marked_for_delete = true;
    check(update() == BT_SUCCESS, "update checks strength before deletion");
    execute();
    centerWork.marked_for_delete = false;
    auto& list = const_cast<GameCore::AI::TargetList&>(targets.GetTargetList());
    const auto add = [&](int type, unsigned id, PlotCoord location) {
        GameCore::AI::AiTarget row;
        row.TargetType = GameCore::AI::AiTargetType(type);
        row.TargetId = {PlayerTypes(63), id, ComponentID::UNIT};
        row.Location = location;
        list.push_back(row);
    };
    add(0, f.warrior.id, target);
    add(4, f.warrior.id, target);
    add(1, f.warrior.id, {25, 11});
    add(2, 0x10017, target);
    execute();
    check(state.AttackedUnit == UnitTypes{-1}, "priority, range and missing slot filters");
    add(3, 0x20000, target);
    f.config.slots[0].status = 3;
    execute();
    f.config.slots[0].status = 2;
    f.warrior.operations.delayed_death = true;
    execute();
    f.warrior.operations.delayed_death = false;
    f.unchanged();

    auto& enemies = f.grants.State(63);
    auto& siege = enemies.units.try_emplace(0x10001, 63, 1, 0x10001).first->second;
    siege.operations.location = target;
    siege.health.barbarian = true;
    siege.health.combat = enemies.movement.units[siege.id].combat = 20;
    GameCore::Unit::Experience siegeXp{siege, siege.health, f.promotions, f.promotion, f.notify};
    f.attacks.experience = [&](Unit& unit) { return Village::Experience{&unit == &siege ? siegeXp : f.xp}; };
    f.processor.players[0].active = false;
    add(1, siege.id, target);
    execute();
    check(state.AttackedUnit == UnitTypes{0} && f.log == "PFPF" && f.gameplay.calls == 601,
          "strict tie keeps first even over preferred, rejected command only previews");
    list.clear();
    add(1, siege.id, target);
    add(3, f.warrior.id, target);
    f.warrior.health.damage = 90;
    f.log.clear();
    execute();
    check(state.AttackedUnit == UnitTypes{1} && f.log == "PF", "preferred leader excludes later nonpreferred kill");
    list.clear();
    add(1, f.warrior.id, target);
    add(1, siege.id, target);
    siege.health.max_damage = 200;
    siege.health.damage = 100;
    f.log.clear();
    execute();
    check(state.AttackedUnit == UnitTypes{0} && f.log == "PFPF" && f.gameplay.calls == 601,
          "lethal leader excludes a higher nonlethal total even for the preferred type");
    f.warrior.health.damage = 0;
    f.processor.players[0].active = true;
    list.clear();
    add(3, 0x20000, target);
    f.log.clear();
    control.DoTurnActivate(true, f.gameplay);
    control.DoTurn(true, f.gameplay);
    check(tree->actions()[1] == BT_SUCCESS && state.AttackedUnit == UnitTypes{0} &&
          !f.state.attacks_remaining && f.warrior.health.damage == 11 && f.log == "PFPFDCB" &&
          f.gameplay.calls == 602 && f.gameplay.seed == 184651763 && !f.map_rng.calls,
          "scheduled tree previews and fires once through the district command manager");
    check(update() == BT_SUCCESS && state.AttackedUnit == UnitTypes{-1}, "spent district retains strength");
    execute();
    check(f.warrior.health.damage == 11 && f.gameplay.calls == 602 && f.gameplay.seed == 184651763,
          "spent district rejected after preview");
    trees.DestroyTree(tree->GetTreeId(), UINT32_MAX);
    trees.Uninitialize();
    bt::Factory::Edit().Uninitialize();
    owner.behavior_trees = nullptr;
    owner.ai_control = nullptr;
    owner.external_targets = nullptr;
    owner.grand_strategic_ai = nullptr;
    owner.districts = nullptr;
    GameCore::Context::Globals::ms_pkCurrentContext = before;
}

void parameters() {
    Fixture f;
    req::RangeAttack p;
    check(p.location == invalid && !p.modifiers &&
        dynamic_cast<req::RangeAttack*>(req::RangeAttack::MakeParameters().get()), "parameter defaults");
    GameCore::City::Commands::RangeAttack::SetParameters(target, p);
    check(p.location == target && p.Read({{{key::x, 19}}, f.cache.definitions}) && p.location == invalid,
        "incomplete location accepted as enumeration");
    check(p.Read({args, f.cache.definitions}) && p.location == target, "typed location");
    p.modifiers = 0x81234567;
    std::stringstream io;
    req::RangeAttack copy;
    check(p.Write(io) && io.str().size() == 16 && copy.Read(io) && copy.modifiers == p.modifiers &&
        copy.location == target, "parameter round trip");
    GameCore::City::Commands::Manager registry;
    req::Request request;
    request.flags = 7;
    request.from_user = true;
    check(!GameCore::City::Commands::RangeAttack::MakeRequest(registry, target, request) && request.flags == 7, "unregistered");
    registry.RegisterRangeAttack();
    check(GameCore::City::Commands::RangeAttack::MakeRequest(registry, target, request) && request.type == 0 && !request.flags &&
        request.from_user && std::get<PlotCoord>(request.Decode(nullptr).parameters) == target &&
        registry.GetHandler(0)->GetHash() == hash && GameCore::City::Commands::RangeAttack::UpdatesEndTurnBlockingState(),
        "handler lookup, flags and parameters");
}

void defenders() {
    Fixture f;
    auto& m = f.attacks;
    auto& a = f.source;
    auto& u = f.warrior;
    check(a.HasRemainingAttacks() && a.GetAttackRange() == 2, "restored attack");
    a.ChangeRemainingAttackCount(-2);
    check(!a.HasRemainingAttacks() && !f.state.attacks_remaining, "zero floor");
    a.ChangeRemainingAttackCount(1);
    a.city.EditCombat().attack_range_modifier = 1;
    check(a.GetAttackRange() == 3, "definition and modifier");
    a.definition_range.reset();
    check(!a.GetAttackRange(), "missing definition");
    a.definition_range = 2;
    f.state.outer_damage = 100;
    check(!a.GetAttackRange(), "collapsed walls");
    f.state.outer_damage = 0;
    f.destination.district = Simulation::Movement::PlacementDistrict{63, 0, true};
    check(m.IsEnemy(63, 0) && m.GetEnemyDefensibleDistrict(target, 0) &&
        !m.TestRangedAttackInto(a, target) && !m.RangedAttackInto(a, target) &&
        !m.RangedAttackInto(a, target.x, target.y) && !m.RangedAttackInto(a, f.field.GetPlot(target)) &&
        !m.RangedAttackInto(a, nullptr) && a.HasRemainingAttacks(), "enemy district protection");
    f.destination.district->defensible = false;
    check(!m.GetEnemyDefensibleDistrict(target, 0) && m.TestRangedAttackInto(a, target) &&
          m.TestRangedAttackInto(a, target.x, target.y) && m.TestRangedAttackInto(a, f.field.GetPlot(target)) &&
          !m.TestRangedAttackInto(a, nullptr), "exposed unit");
    check(!m.GetBestDefender(target, 1, &a, 1) && !m.GetBestDefender(target, -1, &a, 5) &&
        m.GetBestDefender(target, 63, &a, 1) == &u, "owner, movement and combat filters");
    f.visible(false);
    check(!m.GetBestDefender(target, -1, &a, 1) && m.GetBestDefender(target, -1, nullptr, 1) == &u,
        "no district bypasses visibility");
    f.visible(true);
    u.health.delayed_death = true;
    check(!m.GetBestDefender(target, -1, &a, 9), "delayed death");
    u.health.delayed_death = false;
    u.health.combat = 0;
    check(!m.TestRangedAttackInto(a, target) && m.GetBestDefender(target, -1, &a, 9) == &u,
        "execution accepts noncombat, admission does not");
    u.health.combat = 20;
    auto& owner = f.grants.State(63);
    Unit& other = owner.units.try_emplace(7, Unit{63, 0, 7}).first->second;
    owner.movement.units[7].owner = 63;
    other.operations.location = target;
    other.health.combat = 20;
    f.grants.occupants.AddUnit({PlayerTypes(63), 7, ComponentID::UNIT}, target, 0, f.field);
    check(!m.IsBetterDefenderThan(nullptr, &u) && m.IsBetterDefenderThan(&u, nullptr) &&
        !m.IsBetterDefenderThan(&other, &u) && m.GetBestDefender(target, -1, &a, 1) == &u, "stable tie");
    other.health.combat++;
    check(m.IsBetterDefenderThan(&other, &u) && m.GetBestDefender(target, -1, &a, 1) == &other,
        "greater combat wins");
    f.placement.relations.war_types.assign(2016, -1);
    check(!m.IsEnemy(63, 0) && !m.GetBestDefender(target, -1, &a, 9), "peace");
    f.unchanged();
}

void admission() {
    Fixture f;
    auto ctx = f.live.Resolve(actor);
    auto manager = f.live.Manager(*ctx);
    CityCommand cmd{1, target};
    CityCommandResults out{{999}};
    check(GameCore::City::Commands::RangeAttack{}.CanStart(manager, cmd, false, &out) && out.plots[0] == 999 &&
        !GameCore::City::Commands::RangeAttack{}.CanStart(manager, CityCommand{1}, true, nullptr), "explicit target and missing block");
    check(f.api.CanStart(district_id, hash, args) && f.api.CanStart(actor, hash, {}, false, &out) &&
        out.plots.size() == 19 && out.plots.size() == out.attack_types.size() &&
        out.plots[0] == Hash(f.field.GetPlotIndex(center)) && out.plots[1] == Hash(f.field.GetPlotIndex(target)) &&
        out.attack_types[1] == 0x34fec04d && std::ranges::count(out.attack_types, 0u) == 18,
        "sight order and action types");
    f.source.pillaged = true;
    check(!f.api.CanStart(actor, hash, args, true), "pillaged");
    f.source.pillaged = false;
    f.source.complete = false;
    check(!f.api.CanStart(actor, hash, args), "incomplete");
    f.source.complete = true;
    f.state.outer_damage = 100;
    check(!f.api.CanStart(actor, hash, args), "no walls");
    f.state.outer_damage = 0;
    f.source.city.EditCombat().attack_range_modifier = -2;
    check(!f.api.CanStart(actor, hash, args), "too far");
    f.source.city.EditCombat().attack_range_modifier = 0;
    f.api.Request(actor, hash, args);
    f.visible(false);
    f.sent.Execute(f.live);
    check(!f.api.CanStart(actor, hash, {}, false, &out) && out.plots.size() == 19 &&
        std::ranges::count(out.attack_types, 0u) == 19, "enumerate even when none attackable");
    f.unchanged();
    f.visible(true);
    check(f.api.CanStart(actor, hash, {}) && !GameCore::City::Commands::RangeAttack{}.Start(manager, {1, invalid}) && f.log == "C" &&
        !GameCore::City::Commands::RangeAttack{}.Start(manager, {1}) && f.log == "C" && f.gameplay.calls == 601,
        "empty target may pass but only emits base report");
}

void district_strength() {
    Fixture f;
    auto& site = f.source;
    auto& city = f.town;
    auto& unit = f.warrior;
    auto& moves = f.moves;
    moves.domain = 2;
    f.grants.State(0).max_melee = 24;
    f.grants.State(63).max_melee = 8;
    city.identity.original_owner = 63;
    std::vector<const Simulation::Movement::Unit*> occupants{&moves};
    f.placement.occupants = [&](PlotCoord pos, Int layer) -> Simulation::Movement::Occupants {
        check(pos == center && !layer, "garrison query on district layer zero");
        return occupants;
    };
    f.placement.delayed_death = [&](auto&) { return unit.health.delayed_death; };
    Int walls[7]{0, 0, 0, 0, 0, 0, 3}, bonuses[]{2, 4};
    DistrictStrength strength{f.grants, f.placement, walls, bonuses};
    site.strength = &strength;
    check(site.GetGarrisonedUnit() == &unit && site.HasGarrisonedUnit(), "live district garrison");
    auto detached = moves;
    occupants.front() = &detached;
    check(!site.GetGarrisonedUnit(), "an unregistered movement record cannot resolve by owner alone");
    occupants.front() = &moves;
    site.complete = false;
    check(!site.GetGarrisonedUnit() && !site.HasGarrisonedUnit(), "unfinished district");
    site.complete = site.internal_only = true;
    check(!site.HasGarrisonedUnit() && !site.GetGarrisonedUnit(), "internal-only district");
    site.internal_only = false;
    unit.health.delayed_death = true;
    check(!site.HasGarrisonedUnit(), "dying defender");
    unit.health.delayed_death = false;
    check(site.GetBaseDefenseStrength() == 14 * 256, "trained maximum minus militia");
    f.defenses.free_cities = true;
    check(site.GetBaseDefenseStrength() == -2 * 256, "free city uses original owner with no floor");
    f.defenses.free_cities = false;
    f.state.hit_points.reset();
    check(!site.GetBaseDefenseStrength() && !site.GetBaseDefenseStrengthModifiers(false),
          "hit points definition required");
    f.state.hit_points = 0;
    check(!site.GetDefenseStrength(false), "positive definition required");
    f.state.hit_points = 200;
    unit.health.damage = 25;
    unit.health.no_reduction_for_damage = true;
    city.EditCombat().ChangeOuterDefenseStrengthModifier(-1);
    city.EditCombat().ChangeInnerDefenseStrengthModifier(1);
    strength.most_tokens = [](Int owner) { check(!owner, "city influence owner"); return 3; };
    PlotYield::DistrictState one{0, true}, two{1, true, true};
    DistrictWork first{one, 2}, second{two, 3};
    GameCore::Player::Districts player{{}, {}};
    GameCore::City::Districts districts{player, f.tiles, {&first, &second}};
    city.queue.effects.districts = &districts;
    city.districts.Initialize(city, f.cities);
    city.districts.ids = {4, 7, 8};
    player.districts = {{4, &first}, {8, &second}};
    check(site.GetBaseDefenseStrengthModifiers(false) == 11 * 256 + 128 &&
          site.GetDefenseStrength(false) == 25 * 256 + 128 && site.GetDefenseStrength(true) == 22 * 256,
          "wounded garrison, walls, intact districts, envoys, inner bonus");
    moves.domain = 1;
    check(site.HasGarrisonedUnit() && site.GetDefenseStrength(false) == 22 * 256,
          "air excluded only from strength substitution");
    f.state.outer_damage = 100;
    one.complete = false;
    two.pillaged = false;
    strength.most_tokens = {};
    check(site.GetDefenseStrength(false) == 19 * 256, "depleted walls, live district state");
    moves.domain = 2;
    unit.health.combat = 10;
    check(site.GetDefenseStrength(false) == 19 * 256, "weaker defender does not replace militia");

    GameEffects::CombatProposals proposals;
    Combat::MeleeContext context;
    context.type = Combat::CombatType::ranged;
    context.proposals = &proposals;
    unit.health.damage = 0;
    unit.health.ChangeVersusBarbarian(2);
    site.barbarian = true;
    context.plot_defense = 3;
    context.bonus = [](Combat::Bonus kind, const auto&, const auto& opponent, auto, bool attack) {
        check(!attack && !opponent.owner && kind != Combat::Bonus::city, "district attack query");
        return kind == Combat::Bonus::territory ? 256 : 0;
    };
    proposals.proposed = [&](auto, auto& proposal) {
        check(proposal.plot == f.field.GetPlot(target), "district attack proposal plot");
        proposal.attack = 3;
        proposal.defense = 4;
    };
    check(Combat::GetDefenseStrengthModifier(unit.health, site, f.field.GetPlot(target), context) == 10 * 256 &&
          proposals.GetCollection().empty(), "unit defense against district proposal");
    const auto id = proposals.ProposeCombat({0, unit.health, f.field.GetPlot(target), context.type});
    CityRangeAttack::Modifiers mods{context};
    mods.terrain.proposal_id = id;
    mods.attacker_owner = 0;
    mods.attacker_barbarian = true;
    check(Manager::GetDefenseStrengthModifier(unit, mods) == 10 * 256 &&
          Manager::GetAttackStrengthModifier(site, mods) == -7 * 256, "city attack uses both proposal fields");
    proposals.ForgetCombat(id);
}

void damage() {
    Fixture f;
    auto& m = f.attacks;
    auto& u = f.warrior;
    auto& a = f.source;
    CityRangeAttack::Modifiers mods;
    mods.proposed_attack = 2;
    a.garrison = &u;
    u.health.reduction_percent = 50;
    f.town.turn.combat.ranged_modifier = 4;
    f.state.outer_damage = 50;
    check(m.GetDistrictStrengthReductionForDamage(50, 50) == 640 &&
        m.GetAttackStrengthModifier(a, mods) == 896 && a.Strength() == 7 * 256, "wounded and garrison");
    u.health.damage = 50;
    u.health.major = true;
    u.health.fuel_reduction = 2;
    u.health.no_reduction_for_damage = true;
    f.warrior.operations.fortify_turns = 2;
    mods.terrain.plot_defense = 3;
    mods.terrain.river_crossing = true;
    mods.proposed_defense = -1;
    check(m.GetDefenseStrengthModifier(u, mods) == 896, "fuel, terrain, fortification, no river");
    u.health.embarked = true;
    check(m.GetDefenseStrengthModifier(u, mods) == -1152, "embarked only penalties");
    check(m.CalculateDamage(20 * 256, 20 * 256, nullptr) == 30 &&
        m.CalculateDamage(1, 0, nullptr) == 100 && m.CalculateDamage(0, 1, nullptr) == 1,
        "district damage bypasses unit civilian shortcut");
    check(m.CalculateExperienceEarned(nullptr) == 0 && m.CalculateExperienceEarned(&u) == 2,
        "district XP rule");
    f.xp.general_q8 = 512;
    f.xp.level = 4;
    check(m.CalculateExperienceEarned(&u) == 2, "fixed district XP ignores level and modifier");
    f.xp.at_threshold = true;
    check(m.CalculateExperienceEarned(&u) == 0, "XP gate");
    f.xp.at_threshold = false;
    u.health.combat = 0;
    check(m.CalculateExperienceEarned(&u) == 0, "noncombat XP gate");
}

void results() {
    Fixture f;
    auto& m = f.attacks;
    auto& u = f.warrior;
    Results r{&f.source, &u, target, ranged, district_vs_unit};
    f.game.players[0].era = 1;
    f.game.players[63].era = 2;
    check(m.GenerateRangedDistrictVsUnitCombatResults(r, true) && r.defender.damage_to == 14 &&
        r.defender.final_damage_to == 14 && !r.attacker.damage_to && !r.advances && !r.retaliates &&
        r.garrison_hp == 200 && r.outer_hp == r.unit_hp && r.unit_hp == 100 && r.experience == 2 &&
        r.attacker_era == 1 && r.defender_era == 2 && f.log == "PF" && f.gameplay.calls == 601,
        "average result, member state and proposal order");
    check(!m.GenerateRangedCombatResults(nullptr, true) && m.GenerateRangedCombatResults(&r, true) &&
        !m.GenerateCombatResults(nullptr, false) && !m.GenerateCombatResults(ranged, nullptr, &u, r) &&
        !m.GenerateCombatResults(ranged, &f.source, nullptr, r), "dispatcher guards");
    u.health.damage = 95;
    m.retreat = [](auto&) { return center; };
    check(m.GenerateCombatResults(&r, true) && r.retreat_when_killed && r.defender.damage_to == 4 &&
        r.defender.final_damage_to == 99, "valid retreat leaves one hit point");
    m.retreat = [](auto&) { return invalid; };
    check(m.GenerateCombatResults(ranged, &f.source, &u, r) && r.retreat_when_killed &&
        r.defender.final_damage_to >= 100 && r.location == target && f.gameplay.calls == 602,
        "failed retreat retains lethal damage");
    m.creates_relic = [](auto&) { return true; };
    m.ResolveRangedDistrictVsUnitCombat(r);
    check(u.health.delayed_death && u.health.damage == 100 && !f.xp.points &&
        f.steps == std::vector{Step::relic, Step::killed,
            Step::death_notification, Step::district_event}, "lethal resolution order");
}

void generation_controls() {
    Fixture f;
    auto& m = f.attacks;
    auto& u = f.warrior;
    Results r{&f.source, &u, center, UINT32_MAX, district_vs_unit};
    m.SetCombatTypeFromMembers(nullptr);
    check(m.GetCombatType(nullptr, &u) == UINT32_MAX &&
          m.GetCombatType(&f.source, nullptr) == ranged && m.GetCombatTypeFromMembers(r) == ranged,
          "type inference uses district alone");
    f.state.attacks_remaining = 0;
    m.SetCombatTypeFromMembers(&r);
    check(r.type == ranged, "type inference does not consume or check attacks");
    f.source.city.EditCombat().attack_range_modifier = -2;
    check(m.GetCombatType(&f.source, &u) == UINT32_MAX, "no positive range");
    f.source.city.EditCombat().attack_range_modifier = 0;
    f.state.outer_damage = 100;
    check(m.GetCombatTypeFromMembers(r) == UINT32_MAX, "collapsed walls cannot infer ranged");
    f.state.outer_damage = 0;
    f.state.attacks_remaining = 1;

    r.versus = 0xc2f3d823;
    check(!m.GenerateRangedCombatResults(&r, false), "mismatched participants");
    m.ResolveRangedCombat(r);
    f.unchanged();
    r.versus = district_vs_unit;
    r.interceptor.unit = r.anti_air.unit = &u;
    r.interceptor.maximum = r.anti_air.maximum = 100;
    r.ClearSupportMembers();
    check(!r.interceptor.unit && !r.anti_air.unit && r.interceptor.maximum == 100,
          "support clear removes references only");
    r.interceptor.unit = r.anti_air.unit = &u;
    check(!m.GenerateCombatResults(43, &f.source, &u, r, 0x180) && r.location == target &&
          r.type == 43 && r.interceptor.unit == &u && r.anti_air.unit == &u,
          "unknown type still binds participants, bit seven preserves supports");
    f.unchanged();
    check(!m.GenerateCombatResults(43, &f.source, &u, r, 0x100) && !r.interceptor.unit && !r.anti_air.unit,
          "clear ordinary supports before failed generation");
    f.unchanged();
    r.type = UINT32_MAX;
    check(m.GenerateCombatResults(&r, true, false) && r.type == ranged && !r.execution &&
          r.defender.damage_to == 14 && f.gameplay.calls == 601, "average preview infers type");
    check(m.GenerateCombatResults(UINT32_MAX, &f.source, &u, r) && r.execution &&
          r.defender.damage_to == 11 && f.gameplay.seed == 184651763 && f.gameplay.calls == 602,
          "inferred strike uses exactly one draw");

    r.type = 43;
    u.health.damage = 95;
    r.defender.damage_to = 12;
    r.defender.final_damage_to = 107;
    m.retreat = [&](const Unit&) { return center; };
    check(!m.GenerateCombatResults(&r, false) && r.retreat_when_killed &&
          r.defender.damage_to == 4 && r.defender.final_damage_to == 99 &&
          r.attacker_damage_from == -4 && f.gameplay.calls == 602,
          "rejected result still adjusts lethal damage, twice for attribution");
    r.wmd = 3;
    r.type = UINT32_MAX;
    m.generate_icbm = [&](Results& out, GameCore::Random* random, bool execution) {
        return &out == &r && out.type == 0x61c414a2 && !random && !execution;
    };
    check(m.GenerateCombatResults(&r, true, false), "special generator call boundary");
}

void reports() {
    Fixture f;
    f.game.local_observer = 0;
    Results r{&f.source, &f.warrior, center, 43, district_vs_unit};
    r.interceptor.unit = r.anti_air.unit = &f.warrior;
    f.moves.activity = Fortify::sentry;
    f.attacks.ResolveCombat(r);
    check(r.individual_placement && f.steps == std::vector{Step::defender_visibility,
          Step::interceptor_visibility, Step::combat_report, Step::statistics, Step::combat_signal} &&
          f.moves.activity == SkipTurn::awake && f.state.attacks_remaining == 1 && f.gameplay.calls == 601,
          "unknown type reports, wakes sentry and skips damage");
    f.visible(false);
    f.visibility.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, f.field.GetPlotIndex(center), 1);
    r.location = target;
    r.type = 0x61c414a2;
    r.versus = 0xad159255;
    r.unit = nullptr;
    r.ClearSupportMembers();
    f.steps.clear();
    f.attacks.resolve_icbm = [&](const Results& out) {
        check(out.individual_placement && f.steps == std::vector{Step::combat_report},
              "special type includes district visibility before resolution");
        f.log += "R";
    };
    f.attacks.ResolveCombat(r);
    check(f.log.ends_with('R') && f.steps == std::vector{Step::combat_report, Step::statistics,
          Step::combat_signal}, "location-only effects without defender wake");
}

void resolution() {
    Fixture f;
    auto& m = f.attacks;
    auto& u = f.warrior;
    u.health.barbarian = false;
    f.config.game_mode = 0x0c67cee3;
    Results r{&f.source, &u, invalid, ranged, district_vs_unit};
    r.defender.damage_to = 8;
    r.experience = 2;
    u.operations.location = invalid;
    m.ResolveRangedCombat(r);
    f.unchanged();
    u.operations.location = target;
    u.operations.queue.emplace_back(0, 1, SkipTurn::awake, -1);
    u.operations.timer = 9;
    m.ResolveRangedCombat(r);
    check(u.operations.queue.empty() && !u.operations.timer && f.xp.points == 2 && u.health.damage == 8 && !f.state.attacks_remaining &&
        f.steps == std::vector{Step::multiplayer_notification, Step::district_event},
        "fallback location and XP");
    f.state.attacks_remaining = 1;
    f.moves.activity = Fortify::sentry;
    f.steps.clear();
    m.ResolveCombat(r);
    check(f.moves.activity == SkipTurn::awake && f.log == "DDA" && f.steps == std::vector{
        Step::defender_visibility, Step::combat_report,
        Step::multiplayer_notification, Step::district_event,
        Step::statistics, Step::combat_signal}, "post combat and sentry wake");
    f.state.attacks_remaining = 1;
    u.operations.automation = 3;
    f.moves.activity = SkipTurn::sleep;
    f.log.clear();
    check(m.RangedAttackInto(f.source, f.field.GetPlot(target)) && u.operations.automation == -1 && f.log == "PFAD",
        "automated defender wakes before damage");
}

void joint_war() {
    Fixture f;
    auto& m = f.attacks;
    Int plunder = 123, range = 456;
    f.game.lists.majors = {1, 2, 3};
    m.joint_war = [](Int player) { return player == 3 ? JointWar{7, 1} : JointWar{10, 4}; };
    f.config.slots[0].level = Initialization::barbarian;
    check(m.GetJointWarPartners(0, plunder, range).empty() && plunder == 123 && range == 456,
        "no joint war against barbarians");
    f.config.slots[0].level = Initialization::major;
    f.placement.relations.alliance_types.assign(2016, -1);
    check(m.GetJointWarPartners(0, plunder, range) == std::vector<Int>{3} && plunder == 7 && range == 1,
        "last major supplies both values");
    f.placement.relations.alliance_types.assign(2016, 0);
    check(m.GetJointWarExperiencePartners(0, range) == std::vector<Int>({1, 2, 3}) && range == 1,
        "allied partner order");
    const auto add = [&](Int id) -> Unit& {
        auto& owner = f.grants.State(id);
        auto& unit = owner.units.try_emplace(2, Unit{id, 0, 2}).first->second;
        unit.operations.location = center;
        unit.health.combat = owner.movement.units[2].combat = 20;
        return unit;
    };
    auto& u = add(1);
    auto& v = add(3);
    auto& excluded = add(2);
    excluded.operations.location = target;
    bool ready = false;
    GameCore::Unit::Experience xp1{u, u.health, f.promotions, ready, f.notify};
    GameCore::Unit::Experience xp3{v, v.health, f.promotions, f.promotion, f.notify};
    m.experience = [&](Unit& unit) {
        check(unit.owner != 2, "skip original owner");
        return Village::Experience{unit.owner == 1 ? xp1 : xp3};
    };
    m.AwardJointWarExperience(2, 0, target, 2);
    check(xp1.points == 2 && !xp3.points, "one recipient across all partners, first wins tie");
    ready = true;
    m.AwardJointWarExperience(2, 0, target, 2);
    check(xp1.points == 2 && xp3.points == 2, "skip promotion-ready units");
    v.operations.location = {17, 12};
    m.AwardJointWarExperience(2, 0, target, 2);
    check(xp3.points == 2, "outside joint war range");
}

void weariness() {
    Fixture f;
    auto& m = f.attacks;
    auto& u = f.warrior;
    Results r{&f.source, &u, target, ranged, district_vs_unit};
    f.placement.relations.alliance_types.assign(2016, -1);
    f.destination.owner = 1;
    check(!m.IsInAlliedLand(target, nullptr) && !m.IsInAlliedLand(target, &u), "foreign territory");
    f.placement.relations.alliance_types.assign(2016, 0);
    check(m.IsInAlliedLand(target, &u), "allied territory");
    f.destination.owner = 63;
    check(m.IsInAlliedLand(target, &u), "own territory");
    GameCore::Player::Diplomacy a, d;
    Int modifier = 20;
    m.era_warmonger_points = 15;
    m.weariness = [&](Int owner, Int other) {
        check(owner + other == 63, "diplomacy pair");
        return owner == 0 ? Weariness{a, 51, modifier, 5, 0} : Weariness{d, 4, 25, -10, -20};
    };
    f.config.slots[0].level = Initialization::major;
    m.ApplyWarWeariness(r);
    check(!a.weariness[63] && !d.weariness[0], "nonmajor pair");
    f.config.slots[63].level = Initialization::major;
    m.ApplyWarWeariness(r);
    check(a.weariness[63] == 50 && d.weariness[0] == 13, "asymmetric domestic and foreign modifiers");
    f.destination.owner = -1;
    modifier = -90;
    u.health.damage = 100;
    m.ApplyWarWeariness(r);
    check(a.weariness[63] == 50 && d.weariness[0] == 91, "attacker immunity and loss in foreign lands");
    modifier = 0;
    r.unit = nullptr;
    r.versus = 0xad159255;
    r.type = 0x2ca3edd1;
    f.destination.owner = 63;
    m.ApplyWarWeariness(r);
    check(a.weariness[63] == 50 && d.weariness[0] == 91, "melee excludes location targets");
    r.type = 0x61c414a2;
    r.wmd = 7;
    m.ApplyWarWeariness(r);
    check(a.weariness[63] == 298 && d.weariness[0] == 122,
          "district versus location uses plot owner and attacker-only surcharge");
}

void range_notification() {
    Fixture f;
    auto context = f.live.context(f.town);
    const auto commands = f.live.Manager(context);
    const CityDecision cities[]{{10, false, false}, {actor.GetID(), false, false, -1, &commands}};
    PlayerDecisions player{.player = 0, .cities = cities, .command_definitions = &f.cache.definitions};
    GameCore::Reporting::Notification::Instance notice;
    GameCore::Reporting::Notification::CityRangeAttack::Initialize(notice);
    check(notice.type == 0xb9985c59 && notice.count == 0 && notice.check_expiry_on_add &&
          notice.can_user_dismiss && !notice.blocking && !notice.expire_delta, "range overrides");
    check(player.GetFirstRangedAttackCityID() == actor.GetID() && !GameCore::Reporting::Notification::CityRangeAttack::IsExpired(player) &&
          !GameCore::Reporting::Notification::CityRangeAttack::IsValidForPhase(player), "first ready center, separate phase");
    auto other = notice;
    ++other.count;
    check(notice.IsDuplicate(notice) && !notice.IsDuplicate(other), "range count in duplicate key");
    player.strategic_commands = true;
    check(notice.IsValidForPhase(player) && notice.IsNeeded(player), "strategic range eligibility");
    player.player = -1;
    check(notice.IsExpired(player), "no player");
    player.player = 0;
    f.visible(false);
    check(player.GetFirstRangedAttackCityID() == UINT32_MAX && !notice.IsNeeded(player), "lost target");
    f.unchanged();
}

void archived_strike() {
    Fixture f;
    check(f.api.CanStart(actor, hash, args) && f.source.GetAttackRange() == 2, "archived admission");
    f.api.Request(actor, hash, args);
    std::stringstream wire;
    MessageStream::Write(wire, GameCore::Messages::CityCommand::type);
    f.sent.PutInBufferBody(wire);
    Hash digest = 2166136261u;
    for (unsigned char b : wire.str()) digest = (digest ^ b) * 16777619u;
    check(wire.str().size() == 36 && digest == 0xba1130f3, "archived command fingerprint");
    Hash type;
    MessageStream::Read(wire, type);
    GameCore::Messages::CityCommand msg;
    msg.SetFromBufferBody(wire, f.live.handlers);
    check(type == GameCore::Messages::CityCommand::type && wire.peek() == EOF, "complete message");
    f.unchanged();
    msg.Execute(f.live);
    check(f.log == "PFDCBB" && !f.state.attacks_remaining && f.warrior.health.damage == 11 &&
        !f.xp.points && f.gameplay.seed == 184651763 && f.gameplay.calls == 602 &&
        !f.gameplay.resets && !f.gameplay.locks && f.gameplay.sync, "archived strike fields and RNG");
    msg.Execute(f.live);
    check(!f.api.CanStart(actor, hash, args) && f.log == "PFDCBB" && f.gameplay.calls == 602 &&
        f.warrior.health.damage == 11, "repeat request refused");
    f.town.turn.combat.Restore(f.defenses, f.town.buildings);
    check(f.api.CanStart(district_id, hash, args), "activation restores the same district");
}

} // namespace

int main() {
    try {
        parameters();
        defenders();
        admission();
        district_strength();
        damage();
        results();
        generation_controls();
        reports();
        resolution();
        joint_war();
        weariness();
        range_notification();
        archived_strike();
        simple_city_tree();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
