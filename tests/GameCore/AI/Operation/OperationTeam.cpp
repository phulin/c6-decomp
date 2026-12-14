#include "GameCore/AI/Operation/OperationTeam.hpp"

// XP2 test 0x214f360 OperationTeam::GetOpPosition
// XP2 test 0x214f370 OperationTeam::begin
// XP2 test 0x214f380 OperationTeam::end
// XP2 test 0x215cd50 OperationTeam::toString
// XP2 test 0x215d910 OperationTeam::MatchUnitsForFormation
// XP2 test 0x215dde0 OperationTeam::DoesUnitNeedFormation
// XP2 test 0x215ef50 OperationTeam::ChooseForRecruiting
// XP2 test 0x215f340 OperationTeam::RecruitToMinimums
// XP2 test 0x215fa40 OperationTeam::RecruitToStrength
// XP2 test 0x21602d0 OperationTeam::RemoveUnit
// XP2 test 0x2160330 OperationTeam::LogStatus
// XP2 test 0x2161310 OperationTeam::AddUnitList
// XP2 test 0x2161360 OperationTeam::GetUnitList
// XP2 test 0x2161390 OperationTeam::GetUnitList
// XP2 test 0x21613c0 OperationTeam::GetUnitListLocation
// XP2 test 0x21613f0 OperationTeam::GetUnitListLocation
// XP2 test 0x26d7660 OperationTeam::begin
// XP2 test 0x26d7670 OperationTeam::end
// XP2 test 0x26d8160 OperationTeam::AddEndangeredUnit
// XP2 test 0x26f4aa0 OperationTeam::GetEndangeredMembers
// XP2 test 0x2702c40 OperationTeam::HasUnitList
// XP2 test 0x2702cb0 OperationTeam::HasUnitListLocation

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include <source_location>

