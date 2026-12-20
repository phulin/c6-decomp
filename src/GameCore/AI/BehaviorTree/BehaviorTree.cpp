#include "GameCore/AI/BehaviorTree/ArcheologistDigNode.hpp"
#include "GameCore/AI/BehaviorTree/ArchaeologistDonateNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildMilitaryImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationDiplomacy.hpp"
#include "GameCore/AI/BehaviorTree/LaunchInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationMakeFormation.hpp"
#include "GameCore/AI/BehaviorTree/UseScriptedCommand.hpp"
#include "GameCore/AI/BehaviorTree/SettleActionNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/LaunchNukesNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationNavalEscort.hpp"
#include "GameCore/AI/BehaviorTree/SpyDoOperationNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyMoveToCityNode.hpp"
#include "GameCore/AI/BehaviorTree/UseGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseCityForBuildingNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseRailroadTarget.hpp"
#include "GameCore/AI/BehaviorTree/HasValidTargetNode.hpp"
#include "GameCore/AI/BehaviorTree/HasGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/HasInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/IsNearFalloutNode.hpp"
#include "GameCore/AI/BehaviorTree/LuaScriptNode.hpp"
#include "GameCore/AI/BehaviorTree/RunBehaviorTreeNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyChooseMissionNode.hpp"
#include "GameCore/AI/BehaviorTree/WillUseNukesNode.hpp"
#include "Serialization/BehaviorTreeStream.hpp"
#include "Serialization/RecycledStream.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/AddGoalTechNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildProductionNode.hpp"
#include "GameCore/AI/BehaviorTree/CheckPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/ClearPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/CancelContractNode.hpp"
#include "GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"
#include "GameCore/AI/BehaviorTree/ReservePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarNode.hpp"
#include "GameCore/AI/BehaviorTree/LockUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NavalPatrolNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalPillageNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"
#include "GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/BehaviorTree/ConcurrentNode.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerNode.hpp"
#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/PriorityNode.hpp"
#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NotNode.hpp"
#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"

