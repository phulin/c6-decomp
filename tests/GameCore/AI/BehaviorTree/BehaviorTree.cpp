#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Serialization/AIRecordStream.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/Map/Instance.hpp"
#include <iostream>
#include "Serialization/BehaviorTreeStream.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include <sstream>
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "BehaviorTreeGame.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "AssaultRules.hpp"
#include "CampAttackRules.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/FindUnitsEvaluator.hpp"
#include "GameCore/AI/BehaviorTree/NavalEscortEvaluator.hpp"
#include "GameCore/AI/BehaviorTree/SpyAtCityEvaluator.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"
#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"

// XP2 test 0x26b74f0 BehaviorTree::LogNode
// XP2 test 0x26b8bb0 BehaviorTree::DefaultLogFunction

#include "GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruiter.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "GameCore/AI/BehaviorTree/ConcurrentNode.hpp"
#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/AI/BehaviorTree/NotNode.hpp"
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/PriorityNode.hpp"
#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "ConstructionFixture.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/Functions.hpp"

#include <future>
#include <new>
#include <source_location>
#include <thread>

namespace Platform {

struct JobDispatchTest {
    static bool queued(const Job& job, JobSet& set, const char* name) {
        return job.task && job.jobSet == &set && job.id.m_szName == name &&
               job.id.m_nChannel == 31 && !job.id.m_nHash;
    }
    static bool detached(const Job& job) {
        return !job.task && !job.jobSet && job.id.m_nChannel == 31;
    }
};

} // namespace Platform

extern "C" int sqlite3_open_v2(const char*, sqlite3**, int, const char*);

namespace {
using namespace GameCore::AI::BehaviorTree;
using enum ACTION_STATE;
using enum NODE_TYPE;
using enum NODE_SHAPE;
using enum DataTypes;
using Priority = GameCore::AI::Control::ControlPriority;
constexpr Priority normal{2}, high{3};

void check(bool ok, std::source_location location = std::source_location::current()) {
    if (!ok) throw std::runtime_error("tree check failed at line " + std::to_string(location.line()));
}

struct World : Simulation::Test::ConstructionFixture {
    GameCore::AI::Control::Manager control;
    GameCore::Player::Signals& signals =
        *(game.players[0].player_signals = std::make_unique<GameCore::Player::Signals>());
    GameCore::Barbarian::Manager barbarians;
    GameCore::Player::Instance& player = game.players[0];
    Manager trees;
    // Operations remove their trees on teardown, including during unwinding.
    GameCore::AI::Military military;
    World() {
        control.initialized = true;
        player.ai_control = &control;
        player.military_ai = &military;
        player.behavior_trees = &trees;
        player.id = 0;
        player.game = &game;
        trees.grants = &grants;
        trees.barbarians = &barbarians;
        trees.Initialize(&player);
        barbarians.tribes.emplace_back();
        gameplay.Initialize(321);
    }

    template<class T>
    void bind(SharedData<T>& handle, DataTypes type, StoredValue<T> value) {
        auto* list = trees.EditBlackboard().GetList<T>(type);
        handle.Initialize(list, static_cast<int>(type), list->emplace(value));
    }
};

static_assert(sizeof(DecisionState) == 20);
static_assert(sizeof(ConcurrentNodeData) == 40);
static_assert(sizeof(InDifficultyData) == 72);
static_assert(sizeof(GameCore::AI::GameModifierAnalysis) == 224);

void expectDirty(BehaviorTree& tree, std::initializer_list<unsigned> indices) {
    auto& fields = tree.GetAutoArchive().variables;
    for (unsigned i = 0; i < fields.size(); ++i) {
        check(fields[i].dirty == (std::ranges::find(indices, i) != indices.end()));
        fields[i].dirty = false;
    }
}

void TreeArchive(World& w) {
    BehaviorTree tree;
    auto& archive = tree.GetAutoArchive();
    constexpr std::array names{
        "m_numNodes", "m_definitions", "m_decisionStates", "m_actionStates", "m_isActive",
        "m_isTemporary", "m_markForDestroy", "m_allowRecruiting", "m_actionsTaken", "m_controlId",
        "m_treeId", "m_requestPriority", "m_recruitPriority", "m_presentValue", "m_ownerName",
        "m_name", "m_trigger", "m_operationId", "m_managedContracts"};
    check(archive.owner == &tree && archive.variables.size() == names.size());
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto& field = archive.variables[i];
        check(field.name == names[i] && field.value && bool(field.onDeltaDesync) == (i == 1));
    }
    check(tree.GetTreeName().IsEmpty() && tree.ownerName().IsEmpty() && tree.CanRecruit());
    check(tree.GetControlId() == UINT32_MAX && tree.GetTreeId() == UINT32_MAX);
    check(tree.CreateChildTree("unused", nullptr) == -1 && !tree.GetChildTree(0) &&
          !tree.GetChildTree(-1) && &tree.GetNextChild() == &tree);
    expectDirty(tree, {});
    tree.Initialize(2, w.trees, true);
    expectDirty(tree, {0, 1, 2, 3});
    auto& definitions = tree.editDefinitions();
    auto& decisions = tree.editDecisions();
    auto& actions = tree.editActions();
    check(archive.variables[1].value == &definitions && archive.variables[2].value == &decisions &&
          archive.variables[3].value == &actions && archive.variables[15].value == &tree.GetTreeName() &&
          archive.variables[16].value == &tree.GetTrigger() && archive.variables[18].value == &tree.contracts());
    actions[0] = BT_DEFERRED;
    decisions[0].Jump = 3;
    definitions[0].NumSharedData = 1;
    tree.Initialize(3, w.trees, true);
    check(actions.size() == 3 && actions[0] == BT_DEFERRED && actions[2] == BT_READY &&
          !decisions[0].Jump && !definitions[0].NumSharedData);
    tree.Initialize(0, w.trees, true);
    check(!tree.IsInitialized() && actions.empty() && decisions.empty() && definitions.empty());
    expectDirty(tree, {0, 1, 2, 3});
    tree.InitializeTreeId(0x10000);
    tree.AddToAiControl(w.player, normal);
    check(archive.header.m_priority == 5 && archive.debug_full_payload_delta_union);
    expectDirty(tree, {9, 10, 11});
    tree.Activate();
    tree.MakeTemporary();
    tree.MarkForDestroy();
    tree.SetAllowRecruiting(true);
    tree.SetRecruitPriority(high);
    tree.SetPresentValue(FixedPointT<8>{7});
    tree.ChangeOwnerName("Tribe");
    tree.AssignTrigger({});
    expectDirty(tree, {4, 5, 6, 7, 12, 13, 14, 16});
    tree.AssignTrigger(tree.GetTrigger());
    tree.ChangeOwnerName(tree.ownerName());
    expectDirty(tree, {});
    tree.Uninitialize();
    expectDirty(tree, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15, 18});
    check(tree.GetPresentValue().AsInt() == 7 && tree.ownerName().IsEmpty() && w.control.controllers.empty());
}

void ArchiveLifetime(World& w) {
    struct Observer final : Simulation::ArchiveSync {
        std::array<const void*, 19> fields{};
        FAutoArchive* current{};
        unsigned count{}, rejectAt = UINT32_MAX;
        bool ordered = true;

        void Attach(FAutoArchive& archive) override { current = &archive; }
        void Register(FAutoArchive&, const FAutoArchive::Variable& field) override {
            if (count == rejectAt) throw std::runtime_error("registration rejected");
            fields.at(count++) = field.value;
        }
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            ordered &= count && fields[--count] == field.value;
        }
        void Detach(FAutoArchive& archive) noexcept override {
            ordered &= current == &archive && !count;
            current = nullptr;
        }
    } observer;
    Simulation::Test::BehaviorTreeGame active;
    active.components.state = std::make_unique<Simulation::Initialization::GameState>(
        active.components, w.config, w.map_rng, w);
    auto& game = active.components.state->game;
    game.turn_state(0).valid = true;
    game.players[0].behavior_trees = &w.trees;
    active.context.sync = &observer;
    {
        Manager manager;
        check(observer.count == 1 && observer.fields[0] == &manager.GetBlackboard());
        auto& field = observer.current->variables.front();
        check(field.name == "m_blackboard" && !field.dirty);
        check(&manager.EditBlackboard() == field.value && field.dirty);
    }
    check(observer.ordered && !observer.current);
    observer.rejectAt = 5;
    bool rejected = false;
    try { BehaviorTree tree; }
    catch (const std::runtime_error&) { rejected = true; }
    check(rejected && observer.ordered && !observer.current);
    observer.rejectAt = UINT32_MAX;
    auto& tree = w.trees.install(0x20005, "Restored", 1, normal);
    check(observer.count == 19 && observer.current == &tree.GetAutoArchive());
    FAutoArchiveHeader header;
    header.m_id = GameCore::Player::ComponentID{GameCore::PlayerTypes{0}, 0x10005,
                                               GameCore::Player::ComponentID::AI_BEHAVIORTREE}.GetBits();
    check(!w.trees.FindById(0x10005) && w.trees.FindById(0x20005) == &tree);
    check(Manager::DestroyBehaviorTree(header) && !Manager::DestroyBehaviorTree(header));
    check(observer.ordered && !observer.current && !w.trees.FindById(0x20005));
    check(!w.signals.request_units.GetSubscriptionCount() && w.control.controllers.empty());
    game.players[0].behavior_trees = nullptr;
    active.context.sync = nullptr;
}

void PostLoad(World& w) {
    using GameCore::AI::Control::Contract;
    using GameCore::AI::Control::Handle;
    constexpr GameCore::PlayerTypes player{0};
    w.game.player_to_index[0] = 0;
    w.game.turn_state(0).valid = true;
    auto& first = w.trees.install(0x10002, "Contracts", 0, normal);
    auto& last = w.trees.install(0x20010, "Empty", 0, normal);
    auto& contracts = first.editContracts();
    contracts.reserve(2);
    contracts.emplace_back(w.game).Subscribe(player, 17);
    contracts.emplace_back(w.game).Subscribe(player, 18);
    first.InitializePostLoad();
    check(!first.contracts()[0].get() && !first.contracts()[1].get());
    for (auto* tree : {&first, &last}) for (auto& field : tree->GetAutoArchive().variables) field.dirty = false;
    Handle request;
    request.Subscribe(new Contract);
    request->editId() = 18;
    request->editPlayer() = player;
    request->instance = &w.player;
    w.control.DirectlyAddContract(request.get());
    w.trees.InitializePostLoad();
    w.trees.InitializePostLoad();
    check(!first.contracts()[0].get() && first.contracts()[1].get() == request.get() && request->m_numHandles == 2);
    expectDirty(first, {18});
    expectDirty(last, {18});
    w.trees.DestroyTree(first.GetTreeId(), UINT32_MAX);
    check(request->m_numHandles == 1 && !w.trees.FindById(0x10002) && w.trees.FindById(0x20010) == &last);
    w.trees.DestroyTree(last.GetTreeId(), UINT32_MAX);
    check(!w.signals.request_units.GetSubscriptionCount() && w.control.controllers.empty() && !w.gameplay.GetCallCount());
}

void Creation(World& w) {
    GameCore::Definition::BehaviorTreeCollection rows;
    for (const auto& [name, index] : {std::pair{"notify", 2u}, {"empty", 1u}, {"notify", 0u}, {"pillage", 3u}}) {
        auto row = std::make_unique<GameCore::Definition::BehaviorTree>();
        row->SetTreeName(name);
        row->SetCollectionIndex(index);
        rows.push_back(std::move(row));
    }
    Simulation::Test::BehaviorTreeGame treeGame;
    auto* factory = &Factory::Edit();
    check(factory->active && !factory->parent);
    auto& manager = w.trees;
    auto& slot = w.config.slots[0];
    slot.level = Simulation::Initialization::barbarian;
    auto prototypes = factory->configure(rows);
    auto& source = prototypes[2];
    source.Initialize(3, factory->prototypeManager(), true);
    source.editDefinitions()[0] = {NS_PARENT, NT_CONCURRENT, {ConcurrentNodeData{}}};
    source.editDefinitions()[1] = {NS_LEAF, NT_NOTIFY_OWNER, {NotifyOwnerData{}}};
    source.editDefinitions()[2] = {NS_LEAF, NT_NOTIFY_OWNER, {NotifyOwnerData{}}};
    auto& data = source.editDefinitions()[0].Data.get<ConcurrentNodeData>();
    auto& board = source.EditBlackboard();
    auto* ints = board.GetList<int>(INT_DATA);
    auto* flags = board.GetList<bool>(BOOL_DATA);
    data.MaxFailures.Initialize(ints, int(INT_DATA), ints->emplace(7));
    data.ExitOnSuccess.Initialize(flags, int(BOOL_DATA), flags->emplace(false));
    for (int i : {1, 2}) source.editDefinitions()[i].Data.get<NotifyOwnerData>().ExtraData.Initialize(ints, int(INT_DATA), 0);
    source.editDecisions()[0] = {0, 3, 1, 2, 1};
    source.editDecisions()[1] = {0, 2};
    source.editDecisions()[2] = {0, 3};
    source.editActions()[2] = BT_FAILURE;
    auto* local = manager.EditBlackboard().GetList<int>(INT_DATA);
    local->emplace(22);
    {
        BehaviorTree copy;
        for (auto& field : source.GetAutoArchive().variables) field.dirty = false;
        factory->CopyBehaviorTree(copy, "notify", "Camp", manager);
        expectDirty(source, {});
        expectDirty(copy, {0, 1, 2, 3, 14, 15});
        auto& first = copy.editDefinitions()[0].Data.get<ConcurrentNodeData>();
        check(copy.GetTreeName() == "notify" && copy.ownerName() == "Camp" &&
              copy.actions()[2] == BT_FAILURE && copy.editDecisions()[0].LastChild == 2);
        check(local->size() == 2 && first.MaxFailures.Index() == 1 && first.ExitOnSuccess.Index() == 0 &&
              !*first.ExitOnSuccess.Get() && first.ExitOnSuccess.Get() != data.ExitOnSuccess.Get());
        *first.MaxFailures.Get() = 9;
        check(*data.MaxFailures.Get() == 7 &&
              *copy.editDefinitions()[1].Data.get<NotifyOwnerData>().ExtraData.Get() == 9 &&
              *copy.editDefinitions()[2].Data.get<NotifyOwnerData>().ExtraData.Get() == 9);
    }
    check(!manager.CreateBehaviorTree("notify", "", &source, "ignored"));
    slot.status = 3;
    check(!manager.CreateOneUseBehaviorTree("notify", ""));
    slot.status = 1;
    slot.level = Simulation::Initialization::major;
    check(!manager.CreateOneUseBehaviorTree("notify", ""));
    slot.level = Simulation::Religion::minor_level;
    check(!manager.CreateOneUseBehaviorTree("missing", "") && !manager.CreateOneUseBehaviorTree("empty", ""));
    check(!w.signals.request_units.GetSubscriptionCount() && w.control.controllers.empty());
    auto* permanent = manager.CreateBehaviorTree("notify", "City", nullptr, nullptr);
    check(permanent && !permanent->temporary() && permanent->GetTreeId() == 0x30000);
    auto* tree = manager.CreateOneUseBehaviorTree("notify", "City");
    check(tree && tree->GetTreeId() == 0x40001 && tree->temporary() && !manager.FindById(0x10000));
    check(tree->editDefinitions()[0].Data.get<ConcurrentNodeData>().MaxFailures.Get() !=
          permanent->editDefinitions()[0].Data.get<ConcurrentNodeData>().MaxFailures.Get());
    // A delta resolves the generation in the archive, then rebinds only
    // the selected tree's handles to the owning manager's board.
    w.game.turn_state(0).valid = true;
    auto& archive = permanent->GetAutoArchive();
    auto& handle = permanent->editDefinitions()[1].Get<int>(0);
    const auto localIndex = handle.Index();
    handle.Initialize(nullptr, int(INT_DATA), localIndex);
    const auto saved = archive.GetID();
    archive.variables[1].dirty = false;
    archive.SetID(saved ^ (1ULL << 48));
    archive.NotifyDeltaDesync(1);
    check(!archive.variables[1].dirty && !handle.Get());
    archive.SetID(saved);
    archive.NotifyDeltaDesync(1);
    check(archive.variables[1].dirty && handle.Get() == &(*local)[localIndex] &&
          handle.Get() != tree->editDefinitions()[1].Get<int>(0).Get());
    {
        BehaviorTree detached;
        detached.SyncDefsToBlackboard();
        check(!detached.GetAutoArchive().variables[1].dirty);
    }
    manager.DestroyTree(permanent->GetTreeId(), UINT32_MAX);
    {
        auto& pillage = prototypes[3];
        pillage.Initialize(1, factory->prototypeManager(), true);
        pillage.editDefinitions()[0] = {NS_LEAF, NT_OPERATION_PILLAGE, {OperationPillageData{}}};
        auto& fields = pillage.editDefinitions()[0].Data.get<OperationPillageData>();
        fields.PillageDistricts.Initialize(flags, int(BOOL_DATA), flags->emplace(false));
        fields.PillageImprovements.Initialize(flags, int(BOOL_DATA), flags->emplace(true));
        fields.GoodyHuts.Initialize(flags, int(BOOL_DATA), fields.PillageDistricts.Index());
        BehaviorTree copy;
        factory->CopyBehaviorTree(copy, "pillage", "City", manager);
        auto& copied = copy.editDefinitions()[0].Data.get<OperationPillageData>();
        check(copied.PillageDistricts.Get() == copied.GoodyHuts.Get() &&
              copied.PillageDistricts.Get() != fields.PillageDistricts.Get() &&
              copied.PillageImprovements.Get() != fields.PillageImprovements.Get() &&
              !*copied.PillageDistricts.Get() && *copied.PillageImprovements.Get());
    }
    factory->Uninitialize();
    check(!manager.CreateOneUseBehaviorTree("notify", ""));
    tree->AddToAiControl(w.player, normal);
    std::vector<int> values;
    auto disconnect = w.signals.behavior_tree_notification.Subscribe([&](unsigned id, int extra) {
        check(manager.FindById(id) == tree);
        values.push_back(extra);
    });
    manager.DoTurnActivate(normal, true);
    check(manager.DoTurn(normal) && values == std::vector<int>{7, 7} && !manager.FindById(0x40001) &&
          !w.signals.request_units.GetSubscriptionCount() && w.control.controllers.empty() && !w.gameplay.calls);
    disconnect();
}

