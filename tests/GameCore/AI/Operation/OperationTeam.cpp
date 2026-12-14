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
    }
};

void Selection(UnitProduction& production, const Definitions& defs) {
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
    production.Uninitialize();
}
