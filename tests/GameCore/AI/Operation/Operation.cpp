#include "GameCore/AI/Operation/Operation.hpp"

// XP2 test 0x208e9c0 Operation::GetEnemyPlayer
// XP2 test 0x208e9d0 Operation::GetTargetType
// XP2 test 0x214ee60 Operation::SetIsEmergency
// XP2 test 0x214f330 Operation::IsWarReady
// XP2 test 0x214f340 Operation::begin
// XP2 test 0x214f350 Operation::end
// XP2 test 0x214f3a0 Operation::SetEnemyPlayer
// XP2 test 0x214f3c0 Operation::ForceReadiness
// XP2 test 0x215c8c0 Operation::InitArchive
// XP2 test 0x215c970 Operation::toString
// XP2 test 0x215d1a0 Operation::InitializeDefinitionList
// XP2 test 0x215d1d0 Operation::FillInList
// XP2 test 0x215d580 Operation::ModifyDefinitionList
// XP2 test 0x215d5b0 Operation::GetNeededUnit
// XP2 test 0x215d620 Operation::MatchUnitsForFormation
// XP2 test 0x215dd70 Operation::DoesUnitNeedFormation
// XP2 test 0x215de60 Operation::SyncTeamDefs
// XP2 test 0x215dec0 Operation::InitializeTeamDefs
// XP2 test 0x2162370 Operation::Initialize
// XP2 test 0x2162610 Operation::SetTargetAndRallyPoints
// XP2 test 0x21626b0 Operation::UpdateEnemyInfo
// XP2 test 0x2162b20 Operation::UpdateUnits
// XP2 test 0x2162f10 Operation::IsActive
// XP2 test 0x2162f60 Operation::MeetsMinimumRequirements
// XP2 test 0x2163060 Operation::IsFullStrength
// XP2 test 0x21630f0 Operation::IsFinished
// XP2 test 0x2163230 Operation::SwitchToBackupTarget
// XP2 test 0x2163380 Operation::SetBackupTarget
// XP2 test 0x2163470 Operation::IsTargetValid
// XP2 test 0x2163c80 Operation::ClearBackupTarget
// XP2 test 0x2163cf0 Operation::LogStatus
// XP2 test 0x2163db0 Operation::ChooseForRecruiting
// XP2 test 0x2164160 Operation::RemoveUnit
// XP2 test 0x2167480 Operation::SetControlId
// XP2 test 0x26d7620 Operation::begin
// XP2 test 0x26d7640 Operation::end
// XP2 test 0x26e6170 Operation::ForceTargetSwitch
// XP2 test 0x2702c30 Operation::IsEmergencyOperation
// XP2 test 0x2702c80 Operation::HasBackupTarget
// XP2 test 0x2702cf0 Operation::GetTargetStrength
// XP2 test 0x2702ea0 Operation::GetOwner
// XP2 test 0x2702eb0 Operation::SetWarReady

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/npc.hpp"
#include "construction_fixture.hpp"
#include <source_location>