void Trigger() {
    GameCore::AI::CollectionIndexData cursor;
    check(!cursor.FoundItem && !cursor.IteratorIndex && !cursor.IteratorIndex2 && !cursor.IteratorIndex3);
    GameCore::AI::GameModifierAnalysis trigger;
    check(trigger.Handicap == GameCore::HandicapTypes{-1} && !trigger.City && !trigger.StartTurn &&
          trigger.TimeHorizon == 1 && !trigger.AnalysisDepth && trigger.UnitList.empty());
    trigger.UnitList = {7, 9};
    trigger.CollectionIndex.IteratorIndex3 = 11;
    auto copy = trigger;
    GameCore::AI::GameModifierAnalysis assigned;
    assigned = copy;
    copy.UnitList.clear();
    check(assigned.UnitList == trigger.UnitList);
    copy = std::move(assigned);
    check(copy.UnitList == trigger.UnitList && copy.CollectionIndex.IteratorIndex3 == 11);
}

void MilitaryLifecycle(World& w) {
    using namespace GameCore::AI;
    using GameCore::PlayerTypes;
    auto& military = w.military;
    const auto& variables = military.archive().variables;
    check(variables.size() == 25 && variables.front().name == "m_priority" &&
          variables.back().name == "m_mostDesiredTech");
    for (const auto& field : variables) check(field.value && !field.dirty);
    check(!military.HasAnalyzedForces() && military.GetAllOperations().size() == 0);
    military.AllowUnitConstruction(false);
    check(variables[21].name == "m_allowUnitConstruction" && variables[21].dirty);

    ActiveOperations slots;
    Operation::Operation* op = nullptr;
    const auto first = slots.Add(&op);
    check(first == 0x10000 && op && slots.Find(first) == op);
    for (unsigned i = 1; i <= 8; ++i) check(slots.Add(nullptr) == ((i + 1) << 16 | i));
    check(slots.size() == 9 && slots.Find(0) == op);
    slots.Remove(3);
    slots.Remove(first);
    check(!slots.Find(first) && slots.size() == 7);
    check(slots.Add(&op) == 0xa0000 && slots.Find(first) == op && slots.Add(nullptr) == 0xb0003);
    slots.Clear();
    check(!slots.size() && slots.Add(nullptr) == first);

    military.bind(w.player);
    Operation::OperationDef def;
    def.NameHash = -3;
    def.OpType = 2;
    auto& eval = military.addEvaluator(def);
    check(eval.GetOp() == &def && !eval.IsValid() && eval.GetRunningOperation() == UINT32_MAX);
    check(!eval.GetTarget().IsValid() && !eval.GetRally().IsValid() && eval.GetEnemy() == PlayerTypes{-1});
    check(eval.Value().GetRaw() == 0 && eval.GetOdds() == 0);
    auto start = [&](unsigned hash, bool force) {
        return military.StartMilitaryOperation(hash, {6, 6}, force);
    };
    constexpr unsigned hash = unsigned(-3);
    check(!start(hash, true));
    auto& limits = military.GetAllowedOperationTypes();
    check(limits.size() == 3 && variables[1].dirty);
    limits[2] = 1;
    check(!start(hash, false) && !start(hash + 1, true));
    w.config.slots.at(0).status = 3;
    check(!start(hash, true));
    w.config.slots.at(0).status = 1;
    auto& installed = military.install(first, w.player);
    eval.SetBackupTargetSearch({5, 6}, 10, &installed);
    auto copy = eval;
    check(copy.GetRunningOperation() == first && copy.GetOp() == &def && !start(hash, true));
    military.EndOperation(first + 0x10000);
    check(military.GetOperation(first) == &installed);
    military.EndOperation(first);
    check(!military.GetOperation(first) && !start(hash, true));
    copy.Reset();
    check(!copy.GetOp() && copy.GetRunningOperation() == UINT32_MAX && copy.GetEnemy() == PlayerTypes{-1});
    military.install(first + 0x10000, w.player);
    military.Uninitialize();
    check(!military.GetAllOperations().size() && limits.empty() && !start(hash, true));
    check(military.archive().GetID() == UINT32_MAX && w.gameplay.GetCallCount() == 0);
}

void Operations(World& w) {
    auto& military = w.player.GetMilitaryAI();
    check(&military == &w.military && &std::as_const(w.player).GetMilitaryAI() == &military);
    check(military.CanConstructUnits());
    military.AllowUnitConstruction(false);
    check(!std::as_const(w.player).GetMilitaryAI().CanConstructUnits());
    military.AllowUnitConstruction(true);
    check(military.CanConstructUnits());
    BehaviorTree tree;
    check(tree.operationId() == UINT32_MAX && !tree.EditOperation() && !tree.GetOperation());
    tree.Initialize(0, w.trees, true);
    check(!tree.EditOperation() && !tree.GetOperation());
    constexpr unsigned first = 0x10008, stale = 0x20008, last = 0xfffeffff;
    check(!military.GetOperation(first) && !military.EditOperation(first));
    auto& operation = military.install(first, w.player);
    auto& other = military.install(last, w.player);
    check(military.GetOperation(first) == &operation && military.EditOperation(first) == &operation);
    check(!military.GetOperation(stale) && !military.EditOperation(stale));
    check(!military.GetOperation(UINT32_MAX) && !military.EditOperation(UINT32_MAX));
    check(!military.GetOperation(7) && !military.EditOperation(7));
    auto& field = tree.GetAutoArchive().variables.at(17);
    check(field.value == &tree.operationId() && !field.dirty);
    tree.AssignOperation(&operation);
    check(field.dirty && tree.GetOperation() == &operation && tree.EditOperation() == &operation);
    field.dirty = false;
    tree.AssignOperation(&operation);
    check(field.dirty && tree.operationId() == first);
    operation.SetControlId(stale);
    check(!tree.GetOperation() && !tree.EditOperation());
    tree.AssignOperation(&other);
    check(tree.operationId() == last && tree.GetOperation() == &other && tree.EditOperation() == &other);
    tree.Uninitialize();
    check(!tree.GetOperation() && !tree.EditOperation() && tree.operationId() == last);
    check(w.gameplay.GetCallCount() == 0 && w.gameplay.GetSeed() == 321);
}

void Control(World& w) {
    auto& p = w.player;
    check(&p.GetAiControlManager() == &w.control && &std::as_const(p).GetAiControlManager() == &w.control);
    check(&p.GetBehaviorTreeManager() == &w.trees && &std::as_const(p).GetBehaviorTreeManager() == &w.trees);
    check(&p.GetSignals() == &w.signals && w.control.IsInitialized());
    GameCore::AI::Control::Callbacks base;
    check(base.GetName().IsEmpty());
    GameCore::AI::Control::Instance item;
    check(item.GetID() == UINT32_MAX && !item.IsValid() && !item.ShouldDestroy() &&
          int(item.run_priority) == 1 && int(item.GetRecruitPriority()) == 1);
    check(!item.Initialize(UINT32_MAX, &base) && !item.Initialize(3, nullptr) && item.GetID() == UINT32_MAX);
    check(item.Initialize(9, &base) && &item.GetCallbacks() == &base);
    item.SetRunPriority(high);
    check(item.GetRecruitPriority() == high && item.run_priority == high);
    check(!w.control.CreateController(nullptr) && w.control.controllers.empty());
    BehaviorTree t;
    check(!t.IsInitialized() && t.GetActionState() == BT_ERROR && t.Update(normal));
    t.Initialize(2, w.trees, true);
    check(t.IsInitialized() && !w.signals.request_units.GetSubscriptionCount());
    t.InitializeSignals();
    t.InitializeTreeId(0x10005);
    check(t.GetTreeId() == 0x10005 && t.GetAutoArchive().variables.size() == 19);
    check(&t.GetBlackboard() == &w.trees.GetBlackboard() && &t.EditBlackboard() == &w.trees.EditBlackboard());
    t.editName() = "Raid";
    t.ChangeOwnerName("Camp");
    t.AddToAiControl(p, normal);
    check(t.ownerName() == "Camp" && t.GetRequestPriority() == normal && t.GetRecruitPriority() == normal);
    check(w.control.Find(t.GetControlId())->GetCallbacks().GetName() == t.GetTreeName());
    BehaviorTreeControlCallbacks callback(&t);
    check(callback.GetName() == "Raid");
    t.SetRecruitPriority(high);
    check(t.GetRecruitPriority() == high);
    t.SetPresentValue(FixedPointT<8>::FromRaw(511));
    check(t.GetPresentValue().raw == 511 && t.CanRecruit());
    t.Activate();
    check(t.active() && BehaviorTree::DefaultNextIndexFunction(7, {}) == 8);
    BehaviorTree child;
    child.m_parent = &t;
    check(child.GetTreeId() == t.GetTreeId() && child.GetControlId() == t.GetControlId() &&
          child.GetRequestPriority() == normal);
    GameCore::AI::GameModifierAnalysis trigger;
    trigger.UnitList = {1, 2};
    t.AssignTrigger(trigger);
    trigger.UnitList.clear();
    check(t.GetTrigger().UnitList.size() == 2);
    GameCore::Unit::Instance a{0, 1, 8}, b{0, 1, 9};
    auto& roster = w.grants.State(0).movement;
    roster.units[8].formation = 7;
    roster.units[9].formation = 6;
    roster.formations[7].members = {8};
    roster.formations[6].members = {9, 10};
    Simulation::NpcUnit first{t.GetControlId()}, second{t.GetControlId()};
    first.record = &a;
    second.record = &b;
    w.control.units = {&first, &second};
    check(t.ReleaseUnits(normal, 1, false, 55).empty());
    check(t.ReleaseUnits(high, 2, false, t.GetControlId()).empty());
    check(w.signals.request_units.Dispatch(normal, 2, false, 55) == std::vector<unsigned>{8});
    t.SetAllowRecruiting(false);
    check(t.ReleaseUnits(high, 2, false, 55).empty() && t.ReleaseUnits(high, 2, true, 55).size() == 1);
    t.ReleaseUnusedUnits();
    check(a.processed_turn && b.processed_turn);
    t.SetAllowRecruiting(true);
    a.processed_turn = false;
    t.editOperationId() = 55;
    a.controller = t.GetControlId();
    t.ReleaseUnusedUnits();
    check(first.controller == UINT32_MAX && a.controller == UINT32_MAX && second.controller == t.GetControlId());
    t.Uninitialize();
    check(!t.IsInitialized() && !w.signals.request_units.GetSubscriptionCount() && w.control.controllers.empty());
    w.control.units.clear();

    t.Initialize(2, w.trees, true);
    t.AddToAiControl(p, normal);
    const auto stale = t.GetControlId();
    w.control.DestroyController(stale);
    auto* current = w.control.CreateController(&base);
    const auto currentId = current->GetID();
    check((stale & 0xffff) == (currentId & 0xffff) && !w.control.Find(stale));
    t.Uninitialize();
    check(w.control.Find(currentId) == current);
    w.control.DestroyController(current);

    t.Initialize(2, w.trees, true);
    t.AddToAiControl(p, normal);
    auto* reassigned = w.control.Find(t.GetControlId());
    const auto reassignedId = t.GetControlId();
    check(reassigned && reassigned->Initialize(reassignedId, &base));
    t.Uninitialize();
    check(w.control.Find(reassignedId) == reassigned);
    w.control.DestroyController(reassigned);
}

