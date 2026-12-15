#pragma once

#include "GameCore/AI/Control/Handle.hpp"

#include "GameCore/AI/BehaviorTree/BehaviorTreeControlCallbacks.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Signal.hpp"

#include "FAutoArchive.hpp"
#include "String/Basic.hpp"
#include "Types/Vector.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include <memory>

namespace GameCore::AI::BehaviorTree {

class BehaviorTree {
public:
    void AssignTrigger(const GameCore::AI::GameModifierAnalysis & trigger);
    unsigned GetControlId() const;
    unsigned GetTreeId() const;
    void ChangeOwnerName(const String::Basic& name);
    void SetPresentValue(FixedPointT<8> value);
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
    // DWARF: static void SynchronizeDefinitions(FAutoVariableBase * nodeDefs);
    static void SynchronizeDefinitions(::FAutoVariableBase * nodeDefs);

    ~BehaviorTree();
    void Uninitialize();
    void Initialize(unsigned int numNodes, GameCore::AI::BehaviorTree::Manager & manager, bool isPrototype);

    void InitializeSignals();

    void InitializePostLoad();
    void InitializeTreeId(unsigned index);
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

    int CreateChildTree(const String::Basic & treeName, const char * tags);
    GameCore::AI::BehaviorTree::BehaviorTree * GetChildTree(int i);
    GameCore::AI::BehaviorTree::BehaviorTree & GetNextChild();
    const GameCore::AI::BehaviorTree::Blackboard & GetBlackboard() const;
    GameCore::AI::BehaviorTree::Blackboard & EditBlackboard();
    void AssignOperation(GameCore::AI::Operation::Operation * operation);
    const GameCore::AI::Operation::Operation * GetOperation() const;
    void ManageContract(GameCore::AI::Control::Handle & contract);

    GameCore::AI::Control::Handle GetContract(unsigned id);

    const GameCore::AI::Control::Handle GetContract(unsigned id) const;

    void RemoveContract(unsigned id);

    unsigned int ParentUpdate(unsigned int index);
    void SyncDefsToBlackboard();
    // XP2 declaration 0x26b74f0
    void LogNode(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::BehaviorTree::NodeDefinition & def, const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result);

    const String::Basic& GetTreeName() const;
    GameCore::AI::BehaviorTree::ACTION_STATE GetActionState() const;

    static unsigned int DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision);
    // XP2 declaration 0x26b8bb0
    static const char * DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output);

    FixedPointT<8> GetPresentValue() const;
    void Activate();
    void SetAllowRecruiting(bool allow);
    bool IsInitialized() const;
    void MakeTemporary();
    // DWARF: FAutoArchive & GetAutoArchive();
    ::FAutoArchive & GetAutoArchive();

    Manager& manager() const;
private:
    FAutoArchiveClassContainer<BehaviorTree> m_syncArchive;
    template<class T> using Vector = ::Types::Vector<T, ::Types::LinearAlloc::Default<1, 0>>;
    FAutoVariable<unsigned, BehaviorTree> m_numNodes{"m_numNodes", m_syncArchive, 0};
    FAutoVariable<Vector<NodeDefinition>, BehaviorTree> m_definitions{"m_definitions", m_syncArchive};
    FAutoVariable<Vector<DecisionState>, BehaviorTree> m_decisionStates{"m_decisionStates", m_syncArchive};
    FAutoVariable<Vector<ACTION_STATE>, BehaviorTree> m_actionStates{"m_actionStates", m_syncArchive};
public:
    BehaviorTree* m_parent{};
private:
    FAutoVariable<bool, BehaviorTree> m_isActive{"m_isActive", m_syncArchive, false};
    FAutoVariable<bool, BehaviorTree> m_isTemporary{"m_isTemporary", m_syncArchive, false};
    FAutoVariable<bool, BehaviorTree> m_markForDestroy{"m_markForDestroy", m_syncArchive, false};
    FAutoVariable<bool, BehaviorTree> m_allowRecruiting{"m_allowRecruiting", m_syncArchive, true};
    FAutoVariable<bool, BehaviorTree> m_actionsTaken{"m_actionsTaken", m_syncArchive, false};
    FAutoVariable<unsigned, BehaviorTree> m_controlId{"m_controlId", m_syncArchive, UINT32_MAX};
    FAutoVariable<unsigned, BehaviorTree> m_treeId{"m_treeId", m_syncArchive, UINT32_MAX};
    FAutoVariable<Control::ControlPriority, BehaviorTree> m_requestPriority{"m_requestPriority", m_syncArchive, Control::ControlPriority{-1}};
    FAutoVariable<Control::ControlPriority, BehaviorTree> m_recruitPriority{"m_recruitPriority", m_syncArchive, Control::ControlPriority{-1}};
    FAutoVariable<FixedPointT<8>, BehaviorTree> m_presentValue{"m_presentValue", m_syncArchive, FixedPointT<8>{0}};
    BehaviorTreeControlCallbacks m_callbacks{this};
    Manager* m_treeManager{};
    GameCore::Message::Handle m_onRequestUnitHandle;
    FAutoVariable<String::Basic, BehaviorTree> m_ownerName{"m_ownerName", m_syncArchive};
    FAutoVariable<String::Basic, BehaviorTree> m_name{"m_name", m_syncArchive};
    FAutoVariable<GameModifierAnalysis, BehaviorTree> m_trigger{"m_trigger", m_syncArchive};
    FAutoVariable<unsigned, BehaviorTree> m_operationId{"m_operationId", m_syncArchive, UINT32_MAX};
    FAutoVariable<Vector<Control::Handle>, BehaviorTree> m_managedContracts{"m_managedContracts", m_syncArchive};

public:
    // City event triggers borrow the host map view until the tree is recycled.
    std::unique_ptr<Map::Plot::Instance> triggerPlot;

    // Simulator access to the same registered values used by gameplay.
    unsigned nodeCount() const;
    Vector<NodeDefinition>& editDefinitions();
    Vector<DecisionState>& editDecisions();
    Vector<ACTION_STATE>& editActions();
    Vector<Control::Handle>& editContracts();
    const Vector<Control::Handle>& contracts() const;
    const String::Basic& ownerName() const;
    bool active() const;
    bool temporary() const;
    bool markedForDestroy() const;
    bool actionsTaken() const;
    const unsigned& operationId() const;
    GameModifierAnalysis& editTrigger();
    unsigned& editOperationId();
    unsigned& editControlId();
    String::Basic& editName();
    bool& editActionsTaken();
    bool& editDestroyFlag();
    const Vector<NodeDefinition>& definitions() const;
    const Vector<DecisionState>& decisions() const;
    const Vector<ACTION_STATE>& actions() const;

private:
    static bool s_UpdateFunctionsInitialized;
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