namespace {
using namespace GameCore::AI::Operation;
using Unit = c6::initialization::StartingUnit;

void check(bool value, std::source_location at = std::source_location::current()) {
    if (!value) throw std::runtime_error("operation check failed at line " + std::to_string(at.line()));
}

void Teams(c6::initialization::Player& player, Unit& unit) {
    OperationTeam team;
    check(!team.m_player && !team.m_teamDef && !team.m_isAtMinimums && !team.m_isReady);
    check(!team.m_isFullStrength && !team.m_hasEnemiesNear && int(team.m_neededUnit) == -1);
    check(!team.size() && team.GetNewUnits().empty() && !team.HasUnit(&unit));
    for (auto point : team.m_opPositions) check(point == c6::PlotCoord::Default());
    TeamDefinition def;
    team.Initialize(&player, def);
    team.SetTargetPoint({0, 4});
    check(!team.IsReady(&player, true));
    Unit missing{0, 1, 9}, alias{0, 1, unit.GetID()}, recycled{0, 1, unit.GetID() + 0x10000};
    team.AssignToTeam(&missing);
    team.AssignToTeam(&unit);
    team.AssignToTeam(&alias);
    check(team.HasUnit(&alias) && !team.HasUnit(&recycled));
    check(team.size() == 2 && team.GetNewUnits() == GameCore::IdList{9, unit.GetID()});
    check(team.m_teamMembers == team.GetNewUnits());
    unit.operations.location = {12, 4};
    check(!team.IsReady(&player, true));
    unit.operations.location = {13, 4};
    check(!team.IsReady(&player, false) && team.IsReady(&player, true) && !team.m_isReady);
    team.m_isReady = true;
    check(team.IsReady(nullptr, true) && team.IsReady(nullptr, false));

    team.m_localEnemyStrength = 5;
    team.m_localTeamStrength = 9;
    team.m_perRequirement = {3};
    team.m_memberStorage = {{unit.GetID()}};
    team.m_memberStorageLocation = {{11, 4}};
    team.m_endangeredMembers = {9};
    auto& pair = team.m_formationPairs.emplace_back();
    check(pair.Location == c6::PlotCoord::Default());
    pair.FirstUnit = unit.GetID();
    pair.SecondUnit = 9;
    pair.Location = {1, 2};
    auto& target = team.m_teamTargets.emplace_back();
    check(int(target.TargetType) == -1 && !target.Location.IsValid() && target.TargetId.id == UINT32_MAX);
    check(!target.TargetRange && !target.TargetPriority && !target.RefreshLocation &&
          !target.RefreshPriority && target.IsCurrentlyVisible);
    target.TargetId.id = 8;
    target.Location = {5, 6};
    target.RefreshPriority = true;
    const auto movedTarget = std::move(target);
    const auto movedPair = std::move(pair);
    check(movedTarget.TargetId.id == 8 && movedTarget.Location == target.Location);
    check(movedPair.SecondUnit == 9 && movedPair.Location == pair.Location);
    OperationTeam copy(team);
    team.AssignToTeam(&recycled);
    team.m_memberStorage.front().clear();
    team.m_formationPairs.clear();
    team.m_teamTargets.clear();
    check(copy.m_player == &player && copy.m_teamDef == &def && copy.m_isReady);
    check(copy.m_localEnemyStrength == 5 && copy.m_localTeamStrength == 9);
    check(copy.size() == 2 && copy.GetNewUnits().size() == 2 && team.size() == 3);
    check(copy.m_memberStorage.front().front() == unit.GetID() && copy.m_perRequirement.front() == 3);
    check(copy.m_memberStorageLocation == team.m_memberStorageLocation && copy.m_opPositions == team.m_opPositions);
    check(copy.m_endangeredMembers.front() == 9 && copy.m_teamTargets.front().TargetId.id == 8);
    check(copy.m_teamTargets.front().RefreshPriority && copy.m_teamTargets.front().Location == c6::PlotCoord{5, 6});
    const auto& saved = copy.m_formationPairs.front();
    check(saved.FirstUnit == unit.GetID() && saved.SecondUnit == 9 && saved.Location == c6::PlotCoord{1, 2});
}

void Assignment(c6::initialization::Player& player, Unit& unit) {
    c6::NpcUnit view;
    view.record = &unit;
    player.ai_control->units = {&view};
    auto& tree = player.GetBehaviorTreeManager().install(11, "Recruit", 0, GameCore::AI::Control::ControlPriority{2});
    Operation op;
    check(op.GetControlId() == UINT32_MAX && op.GetTreeControlId() == UINT32_MAX &&
          op.GetTreeManagerId() == UINT32_MAX && !op.m_player);
    auto& variables = op.GetAutoArchive().variables;
    check(variables.size() == 16 && variables[2].value == &op.m_teams && !variables[2].dirty);
    check(int(op.m_target.Enemy) == -1 && int(op.m_target.TargetType) == -1);
    check(!op.m_target.Location.IsValid() && !op.m_backupTarget.Rally.IsValid() &&
          op.m_target.TargetId.id == UINT32_MAX);
    auto& def = op.m_opDefinition;
    op.m_opStrength = 17;
    check(&op.GetTargetPoint() == &op.m_target.Location && &op.GetOpDef() == &def &&
          op.GetCombatStrength() == 17);
    check(def.Teams.empty() && def.OpName.empty() && def.UpdateTeamPoints && int(def.Priority) == 3);
    check(!def.NameHash && def.OpType == -1 && int(def.TargetType) == -1 && !def.TargetParameter);
    check(!def.MaxDistInRegion && !def.MaxDistInArea && !def.MaxDistInWorld && !def.MaxTargetStrength &&
          !def.MaxTargetDefense && !def.MinOddsOfSuccess && !def.SelfStart);
    auto& teamDef = def.Teams.emplace_back();
    check(teamDef.MinUnits == -1 && teamDef.MaxUnits == -1 && teamDef.ConditionHash == UINT32_MAX);
    check(!teamDef.StrengthAdvantage && !teamDef.OngoingStrengthAdvantage && !teamDef.SafeRallyPoint &&
          teamDef.Requirements.empty());
    op.m_player = &player;
    op.m_controlId = 0x80000005;
    check(op.IsReady() && op.GetControlId() == 0x80000005);
    op.m_teams.resize(2);
    unit.controller = view.controller = 42;
    check(!op.AssignToTeam(&unit, 0) && !op.IsReady());
    op.m_treeControlId = tree.GetControlId();
    op.m_treeManagerId = tree.GetTreeId();
    check(!op.AssignToTeam(&unit, 2) && !op.AssignToTeam(&unit, UINT32_MAX));
    check(unit.controller == 42 && view.controller == 42 && !variables[2].dirty);
    check(op.AssignToTeam(&unit, 1) && unit.controller == tree.GetControlId());
    check(view.controller == unit.controller && variables[2].dirty && op.m_teams[1].HasUnit(&unit));
    variables[2].dirty = false;
    unit.controller = view.controller = 42;
    check(op.AssignToTeam(&unit, 0) && !op.m_teams[0].size() && !variables[2].dirty);
    check(unit.controller == 42 && view.controller == 42);
    check(op.AssignToTeam(&unit, 1) && op.m_teams[1].GetNewUnits().size() == 1);
    check(unit.controller == tree.GetControlId() && variables[2].dirty);
    Unit second{0, 1, 22};
    check(op.AssignToTeam(&second, 0) && op.m_teams.front().HasUnit(&second));
    check(!op.IsReady());
    op.m_forceReady = true;
    check(op.IsReady());
    op.m_forceReady = false;
    tree.SetAllowRecruiting(false);
    check(op.IsReady());
    tree.SetAllowRecruiting(true);
    op.m_teams[1].SetTargetPoint({0, 4});
    op.m_isEmergency = true;
    check(!op.IsReady());
    op.m_teams[0].m_isReady = true;
    check(op.IsReady());
    op.Uninitialize();
    check(tree.m_markForDestroy && op.m_teams.empty() && op.GetControlId() == 0x80000005);
    check(op.GetTreeManagerId() == UINT32_MAX && op.GetTreeControlId() == UINT32_MAX);
    tree.m_markForDestroy = false;
    {
        Operation temporary;
        temporary.m_player = &player;
        temporary.m_treeManagerId = tree.GetTreeId();
    }
    check(tree.m_markForDestroy);
    player.ai_control->units.clear();
}
} // namespace

int main() {
    c6::test::ConstructionFixture world;
    c6::city_transfer::World transfers{world.cities};
    c6::city_transfer::Player owner{transfers, 0};
    c6::city_transfer::Roster roster{owner};
    auto& player = world.game.players[0];
    player.game = &world.game;
    player.id = 0;
    player.player_signals = std::make_unique<c6::initialization::PlayerSignals>();
    c6::AIControl control;
    control.initialized = true;
    player.ai_control = &control;
    GameCore::AI::BehaviorTree::Manager trees;
    player.behavior_trees = &trees;
    trees.grants = &world.grants;
    trees.Initialize(&player);
    auto& unit = roster.grants.units.try_emplace(0x10003, 0, 1, 0x10003).first->second;
    Teams(player, unit);
    Assignment(player, unit);
}