void Nodes(World& w) {
    auto& m = w.trees;
    auto& p = w.player;
    BehaviorTree t;
    t.Initialize(1, m, true);
    DecisionState d{0, 9, 2, 8, 0};
    NodeData data;
    auto& c = data.value.emplace<ConcurrentNodeData>();
    c.CurrentFailures = 10;
    check(ConcurrentNode::Update(d, data) == BT_READY && !c.CurrentFailures);
    auto state = BT_READY;
    auto concurrent = [&](ACTION_STATE s, unsigned i) {
        return ConcurrentNode::ParentUpdate(state, s, i, data, d, m);
    };
    check(concurrent(BT_FAILURE, 2) == 9 && state == BT_FAILURE);
    w.bind(c.MaxFailures, INT_DATA, 2);
    state = BT_READY;
    check(!concurrent(BT_FAILURE, 2) && c.CurrentFailures == 1 && state == BT_SUCCESS);
    check(!concurrent(BT_RUNNING, 3) && !concurrent(BT_FAILURE, 3) && state == BT_RUNNING);
    check(concurrent(BT_FAILURE, 4) == 9 && c.CurrentFailures == 2);
    w.bind(c.ExitOnSuccess, BOOL_DATA, true);
    check(concurrent(BT_SUCCESS, 5) == 9 && state == BT_SUCCESS);
    data.UninitializeData(NT_CONCURRENT);
    state = PriorityNode::Update(d, data);
    check(!PriorityNode::ParentUpdate(state, BT_FAILURE, 2, data, d, m) && state == BT_FAILURE);
    check(PriorityNode::ParentUpdate(state, BT_RUNNING, 3, data, d, m) == 9 && state == BT_RUNNING);
    check(!PriorityNode::ParentUpdate(state, BT_DEFERRED, 8, data, d, m) && state == BT_DEFERRED);
    state = SequenceNode::Update(d, data);
    check(SequenceNode::ParentUpdate(state, BT_RUNNING, 6, data, d, m) == 9 && SequenceNode::Next(1, d) == 6);
    check(SequenceNode::ParentUpdate(state, BT_ERROR, 7, data, d, m) == 9 && d.StartAt == 2);
    check(NotNode::Update(d, data, p, t) == BT_READY);
    check(NotNode::ParentUpdate(state, BT_RUNNING, 2, data, d, m) == 9 && state == BT_FAILURE);
    check(NotNode::ParentUpdate(state, BT_FAILURE, 2, data, d, m) == 9 && state == BT_SUCCESS);
    auto& range = data.value.emplace<InDifficultyData>();
    GameCore::Definition::Difficulty difficulty;
    difficulty.m_DifficultyTypeHash = GameCore::Utilities::MakeHash("DIFFICULTY_KING");
    difficulty.SetCollectionIndex(4);
    m.difficulties = {&difficulty, 1};
    w.bind(range.LowEndDifficulty, STRING_DATA, "DIFFICULTY_KING");
    p.difficulty = 3;
    check(DifficultyDecorator::Update(d, data, p, t) == BT_SUCCESS && DifficultyDecorator::Next(1, d) == 9);
    w.bind(range.FailIfOutside, BOOL_DATA, true);
    check(DifficultyDecorator::Update(d, data, p, t) == BT_FAILURE);
    w.bind(range.ApplyToOpponent, BOOL_DATA, true);
    check(DifficultyDecorator::Update(d, data, p, t) == BT_READY && d.StartAt == 2);
    t.editTrigger().Handicap = GameCore::HandicapTypes{4};
    check(DifficultyDecorator::Update(d, data, p, t) == BT_READY);
    check(!DifficultyDecorator::ParentUpdate(state, BT_READY, 2, data, d, m));
    check(DifficultyDecorator::ParentUpdate(state, BT_ERROR, 2, data, d, m) == 9 && state == BT_ERROR);
    data.UninitializeData(NT_DIFFICULTY_DECORATOR);
    m.difficulties = {};
    auto& timer = data.value.emplace<TurnLimitData>();
    check(TurnLimitDecorator::Update(d, data, p, t) == BT_ERROR);
    w.processor.turn = 4;
    w.bind(timer.TurnLimit, INT_DATA, 2);
    check(TurnLimitDecorator::Update(d, data, p, t) == BT_READY && timer.NumTurns == 4);
    w.grants.economic = Simulation::Economic{150};
    auto limit = [&](ACTION_STATE s) { return TurnLimitDecorator::ParentUpdate(state, s, 2, data, d, m); };
    w.processor.turn = 6;
    check(limit(BT_RUNNING) == 9 && state == BT_RUNNING);
    w.bind(timer.TurnLimitIsMinimum, BOOL_DATA, true);
    check(!limit(BT_READY) && state == BT_RUNNING);
    check(limit(BT_FAILURE) && state == BT_FAILURE);
    w.processor.turn = 7;
    check(limit(BT_RUNNING) && state == BT_FAILURE);
    w.bind(timer.FailAtLimit, BOOL_DATA, false);
    check(limit(BT_RUNNING) && state == BT_SUCCESS);
    data.UninitializeData(NT_TURNLIMIT_DECORATOR);
    auto& interval = data.value.emplace<IntervalData>();
    w.bind(interval.IntervalDuration, INT_DATA, 3);
    check(IntervalDecorator::ParentUpdate(state, BT_RUNNING, 2, data, d, m) == 9);
    w.processor.turn = 9;
    check(IntervalDecorator::Update(d, data, p, t) == BT_SUCCESS && IntervalDecorator::Next(0, d) == 9);
    w.processor.turn = 10;
    check(IntervalDecorator::Update(d, data, p, t) == BT_READY && d.StartAt == 2);
    data.UninitializeData(NT_INTERVAL_DECORATOR);
    auto& raid = data.value.emplace<BarbarianRaidingScoreData>();
    check(BarbarianRaidingScoreNode::Update(data, state, false, p, t) == BT_ERROR);
    w.bind(raid.TribeNumber, INT_DATA, 0);
    w.bind(raid.NeededScore, INT_DATA, 5);
    w.bind(raid.SignalAtStart, BOOL_DATA, true);
    check(BarbarianRaidingScoreNode::Update(data, state, false, p, t) == BT_FAILURE);
    t.editTrigger().City = &w.city;
    auto disconnect = w.game.GetSignals().barbarian_attack_at_city.Subscribe([&](int tribe, auto* city) {
        check(tribe == 0 && city == &w.city);
        w.barbarians.tribes[0].raid_score += 5;
    });
    check(BarbarianRaidingScoreNode::Update(data, state, false, p, t) == BT_SUCCESS && !raid.HasSignaled);
    disconnect();
    data.UninitializeData(NT_BARBARIAN_RAID);
    data.value.emplace<NotifyOwnerData>();
    int result = -1;
    auto unsubscribe = w.signals.behavior_tree_notification.Subscribe([&](unsigned, int extra) { result = extra; });
    check(NotifyOwnerNode::Update(data, p, t) == BT_SUCCESS);
    NotifyOwnerNode::Execute(data, t, m, p);
    check(result == 0);
    unsubscribe();
}

void Execution(World& w) {
    BehaviorTree::InitializeUpdateFunctions();
    BehaviorTree t;
    t.Initialize(4, w.trees, true);
    t.AddToAiControl(w.player, normal);
    auto& defs = t.editDefinitions();
    defs[0] = {NS_PARENT, NT_SEQUENCE, {SequenceNodeData{}}};
    defs[1] = {NS_PARENT, NT_PRIORITY, {}};
    defs[2] = {NS_DECISION, NT_BARBARIAN_RAID, {BarbarianRaidingScoreData{}}};
    defs[3] = {NS_LEAF, NT_NOTIFY_OWNER, {NotifyOwnerData{}}};
    auto& raid = defs[2].Data.get<BarbarianRaidingScoreData>();
    w.bind(raid.TribeNumber, INT_DATA, 0);
    w.bind(raid.NeededScore, INT_DATA, 10);
    auto& decisions = t.editDecisions();
    decisions[0] = {0, 4, 1, 1};
    decisions[1] = {0, 4, 2, 3};
    decisions[2] = decisions[3] = {1};
    t.editActions()[1] = BT_DEFERRED;
    check(t.UpdateNode(2, w.player, defs[2], t.editDecisions()[2]) == BT_DEFERRED);
    check(t.UpdateNode(3, w.player, defs[3], t.editDecisions()[3]) == BT_DEFERRED);
    for (auto& field : t.GetAutoArchive().variables) field.dirty = false;
    check(t.UpdateNode(2, w.player, defs[2], decisions[2]) == BT_DEFERRED);
    t.Reset(high, true);
    expectDirty(t, {});
    t.Reset(normal, true);
    expectDirty(t, {3, 4, 8, 18});
    check(t.Update(high) && !t.actionsTaken());
    expectDirty(t, {});
    check(t.Update(normal) && t.GetActionState() == BT_SUCCESS && t.actionsTaken());
    expectDirty(t, {1, 2, 3, 8});
    check(t.Update(normal));
    expectDirty(t, {});
    check(t.Next(0) == 1);
    expectDirty(t, {2});
    check(std::ranges::equal(t.actions(), std::array{BT_SUCCESS, BT_SUCCESS, BT_FAILURE, BT_SUCCESS}));
    check(t.ParentUpdate(3) == 4 && t.Next(3) == 4);
    t.Reset(high, true);
    check(t.actionsTaken());
    t.Reset(normal, false);
    defs[2].NodeShape = NS_SUBTREE;
    w.barbarians.tribes[0].raid_score = 10;
    check(t.Update(normal) && t.actions()[3] == BT_READY);
    t.Reset(normal, true);
    defs[2].NodeShape = NS_LEAF;
    check(t.Update(normal) && t.GetActionState() == BT_ERROR && !t.actionsTaken());
    t.DoGameCoreActions(normal);
    check(t.actionsTaken());
    t.MarkForDestroy();
    check(!t.CheckForDestroy(high));
}

