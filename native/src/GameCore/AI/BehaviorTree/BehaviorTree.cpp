#include <algorithm>
#include <cstring>
#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/BehaviorTree/AddGoalTechNode.hpp"
#include "GameCore/AI/BehaviorTree/ArchaeologistDonateNode.hpp"
#include "GameCore/AI/BehaviorTree/ArcheologistDigNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildMilitaryImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildProductionNode.hpp"
#include "GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/CancelContractNode.hpp"
#include "GameCore/AI/BehaviorTree/CheckPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseCityForBuildingNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseRailroadTarget.hpp"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/ClearPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/ConcurrentNode.hpp"
#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerNode.hpp"
#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"
#include "GameCore/AI/BehaviorTree/HasGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/HasInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"
#include "GameCore/AI/BehaviorTree/HasValidTargetNode.hpp"
#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarNode.hpp"
#include "GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"
#include "GameCore/AI/BehaviorTree/IsNearFalloutNode.hpp"
#include "GameCore/AI/BehaviorTree/LaunchInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/LaunchNukesNode.hpp"
#include "GameCore/AI/BehaviorTree/LockUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/LuaScriptNode.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NavalPatrolNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalPillageNode.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/BehaviorTree/NotNode.hpp"
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationDiplomacy.hpp"
#include "GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationMakeFormation.hpp"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationNavalEscort.hpp"
#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/PriorityNode.hpp"
#include "GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/ReservePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/RunBehaviorTreeNode.hpp"
#include "GameCore/AI/BehaviorTree/SequenceNode.hpp"
#include "GameCore/AI/BehaviorTree/SettleActionNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyChooseMissionNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyDoOperationNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyMoveToCityNode.hpp"
#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/UseGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/UseScriptedCommand.hpp"
#include "GameCore/AI/BehaviorTree/WillUseNukesNode.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x1fcce50
void BehaviorTree::AssignTrigger(const GameModifierAnalysis& trigger) {
    m_trigger = trigger;
}

// Linux XP2 RVA 0x1fcce60
IDType BehaviorTree::GetControlId() const {
    return m_parent ? m_parent->GetControlId() : m_controlId.get();
}

// Linux XP2 RVA 0x1fe4830
IDType BehaviorTree::GetTreeId() const {
    return m_parent ? m_parent->GetTreeId() : m_treeId.get();
}

// Linux XP2 RVA 0x1fe4d20
void BehaviorTree::ChangeOwnerName(const ::String::Basic& name) {
    m_ownerName = name;
}

// Linux XP2 RVA 0x1fe4d30
void BehaviorTree::SetPresentValue(GameCore::FixedPoint value) {
    m_presentValue = value;
}

// Linux XP2 RVA 0x214eeb0
Control::ControlPriority BehaviorTree::GetRecruitPriority() const {
    if (m_recruitPriority != Control::ControlPriority::CP_INVALID_PRIORITY)
        return m_recruitPriority.get();
    return GetRequestPriority();
}

// Linux XP2 RVA 0x214f930
Control::ControlPriority BehaviorTree::GetRequestPriority() const {
    return m_parent ? m_parent->GetRequestPriority() : m_requestPriority.get();
}

// Linux XP2 RVA 0x1fe4d40
void BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority priority) {
    m_recruitPriority = priority;
}

// Linux XP2 RVA 0x1fe5980
void BehaviorTree::MarkForDestroy() {
    m_markForDestroy = true;
}

// Linux XP2 RVA 0x26b5c90
BehaviorTree::~BehaviorTree() {
    Uninitialize();
}

// Linux XP2 RVA 0x26b61d0
void BehaviorTree::Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype) {
    m_numNodes = numNodes;
    if (m_numNodes.get()) {
        m_definitions.edit().resize(numNodes);
        m_decisionStates.edit().resize(numNodes);
        m_actionStates.edit().resize(numNodes, ACTION_STATE::BT_READY);
        std::memset(m_definitions.edit().data(), 0, sizeof(NodeDefinition) * numNodes);
        std::memset(m_decisionStates.edit().data(), 0, sizeof(DecisionState) * numNodes);
    } else {
        m_definitions.edit().clear();
        m_decisionStates.edit().clear();
        m_actionStates.edit().clear();
    }
    m_treeManager = &manager;
    if (!isPrototype) InitializeSignals();
}

// Linux XP2 RVA 0x26b63a0
void BehaviorTree::InitializePostLoad() {
    for (auto& handle : m_managedContracts.edit()) handle.InitializePostLoad();
}

// Linux XP2 RVA 0x26b63f0
void BehaviorTree::InitializeTreeId(IDType index) {
    m_treeId = index;
    const Player::ComponentID id{m_treeManager->GetOwner()->GetID(), index, Player::ComponentID::AI_BEHAVIORTREE};
    m_syncArchive.SetID(id.GetBits());
    m_syncArchive.getHeader().SetPriority(5);
    m_syncArchive.SetDebugFullPayloadDeltaUnion(true);
}