namespace {
using namespace GameCore::AI;
using namespace GameCore::AI::Operation;
using GameCore::PlayerTypes;
using GameCore::UnitTypes;
constexpr PlayerTypes noEnemy{-1};

void check(bool ok, std::source_location at = std::source_location::current()) {
    if (!ok) throw std::runtime_error("operation team check failed at " + std::to_string(at.line()));
}

struct Definitions {
    Simulation::Test::DefinitionContext context;
    unsigned melee, ranged, priority;
    Definitions() {
        using namespace GameCore::Definition;
        auto& repo = *(context.context.m_pkDefinitions = std::make_unique<Repository>());
        auto& types = const_cast<UnitAiTypeCollection&>(repo.GetUnitAiTypeDefinitions());
        auto& infos = const_cast<UnitAiInfoCollection&>(repo.GetUnitAiInfoDefinitions());
        auto& units = const_cast<UnitCollection&>(repo.GetUnitDefinitions());
        auto tag = [&](const char* name, bool preferred) {
            auto type = std::make_unique<UnitAiType>();
            type->SetCollectionIndex(types.size());
            type->SetAiType(name);
            type->SetIsPriority(preferred);
            auto info = std::make_unique<UnitAiInfo>();
            info->SetAiType(name);
            info->SetUnitAiTypeReference(type.get());
            const unsigned hash = type->GetAiTypeHash();
            types.push_back(std::move(type));
            infos.push_back(std::move(info));
            return hash;
        };
        melee = tag("UNITAI_COMBAT", false);
        ranged = tag("UNITAI_RANGED", false);
        priority = tag("UNITAI_SIEGE", true);
        auto unit = [&](const char* name, std::initializer_list<unsigned> tags) {
            auto row = std::make_unique<Unit>();
            row->SetUnitType(name);
            row->SetCollectionIndex(units.size());
            UnitAiInfoReferenceCollection refs;
            for (auto index : tags) refs.push_back(infos.At(index));
            row->SetAiInfoCollection(std::move(refs));
            units.push_back(std::move(row));
        };
        unit("UNIT_WARRIOR", {0});
        unit("UNIT_ARCHER", {1});
        unit("UNIT_CATAPULT", {1, 2});
        infos.push_back(std::make_unique<UnitAiInfo>());
        unit("UNIT_PARTIALLY_RESOLVED", {99, 3, 1});
    }
};

void Selection(UnitProduction& production, const Definitions& defs) {
    using GameCore::UnitAITypes;
    check(!production.HasUnitAiType(UnitTypes{-1}, UnitAITypes{1}));
    check(!production.HasUnitAiType(UnitTypes{1}, UnitAITypes{-1}));
    check(!production.HasUnitAiType(UnitTypes{99}, UnitAITypes{1}));
    check(!production.HasUnitAiType(UnitTypes{3}, UnitAITypes{0}));
    check(production.HasUnitAiType(UnitTypes{3}, UnitAITypes{1}));
    auto& rows = production.m_offenseUnits;
    check(rows.empty());
    rows.resize(3);
    for (int i = 0; i < 3; ++i) {
        auto& row = rows[i];
        check(row.UnitType == UnitTypes{-1} && int(row.MaintenainceResource) == -1);
        check(!row.NumInUse && !row.IsObsolete && row.EfficiencyAgainstPlayer.empty());
        row.UnitType = UnitTypes{i};
        row.CanBuild = true;
        row.MaxDamage = 100;
        row.IsRanged = i != 0;
        row.IsNaval = row.HasZoneOfControl = row.CivUnique = row.ExcludeFromEfficiencyCalculation = false;
        row.Speed = row.Range = row.Defense = 0;
        row.MainCombatStrength = 10 + i;
        row.EfficiencyAgainstEveryone = 8 - i;
        row.EfficiencyAgainstAllEnemies = 9 - i;
        row.EfficiencyAgainstPlayer.resize(1);
        row.EfficiencyAgainstPlayer[0] = i;
    }
    auto copy = rows.front();
    copy = rows.back();
    copy.EfficiencyAgainstPlayer.at(0) = 99;
    check(rows.back().EfficiencyAgainstPlayer[0].AsInt() == 2);
    auto moved = std::move(copy);
    copy = std::move(moved);
    check(copy.EfficiencyAgainstPlayer[0].AsInt() == 99);
    check(production.HasUnitTagHashes(UnitTypes{2}, {defs.ranged}, {}));
    check(!production.HasUnitTagHashes(UnitTypes{2}, {defs.ranged}, {defs.priority}));
    check(production.GetBestUnitWith({defs.melee, defs.ranged}, {}, noEnemy) == UnitTypes{0});
    check(production.GetBestUnitWith({defs.priority, defs.melee}, {}, noEnemy) == UnitTypes{2});
    check(production.GetBestUnitWith({defs.ranged, defs.priority}, {}, noEnemy) == UnitTypes{1});
    check(production.GetBestUnitWith({defs.ranged}, {defs.priority}, noEnemy) == UnitTypes{1});
    check(production.GetBestUnitWith({0xdeadbeef}, {}, noEnemy) == UnitTypes{-1});
    rows[1].IsObsolete = true;
    rows[2].CanBuild = false;
    check(production.GetBestUnitWith({defs.ranged}, {}, noEnemy) == UnitTypes{-1});
    check(!production.HasUnitTagHashes(UnitTypes{1}, {defs.ranged}, {}));
    rows[1].IsObsolete = false;
    rows[2].CanBuild = true;
    rows[2].EfficiencyAgainstEveryone = 12;
    check(production.GetBestUnitWith({defs.ranged}, {}, PlayerTypes{0}) == UnitTypes{2});
    check(production.GetBestUnitWith({defs.ranged}, {}, noEnemy) == UnitTypes{1});
    check(rows[0].UnitType == UnitTypes{0} && rows[2].UnitType == UnitTypes{2});
}

void Tick(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player,
          const Definitions& defs) {
    auto list = std::make_unique<TargetList>();
    AiTarget observed;
    list->push_back(observed);
    check(list->size() == 1 && !player.GetTargets().GetTargetList().size());
    list.reset();
    OperationTeam team;
    check(team.UpdateUnits(7, {}, nullptr, true, true) == 0);
    check(team.FindBattleLinesAgainst(noEnemy, "") == 0);
    team.UpdateMovePoints();

    TeamDefinition def;
    auto& req = def.Requirements.emplace_back();
    req.UnitTagHash = int(defs.ranged);
    req.MinUnits = req.MaxUnits = 1;
    team.Initialize(&player, def);
    team.SetTargetPoint({7, 4});
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == Simulation::PlotCoord{7, 4});
    check(team.UpdateUnits(7, {}, nullptr, true, true) == 0 && !team.MeetsMinimumRequirements());
    check(team.GetNeededUnit() == UnitTypes{1});
    auto& roster = *player.EditUnits();
    auto& unit = roster.units.try_emplace(0x10003, 0, 1, 0x10003).first->second;
    unit.health.combat = 15;
    unit.health.damage = 29;
    unit.operations.location = {5, 4};
    unit.controller = 7;
    world.grants.types.resize(3);
    world.grants.types[1].ranged = 30;
    auto& other = roster.units.try_emplace(4, 0, 0, 4).first->second;
    other.controller = 8;
    auto& dying = roster.units.try_emplace(5, 0, 0, 5).first->second;
    dying.operations.delayed_death = true;
    dying.controller = 7;
    // XP2 slot lookup resolves a different generation. It retains both IDs.
    team.m_teamMembers = {0x20003, 4, 5};
    team.AssignToTeam(&unit);
    check(team.UpdateUnits(7, {}, nullptr, true, true) == 56);
    check(team.m_teamMembers == GameCore::IdList{0x20003, unit.id});
    team.m_teamMembers = {9, 4, 5};
    team.AssignToTeam(&unit);
    check(team.UpdateUnits(7, {}, nullptr, true, false) == 28);
    check(team.m_teamMembers == GameCore::IdList{unit.id} && team.GetNewUnits() == team.m_teamMembers);
    check(team.m_perRequirement == std::vector{1} && team.MeetsMinimumRequirements());
    check(team.IsFullStrengfth(nullptr, true) && team.GetNeededUnit() == UnitTypes{-1});
    req.MinUnits = -1;
    req.MinPercentage = .5f;
    req.UnitTagHash = int(defs.melee);
    req.MaxUnits = -1;
    check(team.UpdateUnits(UINT32_MAX, {}, nullptr, true, true) == 28);
    check(team.GetNewUnits().size() == 1 && team.MeetsMinimumRequirements() && team.GetNeededUnit() == UnitTypes{0});
    req.UnitRequirementHash = int(defs.priority);
    req.MinUnits = 2;
    team.UpdateUnits(7, {}, nullptr, true, true);
    check(team.MeetsMinimumRequirements() && team.GetNewUnits().empty() && team.GetNeededUnit() == UnitTypes{-1});
    req.UnitRequirementHash = -1;
    req.UnitTagHash = int(defs.ranged);
    req.MinUnits = 1;
    def.StrengthAdvantage = .5f;
    def.OngoingStrengthAdvantage = 1;
    roster.max_melee = 20;
    team.UpdateUnits(7, {18 * 256}, nullptr, true, false);
    check(team.IsReady(&player, false) && !team.IsFullStrengfth(nullptr, false));
    check(player.GetMilitaryAI().GetOperationAdvantage({-1280}, nullptr, {3456}).raw == -3456);
    team.SetRallyPoint({2, 4});
    def.SafeRallyPoint = true;
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == Simulation::PlotCoord{2, 4});
    auto& candidate = world.yields.plots.at(world.map.GetPlotIndex(unit.GetLocation()));
    candidate.owner = 0;
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == unit.GetLocation());
    world.grants.types[1].domain = 0;
    world.yields.plots.at(world.map.GetPlotIndex({8, 4})).terrain = 15;
    team.UpdateMovePoints();
    check(team.m_opPositions[0] == Simulation::PlotCoord{8, 4});
    team.m_endangeredMembers = {4};
    team.m_teamTargets.emplace_back();
    team.m_hasEnemiesNear = true;
    check(team.FindBattleLinesAgainst(noEnemy, "Raid") == 0 && !team.HasEnemiesInArea());
    check(team.m_endangeredMembers.empty() && team.m_teamTargets.empty() && !team.GetStrengthAdvantage());
    check(team.m_opPositions[3] == unit.GetLocation() && team.m_opPositions[5] == team.m_opPositions[1]);

    GameCore::AI::Control::Manager control;
    player.ai_control = &control;
    Simulation::NpcUnit view;
    view.controller = unit.controller;
    view.record = &unit;
    control.units.push_back(&view);
    Operation::Operation operation;
    operation.m_player = &player;
    operation.m_treeControlId = unit.controller;
    operation.m_opDefinition.Teams.push_back(def);
    operation.InitializeTeamDefs();
    operation.SetTargetAndRallyPoints({7, 4}, {2, 4});
    operation.UpdateUnits(true, true);
    check(operation.m_opStrength == 28 && !operation.m_currentCombatStrength);
    check(operation.m_teams.front().GetNewUnits() == GameCore::IdList{unit.id});
    operation.UpdateUnits(true, true);
    check(operation.m_teams.front().GetNewUnits().empty());

    roster.movement.units[unit.id].formation = 23;
    roster.movement.formations[23].members = {unit.id};
    req.ReconsiderUntilReady = true;
    check(team.UpdateUnits(7, {}, nullptr, false, false) == 28);
    check(unit.controller == UINT32_MAX && view.controller == UINT32_MAX && !team.MeetsMinimumRequirements());
    check(!team.UpdateUnits(7, {}, nullptr, false, false) && team.size() == 0);
    check(!team.FindBattleLinesAgainst(noEnemy, "Raid"));
    player.ai_control = nullptr;
}