void CampAttack(World& w) {
    using namespace Simulation::Test;
    using GameCore::Context::Globals;
    using GameCore::AI::Control::Handle;
    using enum Simulation::AICities::Progress;
    static_assert(sizeof(ContractData) == 88);
    struct RestoreContext {
        GameCore::Context::Instance* previous = Globals::GetContext();
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    auto catalog = std::make_unique<DefinitionContext>();
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    BehaviorTreeGame game(&catalog->global_ai);
    catalog->global_ai.Initialize();
    CampAttackRules rules;
    BehaviorTree::InitializeUpdateFunctions();
    Factory::Edit().Initialize();
    w.config.slots[0].status = 1;
    w.config.slots[0].level = Simulation::Religion::minor_level;
    auto* tree = w.trees.CreateBehaviorTree("Simple Operation Attack", "Attack Barb Camp", nullptr, nullptr);
    check(tree && tree->nodeCount() == 22);
    auto& nodes = tree->editDefinitions();
    auto& states = tree->editDecisions();
    auto& results = tree->editActions();
    check(nodes[7].NodeType == NT_CONTRACT_DECORATOR && nodes[7].NodeShape == NS_DECORATOR &&
          states[7].FirstChild == 8 && states[7].Jump == 9 && states[8].Parent == 7);
    auto& d = nodes[7].Data.get<ContractData>();
    auto& recruit = nodes[8].Data.get<RecruitUnitsData>();
    recruit.UnitContract.Initialize(nullptr, int(INT_DATA), d.Contract.Index());
    tree->SyncDefsToBlackboard();
    check(d.Contract.Get() && d.Contract.Get() == recruit.UnitContract.Get() && !d.MultiContracts.Get());
    check(*d.TurnsUntilRun.Get() == 5 && !*d.BlockWhileRunning.Get() && !d.TurnsRemaining.Get());
    check(nodes[3].Data.get<OperationChangeTargetData>().StrengthWithBackup.Get()->raw == -100 * 256 &&
          nodes[14].Data.get<OperationChangeTargetData>().StrengthForFailure.Get()->raw == -2 * 256);
    for (unsigned i : {8, 15, 19})
        check(nodes[i].Data.get<RecruitUnitsData>().RecruitValue.Get() ==
              nodes[5].Data.get<DecodeTriggerData>().OutputPresentValue.Get());

    GameCore::AI::Targets targets;
    GameCore::Definition::TargetTypeCollection types;
    auto campType = std::make_unique<GameCore::Definition::TargetType>();
    campType->SetTargetType("TARGET_BARBARIAN_CAMP");
    campType->SetCollectionIndex(0);
    types.push_back(std::move(campType));
    targets.targetTypes = &types;
    w.player.external_targets = &targets;
    GameCore::AI::InfluenceMap influence;
    w.player.influence_map = &influence;
    GameCore::Map::Player::Visibility::Manager sight{w.game};
    Simulation::Harvest::World harvest{w.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, w.world};
    auto& camps = targets.EditKnowledgeBase().m_barbarians;
    camps.emplace_back(GameCore::Map::Plot::Instance{terrain, *w.map.GetPlot({5, 4})});
    auto& operation = w.military.install(0x10003, w.player);
    operation.editTarget().TargetType = GameCore::AI::AiTargetType{0};
    operation.editTarget().Location = camps[0].GetLocation();
    tree->AssignOperation(&operation);
    tree->AddToAiControl(w.player, high);
    GameCore::AI::GameModifierAnalysis trigger;
    trigger.Count = 17;
    tree->AssignTrigger(trigger);
    const auto step = [&](unsigned index) {
        return results[index] = tree->UpdateNode(index, w.player, nodes[index], states[index]);
    };
    // An empty team list is ready. Walk the SQL parents until Priority
    // skips the first Operation Move. Do not issue downstream orders.
    unsigned next = 0;
    for (unsigned i = 0; i <= 11; ++i) {
        check(next == i && step(i) != BT_ERROR);
        next = tree->Next(i);
    }
    check(next == 13 && results[3] == BT_SUCCESS && results[5] == BT_SUCCESS &&
          results[7] == BT_SUCCESS && results[8] == BT_SUCCESS && recruit.RecruitedToReady &&
          *recruit.RecruitValue.Get() == 17 && results[11] == BT_SUCCESS && results[12] == BT_READY);
    check(nodes[21].NodeType == NT_OPERATION_ATTACK && step(21) == BT_FAILURE);
    GameCore::Unit::Instance unit{0, 1, 8};
    Simulation::NpcUnit guard{tree->GetControlId()};
    guard.record = &unit;
    w.control.units = {&guard};
    check(step(21) == BT_RUNNING);
    camps.clear();
    check(step(21) == BT_SUCCESS && step(3) == BT_FAILURE);
    w.control.units.clear();

    auto manage = [&](unsigned id, Simulation::AICities::Progress progress) {
        Handle handle;
        handle.Subscribe(new GameCore::AI::Control::Contract);
        handle->editId() = id;
        handle->SetStatus(progress);
        tree->ManageContract(handle);
        return handle;
    };
    auto pending = manage(42, CP_ACCEPTED);
    *recruit.UnitContract.Get() = 42;
    for (int turn = 1; turn <= 5; ++turn)
        check(step(7) == BT_READY && states[7].StartAt == 8 && d.TurnsRunning == turn);
    check(step(7) == BT_FAILURE && states[7].StartAt == 9 && d.TurnsRunning == 6 &&
          pending->GetProgress() == CP_FAILED && !tree->GetContract(42));
    check(step(7) == BT_READY && d.TurnsRunning == 0);

    // Synthetic optional inputs exercise blocking, strict countdown and
    // a failure in the list cancelling the surviving scalar request.
    auto first = manage(43, CP_CLAIMED);
    *d.Contract.Get() = 43;
    w.bind(d.BlockWhileRunning, BOOL_DATA, true);
    check(step(7) == BT_RUNNING && states[7].StartAt == 9 && d.TurnsRunning == 1);
    first->SetStatus(CP_IN_PROGRESS);
    check(step(7) == BT_RUNNING && !d.TurnsRunning);
    first->SetStatus(CP_COMPLETED);
    check(step(7) == BT_SUCCESS && states[7].StartAt == 9);
    w.bind(d.BlockWhileRunning, BOOL_DATA, false);
    w.bind(d.TurnsRemaining, INT_DATA, 3);
    first->SetStatus(CP_ACCEPTED);
    first->SetEstimate(3);
    check(step(7) == BT_RUNNING && states[7].StartAt == 9);
    first->SetEstimate(2);
    check(step(7) == BT_READY && states[7].StartAt == 8);
    auto rejected = manage(44, CP_CANCELLED);
    w.bind(d.MultiContracts, ID_LIST, PriorityList<unsigned>{{44, -1, {}}});
    check(step(7) == BT_FAILURE && states[7].StartAt == 9 && !tree->GetContract(44) &&
          rejected->GetProgress() == CP_CANCELLED && first->GetProgress() == CP_FAILED);
    check(step(7) == BT_FAILURE && !tree->GetContract(43));
    NodeData emptyContract{ContractData{}};
    DecisionState decision{};
    check(ContractManagerDecorator::Update(decision, emptyContract, w.player, *tree) == BT_ERROR);
    check(!w.gameplay.GetCallCount() && w.gameplay.GetSeed() == 321);
    // Stock Operation Attack has no TreeData. Bind its two optional handles
    // after dispatch to observe the reversed release order on the free list.
    auto& attack = nodes[21].Data.get<OperationAttackUnitsData>();
    check(!nodes[21].NumSharedData && !attack.NearbyUnits.Get() && !attack.LineOfMarch.Get());
    w.bind(attack.NearbyUnits, BOOL_DATA, true);
    w.bind(attack.LineOfMarch, BOOL_DATA, false);
    const int nearby = attack.NearbyUnits.Index(), line = attack.LineOfMarch.Index();
    auto* flags = w.trees.EditBlackboard().GetList<bool>(BOOL_DATA);
    w.trees.DestroyTree(tree->GetTreeId(), UINT32_MAX);
    check(flags->emplace(false) == nearby && flags->emplace(true) == line);
    w.player.influence_map = nullptr;
    w.player.external_targets = nullptr;
}

void BarbarianCityAttack() {
    using namespace GameCore::AI;
    std::array<Simulation::NpcUnit, 7> units;
    auto world = std::make_unique<World>();
    auto& w = *world;
    auto& slot = w.config.slots[0];
    slot.status = 1;
    slot.level = Simulation::Initialization::barbarian;
    w.game.grants = &w.grants;
    Simulation::CityTransfer::World transfers{w.cities};
    Simulation::CityTransfer::Player owner{transfers, 0};
    Simulation::CityTransfer::Roster roster{owner};
    InfluenceMap influence;
    w.player.influence_map = &influence;
    Targets targets;
    GameCore::Definition::TargetTypeCollection types;
    auto district = std::make_unique<GameCore::Definition::TargetType>();
    district->SetTargetType("TARGET_ENEMY_COMBAT_DISTRICT");
    district->SetCollectionIndex(0);
    types.push_back(std::move(district));
    targets.targetTypes = &types;
    w.player.external_targets = &targets;
    const std::vector<Simulation::NpcUnitDefinition> definitions{
        {"UNIT_WARRIOR", {"CLASS_MELEE"}, 20}, {"UNIT_ARCHER", {"CLASS_RANGED"}, 15},
        {"UNIT_CATAPULT", {"CLASS_SIEGE"}, 25}, {"UNIT_BATTERING_RAM", {"CLASS_SUPPORT"}, 0}
    };
    Simulation::NpcPlayer player{0, w.yields, definitions};
    w.barbarians.player = &player;
    w.barbarians.names = {{0}};
    auto& type = w.barbarians.types.emplace_back();
    type.melee = "CLASS_MELEE";
    type.ranged = "CLASS_RANGED";
    type.siege = "CLASS_SIEGE";
    type.support = "CLASS_SUPPORT";
    w.barbarians.tribes.front().name = 0;
    constexpr std::array roles{0, 0, 0, 1, 1, 2, 3};
    for (unsigned i = 0; i < units.size(); ++i) {
        const unsigned id = 30 + i;
        auto& view = units[i];
        view.record = &roster.grants.units.try_emplace(id, 0, roles[i], id).first->second;
        view.record->operations.location = i ? w.neighbor(i - 1)->location : w.p->location;
        view.SetBarbarianTribeIndex(0);
        roster.grants.movement.units[id].formation = id;
        roster.grants.movement.formations[id].members = {id};
        w.control.units.push_back(&view);
    }
    auto* tree = w.trees.CreateOneUseBehaviorTree("Barbarian City Attack", "Operation");
    check(tree && tree->nodeCount() == 26);
    const auto id = tree->GetTreeId();
    const Priority priority{4};
    tree->AddToAiControl(w.player, priority);
    tree->SetRecruitPriority(priority);
    auto& operation = w.military.install(0x10003, w.player);
    operation.editTreeControlId() = tree->GetControlId();
    operation.editTreeManagerId() = id;
    operation.editTarget().TargetType = AiTargetType{0};
    operation.editTeams().assign(1, {});
    operation.editTeams()[0].Initialize(&w.player, operation.editOpDefinition().Teams.emplace_back());
    operation.SetTargetAndRallyPoints(w.p->location, w.neighbor(0)->location);
    tree->AssignOperation(&operation);
    GameModifierAnalysis trigger;
    trigger.City = &w.city;
    tree->AssignTrigger(trigger);
    auto& nodes = tree->editDefinitions();
    auto& states = tree->editDecisions();
    auto& results = tree->editActions();
    check(*nodes[1].Data.get<OperationProtectUnitsData>().ProtectPercent.Get() == 66);
    check(nodes[3].Data.get<DecodeTriggerData>().OutputPresentValue.Get() ==
          nodes[25].Data.get<NotifyOwnerData>().ExtraData.Get());
    std::vector<int> strings;
    for (unsigned i : {12, 16, 22}) {
        check(nodes[i].NodeType == NT_MAKE_FORMATION && nodes[i].NumSharedData == 2);
        const auto& f = nodes[i].Data.get<MakeFormationData>();
        check(*f.CombatUnitTag.Get() == "UNITTYPE_MELEE" && *f.SupportUnitTag.Get() == "UNITTYPE_SIEGE_SUPPORT" &&
              !f.DestroyFormation.Get() && !f.CivilianUnitTag.Get() && !f.NavalUnitTag.Get());
        strings.push_back(f.CombatUnitTag.Index());
        strings.push_back(f.SupportUnitTag.Index());
    }
    // Walk the decision pass with the force already at its objective. The
    // target has left city knowledge, so siege and city attack both finish.
    check(operation.IsFinished());
    unsigned next = 0;
    for (unsigned i = 0; i < nodes.size(); ++i) {
        if (i == 9) continue; // Priority skips the fallback after recruitment.
        check(next == i);
        results[i] = tree->UpdateNode(i, w.player, nodes[i], states[i]);
        check(results[i] == (nodes[i].NodeShape == NS_PARENT || nodes[i].NodeShape == NS_DECORATOR
                             ? BT_READY : BT_SUCCESS));
        next = tree->Next(i);
    }
    check(next == 26 && results[9] == BT_READY && tree->GetActionState() == BT_SUCCESS);
    check(operation.teams()[0].size() == units.size());
    for (unsigned i : {13, 17, 24}) {
        const auto& move = nodes[i].Data.get<OperationMoveData>();
        check(move.GoodPosition && move.RequestId == move.VerifyRequestId + 1);
    }
    operation.Uninitialize();
    w.trees.DestroyTree(id, UINT32_MAX);
    check(!w.trees.FindById(id) && w.control.controllers.empty() && !w.signals.request_units.GetSubscriptionCount());
    auto* slots = w.trees.EditBlackboard().GetList<String::Basic>(STRING_DATA);
    for (auto i = strings.rbegin(); i != strings.rend(); ++i) check(slots->emplace("") == *i);
    check(!w.gameplay.GetCallCount() && w.gameplay.GetSeed() == 321);
    w.control.units.clear();
    w.barbarians.player = nullptr;
    w.player.external_targets = nullptr;
    w.player.influence_map = nullptr;
}

void RaidCity(World& w) {
    using namespace Simulation::Test;
    using GameCore::Context::Globals;
    struct RestoreContext {
        GameCore::Context::Instance* previous = Globals::GetContext();
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    auto catalog = std::make_unique<DefinitionContext>();
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    BehaviorTreeGame active(&catalog->global_ai);
    catalog->global_ai.Initialize();
    AssaultRules rules;
    BehaviorTree::InitializeUpdateFunctions();
    auto& factory = Factory::Edit();
    factory.Initialize();
    BarbarianCityAttack();
    check(String::Basic("Tribe").Hash() == 0x7a2cd3e3u && String::Basic("tribe").Hash() == 0xd46fcf43u);
    check(String::Basic("\xc3\xa9").Hash() == 0x3cfa68c1u);

    auto& slot = w.config.slots[0];
    slot.status = 1;
    slot.level = Simulation::Initialization::barbarian;
    auto* tree = w.trees.CreateBehaviorTree("Raid City", "Barbarian Attack", nullptr, nullptr);
    check(tree && tree->nodeCount() == 26);
    auto& nodes = tree->editDefinitions();
    const auto& states = tree->decisions();
    check(states[0].Jump == 26 && states[0].LastChild == 25 && states[2].Jump == 9);
    check(states[4].Jump == 8 && states[5].Parent == 4 && states[5].Jump == 7 && states[6].Parent == 5);
    check(states[14].Jump == 22 && states[15].Parent == 14 && states[18].Jump == 20 && states[19].Parent == 18);
    check(nodes[1].NodeType == NT_DECODE_TRIGGER && nodes[1].NumSharedData == 3);
    check(nodes[6].NodeType == NT_BARBARIAN_RECRUIT && nodes[6].NodeShape == NS_DECISION && nodes[6].NumSharedData == 4);
    auto& decoded = nodes[1].Data.get<DecodeTriggerData>();
    const auto& recruit = nodes[6].Data.get<BarbarianRecruitData>();
    check(!decoded.OutputUnits.Get() && decoded.OutputCity.Get() && decoded.OutputLocation.Get());
    check(decoded.OutputPresentValue.Get() && decoded.OutputPresentValue.Get() == recruit.TribeNumber.Get());
    for (unsigned i : {3, 7, 8})
        check(nodes[i].Data.get<BarbarianSpawnRateData>().TribeNumber.Get() == recruit.TribeNumber.Get());
    check(nodes[13].Data.get<BarbarianRaidingScoreData>().TribeNumber.Get() == recruit.TribeNumber.Get() &&
          nodes[25].Data.get<NotifyOwnerData>().ExtraData.Get() == recruit.TribeNumber.Get());
    check(*recruit.NumMelee.Get() == 2 && *recruit.NumRanged.Get() == 1 && *recruit.RaidingParty.Get() &&
          !recruit.NumSiege.Get() && !recruit.NumSupport.Get());
    const auto& difficulty = nodes[18].Data.get<InDifficultyData>();
    check(*difficulty.LowEndDifficulty.Get() == "DIFFICULTY_IMMORTAL" && !difficulty.HighEndDifficulty.Get() &&
          *difficulty.ApplyToOpponent.Get() && !*difficulty.FailIfOutside.Get());
    check(*nodes[5].Data.get<TurnLimitData>().TurnLimit.Get() == 10 && nodes[20].NodeType == NT_OPERATION_PROTECT);

    BehaviorTree copy;
    factory.CopyBehaviorTree(copy, "Raid City", "other camp", w.trees);
    auto& other = copy.editDefinitions()[1].Data.get<DecodeTriggerData>();
    check(other.OutputPresentValue.Get() && other.OutputPresentValue.Get() != decoded.OutputPresentValue.Get() &&
          other.OutputLocation.Get() && other.OutputLocation.Get() != decoded.OutputLocation.Get());
    auto* tribe = recruit.TribeNumber.Get();
    auto& value = nodes[1].Get<int>(8);
    value.Initialize(nullptr, int(INT_DATA), value.Index());
    auto& city = nodes[1].Get<int>(4);
    auto* cityValue = decoded.OutputCity.Get();
    city.Initialize(nullptr, int(INT_DATA), city.Index());
    check(!decoded.OutputPresentValue.Get() && !decoded.OutputCity.Get());
    tree->SyncDefsToBlackboard();
    check(decoded.OutputPresentValue.Get() == tribe && decoded.OutputCity.Get() == cityValue &&
          !decoded.OutputUnits.Get() && !recruit.NumSiege.Get());
    // A synthetic scalar default on the producer survives later tag-only
    // references. Reloading the unmodified rows must drop that old value.
    rules.execute("UPDATE TreeData SET DefaultData='7' WHERE TreeName='Raid City' AND NodeId=1 AND DefnId=8");
    factory.Initialize();
    {
        BehaviorTree changed;
        factory.CopyBehaviorTree(changed, "Raid City", "override", w.trees);
        check(*changed.editDefinitions()[6].Data.get<BarbarianRecruitData>().TribeNumber.Get() == 7);
    }
    rules.execute("UPDATE TreeData SET DefaultData=NULL WHERE TreeName='Raid City' AND NodeId=1 AND DefnId=8");
    factory.Initialize();
    {
        BehaviorTree fresh;
        factory.CopyBehaviorTree(fresh, "Raid City", "fresh", w.trees);
        check(*fresh.editDefinitions()[6].Data.get<BarbarianRecruitData>().TribeNumber.Get() == 0);
    }
    // Six formerly empty list outputs share a tag but use distinct lists.
    rules.execute("UPDATE TreeData SET Tag='Output' WHERE TreeName='Raid City' AND NodeId=1 "
                  "AND DefnId IN (0,1,2,3,6,7)");
    factory.Initialize();
    {
        BehaviorTree lists;
        factory.CopyBehaviorTree(lists, "Raid City", "named lists", w.trees);
        auto& node = lists.editDefinitions()[1];
        auto& out = node.Data.get<DecodeTriggerData>();
        check(node.NumSharedData == 9 && out.OutputUnits.Get() && out.OutputBuildings.Get() &&
              out.OutputImprovements.Get() && out.OutputDistricts.Get() && out.OutputTech.Get() &&
              out.OutputCivic.Get());
        node.Get<PriorityList<GameCore::TechTypes>>(6).Get()->emplace_back();
        check(out.OutputTech.Get()->size() == 1 && out.OutputCivic.Get()->empty());
    }
    // Wrong types are rejected before allocating or publishing any handles.
    rules.execute("UPDATE NodeDataDefinitions SET DataType='int' WHERE NodeType='Decode Trigger' AND DefnId=6");
    factory.Initialize();
    {
        BehaviorTree rejected;
        factory.CopyBehaviorTree(rejected, "Raid City", "invalid type", w.trees);
        check(rejected.definitions().empty());
    }
    factory.Uninitialize();

    // TRIBE_MELEE with no available units or overriding attack force. Count
    // selects the second tribe, making a lost binding observable at dispatch.
    const std::vector<Simulation::NpcUnitDefinition> definitions{
        {"UNIT_WARRIOR", {"CLASS_MELEE"}, 20}, {"UNIT_ARCHER", {"CLASS_RANGED"}, 15}
    };
    Simulation::NpcPlayer player{0, w.yields, definitions};
    auto& manager = w.barbarians;
    manager.player = &player;
    manager.names = {{0}};
    auto& type = manager.types.emplace_back();
    type.melee = "CLASS_MELEE";
    type.ranged = "CLASS_RANGED";
    manager.tribes.emplace_back().name = 0;
    GameCore::AI::GameModifierAnalysis trigger;
    trigger.Count = 1;
    trigger.City = &w.city;
    tree->AssignTrigger(trigger);
    tree->AddToAiControl(w.player, high);
    tree->SetRecruitPriority(high);
    check(tree->Update(high) && tree->GetActionState() == BT_RUNNING);
    check(tree->actions()[1] == BT_SUCCESS && tree->actions()[3] == BT_SUCCESS &&
          tree->actions()[6] == BT_RUNNING && tree->actions()[7] == BT_READY &&
          states[0].StartAt == 2 && states[2].StartAt == 4);
    check(*decoded.OutputCity.Get() == w.city.GetID() && *decoded.OutputLocation.Get() == GameCore::PlotCoord::Default());
    check(*recruit.TribeNumber.Get() == 1 && *other.OutputPresentValue.Get() == 0);
    check(manager.tribes[0].needed.empty() && manager.tribes[1].interval == 2 &&
          manager.tribes[1].needed == std::vector<std::string>{"CLASS_MELEE", "CLASS_MELEE", "CLASS_RANGED"});

    // Supply the requested roles, then dispatch just the decision. Advancing
    // past it would require an operation with movement and combat services.
    std::array<Simulation::NpcUnit, 3> units;
    auto& roster = w.grants.State(0);
    for (unsigned i = 0; i < units.size(); ++i) {
        const unsigned id = i + 30;
        auto& view = units[i];
        view.record = &roster.units.try_emplace(id, 0, i == 2 ? 1 : 0, id).first->second;
        view.SetBarbarianTribeIndex(1);
        roster.movement.units[id].formation = id;
        roster.movement.formations[id].members = {id};
        w.control.units.push_back(&view);
    }
    check(tree->UpdateNode(6, w.player, nodes[6], tree->editDecisions()[6]) == BT_SUCCESS);
    for (const auto& view : units)
        check(view.controller == tree->GetControlId() && view.record->GetAiController() == view.controller);
    check(!w.gameplay.GetCallCount() && w.gameplay.GetSeed() == 321);
    copy.Uninitialize();
    w.trees.DestroyTree(tree->GetTreeId(), UINT32_MAX);
    check(w.control.controllers.empty() && !w.signals.request_units.GetSubscriptionCount());
    for (const auto& view : units)
        check(view.controller == UINT32_MAX && view.record->GetAiController() == UINT32_MAX);
    w.control.units.clear();
    manager.player = nullptr;
}

void Recruitment(World& w, bool assigned) {
    using Unit = GameCore::Unit::Instance;
    using GameCore::HandicapTypes;
    using GameCore::Definition::BarbarianAttackForce;
    static_assert(sizeof(BarbarianRecruitData) == 96 && sizeof(BarbarianSpawnRateData) == 48);
    BehaviorTree::InitializeUpdateFunctions();
    auto& m = w.barbarians;
    const std::vector<Simulation::NpcUnitDefinition> definitions{
        {"M", {"M"}, 10}, {"Z", {"M", "R", "CLASS_ZOMBIE"}, 15},
        {"S", {"S"}, 5}, {"U", {"S", "U"}, 3, 1, false}, {"M2", {"M", "R"}, 11}
    };
    Simulation::NpcPlayer player{0, w.yields, definitions};
    m.player = &player;
    m.names = {{0}};
    auto& type = m.types.emplace_back();
    type.melee = "M";
    type.ranged = "R";
    type.siege = "S";
    type.support = "U";
    auto& tribe = m.tribes.front();
    tribe.name = 0;
    auto add = [&](unsigned id, int type) -> Unit& {
        return w.grants.State(0).units.try_emplace(id, 0, type, id).first->second;
    };
    auto &a = add(31, 0), &b = add(30, 0), &c = add(32, 0), &zombie = add(33, 1);
    auto &siege = add(34, 2), &support = add(35, 3), &other = add(36, 0), &multi = add(37, 4);
    std::vector<Unit*> units{&other, &a, &b, &c, &zombie, &support, &siege, &multi};
    std::vector<Simulation::NpcUnit> views(units.size());
    auto& roster = w.grants.State(0).movement;
    for (unsigned i = 0; i < units.size(); ++i) {
        auto& view = views[i];
        view.record = units[i];
        view.SetBarbarianTribeIndex(i == 0 ? 1 : 0);
        const auto id = view.record->GetID();
        roster.units[id].formation = id;
        roster.formations[id].members = {id};
        w.control.units.push_back(&view);
    }
    a.health.damage = 30;
    b.health.damage = 50;
    c.health.damage = 10;
    multi.health.damage = 50;
    BarbarianRecruiter choose(m, 0, 2, 1, 1, 1, nullptr);
    auto pool = units;
    check(!choose.IsDoneRecruiting() && choose.ChooseUnitsFrom(pool));
    check(pool == std::vector<Unit*>{&c, &b, &zombie, &siege, &support});
    BarbarianRecruiter shortfall(m, 0, 0, 2, 1, 1, nullptr);
    pool = {&multi, &zombie};
    check(!shortfall.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&multi, &zombie});
    pool = {&support};
    check(!shortfall.ChooseUnitsFrom(pool));
    check(shortfall.GetNeededUnitTags() == std::vector<std::string>{"R", "S", "U"});

    GameCore::Definition::Difficulty min, max;
    min.SetCollectionIndex(2);
    max.SetCollectionIndex(4);
    BarbarianAttackForce raid{}, fallback{};
    raid.SetIsRaidingForce(true);
    raid.SetMinDifficultyReference(&min);
    raid.SetMaxDifficultyReference(&max);
    raid.SetSpawnRate(6);
    raid.SetNumMeleeUnits(1);
    raid.SetMeleeTag("M");
    raid.SetNumRangeUnits(2);
    raid.SetRangeTag("missing");
    raid.SetNumSiegeUnits(1);
    raid.SetNumSupportUnits(0);
    fallback.SetIsRaidingForce(true);
    fallback.SetMinDifficultyReference(nullptr);
    fallback.SetMaxDifficultyReference(nullptr);
    fallback.SetSpawnRate(8);
    type.attacks = {&fallback};
    m.names[0].attacks = {nullptr, &raid};
    for (int level : {-1, 2, 4})
        check(tribe.GetAttackForceForTribe(m, HandicapTypes(level), true) == &raid);
    for (int level : {1, 5})
        check(m.GetAttackForceForTribe(0, HandicapTypes(level), true) == &fallback);
    check(!m.GetAttackForceForTribe(0, HandicapTypes{3}, false));
    check(!m.GetAttackForceForTribe(-1, HandicapTypes{3}, true));
    unsigned x = 9, y = 8, z = 7, u = 6;
    m.AdjustForceNeeded(1, x, y, z, u, HandicapTypes{3}, true);
    check(x == 9 && y == 8 && z == 7 && u == 6);
    tribe.AdjustForceNeeded(m, x, y, z, u, HandicapTypes{3}, true);
    check(x == 1 && y == 0 && z == 0 && u == 0);

    auto& tree = w.trees.install(24, "Raid", 2, high);
    tree.editTrigger().Handicap = HandicapTypes{3};
    auto& rate = tree.editDefinitions()[0];
    rate = {NS_LEAF, NT_BARBARIAN_SPAWN, {BarbarianSpawnRateData{}}};
    auto& spawn = rate.Data.get<BarbarianSpawnRateData>();
    auto& recruit = tree.editDefinitions()[1];
    recruit = {NS_DECISION, NT_BARBARIAN_RECRUIT, {BarbarianRecruitData{}}};
    auto& request = recruit.Data.get<BarbarianRecruitData>();
    auto update = [&](unsigned i) {
        return tree.UpdateNode(i, w.player, tree.editDefinitions()[i], tree.editDecisions()[i]);
    };
    check(update(0) == BT_ERROR && update(1) == BT_ERROR);
    w.bind(spawn.TribeNumber, INT_DATA, 0);
    w.bind(spawn.RaidingForce, BOOL_DATA, true);
    m.names[0].interval = 12;
    m.economic = Simulation::Economic{150};
    check(update(0) == BT_SUCCESS && tribe.interval == 15);
    BarbarianSpawnRateNode::Execute(rate.Data, tree, w.trees, w.player);
    check(tribe.interval == 18);
    w.bind(spawn.NewRate, INT_DATA, 0);
    tree.editActions()[0] = BT_SUCCESS;
    tree.DoGameCoreActions(high);
    check(tribe.interval == 9);
    w.bind(request.TribeNumber, INT_DATA, 0);
    w.bind(request.NumMelee, INT_DATA, 2);
    w.bind(request.NumSupport, INT_DATA, 1);
    c.processed_turn = true;
    support.operations.delayed_death = true;
    check(update(1) == BT_RUNNING && tribe.needed == std::vector<std::string>{"U"});
    check(a.controller == UINT32_MAX && other.controller == UINT32_MAX);
    w.bind(request.RaidingParty, BOOL_DATA, true);
    auto& donor = w.trees.install(25, "Donor", 0, normal);
    for (auto* unit : {&a, &b}) {
        unit->health.damage = 0;
        w.control.findUnit(unit->id)->controller = unit->controller = donor.GetControlId();
    }
    auto& operation = w.military.install(0x10003, w.player);
    operation.editTreeControlId() = tree.GetControlId();
    operation.editTreeManagerId() = tree.GetTreeId();
    operation.editTeams().assign(1, {});
    auto& team = operation.editTeams().front();
    if (assigned) tree.AssignOperation(&operation);
    check(update(1) == BT_SUCCESS);
    const GameCore::IdList expected = assigned ? GameCore::IdList{30, 37} : GameCore::IdList{};
    check(team.m_teamMembers == expected && team.m_newTeamMembers == expected);
    // First pass takes multi. The lower-priority tree offers 31 then 30.
    check(multi.controller == tree.GetControlId() && b.controller == tree.GetControlId());
    check(a.controller == donor.GetControlId() && c.controller == UINT32_MAX);
    check(w.control.findUnit(30)->controller == b.controller && tribe.needed.size() == 1);
    // A due activation consumes the outstanding request even if no unit can train.
    tribe.SetAlive(true);
    tribe.camp = {4, 4};
    tribe.index = 0;
    tribe.turns_since_spawn = 8;
    tribe.OnTurnActivate(m, w.gameplay);
    check(tribe.turns_since_spawn == 0 && tribe.needed.empty());
    check(w.gameplay.GetCallCount() == 0 && w.gameplay.GetSeed() == 321);
    w.military.Uninitialize();
    check(!w.military.GetAllOperations().size() && tree.markedForDestroy());
    w.trees.Uninitialize();
    w.control.units.clear();
    m.player = nullptr;
}

void JobDispatch() {
    using Platform::JobDispatchTest;
    static_assert(sizeof(Platform::JobSet) == 0x10);
    GameCore::AI::GlobalAi ai;
    struct Engine : GameCore::Interfaces::IEngineUtility1, private GameCore::Context::Globals {
        IEngineUtility1* previous = ms_pkEngineUtility;
        GameCore::AI::GlobalAi& ai;
        bool held = true;
        std::string calls;
        explicit Engine(GameCore::AI::GlobalAi& ai) : ai(ai) { ms_pkEngineUtility = this; }
        ~Engine() { ms_pkEngineUtility = previous; }
        bool HasGameCoreLock() override {
            check(!ai.AreJobsRunning());
            calls += '?';
            return held;
        }
        void ReleaseGameCoreLock() override {
            check(held && !ai.AreJobsRunning() && ai.m_bJobsReleasedGameCoreLock);
            held = false;
            calls += '-';
        }
        void GetGameCoreLock() override {
            check(!held && !ai.AreJobsRunning() && ai.m_bJobsReleasedGameCoreLock);
            held = true;
            calls += '+';
        }
        void SendCacheEvent(unsigned, GameCore::Events::CacheEventStreamID) override { check(false); }
        void BeginEventBlock(unsigned) override { check(false); }
        void EndEventBlock(unsigned) override { check(false); }
    } engine(ai);
    struct Job : Platform::Job {
        std::function<void()> body;
        unsigned runs{};
        void Execute(std::uint32_t) override {
            bool detached = JobDispatchTest::detached(*this);
            ++runs;
            body();
            check(detached);
        }
    } first, second;
    const char name[] = "Search";
    const auto caller = std::this_thread::get_id();
    std::promise<void> started, release;
    auto gate = release.get_future();
    first.body = [&] {
        started.set_value();
        gate.get();
        check(std::this_thread::get_id() != caller && ai.AreJobsRunning() && !engine.held);
    };
    second.body = [&] {
        release.set_value();
        check(ai.AreJobsRunning() && !engine.held);
    };
    ai.SubmitJob(first, name);
    {
        Job copy(first), assigned;
        Platform::Job& base = assigned;
        check(&base.operator=(copy) == &base);
        check(JobDispatchTest::queued(copy, ai.m_aiJobs, name) &&
              JobDispatchTest::queued(assigned, ai.m_aiJobs, name));
        base = second;
        check(!JobDispatchTest::queued(assigned, ai.m_aiJobs, name) &&
              JobDispatchTest::queued(first, ai.m_aiJobs, name));
    }
    // A later submission can fail before it appends a task. Unwind both
    // borrowed jobs, preserving the earlier caller's queued work.
    Job third;
    try {
        Simulation::JobSubmission submission(ai.m_aiJobList);
        ai.SubmitJob(second, name);
        ai.SubmitJob(third, name);
        check(JobDispatchTest::queued(second, ai.m_aiJobs, name) &&
              JobDispatchTest::queued(third, ai.m_aiJobs, name));
        throw std::bad_alloc{};
    } catch (const std::bad_alloc&) {
        check(JobDispatchTest::detached(second) && JobDispatchTest::detached(third));
    }
    ai.WaitForJobs(); // An unspawned list stays queued.
    check(!ai.AreJobsRunning() && !first.runs && JobDispatchTest::queued(first, ai.m_aiJobs, name));
    ai.RunJobs();
    started.get_future().get();
    ai.SubmitJob(second, nullptr);
    ai.RunJobs();
    ai.RunJobs();
    ai.WaitForJobs();
    check(first.runs == 1 && second.runs == 1 && engine.calls == "?-+" &&
          !ai.AreJobsRunning() && !ai.m_bJobsReleasedGameCoreLock);
    ai.WaitForJobs();
    check(engine.calls == "?-+");

    engine.held = false;
    ai.RunJobs();
    check(ai.AreJobsRunning());
    ai.WaitForJobs();
    check(!engine.held && engine.calls == "?-+?" && !ai.AreJobsRunning());

    engine.held = true;
    first.body = [] { throw std::logic_error("worker"); };
    second.body = [] {};
    ai.SubmitJob(first, name);
    {
        Simulation::JobSubmission submission(ai.m_aiJobList);
        ai.SubmitJob(second, name);
        ai.RunJobs();
    }
    try {
        ai.WaitForJobs();
        check(false);
    } catch (const std::logic_error& e) {
        check(std::string_view(e.what()) == "worker");
    }
    check(first.runs == 2 && second.runs == 2 && !ai.AreJobsRunning() && engine.held);

    engine.held = false;
    {
        GameCore::AI::GlobalAi other;
        other.SubmitJob(second, name);
        other.RunJobs();
    }
    check(second.runs == 3 && JobDispatchTest::detached(second));

    ai.SubmitJob(first, name);
    ai.RunJobs();
    ai.SubmitJob(third, name);
    try {
        ai.Uninitialize();
        check(false);
    } catch (const std::logic_error& e) {
        check(std::string_view(e.what()) == "worker");
    }
    check(ai.m_eState == GameCore::AI::InitializationState::UNINITIALIZED &&
          !ai.AreJobsRunning() && JobDispatchTest::detached(third) && !third.runs);
    ai.Uninitialize();
    ai.SubmitJob(second, name);
    ai.RunJobs();
    ai.WaitForJobs();
    check(second.runs == 4 && !third.runs);
}

void GreatPersonTargets(World& w, BehaviorTree& tree, NodeDefinition& node,
                        GameCore::Unit::Instance& near, GameCore::Unit::Instance& far) {
    using GameCore::PlotCoord;
    using GameCore::DistrictTypes;
    using GameCore::BuildingTypes;
    using enum BEHAVIOR_TREE_PRIORITY;
    auto& data = node.Data.get<FindTargetsData>();
    auto update = [&] { return FindTargetsNode::Update(node.Data, BT_DEFERRED, true, w.player, tree); };
    auto search = [&] {
        NearestCityJob job;
        job.Initialize(w.player, near.GetID(), DistrictTypes{-1});
        job.Execute(0);
        return job;
    };
    near.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(0), 1);
    const auto prior = near.GetAiGoal();
    try {
        update();
        check(false);
    } catch (const std::logic_error& error) {
        check(std::string_view(error.what()) == "nearest city search needs live Great Person activation rules");
    }
    check(!w.trees.game->GetGlobalAi().AreJobsRunning() && near.GetAiGoal() == prior);

    Simulation::CityTransfer::World world{w.cities};
    Simulation::CityTransfer::Player owner{world, 0};
    Simulation::CityTransfer::Roster roster{owner};
    GameCore::Game::GreatPeople people;
    people.classes = {{.unit = 0}};
    people.individuals = {{0, 0, 1}};
    Simulation::Relics::Rules rules;
    Simulation::Relics::Culture culture{w.gameplay, rules};
    Simulation::GreatPeople::GreatActivation activation{people, w.cities, culture};
    activation.actions.resize(1);
    activation.types.resize(1);
    GameCore::XP2::Unit::Commands::Manager commands;
    commands.worlds.great_people = &activation;
    w.game.commands = &commands;
    w.game.allocation = w.game.lists.ever_alive = {0};
    GameCore::Map::Player::Visibility::Manager sight(w.game);
    sight.Initialize(16, 12, true, false);
    w.game.visibility = &sight;
    GameCore::Player::Districts districts{};
    w.player.districts = &districts;
    GameCore::AI::InfluenceMap influence;
    auto& cells = influence.bindMap(w.map);
    cells.resize(w.map.GetPlotCount());
    w.player.influence_map = &influence;
    check(!search().GetPlot().IsValid());
    auto reveal = [&](int x, int danger) {
        const int index = w.map.GetPlotIndex(x, 4);
        sight.EditVisibility(0).SetGroupRevealed(Simulation::Visibility::combined, index, true);
        cells[index] = danger;
    };
    // From x=15 the safe equidistant plots wrap. Positive influence allows
    // replacement by the next legal candidate even if it is farther away.
    reveal(0, 0);
    reveal(14, 0);
    check(search().GetPlot() == PlotCoord{0, 4});
    reveal(0, 1);
    reveal(2, -1);
    reveal(14, 1);
    check(search().GetPlot() == PlotCoord{2, 4});
    reveal(2, 1);
    check(search().GetPlot() == PlotCoord{14, 4});
    Simulation::PlotYield::DistrictState state{0, true};
    Simulation::DistrictWork district{state, w.map.GetPlotIndex(1, 4)};
    districts.districts.emplace(10, &district);
    activation.sites[district.plot].district = &district;
    check(update() == BT_SUCCESS && near.GetAiGoal() == PlotCoord{1, 4} && !near.processed_turn);

    auto& action = activation.actions.front();
    action.district = 0;
    state.complete = false;
    // Both requirements fail at the unrevealed district. The job keeps both
    // diagnostics but Update processes the district request first.
    action.works = {0};
    culture.works.emplace_back(0, 0, "Writer", 1);
    const auto blocked = search();
    check(!blocked.GetPlot().IsValid() && blocked.GetNeededDistrict() == DistrictTypes{0} &&
          blocked.GetNeedsGreatWorkBuilding());
    far.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(0), 1);
    std::vector<unsigned> processed;
    roster.processed = [&](unsigned id) { processed.push_back(id); };
    check(update() == BT_FAILURE && processed == std::vector<unsigned>{far.GetID(), near.GetID()});
    check(near.processed_turn && far.processed_turn && data.Buildings.Get()->empty() &&
          data.District.Get()->size() == 2 && near.GetAiGoal() == PlotCoord{1, 4});
    for (const auto& row : *data.District.Get())
        check(row.Item == DistrictTypes{0} && row.NumTurns == -1 && row.Priority == BTP_NO_PRIORITY);

    // An omitted building output still consumes the units without consulting city AI.
    NodeDefinition optional{NS_DECISION, NT_FIND_TARGETS, {FindTargetsData{}}};
    w.bind(optional.Data.get<FindTargetsData>().NearestOwnedCity, BOOL_DATA, true);
    action.district = -1;
    near.processed_turn = far.processed_turn = false;
    check(FindTargetsNode::Update(optional.Data, BT_FAILURE, false, w.player, tree) == BT_FAILURE);
    check(near.processed_turn && far.processed_turn && processed.size() == 4);
    optional.Data.UninitializeData(NT_FIND_TARGETS);

    using namespace GameCore::Definitions;
    struct RestoreContext {
        GameCore::Context::Instance* previous = GameCore::Context::Globals::GetContext();
        ~RestoreContext() { GameCore::Context::Globals::ms_pkCurrentContext = previous; }
    } restore;
    auto catalog = std::make_unique<Simulation::Test::DefinitionContext>();
    catalog->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto append = []<class T>(const GameCore::Definition::DefinitionCollectionWithTypeIndex<T>& rows) -> T& {
        auto row = std::make_unique<T>();
        row->SetCollectionIndex(rows.GetCount());
        auto& ref = *row;
        const_cast<GameCore::Definition::DefinitionCollectionWithTypeIndex<T>&>(rows).push_back(std::move(row));
        return ref;
    };
    auto& individual = append(GetGreatPersonIndividualDefinitions());
    auto& work = append(GetGreatWorkDefinitions());
    individual.m_GreatWorkCollection.push_back(nullptr);
    individual.m_GreatWorkCollection.push_back(&work);
    work.m_BuildingCollection.push_back(&append(GetBuildingDefinitions()));
    work.m_BuildingCollection.push_back(nullptr);
    work.m_BuildingCollection.push_back(&append(GetBuildingDefinitions()));
    append(GetCivilizationLevelDefinitions()).m_CivilizationLevelTypeHash = w.config.slots[0].level;
    GameCore::AI::CityManager manager{roster};
    auto& a = manager.state(42);
    auto& b = manager.state(43);
    a.InitializePlotAnalyzers();
    b.InitializePlotAnalyzers();
    check(!a.evaluators.empty() && !b.evaluators.empty());
    auto* first = a.evaluators.front().GetEvaluation().BuildingAdjacencyBonuses;
    auto* second = b.evaluators.front().GetEvaluation().BuildingAdjacencyBonuses;
    first[0].SetRaw(1);
    // The second city has no forecast yet. The first city's fractional bid wins.
    check(update() == BT_FAILURE && data.Buildings.Get()->size() == 1 &&
          data.Buildings.Get()->front().Item == BuildingTypes{0});
    second[1].SetRaw(2);
    near.processed_turn = far.processed_turn = false;
    processed.clear();
    check(update() == BT_FAILURE && data.District.Get()->empty() && data.Buildings.Get()->size() == 1 &&
          data.Buildings.Get()->front().Item == BuildingTypes{1} && processed.size() == 2);
    second[1].SetRaw(1);
    check(update() == BT_FAILURE && data.Buildings.Get()->size() == 1 && processed.size() == 2);
    const auto& winner = data.Buildings.Get()->front();
    check(winner.Item == BuildingTypes{0} && winner.NumTurns == -1 && winner.Priority == BTP_NO_PRIORITY);
    second[1] = first[0] = 0;
    check(update() == BT_FAILURE && data.Buildings.Get()->empty() && *data.ContractValue.Get() == 100);
    near.processed_turn = far.processed_turn = false;
    near.EditGreatPerson().Reset();
    far.EditGreatPerson().Reset();
    w.game.commands = nullptr;
    w.game.visibility = nullptr;
    w.player.influence_map = nullptr;
    w.player.districts = nullptr;
}

