#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "BehaviorTreeGame.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Operation/Operation.hpp"

// XP2 test 0x215c970 Operation::toString
// XP2 test 0x2163cf0 Operation::LogStatus

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "ConstructionFixture.hpp"
#include "CombatParticipants.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include <source_location>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace GameCore::AI {
struct GrandStrategicTest {
    static bool Promote(GrandStrategic& strategy, unsigned id) { return strategy.AddPrimaryRegion(id); }
};

struct HomelandRegionTest {
    static const Map::Plot::Instance* Closest(const Unit::Instance& unit, const IdList& regions) {
        return Homeland::GetClosestUnrevealedPlotInRegions(unit.GetLocation(), regions, &unit);
    }
};

struct TargetsTest {
    static std::uint64_t Archive(const Targets& targets) { return targets.m_syncArchive.GetID(); }
    static auto& Fields(Targets& targets) { return targets.m_syncArchive.variables; }
    static void Desired(Targets& targets, int index, bool enabled) {
        if (!targets.m_desiredTargets.IsValidIndex(index))
            targets.m_desiredTargets.edit().assign(targets.targetTypes->GetCount(), true);
        targets.m_desiredTargets[index] = enabled;
    }
    static void Escorts(Targets& targets) { targets.PrioritizeCivilianEscorts(); }
    static void Camps(Targets& targets) { targets.PrioritizeUnitsNearCamps(); }
    static void Cities(Targets& targets) { targets.PrioritizeUnitsNearMyCities(); }
};

struct CivKnowledgeTest {
    static void Recalculate(CivKnowledge& knowledge) { knowledge.GenerateCalculatedValues(); }
};

struct BarbarianKnowledgeTest {
    static int Age(const BarbarianKnowledge& camp) { return camp.m_turnsSinceObservation; }
    static int Guard(const BarbarianKnowledge& camp) { return int(camp.m_guard); }
};
} // namespace GameCore::AI

namespace Simulation::Test {
GameCore::PlayerTypes TradeOwner(const GameCore::AI::TradeKnowledge&);
void CheckTradeKnowledge(GameCore::Definition::Repository&, const Initialization::Initializer&);
void CheckLiveTrade(ConstructionFixture&, GameCore::AI::Targets&, DistrictConstruction::World&,
                    const CityRangeAttack::DistrictStrength&);
}

namespace {
using namespace GameCore::AI::Operation;
using Unit = GameCore::Unit::Instance;

void check(bool value, std::source_location at = std::source_location::current()) {
    if (!value) throw std::runtime_error("operation check failed at line " + std::to_string(at.line()));
}

void Teams(GameCore::Player::Instance& player, Unit& unit) {
    OperationTeam team;
    check(!team.m_player && !team.m_teamDef && !team.m_isAtMinimums && !team.m_isReady);
    check(!team.m_isFullStrength && !team.m_hasEnemiesNear && int(team.m_neededUnit) == -1);
    check(!team.size() && team.GetNewUnits().empty() && !team.HasUnit(&unit));
    for (auto point : team.m_opPositions) check(point == Simulation::PlotCoord::Default());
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
    check(pair.Location == Simulation::PlotCoord::Default());
    pair.FirstUnit = unit.GetID();
    pair.SecondUnit = 9;
    pair.Location = {1, 2};
    auto& target = team.m_teamTargets.emplace_back();
    check(int(target.TargetType) == -1 && !target.Location.IsValid() && target.TargetId.GetID() == UINT32_MAX);
    check(!target.TargetRange && !target.TargetPriority && !target.RefreshLocation &&
          !target.RefreshPriority && target.IsCurrentlyVisible);
    target.TargetId.SetID(8);
    target.Location = {5, 6};
    target.RefreshPriority = true;
    const auto movedTarget = std::move(target);
    const auto movedPair = std::move(pair);
    check(movedTarget.TargetId.GetID() == 8 && movedTarget.Location == target.Location);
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
    check(copy.m_endangeredMembers.front() == 9 && copy.m_teamTargets.front().TargetId.GetID() == 8);
    check(copy.m_teamTargets.front().RefreshPriority && copy.m_teamTargets.front().Location == Simulation::PlotCoord{5, 6});
    const auto& saved = copy.m_formationPairs.front();
    check(saved.FirstUnit == unit.GetID() && saved.SecondUnit == 9 && saved.Location == Simulation::PlotCoord{1, 2});
}

void ArchiveLifetime() {
    struct Observer final : Simulation::ArchiveSync {
        std::array<std::string_view, 16> names{};
        unsigned count = 0, released = 0, detached = 0;
        bool ordered = true;
        FAutoArchive* current = nullptr;
        void Attach(FAutoArchive& archive) override { current = &archive; }
        void Register(FAutoArchive&, const FAutoArchive::Variable& field) override {
            names.at(count++) = field.name;
        }
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            ordered &= released < count && names[count - 1 - released] == field.name;
            ++released;
        }
        void Detach(FAutoArchive& archive) noexcept override {
            ordered &= archive.variables.empty() && released == count;
            ++detached;
        }
    } observer;
    Simulation::Test::BehaviorTreeGame active;
    active.context.sync = &observer;
    {
        Operation op;
        check(observer.count == 16 && observer.names[2] == "m_teams" &&
              observer.names.back() == "m_treeManagerId");
        const auto& fields = op.GetAutoArchive().variables;
        check(fields[0].value == &op.GetOpDef() && fields[3].value == &op.target() &&
              fields[4].value == &op.rallyPoint() && fields[6].value == &op.backupTarget());
        op.editTeams().emplace_back();
        op.Uninitialize();
        check(op.teams().empty() && fields[2].dirty && !observer.released);
    }
    check(observer.ordered && observer.released == 16 && observer.detached == 1);
    observer = {};
    {
        GameCore::AI::Targets targets;
        const auto& fields = GameCore::AI::TargetsTest::Fields(targets);
        check(observer.count == 6 && fields.size() == 6);
        check(fields[0].name == "m_releaseTurn" && !targets.GetReleaseTurn() &&
              fields[1].name == "m_newWarStarted" && !*static_cast<const bool*>(fields[1].value) &&
              fields[2].name == "m_priority" &&
              int(*static_cast<const GameCore::AI::Control::ControlPriority*>(fields[2].value)) == 4);
        check(fields[3].name == "m_targets" && fields[3].value == &targets.GetTargetList() &&
              fields[4].name == "m_knowledgeBase" && fields[4].value == &targets.GetKnowledgeBase() &&
              fields[5].name == "m_operationStartPoints" && fields[5].value == &targets.GetOperationStartPoints());
        for (const auto& field : fields) check(!field.dirty);
        targets.EditKnowledgeBase();
        for (unsigned i = 0; i < fields.size(); ++i) check(fields[i].dirty == (i == 4));
    }
    check(observer.ordered && observer.released == 6 && observer.detached == 1);
    observer = {};
    {
        GameCore::AI::Tactical tactical;
        check(!tactical.IsInitialized() && observer.current && observer.current->owner == &tactical &&
              observer.current->header.m_typeName == "AI::Tactical" && observer.count == 3);
        const auto& fields = observer.current->variables;
        check(fields[0].name == "m_prioritizedMoves" && fields[0].value == &tactical.priorities() &&
              fields[1].name == "m_controlId" && *static_cast<const unsigned*>(fields[1].value) == UINT32_MAX &&
              fields[2].name == "m_controlPriority" &&
              int(*static_cast<const GameCore::AI::Control::ControlPriority*>(fields[2].value)) == 1);
        for (const auto& field : fields) check(!field.dirty);
    }
    check(observer.ordered && observer.released == 3 && observer.detached == 1);
}