namespace GameCore::AI::BehaviorTree {
using enum ACTION_STATE;

const BehaviorTree::Functions& BehaviorTree::lookup(NODE_TYPE type) {
    static const Functions missing{.next = DefaultNextIndexFunction};
    const auto slot = static_cast<unsigned>(type);
    return slot < functions.size() ? functions[slot] : missing;
}

// Linux XP2 RVA 0x1fcce50
void BehaviorTree::AssignTrigger(const GameCore::AI::GameModifierAnalysis & trigger) {
    if (&trigger != &m_trigger.m_value) m_trigger.edit() = trigger;
}

// Linux XP2 RVA 0x1fcce60
unsigned BehaviorTree::GetControlId() const {
    return m_parent ? m_parent->GetControlId() : m_controlId.m_value;
}

// Linux XP2 RVA 0x1fe4830
unsigned BehaviorTree::GetTreeId() const {
    return m_parent ? m_parent->GetTreeId() : m_treeId.m_value;
}

// Linux XP2 RVA 0x1fe4d20
void BehaviorTree::ChangeOwnerName(const String::Basic& name) {
    if (&name != &m_ownerName.m_value) m_ownerName.edit() = name;
}

// Linux XP2 RVA 0x1fe4d30
void BehaviorTree::SetPresentValue(FixedPointT<8> value) {
    m_presentValue.edit() = value;
}

// Linux XP2 RVA 0x1fe4d40
void BehaviorTree::SetRecruitPriority(Control::ControlPriority priority) {
    m_recruitPriority.edit() = priority;
}

// Linux XP2 RVA 0x1fe5970
const GameCore::AI::GameModifierAnalysis & BehaviorTree::GetTrigger() const {
    return m_trigger.m_value;
}

// Linux XP2 RVA 0x1fe5980
void BehaviorTree::MarkForDestroy() {
    m_markForDestroy.edit() = true;
}

// Linux XP2 RVA 0x214eeb0
Control::ControlPriority BehaviorTree::GetRecruitPriority() const {
    return m_recruitPriority.m_value == Control::ControlPriority{-1} ? GetRequestPriority() : m_recruitPriority.m_value;
}

// Linux XP2 RVA 0x214f930
Control::ControlPriority BehaviorTree::GetRequestPriority() const {
    return m_parent ? m_parent->GetRequestPriority() : m_requestPriority.m_value;
}

// Linux XP2 RVA 0x2167520
bool BehaviorTree::CanRecruit() const {
    return m_allowRecruiting.m_value;
}

// Linux XP2 RVA 0x26b38d0
void BehaviorTree::Write(Serialization::OStream& stream) const {
    using Simulation::MessageStream::Write;
    using Simulation::MessageStream::WriteString;
    auto& out = stream.bytes;
    if (!m_treeManager || !manager().GetOwner()) throw std::invalid_argument("unbound XP2 tree");
    Write(out, 5u);
    Write(out, m_numNodes.m_value);
    Simulation::Initialization::WritePlayerID(out, manager().GetOwner()->GetID());
    Write(out, m_controlId.m_value);
    Write(out, m_isActive.m_value);
    Write(out, m_isTemporary.m_value);
    Write(out, m_markForDestroy.m_value);
    Write(out, m_allowRecruiting.m_value);
    Write(out, m_actionsTaken.m_value);
    for (const auto* name : {&m_name.m_value, &m_ownerName.m_value})
        WriteString(out, {name->c_str(), name->GetLength()});
    Write(out, m_requestPriority.m_value);
    Write(out, m_recruitPriority.m_value);
    Write(out, m_treeId.m_value);
    Write(out, m_operationId.m_value);
    Write(out, m_presentValue.m_value.raw);
    stream << m_trigger.m_value;
    auto list = [&](const auto& values) {
        if (values.size() > UINT32_MAX) throw std::length_error("oversized XP2 tree vector");
        Write(out, unsigned(values.size()));
        for (const auto& value : values) stream << value;
    };
    list(m_actionStates.m_value);
    list(m_decisionStates.m_value);
    list(m_definitions.m_value);
    list(m_managedContracts.m_value);
}

// Linux XP2 RVA 0x26b3a60
void BehaviorTree::Read(Serialization::IStream& stream) {
    using Simulation::MessageStream::Read;
    using Simulation::RecycledStream::word;
    Uninitialize();
    auto& in = stream.bytes;
    if (word(in) != 5) throw std::invalid_argument("unsupported XP2 tree version");
    const auto count = word(in);
    // Bound the eager allocation made by Initialize before the first node.
    if (count > (16u << 20) / sizeof(NodeDefinition)) throw std::length_error("oversized XP2 tree");
    PlayerTypes player;
    Read(in, player);
    if (unsigned(player) >= 64) throw std::invalid_argument("invalid XP2 tree player");
    auto& owner = Context::Globals::GetPlayer(player);
    if (!owner.game || !owner.ai_control || !owner.behavior_trees || !owner.player_signals ||
        owner.behavior_trees->GetOwner() != &owner)
        throw std::invalid_argument("unbound XP2 tree player");
    // XP2 publishes its callback before reading the node payload. If the
    // record ends early, detach it without destroying the saved controller.
    struct PendingRead {
        BehaviorTree* tree;
        Control::Instance* controller = nullptr;
        ~PendingRead() {
            if (!tree) return;
            if (controller) controller->callbacks = nullptr;
            tree->Uninitialize();
        }
    } pending{this};
    Initialize(count, owner.GetBehaviorTreeManager(), false);
    Read(in, m_controlId.edit());
    if (m_controlId.m_value != UINT32_MAX) {
        if (auto* controller = owner.GetAiControlManager().Find(m_controlId.m_value)) {
            if (controller->IsValid()) throw std::invalid_argument("occupied XP2 tree controller");
            pending.controller = controller;
            controller->Initialize(m_controlId.m_value, &m_callbacks);
        }
    }
    Read(in, m_isActive.edit());
    Read(in, m_isTemporary.edit());
    Read(in, m_markForDestroy.edit());
    Read(in, m_allowRecruiting.edit());
    Read(in, m_actionsTaken.edit());
    for (auto* name : {&m_name, &m_ownerName}) {
        std::string text;
        Simulation::MessageStream::ReadString(in, text);
        name->edit().Assign(text.data(), text.size());
    }
    Read(in, m_requestPriority.edit());
    Read(in, m_recruitPriority.edit());
    Read(in, m_treeId.edit());
    Read(in, m_operationId.edit());
    InitializeTreeId(m_treeId.m_value);
    Read(in, m_presentValue.edit().raw);
    stream >> m_trigger.edit();
    auto nodes = [&](auto& values) {
        if (word(in) != count) throw std::invalid_argument("inconsistent XP2 tree node count");
        for (auto& value : values) stream >> value;
    };
    nodes(m_actionStates.edit());
    nodes(m_decisionStates.edit());
    nodes(m_definitions.edit());
    SyncDefsToBlackboard();
    auto& handles = m_managedContracts.edit();
    const auto countHandles = word(in);
    if (countHandles > (16u << 20) / sizeof(Control::Handle)) throw std::length_error("oversized XP2 tree handle list");
    // A Handle copy subscribes immediately. Construct the entire array in
    // place so pending player/ID pairs survive until InitializePostLoad.
    handles.reserve(countHandles);
    for (unsigned i = 0; i < countHandles; ++i) {
        handles.emplace_back(*owner.game);
        stream >> handles.back();
    }
    pending.tree = nullptr;
}

bool BehaviorTree::s_UpdateFunctionsInitialized = false;

// Linux XP2 RVA 0x26b3d60
BehaviorTree::BehaviorTree()
    : m_syncArchive(*this, "BehaviorTree", Simulation::Components::CurrentArchiveSync()) {
    if (!s_UpdateFunctionsInitialized) InitializeUpdateFunctions();
    m_syncArchive.variables[1].onDeltaDesync = &BehaviorTree::SynchronizeDefinitions;
    m_syncArchive.loadFields = [](void* owner, Serialization::IStream& stream) {
        // The host supplies registered fields in archive order, without the
        // outer version and player of BehaviorTree::Read.
        using Simulation::MessageStream::Read;
        using Simulation::RecycledStream::word;
        auto& t = *static_cast<BehaviorTree*>(owner);
        auto& in = stream.bytes;
        const auto count = word(in);
        if (count > (16u << 20) / sizeof(NodeDefinition)) throw std::length_error("oversized tree archive");
        t.m_numNodes.m_value = count;
        auto nodes = [&](auto& values) {
            if (word(in) != count) throw std::invalid_argument("inconsistent tree archive count");
            values.resize(count);
            for (auto& value : values) stream >> value;
        };
        nodes(t.m_definitions.m_value);
        nodes(t.m_decisionStates.m_value);
        nodes(t.m_actionStates.m_value);
        Read(in, t.m_isActive.m_value);
        Read(in, t.m_isTemporary.m_value);
        Read(in, t.m_markForDestroy.m_value);
        Read(in, t.m_allowRecruiting.m_value);
        Read(in, t.m_actionsTaken.m_value);
        Read(in, t.m_controlId.m_value);
        Read(in, t.m_treeId.m_value);
        Read(in, t.m_requestPriority.m_value);
        Read(in, t.m_recruitPriority.m_value);
        Read(in, t.m_presentValue.m_value.raw);
        for (auto* name : {&t.m_ownerName, &t.m_name}) {
            std::string text;
            Simulation::MessageStream::ReadString(in, text);
            name->m_value.Assign(text.data(), text.size());
        }
        stream >> t.m_trigger.m_value;
        Read(in, t.m_operationId.m_value);
        const auto size = word(in);
        if (size > (16u << 20) / sizeof(Control::Handle)) throw std::length_error("oversized tree contracts");
        auto& contracts = t.m_managedContracts.m_value;
        contracts.clear();
        contracts.reserve(size);
        const Player::ComponentID id{t.GetAutoArchive().GetID()};
        auto& player = Context::Globals::GetPlayer(id.GetPlayer());
        for (unsigned i = 0; i < size; ++i) {
            contracts.emplace_back(*player.game);
            stream >> contracts.back();
        }
    };
}

// Linux XP2 RVA 0x26b4600
void BehaviorTree::InitializeUpdateFunctions() {
    using enum NODE_TYPE;
    s_UpdateFunctionsInitialized = true;
    functions.fill({});
    for (auto& entry : functions) entry.next = DefaultNextIndexFunction;
    const auto slot = [](NODE_TYPE type) -> Functions& { return functions[static_cast<unsigned>(type)]; };
    slot(NT_CONTRACT_DECORATOR).decorator = ContractManagerDecorator::Update;
    slot(NT_CONTRACT_DECORATOR).next = ContractManagerDecorator::Next;
    slot(NT_CONTRACT_DECORATOR).parent = [](ACTION_STATE& current, ACTION_STATE child, unsigned index,
                                             NodeData& data, DecisionState& decision, const Manager&) {
        return ContractManagerDecorator::ParentUpdate(current, child, index, data, decision);
    };
    slot(NT_OPERATION_ATTACK).leaf = OperationAttackTarget::Update;
    slot(NT_OPERATION_ATTACK).execute = OperationAttackTarget::Execute;
    slot(NT_CITY_CAN_ALPHA).decision = CanAlphaStrikeCityNode::Update;
    slot(NT_OPERATION_GARRISON_CITY).leaf = OperationGarrisonCityNode::Update;
    slot(NT_OPERATION_GARRISON_CITY).execute = OperationGarrisonCityNode::Execute;
    slot(NT_CITY_THREATENED).decision = IsCityThreatenedNode::Update;
    slot(NT_DECODE_TRIGGER).decision = DecodeTriggerNode::Update;
    slot(NT_CONCURRENT).selector = ConcurrentNode::Update;
    slot(NT_PRIORITY).selector = PriorityNode::Update;
    slot(NT_SEQUENCE).selector = SequenceNode::Update;
    slot(NT_DIFFICULTY_DECORATOR).decorator = DifficultyDecorator::Update;
    slot(NT_NOT).decorator = NotNode::Update;
    slot(NT_INTERVAL_DECORATOR).decorator = IntervalDecorator::Update;
    slot(NT_TURNLIMIT_DECORATOR).decorator = TurnLimitDecorator::Update;
    slot(NT_CONCURRENT).parent = ConcurrentNode::ParentUpdate;
    slot(NT_PRIORITY).parent = PriorityNode::ParentUpdate;
    slot(NT_SEQUENCE).parent = SequenceNode::ParentUpdate;
    slot(NT_DIFFICULTY_DECORATOR).parent = DifficultyDecorator::ParentUpdate;
    slot(NT_NOT).parent = NotNode::ParentUpdate;
    slot(NT_INTERVAL_DECORATOR).parent = IntervalDecorator::ParentUpdate;
    slot(NT_TURNLIMIT_DECORATOR).parent = TurnLimitDecorator::ParentUpdate;
    slot(NT_MAKE_FORMATION).leaf = MakeFormationNode::Update;
    slot(NT_MAKE_FORMATION).execute = MakeFormationNode::Execute;
    slot(NT_PROTECT_UNIT).leaf = ProtectUnitNode::Update;
    slot(NT_PROTECT_UNIT).execute = ProtectUnitNode::Execute;
    slot(NT_OPERATION_PILLAGE).leaf = OperationPillageCityNode::Update;
    slot(NT_OPERATION_PILLAGE).execute = OperationPillageCityNode::Execute;
    slot(NT_OPERATION_PROTECT).leaf = OperationProtectUnits::Update;
    slot(NT_OPERATION_PROTECT).execute = OperationProtectUnits::Execute;
    slot(NT_OPERATION_MOVE).leaf = OperationMoveNode::Update;
    slot(NT_OPERATION_MOVE_ATTACK).leaf = OperationAttackUnits::Update;
    slot(NT_OPERATION_CITY_ATTACK).leaf = OperationAttackCityNode::Update;
    slot(NT_OPERATION_SIEGE_CITY).leaf = OperationSiegeCityNode::Update;
    slot(NT_OPERATION_MOVE).execute = OperationMoveNode::Execute;
    slot(NT_OPERATION_MOVE_ATTACK).execute = OperationAttackUnits::Execute;
    slot(NT_OPERATION_CITY_ATTACK).execute = OperationAttackCityNode::Execute;
    slot(NT_OPERATION_SIEGE_CITY).execute = OperationSiegeCityNode::Execute;
    slot(NT_NAVAL_CHOOSE_TARGET).decorator = NavalChooseTargetDecorator::Update;
    slot(NT_NAVAL_CHOOSE_TARGET).next = NavalChooseTargetDecorator::Next;
    slot(NT_NAVAL_CHOOSE_TARGET).parent = [](ACTION_STATE& current, ACTION_STATE child, unsigned index,
                                            NodeData& data, DecisionState& decision, const Manager&) {
        return NavalChooseTargetDecorator::ParentUpdate(current, child, index, data, decision);
    };
    slot(NT_NAVAL_PILLAGE).leaf = NavalPillageNode::Update;
    slot(NT_NAVAL_PILLAGE).execute = NavalPillageNode::Execute;
    slot(NT_NAVAL_PATROL).leaf = NavalPatrolNode::Update;
    slot(NT_NAVAL_PATROL).execute = NavalPatrolNode::Execute;
    slot(NT_MOVEUNIT).leaf = MoveUnitNode::Update;
    slot(NT_MOVEUNIT).execute = MoveUnitNode::Execute;
    slot(NT_UPGRADE_UNITS).leaf = UpgradeUnitsNode::Update;
    slot(NT_UPGRADE_UNITS).execute = UpgradeUnitsNode::Execute;
    slot(NT_OPERATION_IS_READY).decision = OperationIsReadyNode::Update;
    slot(NT_OPERATION_IS_READY).execute = OperationIsReadyNode::Execute;
    slot(NT_OPERATION_CHANGE_TARGET).leaf = OperationChangeTarget::Update;
    slot(NT_OPERATION_CHANGE_TARGET).execute = OperationChangeTarget::Execute;
    slot(NT_BUILD_FROM_CITY).leaf = BuildFromCityNode::Update;
    slot(NT_BUILD_FROM_CITY).execute = BuildFromCityNode::Execute;
    slot(NT_NOTIFY_OWNER).leaf = NotifyOwnerNode::Update;
    slot(NT_BARBARIAN_SPAWN).leaf = BarbarianSpawnRateNode::Update;
    slot(NT_FIND_TARGETS).decision = FindTargetsNode::Update;
    slot(NT_FINDUNIT).decision = FindAvailableUnitNode::Update;
    slot(NT_PURCHASE_PLOT).leaf = PurchasePlotNode::Update;
    slot(NT_PURCHASE_PLOT).execute = PurchasePlotNode::Execute;
    slot(NT_CANCEL_CONTRACT).decision = CancelContractNode::Update;
    slot(NT_CANCEL_CONTRACT).execute = CancelContractNode::Execute;
    slot(NT_PLAYER_ABILITY_DECORATOR).decorator = HasPlayerAbilityDecorator::Update;
    // The Next table at 0x26b545a..0x26b54ca leaves this decorator on the default.
    slot(NT_PLAYER_ABILITY_DECORATOR).parent = [](ACTION_STATE& current, ACTION_STATE child, unsigned index,
                                                  NodeData& data, DecisionState& decision, const Manager&) {
        return HasPlayerAbilityDecorator::ParentUpdate(current, child, index, data, decision);
    };
    slot(NT_ADDGOALTECH).leaf = AddGoalTechNode::Update;
    slot(NT_ADDGOALTECH).execute = AddGoalTechNode::Execute;
    slot(NT_BUILDIMPROVEMENT).leaf = BuildImprovementNode::Update;
    slot(NT_BUILDIMPROVEMENT).execute = BuildImprovementNode::Execute;
    slot(NT_BUILDPRODUCTION).leaf = BuildProductionNode::Update;
    slot(NT_BUILDPRODUCTION).execute = BuildProductionNode::Execute;
    slot(NT_CHECK_PLOT).decision = CheckPlotNode::Update;
    slot(NT_CITY_ATTACK_UNITS).leaf = CityAttackUnitsNode::Update;
    slot(NT_CITY_ATTACK_UNITS).execute = CityAttackUnitsNode::Execute;
    slot(NT_CLEAR_PLOT).leaf = ClearPlotNode::Update;
    slot(NT_CLEAR_PLOT).execute = ClearPlotNode::Execute;
    slot(NT_RESERVE_PLOT).decision = ReservePlotNode::Update;
    slot(NT_IS_AT_WAR).decision = IsAtWarNode::Update;
    slot(NT_LOCK_UNITS).decision = LockUnitsNode::Update;
    slot(NT_RECRUIT_UNITS).decision = RecruitUnitsNode::Update;
    slot(NT_RECRUIT_UNITS).execute = RecruitUnitsNode::Execute;
    slot(NT_BARBARIAN_RECRUIT).decision = BarbarianRecruitNode::Update;
    slot(NT_BARBARIAN_SPAWN).execute = BarbarianSpawnRateNode::Execute;
    slot(NT_BARBARIAN_RAID).decision = BarbarianRaidingScoreNode::Update;
    slot(NT_NOTIFY_OWNER).execute = NotifyOwnerNode::Execute;
    slot(NT_DIFFICULTY_DECORATOR).next = DifficultyDecorator::Next;
    slot(NT_INTERVAL_DECORATOR).next = IntervalDecorator::Next;
    slot(NT_SEQUENCE).next = SequenceNode::Next;
    slot(NT_ARCHAEOLOGIST_DIG).leaf = ArcheologistDigNode::Update;
    slot(NT_ARCHAEOLOGIST_DONATE).leaf = ArchaeologistDonateNode::Update;
    slot(NT_BUILDMILITARYIMPROVEMENT).leaf = BuildMilitaryImprovementNode::Update;
    slot(NT_DIPLOMACY).leaf = OperationDiplomacy::Update;
    slot(NT_LAUNCH_INQUISITION).leaf = LaunchInquisitionNode::Update;
    slot(NT_OPERATION_MILITARY_FORMATION).leaf = OperationMakeFormation::Update;
    slot(NT_USE_SCRIPTED_COMMAND).leaf = UseScriptedCommand::Update;
    slot(NT_SETTLE_ACTION).leaf = SettleActionNode::Update;
    slot(NT_OPERATION_AIR_ATTACK).leaf = OperationAirstrikeCityNode::Update;
    slot(NT_OPERATION_LAUNCH_NUKES).leaf = LaunchNukesNode::Update;
    slot(NT_OPERATION_NAVAL_ESCORT).leaf = OperationNavalEscort::Update;
    slot(NT_SPY_DO_OPERATION).leaf = SpyDoOperationNode::Update;
    slot(NT_SPY_MOVE_TO_CITY).leaf = SpyMoveToCityNode::Update;
    slot(NT_USE_GREAT_PERSON).leaf = UseGreatPersonNode::Update;
    slot(NT_CHOOSE_CITY).decision = ChooseCityForBuildingNode::Update;
    slot(NT_CHOOSE_IMPROVEMENT).decision = ChooseImprovementNode::Update;
    slot(NT_CITY_BUILD_RAILROAD).decision = ChooseRailroadTarget::Update;
    slot(NT_HAS_VALID_TARGET).decision = HasValidTargetNode::Update;
    slot(NT_HAS_GREAT_PERSON).decision = HasGreatPersonNode::Update;
    slot(NT_HAS_INQUISITION).decision = HasInquisitionNode::Update;
    slot(NT_IS_NEAR_FALLOUT).decision = IsNearFalloutNode::Update;
    slot(NT_LUA_SCRIPT).decision = LuaScriptNode::Update;
    slot(NT_RUNTREE).decision = RunBehaviorTreeNode::Update;
    slot(NT_SPY_CHOOSE_MISSION).decision = SpyChooseMissionNode::Update;
    slot(NT_WILL_USE_NUKES).decision = WillUseNukesNode::Update;
    slot(NT_ARCHAEOLOGIST_DIG).execute = ArcheologistDigNode::Execute;
    slot(NT_ARCHAEOLOGIST_DONATE).execute = ArchaeologistDonateNode::Execute;
    slot(NT_BUILDMILITARYIMPROVEMENT).execute = BuildMilitaryImprovementNode::Execute;
    slot(NT_DIPLOMACY).execute = OperationDiplomacy::Execute;
    slot(NT_LAUNCH_INQUISITION).execute = LaunchInquisitionNode::Execute;
    slot(NT_OPERATION_MILITARY_FORMATION).execute = OperationMakeFormation::Execute;
    slot(NT_USE_SCRIPTED_COMMAND).execute = UseScriptedCommand::Execute;
    slot(NT_SETTLE_ACTION).execute = SettleActionNode::Execute;
    slot(NT_OPERATION_AIR_ATTACK).execute = OperationAirstrikeCityNode::Execute;
    slot(NT_OPERATION_LAUNCH_NUKES).execute = LaunchNukesNode::Execute;
    slot(NT_OPERATION_NAVAL_ESCORT).execute = OperationNavalEscort::Execute;
    slot(NT_SPY_DO_OPERATION).execute = SpyDoOperationNode::Execute;
    slot(NT_SPY_MOVE_TO_CITY).execute = SpyMoveToCityNode::Execute;
    slot(NT_USE_GREAT_PERSON).execute = UseGreatPersonNode::Execute;
}

// Linux XP2 RVA 0x26b5c20
void BehaviorTree::SynchronizeDefinitions(::FAutoVariableBase * nodeDefs) {
    auto& archive = static_cast<FAutoArchive::DeltaVariable*>(nodeDefs)->archive;
    const auto bits = archive.GetID();
    const Player::ComponentID id{bits};
    auto* manager = static_cast<BehaviorTree*>(archive.owner)->m_treeManager;
    auto* owner = manager ? manager->GetOwner() : nullptr;
    if (!owner || !owner->game) throw std::logic_error("unbound behavior tree archive");
    auto* player = owner->game->GetPlayerManager().GetPlayer(int(id.GetPlayer()));
    if (player && player->behavior_trees) {
        if (auto* tree = player->GetBehaviorTreeManager().FindById(id.GetID()))
            tree->SyncDefsToBlackboard();
    }
}

// Linux XP2 RVA 0x26b5c90
BehaviorTree::~BehaviorTree() {
    Uninitialize();
}

// Linux XP2 RVA 0x26b5ea0
void BehaviorTree::Uninitialize() {
    auto& contracts = m_managedContracts.edit();
    for (auto& contract : contracts) {
        if (contract.get() && contract->GetOwner() == GetControlId()) {
            contract->CancelContract();
            contract.Release();
        }
    }
    contracts.clear();
    if (m_treeManager && manager().GetOwner()) {
        auto& owner = *manager().GetOwner();
        auto& control = owner.GetAiControlManager();
        if (m_controlId.m_value != UINT32_MAX) {
            auto* controller = control.Find(m_controlId.m_value);
            if (controller && controller->IsValid() && &controller->GetCallbacks() == &m_callbacks)
                control.DestroyController(m_controlId.m_value);
        }
        owner.GetSignals().request_units.Unsubscribe(m_onRequestUnitHandle);
    }
    for (auto& def : m_definitions.edit()) def.Data.UninitializeData(def.NodeType);
    if (triggerPlot) {
        m_trigger.edit().Plot = nullptr;
        triggerPlot.reset();
    }
    m_definitions.edit().clear();
    m_decisionStates.edit().clear();
    m_actionStates.edit().clear();
    m_numNodes.edit() = 0;
    m_parent = nullptr;
    m_isActive.edit() = false;
    m_isTemporary.edit() = false;
    m_markForDestroy.edit() = false;
    m_allowRecruiting.edit() = true;
    m_actionsTaken.edit() = false;
    m_controlId.edit() = UINT32_MAX;
    m_treeId.edit() = UINT32_MAX;
    m_requestPriority.edit() = Control::ControlPriority{-1};
    m_recruitPriority.edit() = Control::ControlPriority{-1};
    m_ownerName.edit().Empty();
    m_name.edit().Empty();
    m_treeManager = nullptr;
    // EditOperation returns null after the manager pointer is cleared.
}

// Linux XP2 RVA 0x26b61d0
void BehaviorTree::Initialize(unsigned int numNodes, Manager & manager, bool isPrototype) {
    m_numNodes.edit() = numNodes;
    m_definitions.edit().assign(numNodes, {});
    m_decisionStates.edit().assign(numNodes, {});
    m_actionStates.edit().resize(numNodes);
    m_treeManager = &manager;
    if (!isPrototype) InitializeSignals();
}

// Linux XP2 RVA 0x26b6300
void BehaviorTree::InitializeSignals() {
    m_onRequestUnitHandle = manager().GetOwner()->GetSignals().request_units.Subscribe(
        std::bind_front(&BehaviorTree::ReleaseUnits, this));
}

// Linux XP2 RVA 0x26b63a0
void BehaviorTree::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x26b63f0
void BehaviorTree::InitializeTreeId(unsigned index) {
    m_treeId.edit() = index;
    const Player::ComponentID id{GameCore::PlayerTypes(manager().GetOwner()->id), index, Player::ComponentID::AI_BEHAVIORTREE};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(5);
    m_syncArchive.debug_full_payload_delta_union = true;
}

// Linux XP2 RVA 0x26b6480
GameCore::AI::Operation::Operation * BehaviorTree::EditOperation() {
    if (!m_treeManager) return nullptr;
    return manager().GetOwner()->GetMilitaryAI().EditOperation(m_operationId.m_value);
}

// Linux XP2 RVA 0x26b64b0
void BehaviorTree::AddToAiControl(GameCore::Player::Instance & player, Control::ControlPriority priority) {
    if (auto* controller = player.GetAiControlManager().CreateController(&m_callbacks)) {
        controller->SetRunPriority(priority);
        m_controlId.edit() = controller->GetID();
    }
    m_requestPriority.edit() = priority;
}

// Linux XP2 RVA 0x26b6520
void BehaviorTree::Reset(Control::ControlPriority priority, bool firstActivation) {
    if (m_requestPriority.m_value != priority) return;
    std::ranges::fill(m_actionStates.edit(), BT_READY);
    m_isActive.edit() = false;
    if (m_treeManager) EditBlackboard().CleanJobs(manager().currentTurn());
    auto& contracts = m_managedContracts.edit();
    for (auto& contract : contracts)
        if (contract == nullptr || contract->GetProgress() == Simulation::AICities::Progress::CP_INVALID)
            contract.Release();
    const auto tail = std::remove(contracts.begin(), contracts.end(), nullptr);
    while (contracts.end() != tail) contracts.erase(contracts.end() - 1);
    m_actionsTaken.edit() = false;
}

// Linux XP2 RVA 0x26b66b0
bool BehaviorTree::Update(Control::ControlPriority priority) {
    if (!m_numNodes.m_value || !m_treeManager || m_requestPriority.m_value != priority || m_markForDestroy.m_value) return true;
    const auto& owner = *manager().GetOwner();
    if (m_actionStates.m_value[0] != BT_READY && m_actionStates.m_value[0] != BT_DEFERRED) return true;
    for (unsigned i = 0; i < m_numNodes.m_value; i = Next(i)) {
        auto& definition = m_definitions.edit()[i];
        auto& decision = m_decisionStates.edit()[i];
        m_actionStates.edit()[i] = UpdateNode(i, owner, definition, decision);
        if (m_actionStates.m_value[i] == BT_ERROR) m_actionStates.edit()[0] = BT_ERROR;
    }
    const auto result = m_actionStates.m_value[0];
    if (result != BT_READY && result != BT_ERROR && result != BT_DEFERRED) {
        DoGameCoreActions(priority);
        m_actionsTaken.edit() = true;
    }
    return result != BT_DEFERRED;
}

// Linux XP2 RVA 0x26b6890
ACTION_STATE BehaviorTree::UpdateNode(unsigned int index, const GameCore::Player::Instance & owner, NodeDefinition & definition, DecisionState & decision) {
    using enum NODE_SHAPE;
    const auto parent = m_decisionStates.m_value[index].Parent;
    const bool deferred = parent != index && m_actionStates.m_value.at(parent) == BT_DEFERRED;
    const auto& f = lookup(definition.NodeType);
    ACTION_STATE result;
    switch (definition.NodeShape) {
    case NS_PARENT:
        if (!f.selector) return BT_ERROR;
        result = f.selector(decision, definition.Data);
        break;
    case NS_LEAF:
        if (!f.leaf) return BT_ERROR;
        result = f.leaf(definition.Data, owner, *this);
        break;
    case NS_DECISION:
    case NS_SUBTREE:
        if (!f.decision) return BT_ERROR;
        result = f.decision(definition.Data, m_actionStates.m_value[index], deferred, owner, *this);
        break;
    case NS_DECORATOR:
        if (!f.decorator) return BT_ERROR;
        result = f.decorator(decision, definition.Data, owner, *this);
        break;
    default: return BT_ERROR;
    }
    return deferred ? BT_DEFERRED : result;
}

// Linux XP2 RVA 0x26b6a20
unsigned int BehaviorTree::Next(unsigned int index) {
    const auto next = lookup(m_definitions.m_value[index].NodeType).next(index, m_decisionStates.edit()[index]);
    return std::max(next, ParentUpdate(index));
}

// Linux XP2 RVA 0x26b6a90
void BehaviorTree::DoGameCoreActions(Control::ControlPriority priority) {
    if (m_requestPriority.m_value != priority || m_actionsTaken.m_value) return;
    for (unsigned i = 0; i < m_numNodes.m_value; ++i) {
        const auto& def = m_definitions.m_value[i];
        const auto execute = lookup(def.NodeType).execute;
        if (execute && (m_actionStates.m_value[i] == BT_SUCCESS || m_actionStates.m_value[i] == BT_RUNNING))
            execute(m_definitions.edit()[i].Data, *this, manager(), *manager().GetOwner());
    }
    if (!m_markForDestroy.m_value && (!m_isTemporary.m_value || GetActionState() == BT_RUNNING || GetActionState() == BT_READY))
        ReleaseUnusedUnits();
    m_actionsTaken.edit() = true;
}

// Linux XP2 RVA 0x26b6c40
void BehaviorTree::ReleaseUnusedUnits() {
    auto& control = manager().GetOwner()->GetAiControlManager();
    if (control.human) return;
    std::vector<unsigned> units;
    control.GetMyUnits(m_controlId.m_value, units);
    for (auto id : units) {
        auto* unit = control.findUnit(id);
        if (!unit || unit->record->HasProcessedTurn()) continue;
        if (m_allowRecruiting.m_value && m_operationId.m_value != UINT32_MAX)
            unit->record->controller = unit->controller = UINT32_MAX;
        else
            unit->record->processed_turn = true;
    }
}

// Linux XP2 RVA 0x26b6d70
std::vector<unsigned> BehaviorTree::ReleaseUnits(Control::ControlPriority priority, int value, bool steal, unsigned requestor) {
    if (!m_treeManager || !manager().GetOwner() || requestor == m_controlId.m_value || (!CanRecruit() && !steal))
        return {};
    if (m_requestPriority.m_value >= priority &&
        (!CanRecruit() || m_requestPriority.m_value != priority || m_presentValue.m_value.AsInt() >= value)) return {};
    auto& control = manager().GetOwner()->GetAiControlManager();
    std::vector<unsigned> units, available;
    control.GetMyUnits(m_controlId.m_value, units);
    for (auto id : units) {
        auto* unit = control.findUnit(id);
        if (!unit || unit->record->operations.IsDelayedDeath()) continue;
        const auto* formation = unit->record->EditFormation(*manager().grants);
        if (formation && formation->members.size() == 1) available.push_back(id);
    }
    return available;
}

// Linux XP2 RVA 0x26b6f50
bool BehaviorTree::CheckForDestroy(Control::ControlPriority priority) {
    if (priority != m_requestPriority.m_value) return false;
    if (!m_markForDestroy.m_value && (!m_isTemporary.m_value || GetActionState() == BT_RUNNING || GetActionState() == BT_READY))
        return false;
    manager().DestroyTree(m_treeId.m_value, m_operationId.m_value);
    return true;
}

// Linux XP2 RVA 0x26b6fb0
int BehaviorTree::CreateChildTree(const String::Basic & treeName, const char * tags) {
    return -1;
}

// Linux XP2 RVA 0x26b6fc0
GameCore::AI::BehaviorTree::BehaviorTree * BehaviorTree::GetChildTree(int i) {
    return nullptr;
}

// Linux XP2 RVA 0x26b6fd0
GameCore::AI::BehaviorTree::BehaviorTree & BehaviorTree::GetNextChild() {
    return *this;
}

// Linux XP2 RVA 0x26b6fe0
const Blackboard & BehaviorTree::GetBlackboard() const {
    return manager().GetBlackboard();
}

// Linux XP2 RVA 0x26b6ff0
Blackboard & BehaviorTree::EditBlackboard() {
    return manager().EditBlackboard();
}

// Linux XP2 RVA 0x26b7000
void BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation * operation) {
    const auto id = operation->GetControlId();
    m_operationId.edit() = id;
}