void Reachability(Planning::Instance& planner, Simulation::Test::ConstructionFixture& world,
                  GameCore::Unit::Instance& unit, std::vector<Simulation::Movement::Plot>& plots) {
    Targets targets;
    auto& actor = world.grants.players.at(unit.GetOwner()).movement.units.at(unit.GetID());
    actor.base_moves = 2;
    unit.range = 0;
    planner.Initialize(&unit, targets, 2);
    planner.Reinitialize(targets, 1);
    check(!planner.size() && planner.begin() == planner.end());
    auto& blocked = plots.at(world.map.GetPlotIndex({6, 4}));
    blocked.impassable = true;
    planner.Execute();
    check(!planner.CanReach({6, 4}, 2, false, 0, nullptr));
    check(planner.CanReach({8, 4}, 2, false, 0, nullptr));
    check(!planner.CanReach({8, 4}, 1, false, 0, nullptr));
    unsigned turns = 77;
    FixedPointT<8> left{91};
    check(!planner.TurnsTo({6, 4}, turns, left) && turns == 77 && left.raw == 91);
    blocked.impassable = false;
    blocked.terrain_cost = 2;
    planner.Reinitialize(targets, 0);
    planner.Execute();
    check(planner.TurnsTo({6, 4}, turns, left) && turns == 1 && !left.raw);
    blocked.terrain_cost = 1;
    planner.Reinitialize(targets, 0);
    planner.Execute();
    check(planner.TurnsTo({6, 4}, turns, left) && turns == 1 && left.raw == 256);
    check(planner.begin()->ReachablePosition == unit.GetLocation() && planner.end() - planner.begin() == 61);

    planner.Reinitialize(targets, 1);
    unit.operations.delayed_death = true;
    planner.Execute();
    unit.operations.delayed_death = false;
    actor.domain = 1;
    planner.Execute();
    actor.domain = 2;
    const auto link = std::exchange(actor.formation, std::nullopt);
    planner.Execute();
    actor.formation = link;
    check(!planner.size());
    planner.AddReachablePosition({6, 4}, unit.GetLocation(), 1, {256}, true);
    planner.AddReachablePosition(Simulation::PlotCoord::Default(), unit.GetLocation(), 1, {256}, false);
    check(!planner.size());
    auto add = [&](Simulation::PlotCoord p, unsigned turn, int raw) {
        planner.AddReachablePosition(p, unit.GetLocation(), turn, {raw}, false);
    };
    add({7, 4}, 2, 100);
    add({7, 4}, 1, 1);
    add({7, 4}, 2, 300);
    add({7, 4}, 1, -1);
    check(planner.size() == 1 && planner.TurnsTo({7, 4}, turns, left) && turns == 1 && left.raw == 1);
    add({7, 4}, 1, 7);
    check(planner.TurnsTo({7, 4}, turns, left) && turns == 1 && left.raw == 7);
    add({8, 4}, 1, 1);
    add({5, 4}, 1, 0);
    auto output = Simulation::PlotCoord::Default();
    check(!planner.CanReach({6, 4}, 1, true, 1, &output) && !output.IsValid());
    check(planner.CanReach({6, 4}, 1, false, 1, &output) && output == unit.GetLocation());
    check(planner.CanReach({6, 4}, 1, true, 2, &output) && output == Simulation::PlotCoord{8, 4});
    check(planner.CanReach({7, 4}, 1, true, 0, &output) && output == Simulation::PlotCoord{7, 4});
    auto& grid = world.grants.occupants;
    check(grid.RemoveUnit({actor.owner, 4}, {7, 4}, 3) == 3);
    grid.AddUnit({actor.owner, 4}, {7, 4}, 4, world.map);
    check(planner.CanReach({6, 4}, 1, true, 1, &output) && output == Simulation::PlotCoord{7, 4});

    planner.Reinitialize(targets, 1);
    for (unsigned i = 0; i < 61; ++i) add(world.map.GetPlotXY(i), 2, 7);
    add(world.map.GetPlotXY(0), 1, 256);
    add(world.map.GetPlotXY(61), 1, 256);
    check(planner.size() == 61 && planner.TurnsTo(world.map.GetPlotXY(0), turns, left) && turns == 2);
    check(!planner.TurnsTo(world.map.GetPlotXY(61), turns, left));

    AiTarget near;
    near.Location = {9, 4};
    near.TargetType = AiTargetType{0};
    auto far = near;
    far.Location = {10, 4};
    auto& list = const_cast<TargetList&>(targets.GetTargetList());
    list.push_back(far);
    list.push_back(near);
    check(targets.begin()->Location == far.Location && targets.end() - targets.begin() == 2);
    planner.Reinitialize(targets, 1);
    check(planner.GetPotentialTargets().size() == 1 && !planner.size());
    unit.range = 1;
    planner.Reinitialize(targets, 1);
    check(planner.GetPotentialTargets().size() == 2);
}