void Assignment(GameCore::Player::Instance& player, Unit& unit) {
    Simulation::NpcUnit view;
    view.record = &unit;
    player.ai_control->units = {&view};
    auto& tree = player.GetBehaviorTreeManager().install(11, "Recruit", 0, GameCore::AI::Control::ControlPriority{2});
    Operation op;
    check(op.GetControlId() == UINT32_MAX && op.GetTreeControlId() == UINT32_MAX &&
          op.GetTreeManagerId() == UINT32_MAX && !op.m_player);
    auto& variables = op.GetAutoArchive().variables;
    check(variables.size() == 16 && variables[2].value == &op.teams() && !variables[2].dirty);
    check(op.GetAutoArchive().owner == &op && op.GetAutoArchive().header.m_typeName == "AI::Operation");
    check(!op.blockedTurns() && !op.forceTargetSwitch() && !op.forceReady() && !op.IsWarReady() &&
          !op.IsEmergencyOperation() && !op.rallyPoint().IsValid() && op.m_knownEnemies.empty() &&
          op.m_knownEnemyDistricts.empty());
    for (unsigned i = 0; i < variables.size(); ++i)
        check(!variables[i].dirty && bool(variables[i].onDeltaDesync) == (i == 2));
    check(int(op.target().Enemy) == -1 && int(op.target().TargetType) == -1);
    check(!op.target().Location.IsValid() && !op.backupTarget().Rally.IsValid() &&
          op.target().TargetId.GetID() == UINT32_MAX);
    auto& def = op.editOpDefinition();
    op.editOpStrength() = 17;
    check(&op.GetTargetPoint() == &op.target().Location && &op.GetOpDef() == &def &&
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
    op.SetControlId(0x80000005);
    check(op.IsReady() && op.IsFullStrength() && op.GetControlId() == 0x80000005);
    const auto& read = op;
    check(read.begin() == read.end() && !variables[2].dirty);
    check(op.begin() == op.end() && variables[2].dirty);
    op.editTeams().assign(2, {});
    variables[2].dirty = false;
    check(read.begin() == op.teams().data() && read.end() == read.begin() + 2 && !variables[2].dirty);
    check(op.begin() == read.begin() && variables[2].dirty);
    variables[2].dirty = false;
    check(op.end() == read.end() && variables[2].dirty);
    variables[2].dirty = false;
    unit.controller = view.controller = 42;
    check(!op.AssignToTeam(&unit, 0) && !op.IsReady());
    op.editTreeControlId() = tree.GetControlId();
    op.editTreeManagerId() = tree.GetTreeId();
    check(!op.AssignToTeam(&unit, 2) && !op.AssignToTeam(&unit, UINT32_MAX));
    check(unit.controller == 42 && view.controller == 42 && !variables[2].dirty);
    check(op.AssignToTeam(&unit, 1) && unit.controller == tree.GetControlId());
    check(view.controller == unit.controller && variables[2].dirty && op.teams()[1].HasUnit(&unit));
    variables[2].dirty = false;
    unit.controller = view.controller = 42;
    check(op.AssignToTeam(&unit, 0) && !op.teams()[0].size() && !variables[2].dirty);
    check(unit.controller == 42 && view.controller == 42);
    check(op.AssignToTeam(&unit, 1) && op.teams()[1].GetNewUnits().size() == 1);
    check(unit.controller == tree.GetControlId() && variables[2].dirty);
    Unit second{0, 1, 22};
    check(op.AssignToTeam(&second, 0) && op.teams()[0].HasUnit(&second));
    check(!op.IsReady());
    check(!op.IsFullStrength());
    op.ForceReadiness();
    check(variables[11].dirty && !op.IsEmergencyOperation());
    op.SetWarReady(true);
    check(op.IsWarReady() && variables[12].dirty);
    op.SetWarReady(false);
    check(!op.IsWarReady());
    check(op.IsReady() && op.IsFullStrength());
    op.editForceReady() = false;
    tree.SetAllowRecruiting(false);
    check(op.IsReady() && op.IsFullStrength());
    tree.SetAllowRecruiting(true);
    op.editTeams()[1].SetTargetPoint({0, 4});
    op.SetIsEmergency(true);
    check(op.IsEmergencyOperation() && variables[13].dirty);
    check(!op.IsReady());
    op.editTeams()[0].m_isReady = true;
    op.editTeams()[0].m_isFullStrength = true;
    check(op.IsReady() && !op.IsFullStrength());
    op.editTeams()[1].m_isFullStrength = true;
    check(op.IsFullStrength());
    op.Uninitialize();
    check(tree.markedForDestroy() && op.teams().empty() && op.GetControlId() == 0x80000005);
    check(op.GetTreeManagerId() == UINT32_MAX && op.GetTreeControlId() == UINT32_MAX);
    tree.editDestroyFlag() = false;
    {
        Operation temporary;
        temporary.m_player = &player;
        temporary.editTreeManagerId() = tree.GetTreeId();
    }
    check(tree.markedForDestroy());
    player.ai_control->units.clear();
}
using Player = GameCore::Player::Instance;
using Enemy = GameCore::PlayerTypes;
using Coord = Simulation::PlotCoord;

void Startup(Simulation::Test::ConstructionFixture& world, Player& player, GameCore::AI::Targets& targets) {
    GameCore::Definition::TargetTypeCollection types;
    for (const char* name : {"TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_SCRIPT_SUPPLIED", "TARGET_NAVAL_SUPERIORITY"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.GetCount());
        types.push_back(std::move(row));
    }
    targets.targetTypes = &types;
    {
        Operation naval;
        auto& tree = player.GetBehaviorTreeManager().install(12, "Naval", 0, GameCore::AI::Control::ControlPriority{2});
        naval.m_player = &player;
        naval.editTreeManagerId() = tree.GetTreeId();
        naval.editTreeControlId() = tree.GetControlId();
        naval.editOpDefinition().TargetType = GameCore::AI::AiTargetType{2};
        const auto priorEra = player.era;
        world.config.eras.push_back({1234, 3});
        player.era = int(world.config.eras.size() - 1);
        naval.UpdateUnits(false, true);
        check(tree.GetPresentValue().raw == 300 * 256);
        player.era = -1;
        naval.UpdateUnits(false, true);
        check(tree.GetPresentValue().raw == 300 * 256);
        world.config.eras.pop_back();
        player.era = priorEra;
    }
    Operation op;
    OperationDef def;
    def.OpName = "Attack";
    def.TargetType = GameCore::AI::AiTargetType{0};
    def.MustBeAtWar = true;
    def.MustHaveMinUnits = 5;
    op.SetControlId(11);
    check(op.GetAutoArchive().GetID() == 0xb0038ffffULL);
    op.editBlockedTurns() = 6;
    auto& slot = world.config.slots[0];
    slot.status = 3;
    const Coord first{4, 4}, rally{8, 6};
    check(!op.Initialize(&player, 7, def, Enemy{1}, first, rally));
    check(!op.GetOwner() && op.GetControlId() == 11 && op.blockedTurns() == 6);
    slot.status = 1;
    auto& district = world.cities.plots.at(world.map.GetPlotIndex(first));
    district.SetPlayer(1);
    district.SetDistrict(123);
    check(op.Initialize(&player, 0x12340007, def, Enemy{1}, first, rally));
    check(op.GetOwner() == &player && op.GetControlId() == 0x12340007 && op.blockedTurns() == 0);
    check(op.GetAutoArchive().GetID() == 0x1234000700380000ULL);
    check(op.GetTargetPoint() == first && op.GetTargetType() == def.TargetType && op.GetEnemyPlayer() == Enemy{1});
    check(op.target().TargetId == district.GetDistrict() && op.target().TargetId.GetID() == 123);
    check(!op.target().Rally.IsValid() && op.rallyPoint() == rally && op.GetTreeManagerId() == UINT32_MAX);
    check(!op.GetCombatStrength() && !op.GetTargetStrength() && !op.currentCombatStrength());
    check(op.GetOpDef().MustHaveMinUnits == 5 && op.GetOpDef().MustBeAtWar);
    def.Teams.emplace_back().Requirements.emplace_back();
    TeamDefinition other(def.Teams[0]);
    other.MinUnits = 4;
    def.Teams.push_back(std::move(other));
    op.editOpDefinition() = def;
    op.InitializeTeamDefs();
    def.Teams.clear();
    check(op.teams().size() == 2 && op.teams()[1].m_teamDef == &op.GetOpDef().Teams[1]);
    check(op.teams()[1].m_teamDef->MinUnits == 4 && op.teams()[1].m_teamDef->Requirements.size() == 1);
    op.SetTargetAndRallyPoints({7, 6}, rally);
    op.SetEnemyPlayer(Enemy{4});
    for (const auto& team : op.teams())
        check(team.m_player == &player && team.m_opPositions[0] == rally && team.m_opPositions[1] == Coord{7, 6});
    op.ForceTargetSwitch();
    op.SwitchToBackupTarget();
    check(op.forceTargetSwitch() && op.GetTargetPoint() == Coord{7, 6});
    op.editBackupTarget().Location = first;
    op.editBackupTarget().Enemy = Enemy{2};
    op.editBackupTarget().Rally = {3, 1};
    op.editBackupTarget().TargetType = GameCore::AI::AiTargetType{1};
    op.UpdateEnemyInfo();
    check(!op.forceTargetSwitch() && op.GetEnemyPlayer() == Enemy{4} && op.GetTargetPoint() == first);
    check(op.rallyPoint() == rally && op.teams()[1].m_opPositions[0] == Coord{3, 1});
    OperationEvaluator::StartupGame();
    OperationTarget source, assigned;
    source.Location = first;
    source.Rally = rally;
    source.Enemy = Enemy{2};
    source.TargetType = GameCore::AI::AiTargetType{1};
    source.TargetId = GameCore::Player::ComponentID{source.Enemy, 0x10003u, GameCore::Player::ComponentID::UNIT};
    check(&(assigned = std::move(source)) == &assigned && assigned.Enemy == Enemy{2} &&
          assigned.TargetType == source.TargetType && assigned.TargetId == source.TargetId &&
          assigned.Location == first && assigned.Rally == rally && source.Location == first);
    OperationEvaluator evaluator(&player);
    op.editBlockedTurns() = 4;
    op.SetBackupTarget(evaluator);
    check(!op.blockedTurns() && op.IsTargetValid(true));
    op.editTarget().TargetType = GameCore::AI::AiTargetType{-1};
    op.SetBackupTarget(evaluator);
    check(op.blockedTurns() == 1 && op.backupTarget().Location == first);
    targets.targetTypes = nullptr;
}

void ConditionalTeams(Simulation::Test::ConstructionFixture& world, Player& player, GameCore::AI::GlobalAi& ai) {
    using Globals = GameCore::Context::Globals;
    GameCore::Game::Instance active;
    active.global_ai = &ai;
    auto* prior = std::exchange(Globals::ms_pkCurrentGame, &active);
    auto& game = world.game;
    GameCore::Map::Instance map{world.map, world.world};
    auto& context = Globals::GetContext()->GetStream().game;
    auto* priorMap = std::exchange(context.map_instance, &map);
    const auto draws = world.gameplay.GetCallCount();
    const auto coastal = GameCore::Utilities::MakeHash("IsCoastalTarget");
    const Coord target{6, 6}, rally{2, 4};
    auto& neighbor = world.cities.plots.at(world.neighbor(0)->index);
    neighbor.water = true;
    neighbor.landmass = 42;
    world.cities.landmass_sizes[42] = 10;
    Operation probe;
    probe.editTarget().Location = target;
    auto& conditions = ai.GetOperationsSupport();
    check(&conditions == &ai.m_operationsSupport && !conditions.MeetsCondition(coastal, &probe));
    ai.Initialize();
    check(ai.IsInitialized() && conditions.MeetsCondition(coastal, &probe));
    check(!conditions.MeetsCondition(coastal, nullptr) && !conditions.MeetsCondition(coastal ^ 1, &probe));
    {
        OperationConditionFunctions separate;
        check(!separate.MeetsCondition(coastal, &probe));
        separate.Initialize();
        check(separate.MeetsCondition(coastal, &probe));
    }
    probe.editTarget().Location = Coord::Default();
    check(!conditions.MeetsCondition(coastal, &probe));
    probe.editTarget().Location = world.neighbor(0)->location;
    check(!conditions.MeetsCondition(coastal, &probe));
    probe.editTarget().Location = target;
    neighbor.impassable = true;
    check(!conditions.MeetsCondition(coastal, &probe));
    neighbor.impassable = false;
    world.cities.landmass_sizes[42] = 9;
    check(!conditions.MeetsCondition(coastal, &probe));
    world.cities.landmass_sizes[42] = 10;

    GameCore::AI::GrandStrategic strategy;
    strategy.bind(player);
    GameCore::AI::Military military;
    player.military_ai = &military;
    game.turn_state(0).valid = true;
    constexpr unsigned id = 0x80010003;
    auto& op = military.install(id, player);
    OperationDef def;
    def.UpdateTeamPoints = false;
    def.Teams.resize(5);
    def.Teams[0].ConditionHash = coastal;
    def.Teams[1].ConditionHash = coastal ^ 1;
    def.Teams[3].ConditionHash = coastal;
    def.Teams[4].ConditionHash = coastal ^ 1;
    def.Teams[3].Requirements.emplace_back().MinUnits = 1;
    check(op.Initialize(&player, id, def, Enemy{-1}, target, rally));
    def.Teams.clear();
    auto& archive = op.GetAutoArchive();
    check(archive.GetID() == 0x8001000300380000ULL && op.GetTargetPoint() == target);
    check(op.teams().size() == 3 && op.teams().capacity() >= 5);
    const auto& definitions = op.GetOpDef().Teams;
    check(op.teams()[0].m_teamDef == &definitions[0] && op.teams()[1].m_teamDef == &definitions[2] &&
          op.teams()[2].m_teamDef == &definitions[3]);
    for (const auto& team : op.teams())
        check(team.m_player == &player && team.m_opPositions[0] == rally && team.m_opPositions[1] == target);
    check(op.teams()[0].m_isReady && !op.teams()[2].m_isReady &&
          op.teams()[2].m_perRequirement.size() == 1 && !op.teams()[2].m_perRequirement[0]);

    context.map_instance = nullptr;
    check(conditions.MeetsCondition(coastal, &op));
    context.map_instance = &map;
    world.cities.landmass_sizes[42] = 9;
    archive.variables[2].dirty = false;
    archive.NotifyDeltaDesync(1);
    check(!archive.variables[2].dirty && op.teams().size() == 3);
    const auto saved = archive.GetID();
    archive.SetID(saved ^ (1ULL << 48));
    bool stale = false;
    try {
        archive.NotifyDeltaDesync(2);
    } catch (const std::logic_error&) {
        stale = true;
    }
    check(stale && !archive.variables[2].dirty && op.teams().size() == 3);
    archive.SetID(saved);
    archive.NotifyDeltaDesync(2);
    check(archive.variables[2].dirty && op.teams().size() == 1 && op.teams()[0].m_teamDef == &definitions[2]);
    check(!op.teams()[0].m_opPositions[0].IsValid() && !op.teams()[0].m_isReady);
    world.cities.landmass_sizes[42] = 10;
    op.InitializeTeamDefs();
    check(op.teams().size() == 3 && op.teams().back().m_teamDef == &definitions[3]);
    ai.Uninitialize();
    check(!conditions.MeetsCondition(coastal, &probe));
    op.InitializeTeamDefs();
    check(op.teams().size() == 1 && op.teams()[0].m_teamDef == &definitions[2]);
    conditions.Initialize();
    conditions.Initialize();
    check(conditions.MeetsCondition(coastal, &probe));
    conditions.Uninitialize();
    check(!conditions.MeetsCondition(coastal, &probe) && world.gameplay.GetCallCount() == draws);
    military.Uninitialize();
    game.turn_state(0).valid = false;
    player.military_ai = nullptr;
    player.grand_strategic_ai = nullptr;
    neighbor.water = false;
    neighbor.landmass = -1;
    world.cities.landmass_sizes.erase(42);
    context.map_instance = priorMap;
    Globals::ms_pkCurrentGame = prior;
}

void Knowledge(Simulation::Test::ConstructionFixture& world, Player& player, GameCore::AI::Targets& targets) {
    auto& game = world.game;
    GameCore::Game::GlobalParameters rules;
    auto& knowledge = targets.EditKnowledgeBase();
    check(&knowledge == &player.GetTargets().GetKnowledgeBase());
    knowledge.game = &game;
    knowledge.parameters = &rules;
    world.grants.types = {{.combat = 15, .ranged = 20}, {.combat = 11}};
    game.lists.alive = {0, 2, 1};
    Simulation::Movement::Relations relations{3, {0, -1, 0}};
    targets.relations = &relations;
    game.turn_state(1).valid = true;
    game.player_to_index[1] = 1;
    world.config.slots[1].level = Simulation::Initialization::major;
    Simulation::CityTransfer::World transfers{world.cities};
    Simulation::CityTransfer::Player enemy{transfers, 1};
    Simulation::CityTransfer::Roster roster{enemy};
    GameCore::Player::Congress voter;
    auto stats = GameCore::Player::Stats::Construct(roster.grants, voter);
    roster.grants.statistics = &stats;
    roster.grants.max_melee = 39;
    using Type = GameCore::UnitTypes;
    using Rank = GameCore::MilitaryFormationTypes;
    using Army = GameCore::AI::ArmyKnowledge;
    using Camp = GameCore::AI::BarbarianKnowledge;
    using CampTest = GameCore::AI::BarbarianKnowledgeTest;
    static_assert(sizeof(Army) == 24 && sizeof(Camp) == 16 && sizeof(GameCore::AI::UnitInfo) == 32);
    using Globals = GameCore::Context::Globals;
    GameCore::Map::Instance map{world.map, world.world};
    auto& sight = map.EditPlayerVisibility();
    auto& terrain = map.GetTerrainBuilder();
    game.map_instance = &map;
    auto& contextGame = Globals::GetContext()->GetStream().game;
    contextGame.map_instance = &map;
    check(Globals::GetMap() == &map);
    auto& rows = const_cast<GameCore::Definition::UnitCollection&>(Globals::GetDefinitions()->GetUnitDefinitions());
    for (const char* name : {"UNIT_FIRST", "UNIT_WARRIOR"}) {
        auto row = std::make_unique<GameCore::Definition::Unit>();
        row->SetCollectionIndex(rows.size());
        row->SetUnitType(name);
        row->SetCost(rows.size() ? 83 : 50);
        row->SetCombat(rows.size() ? 11 : 15);
        row->SetRangedCombat(rows.size() ? 0 : 20);
        rows.push_back(std::move(row));
    }
    const Coord target{0, 4};
    const Coord west{13, 4};
    const Coord far{12, 4};
    GameCore::Map::Region::Instance region;
    region.Initialize(0x2000a);
    map.GetRegionBuilder().owners.resize(world.map.GetPlotCount());
    map.GetRegionBuilder().owners[world.map.GetPlotIndex(west)] = &region;
    for (auto location : {target, west, far}) {
        const int area = location == west ? 9 : 4;
        world.builder.tiles.at(world.map.GetPlotIndex(location)).area = area;
        world.builder.areas.try_emplace(area);
    }

    Army copy;
    auto& army = knowledge.m_playerArmies[1];
    army.IncrementTurn();
    check(!army.size() && army.begin() == army.end());
    army.Initialize();
    knowledge.m_playerArmies[2].Initialize();
    check(army.size() == 2 && army.end() - army.begin() == 2);
    knowledge.UpdateUnit(Enemy{-1}, Type{0}, Coord::Default(), 0, Rank{0}, 9);
    army.AddUnit(Type{2}, Coord::Default(), 0, Rank{0}, 2);
    check(!army[0] && !army[2] && army.GetUnit(1, 0) == UINT32_MAX && army.GetUnit(2, 0) == UINT32_MAX);
    for (unsigned id : {0x10001u, 0x20001u, 0x10002u, 0x10003u})
        knowledge.UpdateUnit(Enemy{1}, Type{0}, target, 0, Rank{0}, id);
    army.AddUnit(Type{1}, target, 0, Rank{0}, 0x10001);
    check(knowledge.GetNumKnownUnits(Enemy{1}, Type{0}) == 4 && army[1] == 1);
    for (int i = 0; i < 21; ++i) army.IncrementTurn();
    check(army[0] == 4 && army[1] == 1 && army.At(0, target, 0, 20) == 0 && army.At(0, target, 0, 21) == 4);
    army.AddUnit(Type{0}, west, UINT32_MAX, Rank{2}, 0x10002);
    Army::UnitInfoList found;
    check(army.Units(0, found) == 4 && found[2].UnitId == 0x10002 && found[2].KnownDamage == -1 &&
          found[2].MilitaryFormation == Rank{2} && !found[2].TurnsSinceObservation &&
          found[2].AreaId == 9 && found[2].RegionId == region.GetID() && found[2].Location == west);
    check(!army.Units(2, found) && found.size() == 4 && found[0].RegionId == UINT32_MAX);
    check(army.UnitsIn(0, 4, region.GetID(), found) == 4 && army.UnitsIn(0, 99, UINT32_MAX, found) == 3);
    check(!army.UnitsIn(2, 4, 0, found) && found.size() == 3);
    GameCore::AI::CivKnowledge::ArmyInfo regional;
    check(knowledge.GetFullArmyIn(Enemy{1}, nullptr, &region, regional, 0) && regional.size() == 1 &&
          regional[0].UnitType == Type{0} && regional[0].Num == 1 && regional[0].Location == west);
    check(!knowledge.GetFullArmyIn(Enemy{1}, nullptr, nullptr, regional, 20) && !regional.size());
    check(knowledge.GetFullArmyIn(Enemy{1}, nullptr, nullptr, regional, 21) && regional.size() == 4 &&
          regional[0].UnitType == Type{0} && regional[3].UnitType == Type{1});
    check(knowledge.GetArmyStrength(Enemy{1}, nullptr, &region, 0) == 20);
    check(knowledge.GetArmyStrength(Enemy{1}, nullptr, nullptr, 20) == 0);
    check(knowledge.GetArmyStrength(Enemy{1}, nullptr, nullptr, 21) == 71);
    check(knowledge.GetFullArmyAt(Enemy{1}, target, 3, regional, 21) && regional.size() == 5 &&
          regional[2].Location == west && regional[4].UnitType == Type{1} && regional[4].Location == target);
    check(!knowledge.GetFullArmyAt(Enemy{1}, target, 2, regional, 20) && !regional.size());
    check(knowledge.GetFullArmyAt(Enemy{1}, target, 3, regional, 0) && regional.size() == 1 &&
          regional[0].Num == 1 && regional[0].Location == west);
    check(&knowledge.GetArmyKnowledge(Enemy{1}) == &army && &(copy = army) == &copy);
    army.IncrementTurn();
    check(army[0] == 1 && !army[1] && army.GetUnit(0, 0) == 0x10002 && !army.Units(1, found) && !found.size());
    check(army.UnitsAt(0, target, 3, found, 1, world.map) == 1 && found[0].Location == west);
    check(!army.UnitsAt(3, target, 3, found, 1, world.map) && found.size() == 1);
    check(!army.UnitsAt(0, target, 2, found, 1, world.map) && !found.size());
    check(army.At(0, target, 3, 1) == 1 && !army.At(0, target, 2, 1) && !army.At(3, target, 3, 1));
    check(copy[0] == 4 && copy.GetUnit(0, 1) == 0x20001);
    copy = static_cast<const Army&>(copy);
    const auto* bucket = copy.begin()->data();
    copy.m_armySize.resize(5);
    check(copy.begin()->data() == bucket && copy[0] == 4 && !copy[4]);
    copy.m_armySize[4] = copy.m_armySize[0];
    check(copy[4] == 4 && copy.m_armySize[4].data() != bucket);
    copy.Initialize();
    check(copy.size() == 2 && copy[1] == 1);
    copy.m_armySize[1][0].TurnsSinceObservation = UINT32_MAX;
    copy.IncrementTurn();
    check(!copy[1] && copy[0] == 1);
    army.Reset();
    check(army.size() == 2 && !army[0]);

    const GameCore::Map::Plot::Instance camp{terrain, *world.map.GetPlot(target)};
    const GameCore::Map::Plot::Instance other{terrain, *world.map.GetPlot(west)};
    Camp empty;
    check(!empty.GetLocation().IsValid() && !CampTest::Age(empty) && CampTest::Guard(empty) == -1);
    auto& grants = world.grants;
    auto add = [&](unsigned id, int type, int combat, int layer) -> GameCore::Unit::Instance& {
        auto& player = grants.State(1);
        auto& unit = player.units.try_emplace(id, 1, type, id).first->second;
        auto& moving = player.movement.units[id];
        moving.owner = 1;
        moving.type = type;
        moving.combat = unit.health.combat = combat;
        grants.occupants.AddUnit({PlayerTypes(1), id, ComponentID::UNIT}, target, layer, world.map);
        return unit;
    };
    add(0x10001, 8, 0, 0);
    add(0x10002, 9, 99, 1);
    auto& first = add(0x10003, 3, 12, 0);
    auto& second = add(0x10004, 4, 12, 0);
    auto& strongest = add(0x10005, 5, 14, 0);
    grants.occupants.AddUnit({PlayerTypes(1), 0x20005, ComponentID::UNIT}, target, 0, world.map);
    Camp observed(camp);
    check(observed.GetLocation() == target && CampTest::Guard(observed) == -1);
    observed.UpdateCamp(camp);
    observed.IncrementTurn();
    const Camp saved(observed);
    observed.UpdateCamp(other);
    check(observed.GetLocation() == target && !CampTest::Age(observed) && CampTest::Guard(observed) == -1);
    check(CampTest::Age(saved) == 1 && CampTest::Guard(saved) == 5 && saved.GetLocation() == target);
    strongest.operations.delayed_death = true;
    knowledge.UpdateBarbarianCamp(camp);
    knowledge.UpdateBarbarianCamp(other);
    const auto& camps = knowledge.GetKnownBarbCamps();
    check(knowledge.NumKnownCamps() == 2 && CampTest::Guard(camps[0]) == 3 && CampTest::Guard(camps[1]) == -1);
    first.operations.delayed_death = true;
    knowledge.UpdateBarbarianCamp(camp);
    check(knowledge.NumKnownCamps() == 2 && CampTest::Guard(camps[0]) == 4 && camps[1].GetLocation() == west);
    second.operations.delayed_death = true;
    knowledge.UpdateBarbarianCamp(camp);
    check(CampTest::Guard(camps[0]) == -1);

    knowledge.UpdateUnit(Enemy{1}, Type{0}, target, 0, Rank{0}, 1);
    army.IncrementTurn();
    knowledge.UpdateUnit(Enemy{1}, Type{0}, west, 0, Rank{0}, 2);
    army.IncrementTurn();
    knowledge.UpdateUnit(Enemy{1}, Type{0}, far, 0, Rank{0}, 3);
    army.IncrementTurn();
    knowledge.UpdateUnit(Enemy{2}, Type{1}, target, 0, Rank{0}, 1);
    knowledge.UpdateUnit(Enemy{2}, Type{0}, target, 0, Rank{0}, 2);
    knowledge.m_knownCities.reserve(3);
    for (int i = 0; i < 3; ++i) {
        auto& city = knowledge.m_knownCities.emplace_back();
        city.m_id = GameCore::Player::CityID{Enemy{1}, unsigned(i + 5)};
        city.m_location = {i == 2 ? 4 : 3, 4};
        auto& district = city.m_cityDefenses.emplace_back();
        district.GarrisonDefense = 22;
        district.OuterDefense = i == 1 ? 14 : 0;
        district.AttackStrength = 5;
        district.Location = city.m_location;
    }
    auto& observation = knowledge.m_knownCities.front();
    observation.m_cityDistricts = {1, 2, 0, -1, 1};
    observation.m_currentLoyalty.SetRaw(89 * 256 + 1);
    observation.m_loyaltyChangePerTurn.SetRaw(-99);
    observation.m_nextCivIdentity = Enemy{2};
    observation.m_cityReligion = GameCore::ReligionTypes{4};
    const auto& city = knowledge.GetKnownCity(0u);
    check(city.GetNumDistricts() == 2 && city.GetLoyalty().raw == 89 * 256 + 1 &&
          city.GetLoyaltyChange().raw == -99 && city.GetNextHighestIdentity() == Enemy{2} &&
          city.GetReligion() == GameCore::ReligionTypes{4});
    check(knowledge.GetKnownCity(city.GetId()) == &city && !knowledge.GetKnownCity({Enemy{2}, 5}));
    check(city.GetDefense(false) == 12 && city.GetDefense(true) == 22);
    check(knowledge.GetKnownCity(1u).GetDefense(true) == 24);
    GameCore::AI::CivKnowledge::ArmyInfo info;
    check(knowledge.GetArmyAt(Enemy{1}, target, 3, info, 20, 2, true) == 30);
    check(info.size() == 1 && info.front().Num == 1 && !info.front().Location.IsValid());
    check(knowledge.GetArmyAt(Enemy{1}, target, 3, info, 21, UINT32_MAX, false) == 0 && !info.size());
    Operation op;
    OperationDef def;
    check(op.Initialize(&player, 77, def, Enemy{1}, target, target));
    check(op.GetTargetStrength() == 39 + 12 + 14 && op.m_knownEnemyDistricts.size() == 2);
    check(op.m_knownEnemies.size() == 1 && op.m_knownEnemies.front().Num == 1);
    {
        GameCore::Definition::TargetTypeCollection types;
        for (const auto* name : {"TARGET_BARBARIAN_CAMP", "TARGET_ENEMY_COMBAT_DISTRICT",
                                 "TARGET_ENEMY_PASSIVE_DISTRICT", "TARGET_FRIENDLY_CITY",
                                 "TARGET_SETTLE_LOCATION", "TARGET_SCRIPT_SUPPLIED",
                                 "TARGET_ALLY_SUPPORT", "TARGET_DISASTER_CAPABLE"}) {
            auto row = std::make_unique<GameCore::Definition::TargetType>();
            row->SetTargetType(name);
            row->SetCollectionIndex(types.GetCount());
            types.push_back(std::move(row));
        }
        targets.targetTypes = &types;
        Operation goal;
        goal.m_player = &player;
        auto finished = [&](int type, Coord location) {
            goal.editTarget().TargetType = GameCore::AI::AiTargetType{type};
            goal.editTarget().Location = location;
            return goal.IsFinished();
        };
        check(!finished(0, west) && goal.IsTargetValid(false));
        check(finished(0, far) && !goal.IsTargetValid(true));
        for (int type : {1, 2}) {
            check(!finished(type, {4, 4}) && finished(type, far));
        }
        check(!finished(3, far) && !goal.IsTargetValid(false));
        check(!finished(4, far) && finished(5, target) && goal.IsTargetValid(true));
        goal.editTarget().TargetType = GameCore::AI::AiTargetType{7};
        check(goal.IsTargetValid(false));

        goal.editTarget().TargetType = GameCore::AI::AiTargetType{6};
        goal.editTarget().Enemy = Enemy{1};
        goal.editTarget().Location.SetInvalid();
        check(!goal.IsTargetValid(false));
        goal.editTarget().Location = target;
        goal.editTarget().Enemy = Enemy{-1};
        check(!goal.IsTargetValid(false));
        goal.editTarget().Enemy = Enemy{1};
        GameCore::Game::DiplomaticRelations live{3};
        GameCore::Diplomacy::Manager sessions;
        Simulation::Contact::Manager contacts{game, live, sessions, 0};
        Simulation::Deals::Context context;
        Simulation::Diplomacy::WarContext wars{context};
        Simulation::Diplomacy::ProposalEffects proposals{wars};
        Simulation::Diplomacy::DiplomacyState diplomacy{contacts, proposals};
        game.player_lifecycle.diplomacy = &diplomacy;
        check(!goal.IsTargetValid(false));
        live.SetJointWarTarget(0, 1, 2, 1);
        check(goal.IsTargetValid(false));
        live.alliance_types[live.index(0, 1)] = 0;
        live.war_types[live.index(0, 2)] = 0;
        check(!goal.IsTargetValid(true));
        game.lists.majors = {0, 2};
        check(goal.IsTargetValid(true));
        live.war_types[live.index(0, 2)] = -1;
        check(!goal.IsTargetValid(true));
        live.alliance_types[live.index(0, 1)] = -1;
        // West is six tiles away, the fresher sighting at far is seven away.
        goal.editTarget().Location = {3, 4};
        auto& age = army.m_armySize[0][1].TurnsSinceObservation;
        const auto savedAge = age;
        age = 3;
        check(!goal.IsTargetValid(false));
        age = savedAge;
        check(goal.IsTargetValid(false));
        game.lists.majors.clear();
        game.player_lifecycle.diplomacy = nullptr;
        targets.targetTypes = nullptr;
    }
    world.config.slots[1].level = Simulation::Initialization::barbarian;
    op.UpdateEnemyInfo();
    check(op.GetTargetStrength() == 20 + 12 + 14);
    op.SetEnemyPlayer(Enemy{-1});
    op.UpdateEnemyInfo();
    check(op.GetTargetStrength() == 31 + 20 + 12 + 14 + 39);
    check(op.m_knownEnemies.size() == 2 && int(op.m_knownEnemies[0].UnitType) == 0 &&
          op.m_knownEnemies[0].Num == 2 && op.m_knownEnemies[1].Num == 1);
    knowledge.UpdateUnit(Enemy{1}, Type{0}, west, 51, Rank{1}, 2);
    roster.grants.formation_strength[1][1] = 3;
    check(knowledge.GetArmyAt(Enemy{1}, target, 3, info, 0, 2, false) ==
          23 + rules.COMBAT_CORPS_STRENGTH_MODIFIER() - int(51 * rules.COMBAT_WOUNDED_DAMAGE_MULTIPLIER() * 0.01f));
    knowledge.UpdateUnit(Enemy{1}, Type{0}, west, 0, Rank{2}, 2);
    roster.grants.formation_strength[1][0] = 7;
    check(knowledge.GetArmyAt(Enemy{1}, target, 3, info, 0, 2, false) ==
          27 + rules.COMBAT_ARMY_STRENGTH_MODIFIER());
    game.config.participants = {1, 2};
    knowledge.Uninitialize();
    check(!knowledge.NumKnownCities() && !knowledge.NumKnownCamps() && !army.size());
    const auto allocation = game.allocation;
    game.allocation = {0, 1, 2};
    sight.Initialize(world.map.GetGridWidth(), world.map.GetGridHeight(), true, false);
    sight.InitializePlayer(0);
    game.visibility = &sight;
    auto& view = sight.EditVisibility(0);
    const auto visible = world.map.GetPlotIndex(target);
    const auto revealed = world.map.GetPlotIndex(west);
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, visible, 1);
    view.SetGroupRevealed(Simulation::Visibility::combined, revealed, true);
    world.builder.definitions.resize(1);
    world.builder.definitions[0].camp = true;
    game.turn_state(0).alive = false;
    knowledge.Initialize(&player);
    check(knowledge.m_owner == Enemy{0} && !knowledge.m_playerKnowledge.size() && !army.size() &&
          !knowledge.m_knownCities.capacity() && !knowledge.m_yieldAverage.capacity() && !knowledge.m_yieldError.capacity());
    game.turn_state(0).alive = true;
    Simulation::DistrictConstruction::World sites{world.world, {}};
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{world.map, formation, grants.State(0).movement.units, 0, 0};
    Simulation::CityRangeAttack::DistrictStrength strength{grants, placement};
    const bool wasParticipant = std::exchange(player.ever_alive, true);
    check(!targets.IsInitialized() && targets.Initialize(&player, sites, strength));
    check(GameCore::AI::TargetsTest::Archive(targets) == 0x3c0000);
    player.ever_alive = wasParticipant;
    check(targets.IsInitialized() && targets.Initialize(&player, sites, strength));
    check(!game.GetSignals().plot_revealed.Empty() && targets.GetReleaseTurn() == 1);
    static_assert(sizeof(GameCore::AI::WarKnowledge) == 16 && sizeof(GameCore::AI::PlayerKnowledge) == 8);
    check(knowledge.m_playerKnowledge.size() == 64 && knowledge.m_warKnowledge.size() == 64 &&
          army.size() == 2 && !knowledge.m_playerArmies[0].size());
    check(knowledge.m_knownCities.capacity() >= 20 && knowledge.m_totalHostileArmiesOfType.get().size() == 2 &&
          knowledge.m_yieldAverage.size() >= 3 && knowledge.m_yieldAverage.size() == knowledge.m_yieldError.size());
    for (const auto& value : knowledge.m_yieldAverage) check(!value.raw);
    for (const auto& value : knowledge.m_yieldError) check(!value.raw);
    // Both opponents contributed to UpdateEnemyInfo. Make peace with player 2
    // before testing score decay. The packed pairs are (0,2), (1,2), (0,1).
    relations.war_types[0] = -1;
    check(relations.IsAtWar(0, 1) && !relations.IsAtWar(0, 2));
    knowledge.relations = &relations;
    game.lists.majors = {0, 1};
    knowledge.StartWar(Enemy{1}, {}, FixedPointT<8>::FromRaw(17));
    auto& active = knowledge.EditWarKnowledge(Enemy{1});
    active.CaptureUnit({}, FixedPointT<8>{1001});
    check(&active == &knowledge.GetWarKnowledge(Enemy{1}) && active.Goal().raw == 17);
    auto& peaceful = knowledge.EditWarKnowledge(Enemy{2});
    check(peaceful.Opponent() == Enemy{-1} && !peaceful.CurrentWarScore().raw);
    peaceful.Initialize(Enemy{2}, {}, FixedPointT<8>::FromRaw(7));
    peaceful.CaptureUnit({}, FixedPointT<8>{-1000});
    auto copied = peaceful;
    auto movedWar = std::move(copied);
    movedWar.DecayScore();
    check(movedWar.CurrentWarScore().raw == -990 * 256 && copied.CurrentWarScore().raw == -1000 * 256);
    movedWar.CaptureUnit({}, FixedPointT<8>{991});
    movedWar.DecayScore();
    check(!movedWar.CurrentWarScore().raw);
    movedWar.CaptureUnit({}, FixedPointT<8>{-1001});
    movedWar.DecayScore();
    check(movedWar.CurrentWarScore().raw == -901 * 256);
    movedWar.Initialize(Enemy{2}, {}, {});
    movedWar.CaptureUnit({}, FixedPointT<8>::FromRaw(INT32_MIN));
    movedWar.DecayScore();
    check(movedWar.CurrentWarScore().raw == INT32_MIN + 10 * 256);

    knowledge.UpdateBarbarianCamp(camp);
    knowledge.UpdateBarbarianCamp(other);
    knowledge.UpdateBarbarianCamp({terrain, *world.map.GetPlot(far)});
    knowledge.m_barbarians[2].IncrementTurn();
    for (auto location : {target, west, far, Coord{4, 4}, Coord{5, 4}}) {
        auto& known = knowledge.m_knownCities.emplace_back();
        known.m_location = location;
        known.m_id = GameCore::Player::CityID(Enemy{1}, knowledge.NumKnownCities());
        known.m_expectedYield = {1, -1, int(knowledge.NumKnownCities())};
        known.m_buildingsInProgress.assign(3, false);
        known.m_hasBuildings.assign(3, false);
        if (location == target) known.m_buildingsInProgress[0] = true;
        if (location == west) known.m_hasBuildings[1] = true;
        if (location == far) known.m_buildingsInProgress[2] = true;
    }
    using Building = GameCore::BuildingTypes;
    check(knowledge.IsAnyoneBuilding(Building{0}, true) && knowledge.IsAnyoneBuilding(Building{1}, true));
    knowledge.UpdateUnit(Enemy{1}, Type{0}, target, 9, Rank{1}, 0x10006);
    knowledge.UpdateUnit(Enemy{1}, Type{1}, west, 9, Rank{1}, 0x10007);
    knowledge.UpdateUnit(Enemy{2}, Type{1}, far, 0, Rank{0}, 0x10008);
    army.m_armySize[0][0].TurnsSinceObservation = 20;
    knowledge.IncrementTurn();
    check(!knowledge.IsAnyoneBuilding(Building{0}, false) && !knowledge.IsAnyoneBuilding(Building{1}, false) &&
          knowledge.IsAnyoneBuilding(Building{2}, true));
    check(active.CurrentWarScore().raw == 1001 * 256 && peaceful.CurrentWarScore().raw == -990 * 256);
    check(camps.size() == 1 && camps[0].GetLocation() == far && CampTest::Age(camps[0]) == 1);
    check(knowledge.NumKnownCities() == 3 && knowledge.GetKnownCity(0u).GetLocation() == far &&
          knowledge.GetKnownCity(0u).TimeSinceSeen() == 1 && knowledge.GetKnownCity(2u).GetId().GetID() == 5);
    check(knowledge.GetAverageYield(GameCore::YieldTypes{0}).raw == 255 &&
          knowledge.GetAverageYield(GameCore::YieldTypes{1}).raw == -255 &&
          knowledge.GetAverageYield(GameCore::YieldTypes{2}).raw == 1023 &&
          knowledge.GetYieldError(GameCore::YieldTypes{2}).raw == 256);
    GameCore::AI::CityKnowledge assigned;
    assigned = std::move(knowledge.m_knownCities.back());
    check(assigned.GetId().GetID() == 5 && assigned.m_expectedYield[2] == 5);
    while (knowledge.NumKnownCities() > 1) knowledge.m_knownCities.erase(knowledge.m_knownCities.end() - 1);
    check(knowledge.GetTotalHostileArmiesOfType(Type{0}) == 1 && knowledge.GetTotalHostileArmiesOfType(Type{1}) == 1);

    world.yields.plots.at(visible).improvement = 0;
    world.yields.plots.at(revealed).improvement = 0;
    auto& seen = add(0x10006, 0, 12, 0);
    seen.operations.location = target;
    seen.health.damage = 28;
    seen.range = 3;
    GameCore::Definition::TargetTypeCollection types;
    for (const auto* name : {"TARGET_LOW_PRIORITY_UNIT", "TARGET_MEDIUM_PRIORITY_UNIT", "TARGET_HIGH_PRIORITY_UNIT",
                             "TARGET_BARBARIAN_CAMP", "TARGET_FRIENDLY_CITY", "TARGET_ALLY_SUPPORT", "TARGET_CIVILIAN_UNIT",
                             "TARGET_AIR_UNIT", "TARGET_NEUTRAL_CIVILIAN_UNIT", "TARGET_ENEMY_IMPROVEMENT",
                             "TARGET_SETTLE_LOCATION", "TARGET_ENEMY_COMBAT_DISTRICT", "TARGET_RELIGIOUS_CIVILIAN"}) {
        auto row = std::make_unique<GameCore::Definition::TargetType>();
        row->SetTargetType(name);
        row->SetCollectionIndex(types.GetCount());
        types.push_back(std::move(row));
    }
    targets.targetTypes = &types;
    {
        Operation settle;
        settle.m_player = &player;
        settle.editTarget().TargetType = GameCore::AI::AiTargetType{10};
        check(!settle.IsTargetValid(false));
        settle.editTarget().Location = {1, 24};
        check(settle.IsTargetValid(true));
        settle.editTarget().Location = target;
        auto& tile = world.cities.plots.at(visible);
        tile.water = true;
        check(!settle.IsTargetValid(false));
        tile.water = false;
        grants.occupants.AddUnit({PlayerTypes(29), 7, ComponentID::UNIT}, target, 0, world.map);
        check(settle.IsTargetValid(true) && !grants.players.contains(29));
        check(grants.occupants.RemoveUnit({PlayerTypes(29), 7, ComponentID::UNIT}, target, 0) == 0);
        relations.war_types[2] = -1;
        settle.editBlockedTurns() = 2;
        check(settle.IsTargetValid(false) && !settle.IsTargetValid(true));
        settle.editBlockedTurns() = 3;
        check(!settle.IsTargetValid(false));
        view.SetGroupVisibilityCount(Simulation::Visibility::combined, visible, 0);
        check(settle.IsTargetValid(true));
        view.SetGroupVisibilityCount(Simulation::Visibility::combined, visible, 1);
        relations.war_types[2] = 0;
    }
    auto* area = map.EditAreas().Add();
    area->plots = 5;
    world.builder.tiles.at(visible).area = area->GetID();
    world.builder.areas.try_emplace(area->GetID());
    auto& regions = map.EditRegions();
    auto* home = regions.Add();
    auto* frontier = regions.Add();
    auto* unknown = regions.Add();
    home->ChangePlotCount(2);
    frontier->ChangePlotCount(2);
    unknown->ChangePlotCount(1);
    const auto eastIndex = world.map.GetPlotIndex(1, 4);
    const auto wrapIndex = world.map.GetPlotIndex(15, 4);
    map.GetRegionBuilder().owners[visible] = map.GetRegionBuilder().owners[eastIndex] = home;
    map.GetRegionBuilder().owners[revealed] = map.GetRegionBuilder().owners[wrapIndex] = frontier;
    map.GetRegionBuilder().owners[world.map.GetPlotIndex(far)] = unknown;
    const unsigned a = home->GetID(), b = frontier->GetID();
    GameCore::AI::GrandStrategic strategy;
    strategy.bind(player);
    using IDs = GameCore::IdList;
    const auto& tertiary = strategy.GetTertiaryRegions();
    Simulation::Regions::KnownRegions known;
    for (unsigned id : {0u, 8u, 0u, 64u}) known.insert(id);
    strategy.CreateTertiaryRegions(known);
    check(tertiary == IDs{64, 8, 0});
    for (unsigned id = 1; id <= 6; ++id) known.insert(id);
    strategy.CreateTertiaryRegions(known);
    check(tertiary == IDs{0, 64, 8, 1, 2, 3, 4, 5, 6});
    strategy.CreateTertiaryRegions({});
    check(tertiary.empty());

    // Two links to the same neighbor, with opposite endpoint order.
    for (bool reverse : {false, true}) {
        auto* link = regions.AddChokepoint();
        check(link->JoinRegion(reverse ? b : a) && link->JoinRegion(reverse ? a : b));
        home->JoinTo(link->GetID());
        frontier->JoinTo(link->GetID());
    }
    check(home->end() - home->begin() == 2 && *home->begin() == home->GetLink(0));
    using Strategy = GameCore::AI::GrandStrategicTest;
    check(Strategy::Promote(strategy, a) && Strategy::Promote(strategy, a));
    check(strategy.GetPrimaryRegions() == IDs{a} && strategy.GetSecondaryRegions() == IDs{b});
    check(Strategy::Promote(strategy, b) && Strategy::Promote(strategy, UINT32_MAX));
    check(strategy.GetPrimaryRegions() == IDs{a, b, UINT32_MAX} && strategy.GetSecondaryRegions() == IDs{a});
    seen.military_formation = 2;
    auto& hidden = add(0x10009, 1, 8, 0);
    hidden.operations.location = target;
    grants.State(1).movement.units.at(0x10009).hidden_visibility = true;
    player.GetSignals().turn_activate.Emit(4, false);
    player.GetSignals().turn_activate.Emit(3, true);
    check(army.m_armySize[0][0].TurnsSinceObservation == 21 && camps.size() == 1 && tertiary.empty());
    player.GetSignals().turn_activate.Emit(4, true);
    check(tertiary == IDs{a, b} && targets.GetRegionPercentRevealed(a) == 0.5f &&
          targets.GetRegionPercentRevealed(b) == 0.5f && !targets.GetRegionPercentRevealed(unknown->GetID()) &&
          !targets.GetRegionPercentRevealed(UINT32_MAX) && targets.GetAreaPercentRevealed(area->GetID()) == 0.2f &&
          !targets.GetAreaPercentRevealed(UINT32_MAX));
    // The age-21 sighting expired before totals were computed, then the scan added it again.
    check(!knowledge.GetTotalHostileArmiesOfType(Type{0}) && army[0] == 1 && army[1] == 1);
    const auto& fresh = army.m_armySize[0][0];
    check(!fresh.TurnsSinceObservation && fresh.KnownDamage == 28 && fresh.MilitaryFormation == Rank{2});
    check(camps.size() == 3 && CampTest::Guard(camps[1]) == 0 &&
          std::ranges::equal(targets.GetOperationStartPoints(), std::vector<Coord>{far, target, west}));
    check(!knowledge.GetAverageYield(GameCore::YieldTypes{0}).raw &&
          !knowledge.GetYieldError(GameCore::YieldTypes{2}).raw);
    GameCore::AI::CivKnowledgeTest::Recalculate(knowledge);
    check(knowledge.GetTotalHostileArmiesOfType(Type{0}) == 1);
    GameCore::AI::TargetList list;
    GameCore::AI::AiTarget candidate;
    list.push_back(candidate);
    list.clear();
    check(!list.size());
    check(list.begin() == list.end());
    auto& collected = const_cast<GameCore::AI::TargetList&>(targets.GetTargetList());
    collected.push_back(candidate);
    targets.CollectTargets();
    using Target = GameCore::AI::AiTargetType;
    using TargetChecks = GameCore::AI::TargetsTest;
    check(targets.GetReleaseTurn() == 1 && collected.size() == 2 && collected.end() == collected.begin() + 2);
    check(collected.begin()[0].TargetType == Target{2} && collected.begin()[0].Location == target &&
          collected.begin()[0].TargetId == ComponentID{PlayerTypes(1), 0x10006, ComponentID::UNIT} &&
          collected.begin()[0].TargetPriority == 28 && collected.begin()[0].TargetRange == 3 &&
          collected.begin()[0].RefreshLocation && collected.begin()[0].RefreshPriority &&
          collected.begin()[0].IsCurrentlyVisible);
    check(collected.begin()[1].TargetType == Target{3} && collected.begin()[1].Location == west &&
          !collected.begin()[1].TargetId.IsValid() && !collected.begin()[1].TargetPriority &&
          collected.begin()[1].TargetRange == 3 && !collected.begin()[1].RefreshLocation &&
          !collected.begin()[1].RefreshPriority && !collected.begin()[1].IsCurrentlyVisible);
    check(targets.NumNotVisibleTiles() == 4 && targets.NumUnrevealedTiles() == 3);
    check(&(list = collected) == &list && &list[1] == list.begin() + 1 && &list[0] != &collected[0]);
    check(list[0].TargetId == collected[0].TargetId && list[0].TargetPriority == 28 && list[1].Location == west);
    list = static_cast<const GameCore::AI::TargetList&>(list);
    list.clear();
    check(!list.size() && collected.size() == 2 && collected[0].TargetPriority == 28);

    // A rejected defender still consumes the plot. The camp in fog bypasses
    // the desired-type gate, but a visible camp cannot replace this defender.
    TargetChecks::Desired(targets, 0, false);
    TargetChecks::Desired(targets, 3, false);
    auto& fields = TargetChecks::Fields(targets);
    fields[3].dirty = fields[4].dirty = false;
    targets.CollectTargets();
    check(collected.size() == 1 && collected[0].TargetType == Target{3} && collected[0].Location == west &&
          !collected[0].IsCurrentlyVisible && !collected[0].TargetRange && fields[3].dirty && !fields[4].dirty);
    TargetChecks::Desired(targets, 0, true);
    TargetChecks::Desired(targets, 3, true);

    // A stale roster and grid entry cannot make an unallocated player a defender.
    game.player_to_index[1] = -1;
    targets.CollectTargets();
    check(collected.size() == 2 && collected.begin()->TargetType == Target{3});
    game.player_to_index[1] = 1;

    // The stronger hidden unit wins only after detection. Ties preserve grid order.
    hidden.health.combat_modifier = 4;
    check(sight.ChangeGroupHiddenVisibilityCount(Simulation::Visibility::combined, 0, visible, 0, 1));
    targets.CollectTargets();
    check(collected.begin()->TargetId.GetID() == seen.GetID());
    hidden.health.combat_modifier = 5;
    hidden.range = 2;
    hidden.health.damage = 19;
    targets.CollectTargets();
    check(collected.begin()->TargetId.GetID() == hidden.GetID() && collected.begin()->TargetPriority == 19 &&
          collected.begin()->TargetRange == 2 && collected.begin()[1].TargetRange == 2);
    grants.types[1].team_visibility = true;
    targets.CollectTargets();
    check(collected.begin()->TargetId.GetID() == seen.GetID());
    grants.types[1].team_visibility = false;
    check(sight.ChangeGroupHiddenVisibilityCount(Simulation::Visibility::combined, 0, visible, 0, -1));
    targets.CollectTargets();
    check(collected.begin()->TargetId.GetID() == seen.GetID());
    hidden.hidden_visibility_forfeited = true;
    targets.CollectTargets();
    check(collected.begin()->TargetId.GetID() == hidden.GetID());
    hidden.health.damage = hidden.health.max_damage;
    targets.CollectTargets();
    check(collected.size() == 2 && collected.begin()->TargetType == Target{3});
    hidden.operations.delayed_death = true;
    targets.CollectTargets();
    check(collected.begin()->TargetId.GetID() == seen.GetID());
    hidden.operations.delayed_death = hidden.hidden_visibility_forfeited = false;
    hidden.health.combat_modifier = hidden.health.damage = 0;

    // A fresh observation at deactivation never performs the collection pass.
    check(knowledge.GetKnownCity(0u).TimeSinceSeen() == 2);
    world.builder.tiles.at(eastIndex).area = 0;
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, eastIndex, 1);
    player.GetSignals().turn_deactivate.Emit(-1);
    player.GetSignals().turn_activate.Emit(4, false);
    check(knowledge.GetKnownCity(0u).TimeSinceSeen() == 2 && targets.GetRegionPercentRevealed(a) == 0.5f &&
          targets.NumNotVisibleTiles() == 4);
    targets.CollectTargets();
    targets.CollectTargets();
    check(targets.GetRegionPercentRevealed(a) == 1.0f && targets.GetAreaPercentRevealed(area->GetID()) == 0.4f &&
          targets.NumNotVisibleTiles() == 3 && targets.NumUnrevealedTiles() == 2);
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, eastIndex, 0);

    // Revealed fog still supplies a region. Once both cells disappear, the next
    // scan clears the entire borrowed list and zeros the previous counters.
    view.SetGroupRevealed(Simulation::Visibility::combined, revealed, false);
    targets.CollectTargets();
    check(tertiary == IDs{a} && !targets.GetRegionPercentRevealed(b));
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, visible, 0);
    targets.CollectTargets();
    check(tertiary.empty() && !targets.GetRegionPercentRevealed(a) &&
          !targets.GetAreaPercentRevealed(area->GetID()));
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, visible, 1);
    view.SetGroupRevealed(Simulation::Visibility::combined, revealed, true);
    targets.CollectTargets();
    check(tertiary == IDs{a, b} && collected.size() == 2);
    // A noncombat stack member promotes the selected defender even without a camp.
    auto& moving = grants.State(1).movement.units.at(seen.GetID());
    collected.begin()[0].TargetType = Target{0};
    TargetChecks::Escorts(targets);
    check(collected.begin()[0].TargetType == Target{1});
    collected.begin()[1].Location = {5, 4};
    TargetChecks::Camps(targets);
    check(collected.begin()[0].TargetType == Target{1});
    grants.types[0].ranged = 0;
    seen.health.ChangeBombardStrengthModifier(1);
    seen.range = 4;
    TargetChecks::Camps(targets);
    check(collected.begin()[0].TargetType == Target{2} && collected.begin()[0].TargetPriority == 28);
    seen.health.ChangeBombardStrengthModifier(-1);
    moving.base_moves = 2;
    collected.begin()[0].TargetType = Target{0};
    collected.begin()[1].TargetType = Target{5};
    collected.begin()[1].Location = {4, 4};
    TargetChecks::Cities(targets);
    check(collected.begin()[0].TargetType == Target{0});
    collected.begin()[1].Location = west;
    TargetChecks::Cities(targets);
    check(collected.begin()[0].TargetType == Target{1});
    collected.begin()[1].TargetType = Target{4};
    seen.health.ranged_modifier = 8;
    seen.range = 2;
    TargetChecks::Cities(targets);
    check(collected.begin()[0].TargetType == Target{1});
    seen.range = 3;
    TargetChecks::Cities(targets);
    check(collected.begin()[0].TargetType == Target{2});
    seen.health.ranged_modifier = 0;

    // A one-turn-old observation resolves the current location and retains the observed ID.
    auto& absent = grants.State(1).units.try_emplace(0x1000a, 1, 1, 0x1000a).first->second;
    auto& absentMoving = grants.State(1).movement.units[absent.GetID()];
    absentMoving.owner = 1;
    absentMoving.combat = 11;
    absent.operations.location = {11, 4};
    knowledge.UpdateUnit(Enemy{1}, Type{1}, west, 50, Rank{0}, absent.GetID());
    auto& age = army.m_armySize[1].back().TurnsSinceObservation;
    GameCore::AI::CivKnowledge::ArmyInfo unseen;
    check(unseen.emplace_back(Type{1}, west).Num == 1);
    knowledge.GetUnseenUnits(Enemy{1}, unseen, 1, 2);
    check(!unseen.size());
    age = 1;
    knowledge.GetUnseenUnits(Enemy{1}, unseen, 1, 1);
    check(!unseen.size());
    knowledge.GetUnseenUnits(Enemy{1}, unseen, 1, 2);
    check(unseen.size() == 1 && unseen.front().Num == absent.GetID() && unseen.front().Location == absent.GetLocation());
    targets.CollectTargets();
    check(collected.size() == 3 && collected.begin()[2].Location == absent.GetLocation() &&
          collected.begin()[2].TargetId == ComponentID{PlayerTypes(1), absent.GetID(), ComponentID::UNIT} &&
          collected.begin()[2].TargetType == Target{2} && !collected.begin()[2].TargetPriority &&
          !collected.begin()[2].RefreshLocation && !collected.begin()[2].RefreshPriority &&
          !collected.begin()[2].IsCurrentlyVisible);
    absent.operations.delayed_death = true;
    knowledge.GetUnseenUnits(Enemy{1}, unseen, 1, 2);
    check(!unseen.size());
    age = 2;

    // The release turn only blocks visible, foreign-owned plots.
    auto& owner = world.yields.plots.at(visible).owner;
    const auto savedOwner = owner;
    const auto savedTurn = world.processor.turn;
    owner = 1;
    world.processor.turn = 0;
    targets.CollectTargets();
    check(collected.size() == 1 && collected.begin()->Location == west && tertiary == IDs{a, b});
    world.processor.turn = 1;
    targets.CollectTargets();
    check(collected.size() == 2 && collected.begin()->Location == target);
    world.processor.turn = savedTurn;
    owner = savedOwner;

    // An unescorted builder blocks the religious layer. Recycled slots resolve
    // to the current ID even when the grid still contains the old generation.
    {
        auto& enemyUnits = grants.State(1);
        const auto east = world.map.GetPlot(eastIndex)->GetLocation();
        view.SetGroupVisibilityCount(Simulation::Visibility::combined, eastIndex, 1);
        auto& builder = enemyUnits.units.try_emplace(0x2000b, 1, 1, 0x2000b).first->second;
        builder.operations.location = east;
        auto& civilian = enemyUnits.movement.units[builder.GetID()];
        civilian.owner = 1;
        civilian.type = 1;
        const auto saved = grants.types[1];
        grants.types[1] = {.formation_class = 0xc2510aa7};
        const ComponentID old{PlayerTypes(1), 0x1000b, ComponentID::UNIT};
        grants.occupants.AddUnit(old, east, 0, world.map);
        auto& missionary = enemyUnits.units.try_emplace(0x1000c, 1, 1, 0x1000c).first->second;
        missionary.operations.location = east;
        auto& religious = enemyUnits.movement.units[missionary.GetID()];
        religious.owner = 1;
        religious.religion = 2;
        const ComponentID priest{PlayerTypes(1), missionary.GetID(), ComponentID::UNIT};
        grants.occupants.AddUnit(priest, east, 3, world.map);
        targets.CollectTargets();
        check(collected.size() == 3 && collected.begin()[1].TargetType == Target{6} &&
              collected.begin()[1].TargetId.GetID() == builder.GetID() && !collected.begin()[1].RefreshPriority);
        relations.war_types[2] = -1;
        targets.CollectTargets();
        check(collected.begin()[1].TargetType == Target{8});
        relations.war_types[2] = 0;
        grants.types[1].formation_class = 0xf1c32241;
        targets.CollectTargets();
        check(collected.begin()[1].TargetType == Target{2} && collected.begin()[1].RefreshPriority);
        grants.types[1].spy = true;
        targets.CollectTargets();
        check(collected.size() == 2);
        grants.occupants.RemoveUnit(old, east, 0);
        auto& religions = world.cities.religions.religions.Edit();
        religions.push_back({.type = 2, .founder = player.GetReligion()->id});
        targets.CollectTargets();
        check(collected.size() == 2);
        religious.religion = 3;
        targets.CollectTargets();
        check(collected.size() == 3 && collected.begin()[1].TargetType == Target{12} &&
              collected.begin()[1].TargetId == priest && !collected.begin()[1].RefreshPriority);
        religions.pop_back();
        grants.occupants.RemoveUnit(priest, east, 3);
        for (unsigned id : {0x2000bu, 0x1000cu}) {
            enemyUnits.movement.units.erase(id);
            enemyUnits.units.erase(id);
        }
        grants.types[1] = saved;
        view.SetGroupVisibilityCount(Simulation::Visibility::combined, eastIndex, 0);
    }
    // A minor uses the city policy and the signed influence on its actual district.
    world.config.slots[0].level = Simulation::Religion::minor_level;
    GameCore::AI::Targets minor;
    minor.relations = &relations;
    minor.targetTypes = &types;
    minor.UpdateKnowledgeBase({}, player, sites, strength);
    GameCore::AI::InfluenceMap influence;
    auto& cells = influence.bindMap(world.map);
    cells.resize(world.map.GetPlotCount());
    const auto center = world.map.GetPlotIndex(world.city.GetLocation());
    cells.at(center) = -27;
    player.influence_map = &influence;
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, center, 1);
    Simulation::PlotYield::DistrictState state{0, true};
    Simulation::DistrictWork district{state, center};
    district.id = 0x30011;
    district.SetCity(world.city);
    GameCore::Player::Districts districts{};
    districts.districts.emplace(district.id, &district);
    sites.players[0] = &districts;
    auto& cityPlot = world.cities.plots.at(center);
    const auto savedPlot = cityPlot;
    cityPlot.owner = 0;
    cityPlot.district = 0;
    cityPlot.SetDistrict(district.id);
    {
        Operation assault;
        assault.m_player = &player;
        assault.editTarget().TargetType = Target{11};
        check(!assault.IsTargetValid(false));
        assault.editTarget().TargetId = cityPlot.GetDistrict();
        const auto oldOwner = world.yields.plots.at(center).owner;
        world.yields.plots.at(center).owner = world.city.GetOwner();
        check(!assault.IsTargetValid(false));
        auto& observed = knowledge.m_knownCities.emplace_back();
        observed.m_id = GameCore::Player::CityID{Enemy{0}, world.city.GetID()};
        auto& defense = observed.m_cityDefenses.emplace_back();
        defense.GarrisonDefense = 20;
        check(assault.IsTargetValid(false));
        defense.OuterDefense = 10;
        check(!assault.IsTargetValid(false));
        assault.editOpDefinition().TargetParameter = 1;
        check(assault.IsTargetValid(true));
        assault.editOpDefinition().TargetParameter = 0;
        auto& member = player.EditUnits()->units.at(0x10003);
        member.operations.delayed_death = true;
        assault.editTeams().emplace_back().m_teamMembers = {9999, member.GetID()};
        check(!assault.IsTargetValid(false));
        member.operations.delayed_death = false;
        knowledge.m_knownCities.erase(knowledge.m_knownCities.end() - 1);
        world.yields.plots.at(center).owner = oldOwner;
    }
    moving.base_moves = 4;
    strategy.CreateTertiaryRegions({});
    minor.CollectTargets();
    check(minor.GetReleaseTurn() == 0 && minor.GetTargetList().size() == 3 &&
          minor.begin()[0].TargetType == Target{2} && minor.begin()[2].TargetType == Target{4} &&
          minor.begin()[2].Location == world.city.GetLocation() && minor.begin()[2].TargetId == cityPlot.GetDistrict() &&
          minor.begin()[2].TargetPriority == -27 && !minor.begin()[2].RefreshLocation &&
          minor.begin()[2].RefreshPriority && !minor.begin()[2].IsCurrentlyVisible);
    check(tertiary == IDs{a, b});
    check(&Globals::GetPlayerVisibility(Enemy{0}) == &view);
    auto& scout = grants.State(0).units.try_emplace(0x10015, 0, 0, 0x10015).first->second;
    grants.State(0).movement.units[scout.GetID()].domain = 2;
    scout.operations.location = target;
    view.SetGroupRevealed(Simulation::Visibility::combined, visible, true);
    grants.plot = [&](const Unit&, const GameCore::Map::IInstance::Plot& plot) {
        const auto& tile = world.yields.plots.at(plot.index);
        return Simulation::Initialization::PlacementPlot{
            .terrain = tile.GetTerrainType(), .owner = tile.GetOwner(),
            .impassable = tile.impassable, .revealed = view.IsRevealed(plot.index)};
    };
    using Explorer = GameCore::AI::HomelandRegionTest;
    check(!Explorer::Closest(scout, {}));
    // Equidistant wrapped cells use map order even with a reversed region list.
    const auto* east = Explorer::Closest(scout, IDs{b, a});
    check(east && east->plot.index == eastIndex && east->GetRegion() == home);
    grants.layer_zero_counts[eastIndex] = 1;
    const auto* wrapped = Explorer::Closest(scout, tertiary);
    check(wrapped && wrapped->plot.index == wrapIndex && east->plot.index == eastIndex);
    world.yields.plots.at(wrapIndex).impassable = true;
    check(!Explorer::Closest(scout, tertiary));
    grants.layer_zero_counts.erase(eastIndex);
    check(Explorer::Closest(scout, tertiary) == east);
    map.GetRegionBuilder().owners[eastIndex] = nullptr;
    scout.operations.location = east->plot.GetLocation();
    check(!east->GetRegion() && Explorer::Closest(scout, IDs{UINT32_MAX}) == east);
    map.GetRegionBuilder().owners[eastIndex] = home;
    world.yields.plots.at(wrapIndex).impassable = false;
    grants.plot = {};
    grants.State(0).movement.units.erase(scout.GetID());
    grants.State(0).units.erase(0x10015);
    view.SetGroupRevealed(Simulation::Visibility::combined, visible, false);
    player.grand_strategic_ai = nullptr;
    cityPlot = savedPlot;
    sites.players.erase(0);
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, center, 0);
    player.influence_map = nullptr;
    world.config.slots[0].level = Simulation::Initialization::barbarian;
    // Control polls Targets before the first city/tree command, including
    // repeated polls of the same priority. A mid-turn war does not age knowledge.
    {
        GameCore::AI::Control::Manager control;
        auto* oldControl = std::exchange(player.ai_control, &control);
        control.Initialize(&player);
        GameCore::AI::Military military;
        auto* oldMilitary = std::exchange(player.military_ai, &military);
        GameCore::AI::Planning::Manager planning;
        check(planning.Initialize(&player));
        auto& assault = military.install(0x1000a, player);
        assault.editTarget().Enemy = Enemy{1};
        assault.editTarget().Location = target;
        GameCore::AI::Control::Callbacks callbacks;
        assault.editTreeControlId() = control.CreateController(&callbacks)->GetID();
        assault.editOpStrength() = 71;
        const int priorId = std::exchange(game.players[1].id, 1);
        targets.InitializePostLoad();
        game.GetSignals().war_declared.Emit(1, 2, 0, false);
        check(targets.DoTurn({}) && assault.GetCombatStrength() == 71);
        const auto oldAge = army.m_armySize[0][0].TurnsSinceObservation;
        seen.health.damage = 33;
        game.GetSignals().war_declared.Emit(1, 0, 1, true);
        check(active.Opponent() == Enemy{1} && !active.Goal().raw && !active.CurrentWarScore().raw &&
              assault.GetCombatStrength() == 71);
        int polls = 0;
        control.priority = 0;
        control.update.emplace_back([&](int priority) {
            check(priority == 0 && collected.begin()->TargetPriority == 33 &&
                  assault.GetTargetStrength() > 0 && !assault.m_knownEnemies.empty());
            if (!polls++) {
                check(!assault.GetCombatStrength());
                assault.editOpStrength() = 79;
                seen.health.damage = 35;
                return false;
            }
            check(assault.GetCombatStrength() == 79);
            return true;
        });
        control.DoTurn(true, world.gameplay);
        check(polls == 2 && control.IsDoneTurn() && army.m_armySize[0][0].TurnsSinceObservation == oldAge);
        game.GetSignals().war_declared.Emit(0, 1, 1, false);
        control.priority = 0;
        control.update.clear();
        control.DoTurnDeactivate(true);
        check(!assault.GetCombatStrength() && collected.begin()->TargetPriority == 35);
        game.players[1].id = priorId;
        planning.Uninitialize();
        military.Uninitialize();
        player.military_ai = oldMilitary;
        player.ai_control = oldControl;
        seen.health.damage = 28;
    }
    Simulation::Test::CheckLiveTrade(world, targets, sites, strength);
    targets.Uninitialize();
    targets.Uninitialize();
    check(!targets.IsInitialized() && TargetChecks::Archive(targets) == UINT32_MAX &&
          game.GetSignals().plot_revealed.Empty() && game.GetSignals().war_declared.Empty() &&
          !targets.NumUnrevealedTiles() && !targets.NumNotVisibleTiles() && targets.GetOperationStartPoints().empty() &&
          !targets.GetTargetList().size() && !knowledge.NumKnownCamps());
    check(!knowledge.m_playerKnowledge.size() && !knowledge.m_warKnowledge.size());
    knowledge.relations = nullptr;
    game.allocation = allocation;
    game.visibility = nullptr;
    game.map_instance = nullptr;
    game.lists.majors.clear();
    contextGame.map_instance = nullptr;
    check(!Globals::GetMap() && !world.gameplay.GetCallCount());
    game.lists.alive.clear();
    op.UpdateEnemyInfo();
    check(!op.GetTargetStrength() && op.m_knownEnemies.empty() && op.m_knownEnemyDistricts.empty());
    knowledge.parameters = nullptr;
    targets.relations = nullptr;
    targets.targetTypes = nullptr;
}