void FindTargets(World& w, BehaviorTree& tree, GameCore::Unit::Instance& near,
                 GameCore::Unit::Instance& far, Simulation::UnitTraining& training) {
    using GameCore::PlotCoord;
    using GameCore::DistrictTypes;
    using GameCore::Map::Resource::Manager;
    using enum BEHAVIOR_TREE_PRIORITY;
    static_assert(sizeof(FindTargetsData) == 72);
    GameCore::AI::GlobalAi ai;
    GameCore::Game::Instance game;
    game.global_ai = &ai;
    w.trees.game = &game;
    check(&game.GetGlobalAi() == &ai);

    NodeDefinition node{NS_DECISION, NT_FIND_TARGETS, {FindTargetsData{}}};
    auto& d = node.Data.get<FindTargetsData>();
    d.JobNumber = 17;
    w.bind(d.District, DISTRICT_LIST, {{DistrictTypes{1}, 1, BTP_HIGH_PRIORITY}});
    w.bind(d.Buildings, BUILDING_LIST, {{GameCore::BuildingTypes{1}, 2, BTP_LOW_PRIORITY}});
    w.bind(d.ContractValue, INT_DATA, -1);
    check(FindTargetsNode::Update(node.Data, BT_DEFERRED, true, w.player, tree) == BT_FAILURE);
    check(d.District.Get()->empty() && d.Buildings.Get()->empty() && *d.ContractValue.Get() == 100);
    w.bind(d.NearestOwnedCity, BOOL_DATA, false);
    auto update = [&] { return tree.UpdateNode(0, w.player, node, tree.editDecisions()[0]); };
    check(update() == BT_FAILURE && !near.GetAiGoal().IsValid());
    w.trees.EditBlackboard().GetList<bool>(BOOL_DATA)->at(d.NearestOwnedCity.Index()) = true;

    auto heldUnits = std::exchange(w.control.units, {});
    check(update() == BT_FAILURE && !ai.AreJobsRunning());
    w.control.units = std::move(heldUnits);
    auto missing = w.grants.players.extract(0);
    check(update() == BT_FAILURE && !ai.AreJobsRunning() && !w.grants.players.contains(0));
    w.grants.players.insert(std::move(missing));
    auto& roster = w.grants.State(0);
    auto& cities = w.cities.players.at(0).cities;
    auto& second = cities.try_emplace(43, Simulation::WorkerCityID{0, 43}, roster.religion).first->second;
    w.city.identity.location = {0, 4};
    second.identity.location = {12, 4};
    // A tie for the unit at x=6 keeps slot 42. The unit at x=15 wraps.
    check(update() == BT_SUCCESS && near.GetAiGoal() == w.city.GetLocation() &&
          far.GetAiGoal() == w.city.GetLocation() && !ai.AreJobsRunning() && d.JobNumber == 17);
    second.identity.location = {9, 4};
    check(update() == BT_SUCCESS && far.GetAiGoal() == second.GetLocation());

    NearestCityJob job;
    check(!job.GetPlot().IsValid() && job.GetNeededDistrict() == DistrictTypes{-1} &&
          !job.GetNeedsGreatWorkBuilding());
    job.Initialize(w.player, near.GetID(), DistrictTypes{-1});
    ai.SubmitJob(job, "Nearest City Search");
    check(!ai.AreJobsRunning() && !job.GetPlot().IsValid());
    ai.RunJobs();
    check(ai.AreJobsRunning());
    ai.WaitForJobs();
    auto copy = job;
    NearestCityJob moved(std::move(copy));
    check(!ai.AreJobsRunning() && moved.GetUnit() == near.GetID() && moved.GetPlot() == w.city.GetLocation());
    for (auto id : {987u, 35u}) {
        NearestCityJob skipped;
        skipped.Initialize(w.player, id, DistrictTypes{-1});
        skipped.Execute(0);
        check(!skipped.GetPlot().IsValid());
    }

    std::array<Simulation::TrainingDefinition, 3> definitions{};
    definitions[1].strategic_resource = 0;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {std::nullopt}};
    training.definitions = definitions;
    training.resources = &resources;
    auto canAccess = [&](bool ignores) {
        return Manager::CanAccessResourceForUnitUpgrade(ignores, &resources, game.GetParameters(),
            GameCore::DomainTypes{2}, GameCore::ResourceTypes{0});
    };
    auto& stock = resources.Stock()[0];
    stock.amounts[0] = stock.reserved = 1;
    check(!canAccess(false) && canAccess(true));
    far.SetAiGoal({7, 7});
    check(update() == BT_FAILURE && far.GetAiGoal() == PlotCoord{7, 7});
    stock.amounts[1] = 1;
    check(canAccess(false) && update() == BT_SUCCESS && far.GetAiGoal() == second.GetLocation());

    w.grants.types[0].domain = 0;
    check(update() == BT_FAILURE);
    const auto hash = GameCore::Utilities::MakeHash("DISTRICT_HARBOR");
    check(hash == 0xcbecc739u);
    std::array<Simulation::ZoningDefinition, 1> zones{};
    zones[0].hash = hash;
    GameCore::Player::Districts playerDistricts{};
    playerDistricts.definitions = zones;
    Simulation::PlotYield::DistrictState state{0};
    Simulation::DistrictWork harbor{state, w.p->index};
    GameCore::City::Districts districts{playerDistricts, w.yields, {&harbor}};
    w.queue.effects.districts = &districts;
    w.cities.plots.at(w.p->index).water = true;
    near.operations.location = PlotCoord::Default();
    check(update() == BT_SUCCESS && far.GetAiGoal() == w.p->location && near.GetAiGoal() == w.city.GetLocation());
    w.queue.effects.districts = nullptr;
    w.grants.types[0].domain = 2;
    near.operations.location = {15, 4};
    training.definitions = {};
    training.resources = nullptr;

    GreatPersonTargets(w, tree, node, near, far);

    // The shipped Upgrade Units node only binds Nearest Owned City.
    node.Data.UninitializeData(NT_FIND_TARGETS);
    node.Data.value = FindTargetsData{};
    w.bind(d.NearestOwnedCity, BOOL_DATA, true);
    check(update() == BT_SUCCESS && far.GetAiGoal() == second.GetLocation());
    w.config.slots[0].level = Simulation::Initialization::barbarian;
    auto heldCities = std::exchange(cities, {});
    check(update() == BT_FAILURE && !ai.AreJobsRunning() && far.GetAiGoal() == second.GetLocation());
    cities = std::move(heldCities);
    node.Data.UninitializeData(NT_FIND_TARGETS);
    w.config.slots[0].level = Simulation::Religion::minor_level;
    w.trees.game = nullptr;
}

