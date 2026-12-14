#pragma once

#include "GameCore/AI/BehaviorTree/BehaviorTreeControlCallbacks.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "c6/initialization/map_signal.hpp"

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "c6/fixed_point.hpp"
#include "GameCore/Message/Handle.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::BehaviorTree {

class BehaviorTree {
public:
    void AssignTrigger(const GameCore::AI::GameModifierAnalysis & trigger);
    unsigned GetControlId() const;
    unsigned GetTreeId() const;
    void ChangeOwnerName(const std::string& name);
    void SetPresentValue(c6::FixedPointT<8> value);
    void SetRecruitPriority(GameCore::AI::Control::ControlPriority priority);
    const GameCore::AI::GameModifierAnalysis & GetTrigger() const;
    void MarkForDestroy();
    GameCore::AI::Control::ControlPriority GetRecruitPriority() const;
    GameCore::AI::Control::ControlPriority GetRequestPriority() const;
    bool CanRecruit() const;

    // XP2 declaration 0x26b38d0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26b3a60
    void Read(Serialization::IStream & stream);

    BehaviorTree();

    static void InitializeUpdateFunctions();
    // XP2 declaration 0x26b5c20
    // DWARF: static void SynchronizeDefinitions(FAutoVariableBase * nodeDefs);
    static void SynchronizeDefinitions(::c6::FAutoVariableBase * nodeDefs);

    ~BehaviorTree();
    void Uninitialize();
    void Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype);

    void InitializeSignals();

    // XP2 declaration 0x26b63a0
    void InitializePostLoad();
    void InitializeTreeId(unsigned index);
    // XP2 declaration 0x26b6480
    GameCore::AI::Operation::Operation * EditOperation();
    void AddToAiControl(GameCore::Player::Instance & player, GameCore::AI::Control::ControlPriority priority);

    void Reset(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    bool Update(GameCore::AI::Control::ControlPriority priority);
    GameCore::AI::BehaviorTree::ACTION_STATE UpdateNode(unsigned int index, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::DecisionState & decision);
    unsigned int Next(unsigned int index);
    void DoGameCoreActions(GameCore::AI::Control::ControlPriority priority);
    void ReleaseUnusedUnits();
    std::vector<unsigned> ReleaseUnits(GameCore::AI::Control::ControlPriority priority, int value, bool steal, unsigned requestor);
    bool CheckForDestroy(GameCore::AI::Control::ControlPriority priority);

    // XP2 declaration 0x26b6fb0
    int CreateChildTree(const String::Basic & treeName, const char * tags);
    // XP2 declaration 0x26b6fc0
    GameCore::AI::BehaviorTree::BehaviorTree * GetChildTree(int i);
    // XP2 declaration 0x26b6fd0
    GameCore::AI::BehaviorTree::BehaviorTree & GetNextChild();
    const GameCore::AI::BehaviorTree::Blackboard & GetBlackboard() const;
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

    unsigned int ParentUpdate(unsigned int index);
    // XP2 declaration 0x26b7460
    void SyncDefsToBlackboard();
    // XP2 declaration 0x26b74f0
    void LogNode(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::BehaviorTree::NodeDefinition & def, const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result);

    const std::string& GetTreeName() const;
    GameCore::AI::BehaviorTree::ACTION_STATE GetActionState() const;

    static unsigned int DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26b8bb0
    static const char * DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);

    c6::FixedPointT<8> GetPresentValue() const;
    void Activate();
    void SetAllowRecruiting(bool allow);
    bool IsInitialized() const;
    void MakeTemporary();
    // DWARF: FAutoArchive & GetAutoArchive();
    ::c6::FAutoArchive & GetAutoArchive();

    Manager& manager() const { return *m_treeManager; }
    c6::FAutoArchiveClassContainer<BehaviorTree> m_syncArchive{*this, "BehaviorTree"};
    unsigned m_numNodes{};
    std::vector<NodeDefinition> m_definitions;
    std::vector<DecisionState> m_decisionStates;
    std::vector<ACTION_STATE> m_actionStates;
    BehaviorTree* m_parent{};
    bool m_isActive{}, m_isTemporary{}, m_markForDestroy{}, m_allowRecruiting{true}, m_actionsTaken{};
    unsigned m_controlId{UINT32_MAX}, m_treeId{UINT32_MAX};
    Control::ControlPriority m_requestPriority{-1}, m_recruitPriority{-1};
    c6::FixedPointT<8> m_presentValue{};
    BehaviorTreeControlCallbacks m_callbacks{this};
    Manager* m_treeManager{};
    GameCore::Message::Handle m_onRequestUnitHandle;
    std::string m_ownerName, m_name;
    GameModifierAnalysis m_trigger;
    unsigned m_operationId{UINT32_MAX};
    // The configured control nodes do not create contracts.
    std::vector<Control::Handle*> m_managedContracts;
private:
    struct Functions {
        ACTION_STATE (*selector)(DecisionState&, NodeData&);
        ACTION_STATE (*decorator)(DecisionState&, NodeData&, const Player::Instance&, BehaviorTree&);
        unsigned (*parent)(ACTION_STATE&, ACTION_STATE, unsigned, NodeData&, DecisionState&, const Manager&);
        ACTION_STATE (*leaf)(NodeData&, const Player::Instance&, BehaviorTree&);
        ACTION_STATE (*decision)(NodeData&, ACTION_STATE, bool, const Player::Instance&, BehaviorTree&);
        void (*execute)(NodeData&, BehaviorTree&, Manager&, Player::Instance&);
        unsigned (*next)(unsigned, const DecisionState&);
    };
    static inline std::array<Functions, static_cast<unsigned>(NODE_TYPE::Count)> functions{};
    static const Functions& lookup(NODE_TYPE type);
};

} // namespace GameCore::AI::BehaviorTree