void OpeningKnowledge() {
    Simulation::Test::ConstructionFixture world;
    auto& game = world.game;
    game.grants = &world.grants;
    game.config.participants = game.allocation = game.lists.alive = {0, 1};
    game.config.slots[0].level = Simulation::Religion::minor_level;
    game.config.slots[1].level = Simulation::Initialization::major;
    for (int id : {0, 1}) {
        game.turn_state(id).valid = game.turn_state(id).alive = true;
        game.player_to_index[id] = id;
        game.players[id].id = id;
        game.players[id].game = &game;
        game.players[id].ever_alive = true;
    }
    auto& player = game.players[0];
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::Map::Instance map{world.map, world.world};
    auto& sight = map.EditPlayerVisibility();
    sight.Initialize(world.map.GetGridWidth(), world.map.GetGridHeight(), true, false);
    sight.InitializePlayer(0);
    game.visibility = &sight;
    auto& view = sight.EditVisibility(0);
    auto& contextGame = GameCore::Context::Globals::GetContext()->GetStream().game;
    contextGame.map_instance = game.map_instance = &map;
    Simulation::DistrictConstruction::World sites{world.world, {}};
    GameCore::Formation::Instance formation;
    GameCore::Rules::Players::Shared::Instance placement{world.map, formation, world.grants.State(0).movement.units, 0, 0};
    Simulation::CityRangeAttack::DistrictStrength strength{world.grants, placement};
    Simulation::Movement::Relations relations{2, {-1}};
    GameCore::Definition::TargetTypeCollection types;
    GameCore::AI::Targets targets;
    targets.targetTypes = &types;
    targets.relations = &relations;
    player.external_targets = &targets;
    world.builder.definitions.resize(1);
    world.builder.definitions[0].camp = true;
    world.builder.areas.try_emplace(3);
    world.grants.types = {{.combat = 10}, {.combat = 20}};
    constexpr GameCore::UnitTypes warrior{1};
    const Coord west{2, 4}, east{3, 4};
    const auto add = [&](short owner, unsigned id, Coord location, unsigned layer) -> Unit& {
        auto& roster = world.grants.State(owner);
        auto& unit = roster.units.try_emplace(id, owner, int(warrior), id).first->second;
        unit.roster = &world.grants;
        unit.operations.location = location;
        auto& moving = roster.movement.units[id];
        moving.owner = owner;
        moving.type = int(warrior);
        moving.combat = 20;
        const auto index = world.map.GetPlotIndex(location);
        world.builder.tiles.at(index).area = 3;
        view.SetGroupVisibilityCount(Simulation::Visibility::combined, index, 1);
        world.grants.occupants.AddUnit({PlayerTypes(owner), id, ComponentID::UNIT}, location, layer, world.map);
        return unit;
    };
    // Reverse roster order to distinguish the map scan from enumeration of owned units.
    auto& second = add(0, 0x10001, east, 0);
    auto& first = add(0, 0x10002, west, 0);
    add(0, 0x10003, east, 3);
    auto& hidden = add(1, 0x20002, west, 0);
    world.grants.State(1).movement.units.at(hidden.GetID()).hidden_visibility = true;
    check(targets.Initialize(&player, sites, strength));
    const auto& bindings = GameCore::AI::TargetsTest::Fields(targets);
    check(bindings[0].dirty && bindings[1].dirty && !bindings[2].dirty &&
          bindings[3].dirty && bindings[4].dirty && !bindings[5].dirty && !targets.GetReleaseTurn());
    const auto& knowledge = player.GetTargets().GetKnowledgeBase();
    const auto& army = knowledge.GetArmyKnowledge(Enemy{0});
    auto& signals = player.GetSignals();
    // The first off-turn estimate precedes priority 4 in the archived opening.
    game.processor.turn = 1;
    check(army.size() == 2 && knowledge.GetNumKnownUnits(Enemy{0}, warrior) == 0);
    signals.turn_activate.Emit(4, false);
    signals.turn_activate.Emit(3, true);
    check(!army[1] && targets.GetOperationStartPoints().empty());
    signals.turn_activate.Emit(4, true);
    check(army[1] == 2 && army.GetUnit(1, 0) == first.GetID() && army.GetUnit(1, 1) == second.GetID());
    check(!knowledge.GetNumKnownUnits(Enemy{1}, warrior) && !targets.GetTargetList().size());
    first.health.damage = 13;
    for (int priority = 3; priority >= 0; --priority) signals.turn_activate.Emit(priority, true);
    GameCore::AI::ArmyKnowledge::UnitInfoList rows;
    check(army.Units(1, rows) == 2 && rows[0].Location == west && !rows[0].KnownDamage && rows[0].AreaId == 3);
    // A recycled grid key resolves through the live roster. The hidden unit
    // becomes observable on deactivation after forfeiting hidden visibility.
    world.grants.occupants.RemoveUnit({PlayerTypes(1), hidden.GetID(), ComponentID::UNIT}, west, 0);
    world.grants.occupants.AddUnit({PlayerTypes(1), 0x10002, ComponentID::UNIT}, west, 0);
    hidden.hidden_visibility_forfeited = true;
    signals.turn_deactivate.Emit(-1);
    game.processor.turn = 2;
    check(knowledge.GetNumKnownUnits(Enemy{0}, warrior) == 2 &&
          knowledge.GetArmyKnowledge(Enemy{1}).GetUnit(1, 0) == hidden.GetID());
    check(army.Units(1, rows) == 2 && rows[0].KnownDamage == 13 && !rows[1].TurnsSinceObservation);
    view.SetGroupVisibilityCount(Simulation::Visibility::combined, world.map.GetPlotIndex(east), 0);
    view.SetGroupRevealed(Simulation::Visibility::combined, world.map.GetPlotIndex(east), true);
    second.health.damage = 17;
    signals.turn_activate.Emit(4, true);
    check(army.Units(1, rows) == 2 && !rows[0].TurnsSinceObservation &&
          rows[1].TurnsSinceObservation == 1 && !rows[1].KnownDamage && !world.gameplay.GetCallCount());
    // Direct observations arrive even after the owner's turn and outside current sight.
    auto& events = game.GetSignals();
    auto& live = targets.EditKnowledgeBase();
    const auto seed = world.gameplay.GetSeed();
    Simulation::Test::Participant home(world, second), away(world, hidden);
    auto& friendly = home.xp;
    auto& hostile = away.xp;
    world.grants.experience = [&](Unit& unit) -> GameCore::Unit::Experience& {
        if (&unit == &friendly.unit) return friendly;
        check(&unit == &hostile.unit);
        return hostile;
    };
    auto& war = live.EditWarKnowledge(Enemy{1});
    war.Initialize(Enemy{1}, GameCore::WarTypes{0}, 40);
    live.UnitKilledBy(nullptr, Enemy{1});
    live.UnitKilledBy(&second, Enemy{-1});
    war.CaptureCity({Enemy{0}, world.city.GetID()});
    check(!war.CurrentWarScore().raw);
    friendly.level = 3;
    live.UnitKilledBy(&second, Enemy{1});
    check(war.CurrentWarScore().raw == -30 * 256);
    live.UnitKilledBy(&hidden, Enemy{0});
    check(war.CurrentWarScore().raw == -10 * 256 && !live.GetWarKnowledge(Enemy{0}).CurrentWarScore().raw);
    hostile.level = 4;
    live.UnitKilledBy(&hidden, Enemy{2});
    check(war.CurrentWarScore().raw == 25 * 256 && !live.GetWarKnowledge(Enemy{2}).CurrentWarScore().raw);
    using Simulation::RangedOperations::Slot;
    GameCore::Combat::Results results;
    results.SetUnit(Slot::attacker, &home.actor);
    results.SetUnit(Slot::defender, &away.actor);
    hidden.health.damage = hidden.health.max_damage;
    second.health.damage = second.health.max_damage;
    events.combat_occurred.Emit(results);
    check(war.CurrentWarScore().raw == -5 * 256);
    second.health.damage = 17;
    events.combat_occurred.Emit(results);
    check(war.CurrentWarScore().raw == 30 * 256);
    results.SetUnit(Slot::attacker, nullptr);
    events.combat_occurred.Emit(results);
    check(war.CurrentWarScore().raw == 30 * 256);
    results.SetUnit(Slot::attacker, &away.actor);
    results.SetUnit(Slot::defender, &home.actor);
    events.combat_occurred.Emit(results);
    check(war.CurrentWarScore().raw == 65 * 256);
    hidden.health.damage = 0;
    second.health.damage = second.health.max_damage;
    events.combat_occurred.Emit(results);
    check(war.CurrentWarScore().raw == 35 * 256);
    second.health.damage = 17;
    events.combat_occurred.Emit(results);
    check(war.CurrentWarScore().raw == 35 * 256);
    world.grants.experience = {};
    const auto& definitions = *GameCore::Context::Globals::GetDefinitions();
    auto& buildings = const_cast<GameCore::Definition::BuildingCollection&>(definitions.GetBuildingDefinitions());
    auto& districtsDef = const_cast<GameCore::Definition::DistrictCollection&>(definitions.GetDistrictDefinitions());
    auto building = std::make_unique<GameCore::Definition::Building>();
    auto districtDef = std::make_unique<GameCore::Definition::District>();
    const auto buildingType = GameCore::BuildingTypes(buildings.GetCount());
    const auto districtType = GameCore::DistrictTypes(districtsDef.GetCount());
    building->SetCollectionIndex(buildings.GetCount());
    building->SetBuildingType("BUILDING_LIBRARY");
    building->SetCost(91);
    districtDef->SetCollectionIndex(districtsDef.GetCount());
    districtDef->SetDistrictType("DISTRICT_CAMPUS");
    districtDef->SetCost(55);
    buildings.push_back(std::move(building));
    districtsDef.push_back(std::move(districtDef));
    war.ImprovementPillaged(GameCore::ImprovementTypes{0}, true);
    war.BuildingPillaged(buildingType, false);
    war.DistrictPillaged(districtType, true);
    check(war.CurrentWarScore().raw == 14 * 256);
    war.ImprovementPillaged(GameCore::ImprovementTypes{0}, false);
    war.BuildingPillaged(buildingType, true);
    war.DistrictPillaged(districtType, false);
    check(war.CurrentWarScore().raw == 35 * 256 && war.Goal().raw == 40 * 256);
    second.military_formation = 1;
    signals.unit_created_in_city.Emit(&second, world.city.GetID());
    check(army.Units(1, rows) == 2 && rows[1].UnitId == second.GetID() &&
          rows[1].KnownDamage == 17 && !rows[1].TurnsSinceObservation &&
          int(rows[1].MilitaryFormation) == 1);
    hidden.health.damage = 31;
    signals.unit_damaged_by.Emit(&hidden);
    const auto& opponent = knowledge.GetArmyKnowledge(Enemy{1});
    check(opponent.Units(1, rows) == 1 && rows[0].KnownDamage == 31);
    events.player_introduced.Emit(nullptr, 0);
    live.IntroducePlayer(Enemy{-1});
    check(opponent[1] == 1);
    events.player_introduced.Emit(&game.players[1], 1);
    check(opponent.size() == 2 && !opponent[1] && army[1] == 2);
    signals.unit_damaged_by.Emit(&hidden);

    using Simulation::Test::TradeOwner;
    auto& knowledgeField = GameCore::AI::TargetsTest::Fields(targets).at(4);
    knowledgeField.dirty = false;
    events.players_met.Emit(1, 1);
    check(!knowledgeField.dirty);
    check(TradeOwner(knowledge.GetTradeKnowledge()) == Enemy{0});
    game.player_to_index[1] = 64;
    events.players_met.Emit(0, 1);
    check(TradeOwner(knowledge.GetTradeKnowledge()) == Enemy{0});
    game.player_to_index[1] = 3;
    events.players_met.Emit(1, 0);
    check(knowledgeField.dirty);
    check(TradeOwner(knowledge.GetTradeKnowledge()) == Enemy{1} &&
          &knowledge.GetPlayerKnowledge(Enemy{1}) == &live.m_playerKnowledge[3]);
    live.InitializePlayer(Enemy{0});
    events.players_met.Emit(0, 1);
    check(TradeOwner(knowledge.GetTradeKnowledge()) == Enemy{1});
    game.player_to_index[1] = 1;

    GameCore::Player::Districts districts{};
    player.districts = &districts;
    auto& owned = world.city.EditDistricts();
    owned.Initialize(world.city, world.cities);
    const auto plot = world.map.GetPlotIndex(east);
    Simulation::PlotYield::DistrictState state{0, true};
    Simulation::DistrictWork district{state, plot};
    district.id = 0x10004;
    district.SetCity(world.city);
    districts.districts.emplace(district.id, &district);
    owned.ids = {0x10005, district.id};
    const auto remember = [&](int owner, unsigned id) {
        live.m_knownCities.emplace_back().m_id = GameCore::Player::CityID{Enemy{owner}, id};
    };
    remember(1, 17);
    remember(0, world.city.GetID());
    remember(1, world.city.GetID());
    remember(0, 81);
    GameCore::AI::CivKnowledge snapshot;
    check(&(snapshot = live) == &snapshot && snapshot.NumKnownCities() == 4 &&
          snapshot.GetKnownCity(2u).GetOwner() == Enemy{1} &&
          snapshot.GetArmyKnowledge(Enemy{1}).GetUnit(1, 0) == hidden.GetID() &&
          snapshot.GetWarKnowledge(Enemy{1}).CurrentWarScore() == war.CurrentWarScore() &&
          TradeOwner(snapshot.GetTradeKnowledge()) == Enemy{1});
    snapshot.EditWarKnowledge(Enemy{1}).DecayScore();
    check(snapshot.GetWarKnowledge(Enemy{1}).CurrentWarScore().raw == 25 * 256 &&
          war.CurrentWarScore().raw == 35 * 256);
    view.SetGroupRevealed(Simulation::Visibility::combined, plot, false);
    events.city_destroyed.Emit(&world.city);
    check(knowledge.NumKnownCities() == 4);
    view.SetGroupRevealed(Simulation::Visibility::combined, plot, true);
    events.city_destroyed.Emit(&world.city);
    events.city_destroyed.Emit(&world.city);
    check(knowledge.NumKnownCities() == 3 && knowledge.GetKnownCity(1u).GetOwner() == Enemy{1} &&
          knowledge.GetKnownCity(1u).GetId().GetID() == world.city.GetID());
    knowledgeField.dirty = false;
    events.player_destroyed.Emit(1);
    check(knowledgeField.dirty);
    check(knowledge.NumKnownCities() == 1 && knowledge.GetKnownCity(0u).GetId().GetID() == 81 &&
          !opponent[1] && opponent.size() == 2 && army[1] == 2);
    check(snapshot.NumKnownCities() == 4 && snapshot.GetArmyKnowledge(Enemy{1})[1] == 1);
    check(&(snapshot = live) == &snapshot && snapshot.NumKnownCities() == 1 &&
          snapshot.GetKnownCity(0u).GetId().GetID() == 81 && !snapshot.GetArmyKnowledge(Enemy{1})[1]);
    owned.ids.clear();
    player.districts = nullptr;
    targets.Uninitialize();
    check(signals.unit_event.Empty() && events.combat_occurred.Empty() && events.city_destroyed.Empty() && events.player_destroyed.Empty() && events.players_met.Empty() &&
          events.player_introduced.Empty() && signals.unit_created_in_city.Empty() &&
          signals.unit_damaged_by.Empty() && world.gameplay.GetSeed() == seed && !world.gameplay.GetCallCount());
    player.external_targets = nullptr;
    player.ever_alive = false;
    {
        GameCore::AI::Targets transient;
        transient.targetTypes = &types;
        transient.relations = &relations;
        check(transient.Initialize(&player, sites, strength));
        check(GameCore::AI::TargetsTest::Archive(transient) == UINT32_MAX &&
              !signals.unit_damaged_by.Empty() && !events.players_met.Empty());
        signals.unit_damaged_by.Emit(&hidden);
        check(transient.GetKnowledgeBase().GetArmyKnowledge(Enemy{1})[1] == 1);
    }
    check(signals.turn_activate.Empty() && signals.turn_deactivate.Empty() && signals.unit_event.Empty() &&
          signals.unit_created_in_city.Empty() && signals.unit_damaged_by.Empty() && events.players_met.Empty() &&
          events.player_destroyed.Empty() && events.player_introduced.Empty() && events.city_destroyed.Empty() &&
          events.war_declared.Empty() && events.combat_occurred.Empty() && events.plot_revealed.Empty());
    check(world.gameplay.GetSeed() == seed && !world.gameplay.GetCallCount());
    contextGame.map_instance = nullptr;
}