// Linux XP2 RVA 0x26b6480
Operation::Operation* BehaviorTree::EditOperation() {
    if (!m_treeManager) return nullptr;
    return m_treeManager->GetOwner()->GetMilitaryAI().EditOperation(m_operationId.get());
}

// Linux XP2 RVA 0x26b5c20
void BehaviorTree::SynchronizeDefinitions(FAutoVariableBase* nodeDefs) {
    const Player::ComponentID id(nodeDefs->GetOwnerID());
    const PlayerTypes owner = id.GetPlayer();
    auto& manager = Player::Manager::GetInstance().GetPlayer(owner).GetBehaviorTreeManager();
    if (auto* tree = manager.FindById(id.GetID())) tree->SyncDefsToBlackboard();
}

// Linux XP2 RVA 0x26b64b0
void BehaviorTree::AddToAiControl(Player::Instance& player, Control::ControlPriority priority) {
    if (auto* controller = player.GetAiControlManager().CreateController(&m_callbacks)) {
        controller->SetRunPriority(priority);
        m_controlId = controller->GetID();
    }
    m_requestPriority = priority;
}

// Linux XP2 RVA 0x26b6f50
bool BehaviorTree::CheckForDestroy(Control::ControlPriority priority) {
    if (m_requestPriority.get() != priority) return false;
    if (m_markForDestroy.get() ||
        (m_isTemporary.get() && GetActionState() != ACTION_STATE::BT_RUNNING &&
         GetActionState() != ACTION_STATE::BT_READY)) {
        m_treeManager->DestroyTree(m_treeId.get(), m_operationId.get());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x26b6fb0
int BehaviorTree::CreateChildTree(const ::String::Basic & treeName, const char * tags) {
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
const Blackboard& BehaviorTree::GetBlackboard() const {
    return m_treeManager->GetBlackboard();
}

// Linux XP2 RVA 0x26b6ff0
Blackboard& BehaviorTree::EditBlackboard() {
    return m_treeManager->EditBlackboard();
}

// Linux XP2 RVA 0x26b7030
const Operation::Operation* BehaviorTree::GetOperation() const {
    if (!m_treeManager) return nullptr;
    return m_treeManager->GetOwner()->GetMilitaryAI().GetOperation(m_operationId.get());
}

// Linux XP2 RVA 0x26b7000
void BehaviorTree::AssignOperation(GameCore::AI::Operation::Operation * operation) {
    m_operationId = operation->GetControlId();
}

// Linux XP2 RVA 0x26b7060
void BehaviorTree::ManageContract(GameCore::AI::Control::Handle & contract) {
    m_managedContracts.edit().push_back(contract);
}

// Linux XP2 RVA 0x26b7080
Control::Handle BehaviorTree::GetContract(IDType id) {
    for (const auto& contract : m_managedContracts.get())
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b7110
const Control::Handle BehaviorTree::GetContract(IDType id) const {
    for (const auto& contract : m_managedContracts.get())
        if (contract->GetId() == id) return contract;
    return {};
}

// Linux XP2 RVA 0x26b71a0
void BehaviorTree::RemoveContract(IDType id) {
    m_managedContracts.edit().erase(
        std::remove_if(m_managedContracts.edit().begin(), m_managedContracts.edit().end(),
                       [&id](const Control::Handle& contract) { return contract->GetId() == id; }),
        m_managedContracts.edit().end());
}

// Linux XP2 RVA 0x26b7760
const ::String::Basic& BehaviorTree::GetTreeName() const {
    return m_name.get();
}

// Linux XP2 RVA 0x26b8400
ACTION_STATE BehaviorTree::GetActionState() const {
    if (m_numNodes.get()) return m_actionStates.get()[0];
    return ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26d72c0
GameCore::FixedPoint BehaviorTree::GetPresentValue() const {
    return m_presentValue.get();
}

// Linux XP2 RVA 0x26e5860
bool BehaviorTree::IsInitialized() const {
    return m_numNodes.get() != 0;
}

// Linux XP2 RVA 0x26b7460
void BehaviorTree::SyncDefsToBlackboard() {
    if (!m_treeManager) return;
    for (auto& def : m_definitions.edit())
        def.Data.SyncNodeData(def.NodeType, m_treeManager->EditBlackboard());
}

// Linux XP2 RVA 0x26b8ba0
unsigned int BehaviorTree::DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return index + 1;
}

// Linux XP2 RVA 0x26dc9a0
void BehaviorTree::Activate() {
    m_isActive = true;
}

// Linux XP2 RVA 0x26ddac0
void BehaviorTree::SetAllowRecruiting(bool allow) {
    m_allowRecruiting = allow;
}

// Linux XP2 RVA 0x26e5970
void BehaviorTree::MakeTemporary() {
    m_isTemporary = true;
}

// Linux XP2 RVA 0x26e5c20
FAutoArchive & BehaviorTree::GetAutoArchive() {
    return m_syncArchive;
}

} // namespace GameCore::AI::BehaviorTree

// Linux XP2 RVA 0x1fe5970
const GameCore::AI::GameModifierAnalysis & GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const { return m_trigger.get(); }

// Linux XP2 RVA 0x2167520
bool GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const { return m_allowRecruiting.get(); }