void OperationNodes(Simulation::Test::ConstructionFixture& world, GameCore::Player::Instance& player) {
    namespace BT = GameCore::AI::BehaviorTree;
    using enum BT::ACTION_STATE;
    using enum BT::DataTypes;
    using enum BT::NODE_TYPE;
    using enum BT::NODE_SHAPE;
    static_assert(sizeof(BT::OperationChangeTargetData) == 0x58);
    static_assert(sizeof(Planning::Instance::MoveInformation) == 0x10);
    GameCore::Definition::TargetTypeCollection types;
    auto row = std::make_unique<GameCore::Definition::TargetType>();
    row->SetTargetType("TARGET_SCRIPT_SUPPLIED");
    row->SetCollectionIndex(0);
    types.push_back(std::move(row));
    player.external_targets->targetTypes = &types;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    Control::Manager control;
    player.ai_control = &control;
    BT::Manager manager;
    manager.Initialize(&player);
    player.behavior_trees = &manager;
    BT::BehaviorTree::InitializeUpdateFunctions();
    BT::BehaviorTree tree;
    tree.Initialize(1, manager, false);
    tree.MakeTemporary();
    world.gameplay.Initialize(321);
    auto& def = tree.m_definitions.front();
    def = {NS_DECISION, NT_OPERATION_IS_READY, {}};
    auto ready = [&] { return BT::OperationIsReadyNode::Update(def.Data, BT_DEFERRED, true, player, tree); };
    check(ready() == BT_ERROR);
    BT::OperationIsReadyNode::Execute(def.Data, tree, manager, player);
    auto& op = player.GetMilitaryAI().install(0x10009, player);
    tree.AssignOperation(&op);
    check(op.MeetsMinimumRequirements() && ready() == BT_SUCCESS);
    op.m_teams = std::vector<OperationTeam>(2);
    op.m_teams[0].m_isReady = true;
    check(ready() == BT_FAILURE);
    op.m_forceReady = true;
    check(tree.Update(tree.m_requestPriority) && tree.GetActionState() == BT_SUCCESS && tree.m_actionsTaken);
    BT::OperationIsReadyNode::Execute(def.Data, tree, manager, player);
    check(op.m_forceReady && !op.m_teams[1].m_isReady);
    tree.Reset(tree.m_requestPriority, true);

    def = {NS_LEAF, NT_OPERATION_CHANGE_TARGET, {BT::OperationChangeTargetData{}}};
    auto& state = def.Data.get<BT::OperationChangeTargetData>();
    auto bind = [&]<class T>(BT::SharedData<T>& handle, BT::DataTypes kind, BT::StoredValue<T> value) {
        auto* list = manager.EditBlackboard().GetList<T>(kind);
        handle.Initialize(list, int(kind), list->emplace(value));
    };
    auto update = [&] { return BT::OperationChangeTarget::Update(def.Data, player, tree); };
    state.Fighting = state.SwapTarget = true;
    check(!op.HasBackupTarget() && update() == BT_FAILURE && !state.Fighting && !state.SwapTarget);
    op.m_backupTarget.Location = {7, 4};
    op.m_backupTarget.TargetType = AiTargetType{0};
    check(!op.HasBackupTarget() && update() == BT_FAILURE);
    op.m_backupTarget.TargetType = AiTargetType{-1};
    check(op.HasBackupTarget() && update() == BT_SUCCESS && state.SwapTarget);
    check(op.GetTargetPoint() == Simulation::PlotCoord{7, 4});
    op.m_target.TargetType = op.m_backupTarget.TargetType = AiTargetType{0};
    op.m_backupTarget.Location = {6, 3};
    bind(state.FailOnInvalid, BOOL_DATA, true);
    check(!op.MeetsMinimumRequirements() && update() == BT_FAILURE && !state.SwapTarget);
    bind(state.AlwaysSwap, BOOL_DATA, true);
    check(tree.Update(tree.m_requestPriority) && tree.GetActionState() == BT_SUCCESS && state.SwapTarget);
    check(op.GetTargetPoint() == Simulation::PlotCoord{6, 3});
    op.m_backupTarget.Location = {8, 5};
    BT::OperationChangeTarget::Execute(def.Data, tree, manager, player);
    check(op.GetTargetPoint() == Simulation::PlotCoord{6, 3} && state.SwapTarget);
    op.m_backupTarget.Location.SetInvalid();
    op.m_teams[0].m_isAtMinimums = true;
    check(!op.MeetsMinimumRequirements());
    op.m_teams[1].m_isAtMinimums = true;
    check(op.MeetsMinimumRequirements() && update() == BT_SUCCESS && !state.SwapTarget);
    player.EditUnits()->max_melee = 20;
    op.m_targetStrength = 50;
    op.m_opStrength = 29;
    check(update() == BT_FAILURE);
    op.m_opStrength = 30;
    check(update() == BT_SUCCESS);
    bind(state.StrengthForFailure, FIXED_POINT_DATA, FixedPointT<8>{-1});
    op.m_opStrength = 48;
    check(update() == BT_FAILURE);
    op.m_opStrength = 49;
    check(update() == BT_SUCCESS);
    bind(state.StrengthWithBackup, FIXED_POINT_DATA, FixedPointT<8>{128});
    op.m_backupTarget.Location = {8, 5};
    op.m_opStrength = 60;
    manager.EditBlackboard().GetList<bool>(BOOL_DATA)->at(state.AlwaysSwap.Index()) = false;
    check(update() == BT_SUCCESS && !state.SwapTarget);
    op.m_opStrength = 59;
    check(update() == BT_SUCCESS && state.SwapTarget && op.GetTargetPoint() == Simulation::PlotCoord{8, 5});

    bind(state.RequiredAiTag, STRING_DATA, "UNITAI_UNKNOWN");
    op.m_teams[0].m_teamMembers = {9999, 4};
    check(update() == BT_FAILURE && !state.SwapTarget);
    manager.EditBlackboard().GetList<std::string>(STRING_DATA)->at(state.RequiredAiTag.Index()) = "UNITAI_RANGED";
    check(update() == BT_FAILURE);
    auto& unit = player.EditUnits()->units.at(0x10003);
    check(!unit.GetAiPlanner());
    check(&std::as_const(player).GetGrandStrategicAI().GetUnitProduction() ==
          &player.GetGrandStrategicAI().GetUnitProduction());
    op.m_teams[1].m_teamMembers = {unit.id};
    op.m_backupTarget.Location.SetInvalid();
    check(update() == BT_SUCCESS);
    op.m_opStrength = 0;
    check(update() == BT_FAILURE);
    {
        Planning::Instance planner;
        planner.Execute();
        check(!planner.GetUnit() && !planner.HasPotentialKill() && planner.GetsCombatInfo() && !planner.size());
        Planning::Instance::MoveInformation move;
        check(!move.ReachablePosition.IsValid() && !move.MovesRemaining.raw);
        unit.SetAiPlanner(&planner);
        check(unit.GetAiPlanner() == &planner && update() == BT_FAILURE);
        auto& roster = world.grants.players.at(unit.GetOwner());
        auto& movement = roster.movement;
        auto& actor = movement.units.at(unit.GetID());
        actor.owner = unit.GetOwner();
        actor.type = unit.GetType();
        actor.layer = 3;
        actor.domain = 2;
        actor.base_moves = world.map.GetPlotDistance(unit.GetLocation(), op.GetTargetPoint());
        auto& group = movement.formations.at(*actor.formation);
        group.owner = actor.owner;
        group.domain = actor.domain;
        group.location = unit.GetLocation();
        auto& blocker = movement.units[4];
        blocker.owner = actor.owner;
        blocker.type = roster.units.at(4).GetType();
        auto& grid = world.grants.occupants;
        grid.AddUnit({actor.owner, unit.GetID()}, unit.GetLocation(), 3, world.map);
        grid.AddUnit({blocker.owner, 4}, {7, 4}, 3, world.map);
        GameCore::Rules::Players::Shared::Instance rules{world.map, group, movement.units, actor.owner, 3};
        rules.players[actor.owner].player = &movement;
        rules.players[actor.owner].alive = true;
        rules.players[actor.owner].valid = true;
        rules.definitions[actor.type].formation_class_hash = 7;
        rules.definitions[blocker.type].formation_class_hash = 7;
        GameCore::Formation::Movement pool{{false, true}};
        pool.Initialize(world.map);
        GameCore::Map::Player::Visibility::Instance visibility;
        visibility.Initialize(nullptr, actor.owner, world.map.GetGridWidth(), world.map.GetGridHeight(), true, false);
        std::vector<Simulation::Movement::Plot> plots(world.map.GetPlotCount());
        for (unsigned i = 0; i < plots.size(); ++i) {
            plots[i].location = world.map.GetPlotXY(i);
            plots[i].terrain_cost = 1;
            visibility.SetGroupRevealed(Simulation::Visibility::combined, i, true);
            visibility.SetGroupVisibilityCount(Simulation::Visibility::combined, i, 1);
        }
        planner.bindPlacement(unit, world.grants, rules, plots);
        planner.bindSearch(pool, visibility, {1, 2, 1, 2});
        planner.Initialize(&unit, player.GetTargets(), 1);
        check(planner.GetUnit() == &unit && unit.GetLocation() == Simulation::PlotCoord{5, 4});
        planner.Execute();
        auto output = Simulation::PlotCoord::Default();
        check(!planner.CanReach(op.GetTargetPoint(), 1, true, 0, &output) && !output.IsValid());
        check(planner.CanReach(op.GetTargetPoint(), 1, false, 0, &output) && output == op.GetTargetPoint());
        check(update() == BT_FAILURE);
        actor.modifiers.extra_moves = 1;
        planner.Initialize(&unit, player.GetTargets(), 1);
        planner.Reinitialize(player.GetTargets(), 3);
        planner.Execute();
        check(update() == BT_SUCCESS && !state.SwapTarget && !state.Fighting);
        auto& finder = *pool.finders.front();
        check(!finder.GetScratchPointer1() && finder.GetInfo() == 0x915 && finder.max_turns == 1);
        actor.modifiers.extra_moves = 0;
        Planning::Instance twoTurns;
        twoTurns.bindPlacement(unit, world.grants, rules, plots);
        twoTurns.bindSearch(pool, visibility, {1, 2, 1, 2});
        Reachability(twoTurns, world, unit, plots);
        unit.SetAiPlanner(nullptr);
    }
    tree.Uninitialize();
    check(world.gameplay.GetCallCount() == 0 && world.gameplay.GetSeed() == 321);
    player.behavior_trees = nullptr;
    player.ai_control = nullptr;
    player.external_targets->targetTypes = nullptr;
}
} // namespace

int main() {
    Definitions defs;
    Simulation::Test::ConstructionFixture world;
    world.game.grants = &world.grants;
    world.cities.BindPlotYields(world.yields);
    Simulation::CityTransfer::World transfers{world.cities};
    Simulation::CityTransfer::Player owner{transfers, 0};
    Simulation::CityTransfer::Roster roster{owner};
    auto& player = world.game.players[0];
    player.game = &world.game;
    player.id = 0;
    GameCore::Player::Congress voter;
    auto stats = GameCore::Player::Stats::Construct(roster.grants, voter);
    roster.grants.statistics = &stats;
    Military military;
    player.military_ai = &military;
    military.bind(player);
    Targets targets;
    player.external_targets = &targets;
    GrandStrategic strategic;
    player.grand_strategic_ai = &strategic;
    auto& production = player.GetGrandStrategicAI().GetUnitProduction();
    production.Initialize(&player);
    Selection(production, defs);
    Tick(world, player, defs);
    OperationNodes(world, player);
    production.Uninitialize();
}