void CityOrder(Simulation::Test::ConstructionFixture& world, Player& player) {
    GameCore::Definition::BehaviorTreeCollection rows;
    auto row = std::make_unique<GameCore::Definition::BehaviorTree>();
    row->SetTreeName("Assault");
    row->SetCollectionIndex(0);
    rows.push_back(std::move(row));
    using namespace GameCore::AI::BehaviorTree;
    Simulation::Test::BehaviorTreeGame treeGame;
    auto& factory = Factory::Edit();
    auto& prototype = factory.configure(rows)[0];
    prototype.Initialize(1, factory.prototypeManager(), true);
    prototype.editDefinitions()[0] = {NODE_SHAPE::NS_LEAF, NODE_TYPE::NT_NOTIFY_OWNER, {NotifyOwnerData{}}};
    prototype.editDecisions()[0].Jump = 1;
    auto& trees = player.GetBehaviorTreeManager();
    OperationDef def;
    def.NameHash = int(GameCore::Utilities::MakeHash("Order"));
    def.BehaviorTreeName = "Assault";
    def.Priority = GameCore::AI::Control::ControlPriority{2};
    GameCore::AI::Military military;
    player.military_ai = &military;
    military.bind(player);
    military.addEvaluator(def);
    std::vector<Simulation::NpcUnitDefinition> definitions;
    Simulation::NpcPlayer npc{0, world.yields, definitions};
    GameCore::Barbarian::Manager manager;
    manager.player = &npc;
    manager.build = &world.builder;
    manager.tribes.resize(2);
    auto& tribe = manager.tribes[1];
    tribe.camp = {3, 4};
    auto& city = world.cities.players[1].cities.try_emplace(19, Simulation::WorkerCityID{1, 19},
        world.grants.State(1).religion).first->second;
    city.identity.location = {8, 5};
    world.config.slots[1].status = 3;
    world.game.players[1].difficulty = 6;
    check(!manager.StartOperationWithCityTarget(-1, "Order", 1, 19));
    check(!manager.StartOperationWithCityTarget(1, "Order", 1, 20));
    check(military.GetAllOperations().size() == 0);
    check(manager.StartOperationWithCityTarget(1, "Order", 1, 19));
    auto* op = military.GetOperation(0x10000);
    check(op && op->GetEnemyPlayer() == Enemy{1} && op->GetTargetPoint() == city.GetLocation());
    check(op->rallyPoint() == tribe.camp && !op->target().Rally.IsValid());
    auto* tree = trees.FindById(op->GetTreeManagerId());
    check(tree && tree->GetOperation() == op && tree->temporary() && tree->ownerName() == "Tribe 1");
    check(tree->GetTrigger().City == &city && tree->GetTrigger().Count == 1 && int(tree->GetTrigger().Handicap) == 6);
    check(tree->GetRequestPriority() == def.Priority && player.GetAiControlManager().Find(op->GetTreeControlId()));
    check(op->IsActive() && military.HasActiveOperationAgainst(Enemy{1}, false, city.GetLocation(), 0));
    check(military.IsActivelyTargeting(city.GetLocation()) && !military.IsActivelyTargeting(tribe.camp));
    auto* live = military.EditOperation(op->GetControlId());
    constexpr GameCore::AI::Operation::OPERATION_POINTS any{-1};
    check(military.HasOperationAgainst(Enemy{1}, false, 0, any) &&
          !military.HasOperationAgainst(Enemy{0}, false, 0, any));
    check(!live->IsWarReady() && !military.HasOperationAgainst(Enemy{1}, true, 0, any));
    live->ForceReadiness();
    live->SetWarReady(true);
    check(live->IsWarReady() && military.HasOperationAgainst(Enemy{1}, true, 0, any));
    check(!military.HasOperationAgainst(Enemy{1}, true, 5, GameCore::AI::Operation::OPERATION_POINTS{1}));
    live->editBackupTarget() = op->target();
    live->editBackupTarget().Rally = tribe.camp;
    live->editBackupTarget().TargetId.SetID(23);
    live->GetAutoArchive().variables[6].dirty = false;
    live->ClearBackupTarget();
    check(!live->backupTarget().Location.IsValid() && !live->backupTarget().Rally.IsValid() &&
          int(live->backupTarget().Enemy) == -1 && int(live->backupTarget().TargetType) == -1 &&
          live->backupTarget().TargetId.GetID() == 23 && live->GetAutoArchive().variables[6].dirty);
    check(!military.HasActiveOperationAgainst(Enemy{1}, false, tribe.camp, 0) &&
          !military.HasActiveOperationAgainst(Enemy{0}, false, Coord::Default(), 5));
    check(tribe.raiding_tree == UINT32_MAX && tribe.attack_tree == UINT32_MAX);
    military.EndOperation(op->GetControlId());
    check(tree->markedForDestroy());
    world.config.slots[1].status = 1;
    check(manager.StartOperationWithCityTarget(1, "Order", 1, 19));
    op = military.GetOperation(0x20000);
    check(op && int(trees.FindById(op->GetTreeManagerId())->GetTrigger().Handicap) == 3);
    military.EndOperation(op->GetControlId());
    def.BehaviorTreeName = "Missing";
    check(manager.StartOperationWithCityTarget(1, "Order", 1, 19));
    op = military.GetOperation(0x30000);
    check(op && op->GetTreeManagerId() == UINT32_MAX && op->GetEnemyPlayer() == Enemy{1});
    check(!military.IsActivelyTargeting(city.GetLocation()));
    check(!op->IsActive() && !military.HasActiveOperationAgainst(Enemy{1}, false, Coord::Default(), 5));
    check(!military.HasOperationAgainst(Enemy{1}, false, 0, any));
    military.Uninitialize();
    check(!world.gameplay.GetCallCount());
    player.military_ai = nullptr;
}
} // namespace