void AvailableUnits(World& w) {
    using GameCore::UnitTypes;
    using Unit = GameCore::Unit::Instance;
    using enum BEHAVIOR_TREE_PRIORITY;
    static_assert(sizeof(FindUnitsData) == 80);
    BehaviorTree::InitializeUpdateFunctions();
    w.config.slots[0].level = Simulation::Religion::minor_level;
    w.processor.players[0].valid = true;
    w.grants.types.resize(3);
    w.grants.types[0].hash = GameCore::Utilities::MakeHash("UNIT_WARRIOR");
    w.grants.types[0].upgrades = {1};
    auto& roster = w.grants.State(0);
    roster.build_units.assign(3, -1);
    std::array<Simulation::NpcUnit, 5> views;
    auto add = [&](unsigned i, int type, int x) -> Unit& {
        unsigned id = 31 + i;
        auto& u = roster.units.try_emplace(id, 0, type, id).first->second;
        u.operations.location = {x, 4};
        views[i].record = &u;
        w.control.units.push_back(&views[i]);
        roster.movement.units[id].formation = id;
        roster.movement.formations[id].members = {id};
        return u;
    };
    auto& far = add(0, 0, 6);
    auto& near = add(1, 0, 15);
    auto& tie = add(2, 0, 1);
    auto& other = add(3, 1, 0);
    auto& dead = add(4, 0, 0);
    dead.operations.delayed_death = true;
    const Simulation::PlotCoord goal{0, 4};
    UnitPriorityList rows;
    FindUnitsEvaluator ranked(rows, goal, true, w.game);
    rows.push_back({UnitTypes{1}, 0, BTP_LOW_PRIORITY});
    rows.push_back({UnitTypes{1}, 0, BTP_HIGH_PRIORITY});
    rows.push_back({UnitTypes{0}, 99, BTP_MEDIUM_PRIORITY});
    std::vector<Unit*> pool{&far, &other, &near, &tie};
    check(ranked.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&near});
    rows.clear();
    rows.push_back({UnitTypes{2}, -1, BTP_HIGH_PRIORITY});
    check(!ranked.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{nullptr});
    rows.clear();
    pool = {&other};
    FindUnitsEvaluator empty(rows, goal, false, w.game);
    check(!empty.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&other});

    auto& tree = w.trees.install(24, "Upgrade Units", 1, high);
    auto& node = tree.editDefinitions().front();
    node = {NS_DECISION, NT_FINDUNIT, {FindUnitsData{}}};
    auto& d = node.Data.get<FindUnitsData>();
    auto update = [&] { return tree.UpdateNode(0, w.player, node, tree.editDecisions()[0]); };
    w.bind(d.LocatedUnits, ID_LIST, {{99, 4, BTP_HIGH_PRIORITY}});
    auto& output = *d.LocatedUnits.Get();
    check(FindAvailableUnitNode::Update(node.Data, BT_DEFERRED, true, w.player, tree) == BT_ERROR);
    check(output.size() == 1);
    w.bind(d.UnitTypeName, STRING_DATA, "UNIT_WARRIOR");
    // A name alone matches controlled units but cannot populate an absent list.
    check(update() == BT_FAILURE && output.size() == 1);
    w.bind(d.NeededUnits, UNIT_LIST, {});
    w.bind(d.GoalLocation, MAP_POINT_DATA, goal);
    auto& operation = w.military.install(0x10003, w.player);
    operation.editTreeControlId() = tree.GetControlId();
    operation.editTreeManagerId() = tree.GetTreeId();
    operation.editTeams().assign(1, {});
    tree.AssignOperation(&operation);
    auto& members = operation.editTeams().front().m_teamMembers;
    check(update() == BT_SUCCESS && near.controller == tree.GetControlId());
    auto& needed = *d.NeededUnits.Get();
    check(needed.size() == 1 && needed.front().Item == UnitTypes{0} && needed.front().NumTurns == -1);
    check(members == GameCore::IdList{near.id});
    check(output.size() == 3 && output[0].Item == 99 && output[1].Item == near.id &&
          output[2].Item == near.id && output[2].NumTurns == -1 && output[2].Priority == BTP_NO_PRIORITY);
    needed.push_back(needed.front());
    check(update() == BT_SUCCESS && output.size() == 6 && tie.controller == UINT32_MAX);
    needed.clear();
    w.trees.EditBlackboard().GetList<String::Basic>(STRING_DATA)->at(d.UnitTypeName.Index()) = "UNKNOWN";
    check(update() == BT_SUCCESS && output.empty());

    struct Effects : Simulation::Combat::HealthEffects, Simulation::SkipTurn::Effects {
        using MeleeUnit = Simulation::Combat::MeleeUnit;
        void Kill(MeleeUnit&, bool, int) override { check(false); }
        void DamageChanged(const MeleeUnit&, int, int, int) override { check(false); }
        bool HealOperationAtFront(const MeleeUnit&) override { return false; }
        void ClearOperations(MeleeUnit&) override { check(false); }
        void UnitHealed(const MeleeUnit&, int, int) override { check(false); }
        std::optional<bool> CanStartOperation(int, int, int) override { return {}; }
        void Send(int, unsigned, Simulation::SkipTurn::Event) override { check(false); }
        void ProcessPending() override { check(false); }
        void UpdateEndTurnBlockingState(int) override { check(false); }
    } effects;
    GameCore::Unit::Manager lifetime{w.cities};
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{roster.treasury, congress};
    Simulation::PlayerUnitProduction costs;
    Simulation::UnitTraining training{{}, costs, nullptr};
    Simulation::CityTraining live{w.grants, stats, 0, 42, goal};
    Simulation::ResourceClimate climate;
    Simulation::Components::Context parent;
    Simulation::Components::Game components{parent, {}};
    w.game.components = &components;
    components.unit_upgrade_index = components.GetComponentCount();
    components.AddComponent(std::make_unique<GameCore::Unit::Upgrade::Manager>(
        lifetime, training, live, climate, effects, effects, decltype(w.grants.experience){}), "UnitUpgrade");
    pool = {&other, &tie, &far};
    check(ranked.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&tie, &far});
    w.bind(d.UpgradeableUnits, BOOL_DATA, true);
    tie.processed_turn = true;
    check(update() == BT_SUCCESS && output.empty());
    check(members == GameCore::IdList{near.id, far.id});
    check(far.controller == tree.GetControlId() && tie.controller == UINT32_MAX &&
          other.controller == UINT32_MAX && dead.controller == UINT32_MAX);
    FindTargets(w, tree, near, far, training);
    w.grants.types[0].upgrades.clear();
    check(update() == BT_SUCCESS); // Already controlled, even without any eligible upgrade.
    for (auto& view : views) view.controller = view.record->controller = UINT32_MAX;
    check(update() == BT_FAILURE && output.empty());
    check(!w.gameplay.GetCallCount() && w.gameplay.GetSeed() == 321);
    w.military.Uninitialize();
    check(!w.military.GetAllOperations().size() && tree.markedForDestroy());
    w.trees.Uninitialize();
    w.control.units.clear();
    w.game.components = nullptr;
}