// Linux XP2 RVA 0x26b7030
const GameCore::AI::Operation::Operation * BehaviorTree::GetOperation() const {
    if (!m_treeManager) return nullptr;
    return manager().GetOwner()->GetMilitaryAI().GetOperation(m_operationId.m_value);
}

// Linux XP2 RVA 0x26b7060
void BehaviorTree::ManageContract(GameCore::AI::Control::Handle & contract) {
    m_managedContracts.edit().push_back(contract);
}

// Linux XP2 RVA 0x26b7080
GameCore::AI::Control::Handle BehaviorTree::GetContract(unsigned id) {
    for (const auto& contract : m_managedContracts.m_value)
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b7110
const GameCore::AI::Control::Handle BehaviorTree::GetContract(unsigned id) const {
    for (const auto& contract : m_managedContracts.m_value)
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b71a0
void BehaviorTree::RemoveContract(unsigned id) {
    auto& contracts = m_managedContracts.edit();
    const auto tail = std::remove_if(contracts.begin(), contracts.end(), [id](const Control::Handle& contract) {
        return contract->GetId() == id;
    });
    while (contracts.end() != tail) contracts.erase(contracts.end() - 1);
}

// Linux XP2 RVA 0x26b72b0
unsigned int BehaviorTree::ParentUpdate(unsigned int index) {
    while (m_decisionStates.m_value[index].Parent < index) {
        const auto parent = m_decisionStates.m_value[index].Parent;
        const auto& def = m_definitions.m_value[parent];
        if (def.NodeShape != NODE_SHAPE::NS_PARENT && def.NodeShape != NODE_SHAPE::NS_DECORATOR) break;
        const auto update = lookup(def.NodeType).parent;
        if (!update) break;
        auto& actions = m_actionStates.edit();
        auto& data = m_definitions.edit()[parent].Data;
        auto& decision = m_decisionStates.edit()[parent];
        const auto jump = update(actions[parent], actions[index], index, data, decision, manager());
        if (!jump) break;
        // The comparison recurses, then the tail path visits the parent again on a tie.
        if (jump > ParentUpdate(parent)) return jump;
        index = parent;
    }
    return 0;
}

// Linux XP2 RVA 0x26b7460
void BehaviorTree::SyncDefsToBlackboard() {
    if (!m_treeManager) return;
    for (auto& def : m_definitions.edit())
        def.Data.SyncNodeData(def.NodeType, m_treeManager->EditBlackboard());
}

// XP2 pending 0x26b74f0
void BehaviorTree::LogNode(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::BehaviorTree::NodeDefinition & def, const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result) {
    /* XP2 assembly
    0x26b74f0: push   rbp
    0x26b74f1: push   r15
    0x26b74f3: push   r14
    0x26b74f5: push   r13
    0x26b74f7: push   r12
    0x26b74f9: push   rbx
    0x26b74fa: sub    rsp,0x28
    0x26b74fe: mov    r15d,r8d
    0x26b7501: mov    r14,rcx
    0x26b7504: mov    rbx,rdx
    0x26b7507: mov    r12,rsi
    0x26b750a: mov    rbp,rdi
    0x26b750d: test   r12,r12
    0x26b7510: je     26b7618
    0x26b7516: mov    rdi,rsp
    0x26b7519: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26b751e: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b7523: mov    esi,DWORD PTR [rbx+0x4]
    0x26b7526: mov    rdi,rax
    0x26b7529: call   1f66960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::At(unsigned int) const@plt>
    0x26b752e: mov    rdi,rax
    0x26b7531: call   1e6f230 <GameCore::Definition::NodeDefinition::GetNodeType() const@plt>
    0x26b7536: test   rax,rax
    0x26b7539: je     26b7610
    0x26b753f: mov    rax,QWORD PTR [r12]
    0x26b7543: mov    rax,QWORD PTR [rax+0x10]
    0x26b7547: mov    QWORD PTR [rsp+0x20],rax
    0x26b754c: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26b7551: mov    rdi,rax
    0x26b7554: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26b7559: mov    DWORD PTR [rsp+0xc],eax
    0x26b755d: mov    rdi,QWORD PTR [rbp+0x230]
    0x26b7564: call   1e3e7a0 <GameCore::AI::BehaviorTree::Manager::GetOwner()@plt>
    0x26b7569: mov    rdi,rax
    0x26b756c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b7571: mov    DWORD PTR [rsp+0x8],eax
    0x26b7575: lea    rdi,[rbp+0x258]
    0x26b757c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b7581: mov    QWORD PTR [rsp+0x18],rax
    0x26b7586: lea    rdi,[rbp+0x270]
    0x26b758d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26b7592: mov    QWORD PTR [rsp+0x10],rax
    0x26b7597: call   1f85070 <GameCore::Definitions::GetNodeDefinitionDefinitions()@plt>
    0x26b759c: mov    esi,DWORD PTR [rbx+0x4]
    0x26b759f: mov    rdi,rax
    0x26b75a2: call   1f66960 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>::At(unsigned int) const@plt>
    0x26b75a7: mov    rdi,rax
    0x26b75aa: call   1e6f230 <GameCore::Definition::NodeDefinition::GetNodeType() const@plt>
    0x26b75af: mov    r13,rax
    0x26b75b2: mov    esi,DWORD PTR [rbx+0x4]
    0x26b75b5: mov    rdi,QWORD PTR [rip+0x1468c5c]        # 3b20218 <GameCore::AI::BehaviorTree::BehaviorTree::s_LogFunctions-0xe15d0>
    0x26b75bc: call   1e1dd20 <GameCore::IndexList<char const* (*)(GameCore::AI::BehaviorTree::NodeData const&, GameCore::AI::BehaviorTree::ACTION_STATE, GameCore::AI::BehaviorTree::BehaviorTree const&, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void>::operator[](int)@plt>
    0x26b75c1: mov    rcx,rsp
    0x26b75c4: mov    rdi,r14
    0x26b75c7: mov    esi,r15d
    0x26b75ca: mov    rdx,rbp
    0x26b75cd: call   QWORD PTR [rax]
    0x26b75cf: mov    rbp,rax
    0x26b75d2: movsxd rbx,r15d
    0x26b75d5: lea    r10,[rip+0x13fbdf4]        # 3ab33d0 <GameCore::AI::BehaviorTree::ACTION_STATE_NAMES>
    0x26b75dc: sub    rsp,0x8
    0x26b75e0: lea    rsi,[rip+0x84c89c]        # 2f03e83 <typeinfo name for GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks+0x133>
    0x26b75e7: mov    eax,0x0
    0x26b75ec: mov    rdi,r12
    0x26b75ef: mov    edx,DWORD PTR [rsp+0x14]
    0x26b75f3: mov    ecx,DWORD PTR [rsp+0x10]
    0x26b75f7: mov    r8,QWORD PTR [rsp+0x20]
    0x26b75fc: mov    r9,QWORD PTR [rsp+0x18]
    0x26b7601: push   rbp
    0x26b7602: push   r13
    0x26b7604: push   QWORD PTR [r10+rbx*8]
    0x26b7608: call   QWORD PTR [rsp+0x40]
    0x26b760c: add    rsp,0x20
    0x26b7610: mov    rdi,rsp
    0x26b7613: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b7618: add    rsp,0x28
    0x26b761c: pop    rbx
    0x26b761d: pop    r12
    0x26b761f: pop    r13
    0x26b7621: pop    r14
    0x26b7623: pop    r15
    0x26b7625: pop    rbp
    0x26b7626: ret
    0x26b7627: mov    rbx,rax
    0x26b762a: mov    rdi,rsp
    0x26b762d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26b7632: mov    rdi,rbx
    0x26b7635: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26b74f0);
}

// Linux XP2 RVA 0x26b7760
const String::Basic& BehaviorTree::GetTreeName() const {
    return m_name.m_value;
}

// Linux XP2 RVA 0x26b8400
ACTION_STATE BehaviorTree::GetActionState() const {
    return m_numNodes.m_value ? m_actionStates.m_value[0] : BT_ERROR;
}

// Linux XP2 RVA 0x26b8ba0
unsigned int BehaviorTree::DefaultNextIndexFunction(unsigned int index, const DecisionState & decision) {
    return index + 1;
}

// XP2 pending 0x26b8bb0
const char * BehaviorTree::DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b8bb0: lea    rax,[rip+0x74419b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26b8bb7: ret
    */
    xp2::unimplemented(0x26b8bb0);
}

// Linux XP2 RVA 0x26d72c0
FixedPointT<8> BehaviorTree::GetPresentValue() const {
    return m_presentValue.m_value;
}

// Linux XP2 RVA 0x26dc9a0
void BehaviorTree::Activate() {
    m_isActive.edit() = true;
}

// Linux XP2 RVA 0x26ddac0
void BehaviorTree::SetAllowRecruiting(bool allow) {
    m_allowRecruiting.edit() = allow;
}

// Linux XP2 RVA 0x26e5860
bool BehaviorTree::IsInitialized() const {
    return m_numNodes.m_value != 0;
}

// Linux XP2 RVA 0x26e5970
void BehaviorTree::MakeTemporary() {
    m_isTemporary.edit() = true;
}

// Linux XP2 RVA 0x26e5c20
::FAutoArchive & BehaviorTree::GetAutoArchive() {
    return m_syncArchive;
}

unsigned BehaviorTree::nodeCount() const { return m_numNodes.m_value; }
BehaviorTree::Vector<NodeDefinition>& BehaviorTree::editDefinitions() { return m_definitions.edit(); }
BehaviorTree::Vector<DecisionState>& BehaviorTree::editDecisions() { return m_decisionStates.edit(); }
BehaviorTree::Vector<ACTION_STATE>& BehaviorTree::editActions() { return m_actionStates.edit(); }
BehaviorTree::Vector<Control::Handle>& BehaviorTree::editContracts() { return m_managedContracts.edit(); }
const BehaviorTree::Vector<Control::Handle>& BehaviorTree::contracts() const { return m_managedContracts.m_value; }
const String::Basic& BehaviorTree::ownerName() const { return m_ownerName.m_value; }
bool BehaviorTree::active() const { return m_isActive.m_value; }
bool BehaviorTree::temporary() const { return m_isTemporary.m_value; }
bool BehaviorTree::markedForDestroy() const { return m_markForDestroy.m_value; }
bool BehaviorTree::actionsTaken() const { return m_actionsTaken.m_value; }
const unsigned& BehaviorTree::operationId() const { return m_operationId.m_value; }
GameModifierAnalysis& BehaviorTree::editTrigger() { return m_trigger.edit(); }
unsigned& BehaviorTree::editOperationId() { return m_operationId.edit(); }
unsigned& BehaviorTree::editControlId() { return m_controlId.edit(); }
String::Basic& BehaviorTree::editName() { return m_name.edit(); }
bool& BehaviorTree::editActionsTaken() { return m_actionsTaken.edit(); }
bool& BehaviorTree::editDestroyFlag() { return m_markForDestroy.edit(); }
const BehaviorTree::Vector<NodeDefinition>& BehaviorTree::definitions() const { return m_definitions.m_value; }
const BehaviorTree::Vector<DecisionState>& BehaviorTree::decisions() const { return m_decisionStates.m_value; }
const BehaviorTree::Vector<ACTION_STATE>& BehaviorTree::actions() const { return m_actionStates.m_value; }

Manager& BehaviorTree::manager() const { return *m_treeManager; }

} // namespace GameCore::AI::BehaviorTree
