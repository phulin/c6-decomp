#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::BehaviorTree {

class BehaviorTree {
public:
    // XP2 declaration 0x1fcce50
    void AssignTrigger(const GameCore::AI::GameModifierAnalysis & trigger);
    // XP2 declaration 0x1fcce60
    GameCore::IDType GetControlId() const;
    // XP2 declaration 0x1fe4830
    GameCore::IDType GetTreeId() const;
    // XP2 declaration 0x1fe4d20
    void ChangeOwnerName(const String::Basic & name);
    // XP2 declaration 0x1fe4d30
    void SetPresentValue(GameCore::FixedPoint value);
    // XP2 declaration 0x1fe4d40
    void SetRecruitPriority(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x1fe5970
    const GameCore::AI::GameModifierAnalysis & GetTrigger() const;
    // XP2 declaration 0x1fe5980
    void MarkForDestroy();
    // XP2 declaration 0x214eeb0
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    // XP2 declaration 0x214f930
    GameCore::AI::Control::ControlPriority GetRequestPriority() const;
    // XP2 declaration 0x2167520
    bool CanRecruit() const;
private:
    // XP2 declaration 0x26b38d0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26b3a60
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x26b3d60
    BehaviorTree();
private:
    // XP2 declaration 0x26b4600
    static void InitializeUpdateFunctions();
    // XP2 declaration 0x26b5c20
    // DWARF: static void SynchronizeDefinitions(FAutoVariableBase * nodeDefs);
    static void SynchronizeDefinitions(::c6::FAutoVariableBase * nodeDefs);
public:
    // XP2 declaration 0x26b5c90
    ~BehaviorTree();
    // XP2 declaration 0x26b5ea0
    void Uninitialize();
    // XP2 declaration 0x26b61d0
    void Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype);
private:
    // XP2 declaration 0x26b6300
    void InitializeSignals();
public:
    // XP2 declaration 0x26b63a0
    void InitializePostLoad();
    // XP2 declaration 0x26b63f0
    void InitializeTreeId(GameCore::IDType index);
    // XP2 declaration 0x26b6480
    GameCore::AI::Operation::Operation * EditOperation();
    // XP2 declaration 0x26b64b0
    void AddToAiControl(GameCore::Player::Instance & player, GameCore::AI::Control::ControlPriority priority);
private:
    // XP2 declaration 0x26b6520
    void Reset(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x26b66b0
    bool Update(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26b6890
    GameCore::AI::BehaviorTree::ACTION_STATE UpdateNode(unsigned int index, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26b6a20
    unsigned int Next(unsigned int index);
    // XP2 declaration 0x26b6a90
    void DoGameCoreActions(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26b6c40
    void ReleaseUnusedUnits();
    // XP2 declaration 0x26b6d70
    GameCore::IdList ReleaseUnits(GameCore::AI::Control::ControlPriority priority, int value, bool steal, GameCore::IDType requestor);
    // XP2 declaration 0x26b6f50
    bool CheckForDestroy(GameCore::AI::Control::ControlPriority priority);
public:
    // XP2 declaration 0x26b6fb0
    int CreateChildTree(const String::Basic & treeName, const char * tags);
    // XP2 declaration 0x26b6fc0
    GameCore::AI::BehaviorTree::BehaviorTree * GetChildTree(int i);
    // XP2 declaration 0x26b6fd0
    GameCore::AI::BehaviorTree::BehaviorTree & GetNextChild();
    // XP2 declaration 0x26b6fe0
    const GameCore::AI::BehaviorTree::Blackboard & GetBlackboard() const;
    // XP2 declaration 0x26b6ff0
    GameCore::AI::BehaviorTree::Blackboard & EditBlackboard();
    // XP2 declaration 0x26b7000
    void AssignOperation(GameCore::AI::Operation::Operation * operation);
    // XP2 declaration 0x26b7030
    const GameCore::AI::Operation::Operation * GetOperation() const;
    // XP2 declaration 0x26b7060
    void ManageContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x26b7080
    GameCore::AI::Control::Handle GetContract(GameCore::IDType id);
    // XP2 declaration 0x26b7110
    const GameCore::AI::Control::Handle GetContract(GameCore::IDType id) const;
    // XP2 declaration 0x26b71a0
    void RemoveContract(GameCore::IDType id);
private:
    // XP2 declaration 0x26b72b0
    unsigned int ParentUpdate(unsigned int index);
    // XP2 declaration 0x26b7460
    void SyncDefsToBlackboard();
    // XP2 declaration 0x26b74f0
    void LogNode(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::BehaviorTree::NodeDefinition & def, const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result);
public:
    // XP2 declaration 0x26b7760
    const String::Basic & GetTreeName() const;
    // XP2 declaration 0x26b8400
    GameCore::AI::BehaviorTree::ACTION_STATE GetActionState() const;
private:
    // XP2 declaration 0x26b8ba0
    static unsigned int DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26b8bb0
    static const char * DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
public:
    // XP2 declaration 0x26d72c0
    GameCore::FixedPoint GetPresentValue() const;
    // XP2 declaration 0x26dc9a0
    void Activate();
    // XP2 declaration 0x26ddac0
    void SetAllowRecruiting(bool allow);
    // XP2 declaration 0x26e5860
    bool IsInitialized() const;
    // XP2 declaration 0x26e5970
    void MakeTemporary();
    // XP2 declaration 0x26e5c20
    // DWARF: FAutoArchive & GetAutoArchive();
    ::c6::FAutoArchive & GetAutoArchive();
private:
    xp2::Type<"const unsigned int"> NUM_CHILD_TREES;
    ::c6::FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::BehaviorTree> m_syncArchive{*this, "BehaviorTree"};  // 0x0
    ::c6::FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_numNodes;  // 0x98
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree>"> m_definitions;  // 0xb0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree>"> m_decisionStates;  // 0xd8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree>"> m_actionStates;  // 0x100
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;  // 0x128
    ::c6::FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_isActive;  // 0x130
    ::c6::FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_isTemporary;  // 0x148
    ::c6::FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_markForDestroy;  // 0x160
    ::c6::FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_allowRecruiting;  // 0x178
    ::c6::FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_actionsTaken;  // 0x190
    ::c6::FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_controlId;  // 0x1a8
    ::c6::FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_treeId;  // 0x1c0
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> m_requestPriority;  // 0x1d8
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> m_recruitPriority;  // 0x1f0
    ::c6::FAutoVariable<::c6::FixedPointT<8>, GameCore::AI::BehaviorTree::BehaviorTree> m_presentValue;  // 0x208
    xp2::Type<"GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks"> m_callbacks;  // 0x220
    GameCore::AI::BehaviorTree::Manager * m_treeManager;  // 0x230
    GameCore::Message::Handle m_onRequestUnitHandle;  // 0x238
    xp2::Type<"FAutoVariable<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::BehaviorTree>"> m_ownerName;  // 0x248
    xp2::Type<"FAutoVariable<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::BehaviorTree>"> m_name;  // 0x260
    xp2::Type<"FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree>"> m_trigger;  // 0x278
    ::c6::FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_operationId;  // 0x368
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree>"> m_managedContracts;  // 0x380
    bool s_UpdateFunctionsInitialized;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateSelectorNodeFcn>"> s_SelectorUpdateFunctions;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateDecoratorNodeFcn>"> s_DecoratorUpdateFunctions;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::ParentSelectorNodeFcn>"> s_SelectorParentFunctions;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateLeafNodeFcn>"> s_LeafUpdateFunctions;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateDecisionNodeFcn>"> s_DecisionUpdateFunctions;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::ExecuteActionFcn>"> s_ExecuteFunctions;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::NextFcn>"> s_NextIndexFunctions;
    xp2::Type<"GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::LogFcn>"> s_LogFunctions;
};

} // namespace GameCore::AI::BehaviorTree