void NavalEscortAndSpyEvaluators(World& w) {
    using Unit = GameCore::Unit::Instance;
    w.grants.types.resize(4);
    // 0: sea + naval formation class (0xfeeb5b2f -> 3)
    w.grants.types[0].domain = 0;
    w.grants.types[0].formation_class = 0xfeeb5b2f;
    // 1: land + naval formation class (rejected by domain != 0)
    w.grants.types[1].domain = 2;
    w.grants.types[1].formation_class = 0xfeeb5b2f;
    // 2: sea + civilian/support formation class (0xf1c32241 -> 1, rejected by formation class != 3)
    w.grants.types[2].domain = 0;
    w.grants.types[2].formation_class = 0xf1c32241;
    // 3: spy unit
    w.grants.types[3].domain = 2;
    w.grants.types[3].formation_class = 0xf1c32241;
    w.grants.types[3].spy = true;

    auto& roster = w.grants.State(0);
    auto makeUnit = [&](unsigned id, int type, int domain, Simulation::PlotCoord pos, bool solo = true) -> Unit& {
        auto& u = roster.units.try_emplace(id, 0, type, id).first->second;
        u.roster = &w.grants;
        u.operations.location = pos;
        auto& mv = roster.movement.units[id];
        mv.domain = domain;
        mv.formation = id;
        roster.movement.formations[id].members = solo ? std::vector<unsigned>{id} : std::vector<unsigned>{id, id + 100};
        return u;
    };

    const Simulation::PlotCoord center{6, 6};
    auto& landUnit = makeUnit(101, 1, 2, {6, 6});
    auto& nonSolo = makeUnit(102, 0, 0, {6, 6}, false);
    auto& wrongClass = makeUnit(103, 2, 0, {6, 6});
    auto& dist5 = makeUnit(104, 0, 0, {11, 6}); // distance 5 (equal to range 5 -> rejected!)
    auto& dist4 = makeUnit(105, 0, 0, {10, 6}); // distance 4
    auto& dist2 = makeUnit(106, 0, 0, {8, 6});  // distance 2 (< furthest 4 -> also chosen!)
    auto& dist4Tie = makeUnit(107, 0, 0, {2, 6}); // distance 4 (not < furthest 4, and size >= 1 -> rejected!)
    auto& dist3 = makeUnit(108, 0, 0, {9, 6});  // distance 3 (< furthest 4 -> chosen!)

    // Empty input returns false.
    std::vector<Unit*> pool;
    NavalEscortEvaluator emptyEval(2, center, 5);
    check(!emptyEval.ChooseUnitsFrom(pool) && pool.empty());

    // Zero escorts needed selects nothing and empties availableUnits.
    pool = {&dist2, &dist4};
    NavalEscortEvaluator zeroNeeded(0, center, 5);
    check(!zeroNeeded.ChooseUnitsFrom(pool) && pool.empty());

    // Positive range is strict (dist < m_range); furthest-distance rule keeps closer units even after reaching m_escortsNeeded.
    pool = {&landUnit, &nonSolo, &wrongClass, &dist5, &dist4, &dist2, &dist4Tie, &dist3};
    NavalEscortEvaluator ranged(1, center, 5);
    check(ranged.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&dist4, &dist2, &dist3});

    // Negative range disables the range check so dist5 is eligible.
    pool = {&dist5, &dist4};
    NavalEscortEvaluator unlimited(1, center, -1);
    check(unlimited.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&dist5, &dist4});

    // SpyAtCityEvaluator: exact plot, uncontrolled (UINT32_MAX), IsSpy(), breaks after first match.
    const Simulation::PlotCoord spyCity{4, 4};
    auto& wrongPlotSpy = makeUnit(201, 3, 2, {5, 4});
    auto& controlledSpy = makeUnit(202, 3, 2, spyCity);
    controlledSpy.SetAiController(7);
    auto& nonSpyAtCity = makeUnit(203, 1, 2, spyCity);
    auto& firstSpy = makeUnit(204, 3, 2, spyCity);
    auto& secondSpy = makeUnit(205, 3, 2, spyCity);

    SpyAtCityEvaluator spyEval(spyCity);
    pool = {&wrongPlotSpy, &controlledSpy, &nonSpyAtCity};
    check(!spyEval.ChooseUnitsFrom(pool) && pool.empty());

    pool = {&wrongPlotSpy, &controlledSpy, &nonSpyAtCity, &firstSpy, &secondSpy};
    check(spyEval.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&firstSpy});

    // Also verify base UnitEvaluator virtual dispatch.
    GameCore::AI::Control::UnitEvaluator& baseSpy = spyEval;
    pool = {&secondSpy};
    check(baseSpy.ChooseUnitsFrom(pool) && pool == std::vector<Unit*>{&secondSpy});
}

void capturedTree(const char* path) {
    sqlite3* raw{};
    check(sqlite3_open_v2(path, &raw, 1, nullptr) == 0);
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto w = std::make_unique<Simulation::Test::ConstructionFixture>(0x10000);
    auto context = std::make_unique<Simulation::Test::DefinitionContext>(w->game);
    context->context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(raw));
    context->context.LoadCatalogs();
    Simulation::Test::BehaviorTreeGame active(&context->global_ai);
    context->global_ai.Initialize();
    auto& factory = Factory::Edit();
    factory.Initialize();
    // Check catalog construction separately from the archived bytes.
    // No decisions or orders are run on these copies.
    {
        auto recipient = std::make_unique<World>();
        const auto& registry = GameCore::Definitions::GetNodeDefinitionDefinitions();
        check(registry.GetCount() == unsigned(NODE_TYPE::Count));
        for (const auto& type : registry) {
            const auto index = type->GetCollectionIndex();
            check(factory.definitionIndex(factory.nodeType(index)) == int(index));
        }
        unsigned count = 0, nodes = 0;
        for (const auto& row : GameCore::Definitions::GetBehaviorTreeDefinitions()) {
            BehaviorTree copy;
            factory.CopyBehaviorTree(copy, row->GetTreeName(), "test", recipient->trees);
            if (!copy.nodeCount()) throw std::runtime_error(row->GetTreeName());
            ++count;
            nodes += copy.nodeCount();
            for (const auto& node : copy.definitions()) {
                const auto index = factory.definitionIndex(node.NodeType);
                check(factory.nodeType(index) == node.NodeType);
                node.validateSharedTypes();
            }
        }
        check(count == 30 && nodes == 594 && !recipient->signals.request_units.GetSubscriptionCount() &&
              !recipient->gameplay.calls && !recipient->map_rng.calls);
    }

    // The archived trigger borrows player 0's city 0x10000, plot 457 and
    // a live barbarian unit at 0x10000. No other map state is compared.
    auto& game = w->game;
    Simulation::Map::LiveCityMap grid{44, 26, true, false};
    game.map = &grid;
    GameCore::Map::Improvement::Yields yields{grid, w->defs};
    GameCore::Map::Improvement::Builder builder{w->cities, yields};
    Simulation::Wonders::World land{builder};
    GameCore::Map::Instance map{grid, land};
    game.map_instance = &map;
    game.config.slots[63].level = Simulation::Initialization::barbarian;
    game.turn_state(63).valid = true;
    auto& player = game.players[63];
    player.game = &game;
    player.id = 63;
    player.ever_alive = true;
    Simulation::CityTransfer::World transfers{w->cities};
    game.turn_state(0).valid = true;
    game.player_to_index[0] = 0;
    game.players[0].initialized = true;
    game.players[0].game = &game;
    game.players[0].id = 0;
    Simulation::CityTransfer::Player capital{transfers, 0};
    Simulation::CityTransfer::Roster cities{capital};
    Simulation::CityTransfer::Player owner{transfers, 63};
    Simulation::CityTransfer::Roster roster{owner};
    auto& unit = roster.grants.units.try_emplace(0x10000, 63, 0, 0x10000).first->second;
    GameCore::AI::Control::Manager control;
    Manager trees;
    GameCore::AI::InfluenceMap danger;
    GameCore::AI::Planning::Manager planning;
    // The trigger fixture supplies a formationless unit. The loaded planning
    // callback still binds it on each activation without running a path search.
    GameCore::AI::Targets targets;
    player.external_targets = &targets;
    auto& moving = roster.grants.movement.units[unit.GetID()];
    moving.base_moves = 2;
    moving.domain = 2;
    GameCore::Formation::Instance empty;
    GameCore::Rules::Players::Shared::Instance rules{grid, empty, roster.grants.movement.units, 63, 0};
    std::vector<Simulation::Movement::Plot> plots(grid.GetPlotCount());
    int planned = 0;
    planning.bindUnit = [&](auto& planner, auto& record) {
        check(&record == &unit);
        planner.bindPlacement(record, w->grants, rules, plots);
        ++planned;
    };
    player.unit_planning = &planning;
    player.ai_control = &control;
    player.behavior_trees = &trees;
    Serialization::IStream input{std::cin, w->defs, {}};
    Serialization::OStream output{std::cout, w->defs, {}};
    for (int i = 0; i < 4; ++i) {
        danger.Initialize(&player);
        input >> control;
        input >> danger >> planning;
        check(!danger.NumCells() && danger.religiousCells().empty() && planning.boundTo(player));
        auto* controller = control.Find(0x30002);
        check(controller && !controller->IsValid());
        input >> trees;
        trees.InitializePostLoad();
        control.InitializePostLoad();
        control.InitializePostLoad();
        check(control.turn_cache && control.listeners.size() == 2 && control.update.size() == 1 &&
              control.finish.size() == 1);
        auto* tree = trees.FindById(0x10000);
        check(tree && tree->nodeCount() == 6 && tree->GetTreeName() == "Barbarian Found City" &&
              tree->GetControlId() == controller->GetID() && controller->IsValid() &&
              &controller->GetCallbacks().GetName() == &tree->GetTreeName());
        check(tree->GetTrigger().City == &w->city);
        check(tree->GetTrigger().Unit == &unit);
        check(tree->GetTrigger().Plot == map.BorrowPlot(457));
        auto& nodes = tree->editDefinitions();
        auto& trigger = nodes[1].Data.get<DecodeTriggerData>();
        check(trigger.OutputLocation.Get() && trigger.OutputLocation.Get() == nodes[4].Data.get<MoveUnitData>().Location.Get() &&
              trigger.OutputPresentValue.Get() && trigger.OutputPresentValue.Get() == nodes[5].Data.get<NotifyOwnerData>().ExtraData.Get());
        check(player.GetSignals().request_units.GetSubscriptionCount() == 1 && !w->gameplay.calls && !w->map_rng.calls);
        output << control;
        output << danger << planning << trees;
        control.DoTurnActivate(true, w->gameplay);
        check(controller->IsValid() && !w->gameplay.calls && !w->map_rng.calls &&
              planned == i + 1 && unit.GetAiPlanner() && unit.GetAiPlanner()->GetUnit() == &unit);
    }
    check(std::cin.peek() == EOF);
    trees.Uninitialize();
    game.map_instance = nullptr;
}

