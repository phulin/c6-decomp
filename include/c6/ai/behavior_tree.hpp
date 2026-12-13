#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTree
namespace GameCore::AI::BehaviorTree {
class BehaviorTree {
private:
    // No separate body
    BehaviorTree(const GameCore::AI::BehaviorTree::BehaviorTree &);
    // No separate body
    GameCore::AI::BehaviorTree::BehaviorTree & operator=(const GameCore::AI::BehaviorTree::BehaviorTree &);
    // No separate body
    BehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree &&);
    // No separate body
    GameCore::AI::BehaviorTree::BehaviorTree & operator=(GameCore::AI::BehaviorTree::BehaviorTree &&);
public:
    // XP2 declaration 0x26b3d60
    BehaviorTree();
    // XP2 declaration 0x26b5c90
    ~BehaviorTree();
    // XP2 declaration 0x26b61d0
    void Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype);
    // XP2 declaration 0x26b63a0
    void InitializePostLoad();
    // XP2 declaration 0x26b63f0
    void InitializeTreeId(GameCore::IDType index);
    // XP2 declaration 0x26b5ea0
    void Uninitialize();
    // XP2 declaration 0x26b64b0
    void AddToAiControl(GameCore::Player::Instance & player, GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26b8400
    GameCore::AI::BehaviorTree::ACTION_STATE GetActionState() const;
    // XP2 declaration 0x1fcce60
    GameCore::IDType GetControlId() const;
    // XP2 declaration 0x1fe4830
    GameCore::IDType GetTreeId() const;
    // No separate body
    const String::Basic & GetOwnerName() const;
    // XP2 declaration 0x26b7760
    const String::Basic & GetTreeName() const;
    // XP2 declaration 0x1fe4d20
    void ChangeOwnerName(const String::Basic & name);
    // XP2 declaration 0x214f930
    GameCore::AI::Control::ControlPriority GetRequestPriority() const;
    // XP2 declaration 0x214eeb0
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    // XP2 declaration 0x1fe4d40
    void SetRecruitPriority(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26d72c0
    GameCore::FixedPoint GetPresentValue() const;
    // XP2 declaration 0x1fe4d30
    void SetPresentValue(GameCore::FixedPoint value);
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
    // XP2 declaration 0x26dc9a0
    void Activate();
    // No separate body
    bool IsActive() const;
    // XP2 declaration 0x26e5860
    bool IsInitialized() const;
    // XP2 declaration 0x26e5970
    void MakeTemporary();
    // XP2 declaration 0x1fe5980
    void MarkForDestroy();
    // XP2 declaration 0x1fcce50
    void AssignTrigger(const GameCore::AI::GameModifierAnalysis & trigger);
    // XP2 declaration 0x1fe5970
    const GameCore::AI::GameModifierAnalysis & GetTrigger() const;
    // XP2 declaration 0x26b7000
    void AssignOperation(GameCore::AI::Operation::Operation * operation);
    // XP2 declaration 0x26b7030
    const GameCore::AI::Operation::Operation * GetOperation() const;
    // XP2 declaration 0x26b6480
    GameCore::AI::Operation::Operation * EditOperation();
    // XP2 declaration 0x26b7060
    void ManageContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x26b7080
    GameCore::AI::Control::Handle GetContract(GameCore::IDType id);
    // XP2 declaration 0x26b7110
    const GameCore::AI::Control::Handle GetContract(GameCore::IDType id) const;
    // XP2 declaration 0x26ddac0
    void SetAllowRecruiting(bool allow);
    // XP2 declaration 0x2167520
    bool CanRecruit() const;
    // XP2 declaration 0x26b71a0
    void RemoveContract(GameCore::IDType id);
    // XP2 declaration 0x26e5c20
    FAutoArchive & GetAutoArchive();
    // No separate body
    AutoVariableString toString() const;
private:
    static const unsigned int NUM_CHILD_TREES = 10;
    // XP2 declaration 0x26b6520
    void Reset(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x26b66b0
    bool Update(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26b6a90
    void DoGameCoreActions(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26b6f50
    bool CheckForDestroy(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26b6c40
    void ReleaseUnusedUnits();
    // XP2 declaration 0x26b6d70
    GameCore::IdList ReleaseUnits(GameCore::AI::Control::ControlPriority priority, int value, bool steal, GameCore::IDType requestor);
    // XP2 declaration 0x26b6300
    void InitializeSignals();
    // XP2 declaration 0x26b6890
    GameCore::AI::BehaviorTree::ACTION_STATE UpdateNode(unsigned int index, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26b6a20
    unsigned int Next(unsigned int index);
    // XP2 declaration 0x26b72b0
    unsigned int ParentUpdate(unsigned int index);
    // XP2 declaration 0x26b5c20
    static void SynchronizeDefinitions(FAutoVariableBase * nodeDefs);
    // XP2 declaration 0x26b7460
    void SyncDefsToBlackboard();
    // XP2 declaration 0x26b74f0
    void LogNode(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::BehaviorTree::NodeDefinition & def, const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result);
    // XP2 declaration 0x26b8ba0
    static unsigned int DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26b8bb0
    static const char * DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);
    // XP2 declaration 0x26b3a60
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26b38d0
    void Write(Serialization::OStream & stream) const;
    FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::BehaviorTree> m_syncArchive;  // offset 0x0
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_numNodes;  // offset 0x98
    FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_definitions;  // offset 0xb0
    FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::DecisionState, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_decisionStates;  // offset 0xd8
    FAutoVariable<Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_actionStates;  // offset 0x100
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;  // offset 0x128
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_isActive;  // offset 0x130
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_isTemporary;  // offset 0x148
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_markForDestroy;  // offset 0x160
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_allowRecruiting;  // offset 0x178
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_actionsTaken;  // offset 0x190
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_controlId;  // offset 0x1a8
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_treeId;  // offset 0x1c0
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> m_requestPriority;  // offset 0x1d8
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> m_recruitPriority;  // offset 0x1f0
    FAutoVariable<FixedPointT<8>, GameCore::AI::BehaviorTree::BehaviorTree> m_presentValue;  // offset 0x208
    GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks m_callbacks;  // offset 0x220
    GameCore::AI::BehaviorTree::Manager * m_treeManager;  // offset 0x230
    GameCore::Message::Handle m_onRequestUnitHandle;  // offset 0x238
    FAutoVariable<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::BehaviorTree> m_ownerName;  // offset 0x248
    FAutoVariable<String::BasicT<String::BasicStringAlloc, ASCII>, GameCore::AI::BehaviorTree::BehaviorTree> m_name;  // offset 0x260
    FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree> m_trigger;  // offset 0x278
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_operationId;  // offset 0x368
    FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_managedContracts;  // offset 0x380
    static bool s_UpdateFunctionsInitialized;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateSelectorNodeFcn> s_SelectorUpdateFunctions;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateDecoratorNodeFcn> s_DecoratorUpdateFunctions;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::ParentSelectorNodeFcn> s_SelectorParentFunctions;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateLeafNodeFcn> s_LeafUpdateFunctions;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::UpdateDecisionNodeFcn> s_DecisionUpdateFunctions;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::ExecuteActionFcn> s_ExecuteFunctions;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::NextFcn> s_NextIndexFunctions;
    static GameCore::BehaviorTreeNodeTypeIndexList<GameCore::AI::BehaviorTree::BehaviorTree::LogFcn> s_LogFunctions;
    // XP2 declaration 0x26b4600
    static void InitializeUpdateFunctions();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks
namespace GameCore::AI::BehaviorTree {
class BehaviorTreeControlCallbacks : public GameCore::AI::Control::Callbacks {
public:
    // XP2 declaration 0x26b3d20
    BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree);
    // XP2 declaration 0x26b3d50
    virtual const String::Basic & GetName() const;  // virtual slot 0
private:
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;  // offset 0x8
};
}
#endif // XP2 scaffold