int main() {
    Simulation::Test::ConstructionFixture world;
    Simulation::CityTransfer::World transfers{world.cities};
    Simulation::CityTransfer::Player owner{transfers, 0};
    Simulation::CityTransfer::Roster roster{owner};
    auto& player = world.game.players[0];
    player.game = &world.game;
    player.id = 0;
    player.player_signals = std::make_unique<GameCore::Player::Signals>();
    GameCore::AI::Control::Manager control;
    control.initialized = true;
    player.ai_control = &control;
    GameCore::AI::BehaviorTree::Manager trees;
    player.behavior_trees = &trees;
    trees.grants = &world.grants;
    trees.Initialize(&player);
    auto& unit = roster.grants.units.try_emplace(0x10003, 0, 1, 0x10003).first->second;
    Teams(player, unit);
    Assignment(player, unit);
    world.game.grants = &world.grants;
    world.config.slots[0].level = Simulation::Initialization::barbarian;
    Simulation::Test::DefinitionContext definitions;
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    {
        using namespace GameCore::Definition;
        auto& repo = *definitions.context.m_pkDefinitions;
        const_cast<BuildingCollection&>(repo.GetBuildingDefinitions()).push_back(std::make_unique<Building>());
        auto& districts = const_cast<DistrictCollection&>(repo.GetDistrictDefinitions());
        auto& yields = const_cast<YieldCollection&>(repo.GetYieldDefinitions());
        auto& resources = const_cast<ResourceCollection&>(repo.GetResourceDefinitions());
        for (int i = 0; i < 2; ++i) districts.push_back(std::make_unique<District>());
        for (int i = 0; i < 3; ++i) yields.push_back(std::make_unique<Yield>());
        for (int i = 0; i < 4; ++i) resources.push_back(std::make_unique<Resource>());
        GameCore::AI::CityKnowledge city;
        check(city.TimeSinceSeen() == 0 && city.GetPopulation() == 0 && !city.GetLoyalty().raw &&
              !city.GetLoyaltyChange().raw && city.GetNextHighestIdentity() == GameCore::PlayerTypes{-1} &&
              city.m_hasBuildings.size() == 1 && !city.m_hasBuildings[0] &&
              city.m_buildingsInProgress.size() == 1 && !city.m_buildingsInProgress[0] &&
              city.m_cityDistricts == std::vector<int>(2) && city.m_expectedYield == std::vector<int>(3) &&
              city.GetOwnedResources().get() == std::vector<int>(4) && city.GetOwnedResources()[9] == 0 &&
              city.GetCityGreatWorks().empty() && city.m_cityDefenses.empty());
    }
    definitions.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    ArchiveLifetime();
    Simulation::Test::CheckTradeKnowledge(*definitions.context.m_pkDefinitions, world.game);
    GameCore::AI::Targets targets;
    player.external_targets = &targets;
    Startup(world, player, targets);
    ConditionalTeams(world, player, definitions.global_ai);
    Knowledge(world, player, targets);
    OpeningKnowledge();
    CityOrder(world, player);
    auto& names = const_cast<GameCore::Definition::TargetTypeCollection&>(
        definitions.context.m_pkDefinitions->GetTargetTypeDefinitions());
    auto row = std::make_unique<GameCore::Definition::TargetType>();
    row->SetTargetType("TARGET_BARBARIAN_CAMP");
    const auto type = GameCore::AI::AiTargetType(names.GetCount());
    row->SetCollectionIndex(names.GetCount());
    const auto* name = row->GetTargetType();
    names.push_back(std::move(row));
    check(GameCore::AI::Targets::TargetName(type) == name);
    player.external_targets = nullptr;
}