void TreeRestore(World& w) {
    using namespace Simulation::Test;
    using GameCore::Context::Globals;
    struct RestoreContext {
        GameCore::Context::Instance* previous = Globals::GetContext();
        ~RestoreContext() { Globals::ms_pkCurrentContext = previous; }
    } restore;
    auto context = std::make_unique<DefinitionContext>(w.game);
    context->context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& repo = *context->context.m_pkDefinitions;
    BehaviorTreeGame active;
    auto& nodes = const_cast<GameCore::Definition::NodeDefinitionCollection&>(repo.GetNodeDefinitionDefinitions());
    for (const auto* name : {"Notify Owner", "Turn Limiter", "SPY: Choose Mission", "SPY: Do Operation", "SPY: Travel",
                             "Run Behavior Tree", "Choose Improvement", "Is Near Fallout", "LUA Script Condition",
                             "Has Inquisition", "Launch Inquisition", "Operation Military Formation", "Use Scripted Command"}) {
        auto row = std::make_unique<GameCore::Definition::NodeDefinition>();
        row->SetNodeType(name);
        row->SetCollectionIndex(nodes.size());
        nodes.push_back(std::move(row));
    }
    InitializeBehaviorTreeNodeIndices();
    w.game.turn_state(0).valid = true;
    w.game.player_to_index[0] = 0;
    w.config.slots[0].status = 1;
    w.config.slots[0].level = Simulation::Religion::minor_level;
    w.control.Initialize(&w.player);

    {
        // XP2 visits the second handle before the first in this payload.
        NodeData source{OperationAirAssaultData{}};
        auto& priorities = source.get<OperationAirAssaultData>();
        w.bind(priorities.ImprovementPriority, INT_DATA, 13);
        w.bind(priorities.CombatDistrictPriority, INT_DATA, 47);
        priorities.ContractId = 918;
        std::stringstream record;
        Serialization::OStream out{record, w.defs, {}};
        source.WriteNodeData(out, NT_OPERATION_AIR_ATTACK);
        int version, type;
        unsigned index;
        Simulation::MessageStream::Read(record, version);
        Simulation::MessageStream::Read(record, type);
        Simulation::MessageStream::Read(record, index);
        check(version == 33 && type == int(INT_DATA) && index == priorities.CombatDistrictPriority.Index());
        record.seekg(0);
        NodeData loaded;
        Serialization::IStream in{record, w.defs, {}};
        loaded.ReadNodeData(in, NT_OPERATION_AIR_ATTACK);
        auto& copy = loaded.get<OperationAirAssaultData>();
        check(!copy.ImprovementPriority.Get() && record.peek() == EOF);
        loaded.SyncNodeData(NT_OPERATION_AIR_ATTACK, w.trees.EditBlackboard());
        check(*copy.ImprovementPriority.Get() == 13 && *copy.CombatDistrictPriority.Get() == 47 &&
              !copy.PassiveDistrictPriority.Get() && copy.ContractId == 918);
        loaded.UninitializeData(NT_OPERATION_AIR_ATTACK);
    }

    {
        using Simulation::MessageStream::Write;
        using Simulation::MessageStream::WriteString;
        context->context.RegisterAutoArchiveTypes();
        const auto factory = context->context.archiveFactories.at("BehaviorTree");
        FAutoArchiveHeader header;
        header.m_id = GameCore::Player::ComponentID{GameCore::PlayerTypes{0}, 0x10007,
                                                   GameCore::Player::ComponentID::AI_BEHAVIORTREE}.GetBits();
        // AutoArchive fields have registration order, distinct from the v5 tree stream.
        std::stringstream bytes;
        Serialization::OStream stream{bytes, w.defs, {}};
        NodeDefinition notice{NS_LEAF, NT_NOTIFY_OWNER, {NotifyOwnerData{}}, 1};
        auto& extra = notice.Data.get<NotifyOwnerData>().ExtraData;
        w.bind(extra, INT_DATA, 83);
        Write(bytes, 1u);
        Write(bytes, 1u);
        stream << notice;
        Write(bytes, 1u);
        stream << DecisionState{0, 1};
        Write(bytes, 1u);
        stream << BT_RUNNING;
        for (auto flag : {true, true, false, false, true}) Write(bytes, flag);
        Write(bytes, UINT32_MAX);
        Write(bytes, 0x30007u);
        Write(bytes, normal);
        Write(bytes, high);
        Write(bytes, -471);
        WriteString(bytes, "Camp");
        WriteString(bytes, "Alert");
        stream << GameCore::AI::GameModifierAnalysis{};
        Write(bytes, UINT32_MAX);
        Write(bytes, 0u);
        Serialization::IStream in{bytes, w.defs, {}};
        auto* archive = factory.create(header, in);
        auto* loaded = w.trees.FindById(0x30007);
        check(loaded && archive == &loaded->GetAutoArchive() && bytes.peek() == EOF);
        check(loaded->active() && loaded->temporary() && !loaded->CanRecruit() && loaded->actionsTaken());
        check(loaded->GetTreeName() == "Alert" && loaded->ownerName() == "Camp" &&
              loaded->GetPresentValue().raw == -471 && loaded->GetRecruitPriority() == high);
        check(loaded->actions()[0] == BT_RUNNING && loaded->decisions()[0].Jump == 1 &&
              loaded->editDefinitions()[0].Get<int>(0).Get() == extra.Get());
        check(!w.signals.request_units.GetSubscriptionCount() && factory.destroy(header) && !factory.destroy(header));
        std::istringstream truncated(bytes.str().substr(0, 4));
        Serialization::IStream bad{truncated, w.defs, {}};
        bool rejected = false;
        try { factory.create(header, bad); } catch (const std::exception&) { rejected = true; }
        check(rejected && !w.trees.FindById(0x30007) && !factory.destroy(header));
        context->context.UnRegisterAutoArchiveTypes();
        check(!context->context.archiveFactories.contains("BehaviorTree"));
    }
    {
        NodeData concurrent{ConcurrentNodeData{}};
        check(concurrent.ToStringNodeData(NT_CONCURRENT) ==
              "MaxFailures=-1, ExitOnSuccess=0, CurrentFailures=0, LastChildIndex=0");
        NodeData city{CityAttackUnitsData{}};
        check(city.ToStringNodeData(NT_CITY_ATTACK_UNITS) == "PreferredTag=nullptr, TagHash=0, AttackedUnit=0");
        check(NodeData{}.ToStringNodeData(NT_OPERATION_CITY_ATTACK) == "No Data");

        std::array<NodeDefinition, 8> source{{
            {NS_SUBTREE, NT_RUNTREE, {RunBehaviorTreeData{}}, 1},
            {NS_LEAF, NT_CHOOSE_IMPROVEMENT, {ChooseImprovementData{}}, 1},
            {NS_DECISION, NT_IS_NEAR_FALLOUT, {IsNearFalloutData{}}, 1},
            {NS_DECISION, NT_LUA_SCRIPT, {LuaScriptData{}}, 1},
            {NS_DECISION, NT_HAS_INQUISITION, {HasInquisitionData{}}, 1},
            {NS_LEAF, NT_LAUNCH_INQUISITION, {LaunchInquisitionData{}}, 1},
            {NS_LEAF, NT_OPERATION_MILITARY_FORMATION, {}, 0},
            {NS_LEAF, NT_USE_SCRIPTED_COMMAND, {}, 0}
        }};
        auto& run = source[0].Data.get<RunBehaviorTreeData>();
        run.Initialized = true;
        run.ChildTree = -13;
        w.bind(run.BehaviorTreeDataTag, STRING_DATA, "nested");
        auto& choice = source[1].Data.get<ChooseImprovementData>();
        choice.BuilderType = GameCore::UnitTypes{-1};
        w.bind(choice.ImprovementLocation, MAP_POINT_DATA, {17, 42});
        w.bind(source[2].Data.get<IsNearFalloutData>().Range, INT_DATA, 4);
        w.bind(source[3].Data.get<LuaScriptData>().FunctionName, STRING_DATA, "CivRoyale_SmallSafeZone");
        w.bind(source[4].Data.get<HasInquisitionData>().Unused, INT_DATA, 8);
        w.bind(source[5].Data.get<LaunchInquisitionData>().Units, ID_LIST, {});
        check(source[0].Data.ToStringNodeData(NT_RUNTREE).find("NodeType=5,Share -1:-1,") == 0);
        std::stringstream fields;
        Serialization::OStream out{fields, w.defs, {}};
        for (auto& node : source) out << node;
        Serialization::IStream input{fields, w.defs, {}};
        for (auto& original : source) {
            NodeDefinition copy;
            input >> copy;
            check(copy.NodeType == original.NodeType);
            copy.Data.SyncNodeData(copy.NodeType, w.trees.EditBlackboard());
            const auto before = original.sharedSlots(), after = copy.sharedSlots();
            for (unsigned i = 0; i < before.size(); ++i)
                check(before[i].type == after[i].type && before[i].index == after[i].index);
            if (copy.NodeType == NT_RUNTREE) {
                auto& child = copy.Data.get<RunBehaviorTreeData>();
                check(child.Initialized && child.ChildTree == -13 && *child.BehaviorTreeDataTag.Get() == "nested");
            }
            copy.Data.UninitializeData(copy.NodeType);
        }
        check(fields.peek() == EOF);
    }

    // The three v33 spy payloads share board handles with runtime fields
    // interleaved between consecutive node records.
    NodeDefinition choose{NS_LEAF, NT_SPY_CHOOSE_MISSION, {SpyChooseMissionData{}}, 2};
    NodeDefinition operation{NS_LEAF, NT_SPY_DO_OPERATION, {SpyDoOperationData{}}, 3};
    NodeDefinition travel{NS_LEAF, NT_SPY_MOVE_TO_CITY, {SpyMoveToCityData{}}, 2};
    w.bind(choose.Data.get<SpyChooseMissionData>().SpyOperation, INT_DATA, 7);
    auto& mission = operation.Data.get<SpyDoOperationData>();
    w.bind(mission.MinimumOdds, INT_DATA, 77);
    mission.GainingSources = true;
    auto& trip = travel.Data.get<SpyMoveToCityData>();
    w.bind(trip.GoHome, BOOL_DATA, true);
    trip.ReturnTurn = 123;
    std::stringstream buffer;
    Serialization::OStream writer{buffer, w.defs, {}};
    writer << choose << operation << travel;
    Serialization::IStream reader{buffer, w.defs, {}};
    NodeDefinition a, b, c;
    reader >> a >> b >> c;
    check(buffer.peek() == EOF);
    for (auto* node : {&a, &b, &c}) node->Data.SyncNodeData(node->NodeType, w.trees.EditBlackboard());
    check(*a.Data.get<SpyChooseMissionData>().SpyOperation.Get() == 7);
    const auto& restored = b.Data.get<SpyDoOperationData>();
    check(*restored.MinimumOdds.Get() == 77 && !restored.HasStartedOp && restored.GainingSources);
    check(*c.Data.get<SpyMoveToCityData>().GoHome.Get() && c.Data.get<SpyMoveToCityData>().ReturnTurn == 123);
    for (auto* node : {&a, &b, &c}) node->Data.UninitializeData(node->NodeType);

    auto& tree = w.trees.install(0x30005, "Reload", 2, normal);
    const auto id = tree.GetControlId();
    tree.ChangeOwnerName("Camp");
    tree.SetPresentValue(FixedPointT<8>::FromRaw(-987));
    tree.SetRecruitPriority(high);
    tree.SetAllowRecruiting(false);
    tree.editDefinitions()[0] = {NS_DECORATOR, NT_TURNLIMIT_DECORATOR, {TurnLimitData{}}, 3};
    tree.editDefinitions()[1] = {NS_LEAF, NT_NOTIFY_OWNER, {NotifyOwnerData{}}, 1};
    tree.editDecisions()[0] = {0, 2, 1, 1};
    auto& timer = tree.editDefinitions()[0].Data.get<TurnLimitData>();
    w.bind(timer.TurnLimit, INT_DATA, 1);
    w.bind(timer.TurnLimitIsMinimum, BOOL_DATA, true);
    w.bind(tree.editDefinitions()[1].Data.get<NotifyOwnerData>().ExtraData, INT_DATA, 37);
    auto& trigger = tree.editTrigger();
    trigger.ExpectedBonusValue = -111;
    trigger.UnitList = {0x10003, 0x20003};
    trigger.DiscountRate = -0.875f;
    trigger.Player = &w.player;
    trigger.CollectionIndex.FoundItem = true;
    trigger.CollectionIndex.IteratorIndex = 123;
    tree.editContracts().reserve(2);
    for (unsigned key : {11, 12}) tree.editContracts().emplace_back(w.game).Subscribe(GameCore::PlayerTypes{0}, key);

    std::stringstream bytes;
    Serialization::OStream out{bytes, w.defs, {}};
    out << w.control;
    const auto board = bytes.tellp();
    out << w.trees;
    const auto saved = bytes.str();
    const auto before = w.gameplay.GetCallCount();
    for (int pass = 0; pass < 2; ++pass) {
        std::istringstream input(saved + '!');
        Serialization::IStream in{input, w.defs, {}};
        in >> w.control;
        auto* controller = w.control.Find(id);
        check(input.tellg() == board && controller && !controller->IsValid());
        in >> w.trees;
        auto* loaded = w.trees.FindById(0x30005);
        check(input.get() == '!' && loaded && !w.trees.FindById(5) && loaded->GetControlId() == id);
        check(&loaded->manager() == &w.trees && w.trees.GetOwner() == &w.player);
        check(controller->IsValid() && &controller->GetCallbacks().GetName() == &loaded->GetTreeName());
        check(loaded->GetTreeName() == "Reload" && loaded->ownerName() == "Camp" &&
              loaded->GetPresentValue().raw == -987 && !loaded->CanRecruit() && loaded->GetRecruitPriority() == high);
        check(loaded->GetTrigger().UnitList == std::vector<unsigned>{0x10003, 0x20003} &&
              loaded->GetTrigger().Player == &w.player && loaded->GetTrigger().ExpectedBonusValue == -111 &&
              loaded->GetTrigger().DiscountRate == -0.875f && loaded->GetTrigger().CollectionIndex.IteratorIndex == 123);
        auto& extra = loaded->editDefinitions()[1].Data.get<NotifyOwnerData>().ExtraData;
        check(extra.Get() && *extra.Get() == 37 && w.signals.request_units.GetSubscriptionCount() == 1);
        check(loaded->definitions()[0].NumSharedData == 3 && loaded->decisions()[0].FirstChild == 1 &&
              loaded->decisions()[0].Jump == 2 && loaded->contracts().size() == 2);
        std::ostringstream copy;
        Serialization::OStream rewrite{copy, w.defs, {}};
        rewrite << w.control;
        rewrite << w.trees;
        check(copy.str() == saved);
    }
    GameCore::AI::Control::Handle request;
    request.Subscribe(new GameCore::AI::Control::Contract);
    request->editPlayer() = GameCore::PlayerTypes{0};
    request->editId() = 11;
    request->instance = &w.player;
    w.control.DirectlyAddContract(request.get());
    w.trees.InitializePostLoad();
    w.trees.InitializePostLoad();
    auto* loaded = w.trees.FindById(0x30005);
    check(loaded->contracts()[0].get() == request.get() && !loaded->contracts()[1].get());
    w.control.InitializePostLoad();
    std::vector<std::pair<unsigned, int>> notices;
    auto disconnect = w.signals.behavior_tree_notification.Subscribe([&](unsigned key, int value) {
        notices.emplace_back(key, value);
    });
    w.control.DoTurnActivate(true, w.gameplay);
    w.control.DoTurn(true, w.gameplay);
    check(notices == decltype(notices){{0x30005, 37}} && loaded->GetActionState() == BT_RUNNING);
    disconnect();

    // A second receiver cannot take an already occupied ID.
    std::stringstream duplicate;
    Serialization::OStream occupied{duplicate, w.defs, {}};
    occupied << *loaded;
    BehaviorTree other;
    Serialization::IStream second{duplicate, w.defs, {}};
    bool rejected = false;
    try { second >> other; }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && w.signals.request_units.GetSubscriptionCount() == 1 &&
          &w.control.Find(id)->GetCallbacks().GetName() == &loaded->GetTreeName());

    // A stale full ID must leave the incumbent callback in the reused slot alone.
    std::stringstream single;
    Serialization::OStream record{single, w.defs, {}};
    loaded->editControlId() = id + 0x10000;
    record << *loaded;
    loaded->editControlId() = id;
    BehaviorTree stale;
    Serialization::IStream read{single, w.defs, {}};
    read >> stale;
    check(stale.GetControlId() == id + 0x10000 && !w.control.Find(stale.GetControlId()) &&
          &w.control.Find(id)->GetCallbacks().GetName() == &loaded->GetTreeName());
    stale.Uninitialize();
    check(w.signals.request_units.GetSubscriptionCount() == 1 && w.control.Find(id));
    w.trees.Uninitialize();
    check(!w.signals.request_units.GetSubscriptionCount() && !w.control.Find(id));

    // Truncate immediately after the controller ID. The installed callback
    // and signal must both detach, leaving the original controller intact.
    std::istringstream controlOnly(saved);
    Serialization::IStream restoreControl{controlOnly, w.defs, {}};
    restoreControl >> w.control;
    std::istringstream truncated(duplicate.str().substr(0, 16));
    Serialization::IStream incomplete{truncated, w.defs, {}};
    rejected = false;
    try { incomplete >> other; }
    catch (const std::runtime_error&) { rejected = true; }
    check(rejected && !w.signals.request_units.GetSubscriptionCount() && w.control.Find(id) && !w.control.Find(id)->IsValid());
    check(w.gameplay.GetCallCount() == before && w.gameplay.GetSeed() == 321);
}

void Turns(World& w) {
    auto& m = w.trees;
    w.control.listeners.clear();
    w.control.update.clear();
    w.control.finish.clear();
    w.control.InitializePostLoad();
    w.control.InitializePostLoad();
    check(w.control.listeners.size() == 1 && w.control.update.size() == 1 && w.control.finish.size() == 1);
    check(m.GetOwner() == &w.player && &m.GetBlackboard() == &m.EditBlackboard());
    auto& last = m.install(7, "Notify", 1, normal);
    auto& first = m.install(65538, "Timed", 2, normal);
    first.editDefinitions()[0] = {NS_DECORATOR, NT_TURNLIMIT_DECORATOR, {TurnLimitData{}}};
    first.editDecisions()[0] = {0, 2, 1, 1};
    auto& timer = first.editDefinitions()[0].Data.get<TurnLimitData>();
    w.bind(timer.TurnLimit, INT_DATA, 1);
    w.bind(timer.TurnLimitIsMinimum, BOOL_DATA, true);
    first.editDefinitions()[1] = last.editDefinitions()[0] = {NS_LEAF, NT_NOTIFY_OWNER, {NotifyOwnerData{}}};
    w.bind(first.editDefinitions()[1].Data.get<NotifyOwnerData>().ExtraData, INT_DATA, 9);
    first.MakeTemporary();
    check(!m.FindById(2) && std::as_const(m).FindById(65538) == &first);
    std::vector<std::pair<unsigned, int>> notices;
    auto disconnect = w.signals.behavior_tree_notification.Subscribe([&](unsigned id, int extra) {
        notices.emplace_back(id, extra);
    });
    w.control.DoTurnActivate(true, w.gameplay);
    w.control.DoTurn(true, w.gameplay);
    check(notices == decltype(notices){{65538, 9}, {7, 0}} && first.GetActionState() == BT_RUNNING);
    m.DoTurnActivate(normal, false);
    check(m.DoTurn(normal) && notices.size() == 2);
    m.DoTurnEnd(normal);
    check(notices.size() == 2 && m.FindById(65538) == &first);
    w.processor.turn += 2;
    m.DoTurnActivate(normal, true);
    check(m.DoTurn(normal) && notices.size() == 4 && !m.FindById(65538));
    check(w.signals.request_units.GetSubscriptionCount() == 1);
    m.RemoveTree(7);
    check(m.DoTurn(high) && m.FindById(7));
    check(m.DoTurn(normal) && !m.FindById(7) && w.control.controllers.empty());
    m.install(65543, "Reused", 0, normal);
    check(!m.FindById(7));
    m.DestroyTree(65543, UINT32_MAX);
    m.Uninitialize();
    check(w.control.update.front()(2) && !w.signals.request_units.GetSubscriptionCount());
    disconnect();
    check(w.gameplay.GetCallCount() == 0 && w.gameplay.GetSeed() == 321);
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 3 && std::string_view(argv[1]) == "--captured-tree") {
        capturedTree(argv[2]);
        return 0;
    }
    JobDispatch();
    auto world = std::make_unique<World>();
    TreeArchive(*std::make_unique<World>());
    ArchiveLifetime(*std::make_unique<World>());
    PostLoad(*std::make_unique<World>());
    TreeRestore(*std::make_unique<World>());
    Creation(*std::make_unique<World>());
    AvailableUnits(*std::make_unique<World>());
    NavalEscortAndSpyEvaluators(*std::make_unique<World>());
    Trigger();
    MilitaryLifecycle(*std::make_unique<World>());
    Operations(*std::make_unique<World>());
    Control(*world);
    Nodes(*world);
    Execution(*world);
    Turns(*world);
    CampAttack(*std::make_unique<World>());
    RaidCity(*std::make_unique<World>());
    Recruitment(*std::make_unique<World>(), false);
    Recruitment(*std::make_unique<World>(), true);
}
