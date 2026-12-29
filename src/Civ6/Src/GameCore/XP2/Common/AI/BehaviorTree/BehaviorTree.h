#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI::BehaviorTree {

class BehaviorTreeControlCallbacks : public GameCore::AI::Control::Callbacks {
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;
public:
    // XP2 declaration 0x26b3d20
    BehaviorTreeControlCallbacks(GameCore::AI::BehaviorTree::BehaviorTree * tree);
    // XP2 declaration 0x26b3d50
    virtual const ::String::Basic & GetName() const;
};

} // namespace GameCore::AI::BehaviorTree

class AutoVariableString;
class FAutoArchive;
class FAutoVariableBase;
namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { struct DecisionState; }
namespace GameCore::AI::BehaviorTree { class Factory; }
namespace GameCore::AI::BehaviorTree { class Manager; }
namespace GameCore::AI::BehaviorTree { union NodeData; }
namespace GameCore::AI::BehaviorTree { struct NodeDefinition; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI::Operation { class Operation; }
namespace GameCore::Definition { class NodeDefinition; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetNodeDefinitionDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BehaviorTree::BehaviorTree &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BehaviorTree::BehaviorTree &);
}

namespace GameCore::AI::BehaviorTree {

class BehaviorTree {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BehaviorTree::BehaviorTree &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BehaviorTree::BehaviorTree &);
    friend class Factory;
    friend class Manager;
    static const unsigned int NUM_CHILD_TREES = 10;
    FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::BehaviorTree> m_syncArchive;
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_numNodes;
    FAutoVariable<::Types::Vector<GameCore::AI::BehaviorTree::NodeDefinition, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_definitions;
    FAutoVariable<::Types::Vector<GameCore::AI::BehaviorTree::DecisionState, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_decisionStates;
    FAutoVariable<::Types::Vector<GameCore::AI::BehaviorTree::ACTION_STATE, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_actionStates;
    GameCore::AI::BehaviorTree::BehaviorTree * m_parent;
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_isActive;
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_isTemporary;
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_markForDestroy;
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_allowRecruiting;
    FAutoVariable<bool, GameCore::AI::BehaviorTree::BehaviorTree> m_actionsTaken;
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_controlId;
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_treeId;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> m_requestPriority;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::BehaviorTree::BehaviorTree> m_recruitPriority;
    FAutoVariable<FixedPointT<8>, GameCore::AI::BehaviorTree::BehaviorTree> m_presentValue;
    GameCore::AI::BehaviorTree::BehaviorTreeControlCallbacks m_callbacks;
    GameCore::AI::BehaviorTree::Manager * m_treeManager;
    GameCore::Message::Handle m_onRequestUnitHandle;
    FAutoVariable<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, GameCore::AI::BehaviorTree::BehaviorTree> m_ownerName;
    FAutoVariable<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, GameCore::AI::BehaviorTree::BehaviorTree> m_name;
    FAutoVariable<GameCore::AI::GameModifierAnalysis, GameCore::AI::BehaviorTree::BehaviorTree> m_trigger;
    FAutoVariable<unsigned int, GameCore::AI::BehaviorTree::BehaviorTree> m_operationId;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::BehaviorTree::BehaviorTree> m_managedContracts;
    static bool s_UpdateFunctionsInitialized;
    static GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_SelectorUpdateFunctions;
    static GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::DecisionState &, GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_DecoratorUpdateFunctions;
    static GameCore::IndexList<unsigned int (*)(GameCore::AI::BehaviorTree::ACTION_STATE &, GameCore::AI::BehaviorTree::ACTION_STATE, unsigned int, GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_SelectorParentFunctions;
    static GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_LeafUpdateFunctions;
    static GameCore::IndexList<GameCore::AI::BehaviorTree::ACTION_STATE (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, bool, const GameCore::Player::Instance &, GameCore::AI::BehaviorTree::BehaviorTree &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_DecisionUpdateFunctions;
    static GameCore::IndexList<void (*)(GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::BehaviorTree &, GameCore::AI::BehaviorTree::Manager &, GameCore::Player::Instance &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_ExecuteFunctions;
    static GameCore::IndexList<unsigned int (*)(unsigned int, const GameCore::AI::BehaviorTree::DecisionState &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_NextIndexFunctions;
    static GameCore::IndexList<const char *(*)(const GameCore::AI::BehaviorTree::NodeData &, GameCore::AI::BehaviorTree::ACTION_STATE, const GameCore::AI::BehaviorTree::BehaviorTree &, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> &), GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NodeDefinition>, &GameCore::Definitions::GetNodeDefinitionDefinitions, void> s_LogFunctions;
    BehaviorTree(const GameCore::AI::BehaviorTree::BehaviorTree &);
    GameCore::AI::BehaviorTree::BehaviorTree & operator=(const GameCore::AI::BehaviorTree::BehaviorTree &);
    BehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree &&);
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
    const ::String::Basic & GetOwnerName() const;
    // XP2 declaration 0x26b7760
    const ::String::Basic & GetTreeName() const;
    // XP2 declaration 0x1fe4d20
    void ChangeOwnerName(const ::String::Basic & name);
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
    int CreateChildTree(const ::String::Basic & treeName, const char * tags);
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
    AutoVariableString toString() const;
private:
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
    // Linux XP2 RVA 0x26b8bb0
    static const char * DefaultLogFunction(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE state, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, ::String::Basic & output) { return ""; }
    // XP2 declaration 0x26b3a60
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26b38d0
    void Write(::Serialization::OStream & stream) const;
    // XP2 declaration 0x26b4600
    static void InitializeUpdateFunctions();
};

} // namespace GameCore::AI::BehaviorTree

// Linux XP2 RVA 0x2167520
inline bool GameCore::AI::BehaviorTree::BehaviorTree::CanRecruit() const { return m_allowRecruiting.get(); }

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b8400
inline ACTION_STATE BehaviorTree::GetActionState() const {
    ACTION_STATE result = ACTION_STATE::BT_ERROR;
    if (m_numNodes.get()) result = m_actionStates.get()[0];
    return result;
}

inline void BehaviorTree::AssignTrigger(const GameModifierAnalysis& trigger) {
    m_trigger = trigger;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::ChangeOwnerName(const ::String::Basic& name) {
    m_ownerName = name;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::SetPresentValue(GameCore::FixedPoint value) {
    m_presentValue = value;
}
}
namespace GameCore::AI::BehaviorTree {
inline Control::ControlPriority BehaviorTree::GetRecruitPriority() const {
    if (m_recruitPriority != Control::ControlPriority::CP_INVALID_PRIORITY)
        return m_recruitPriority.get();
    return GetRequestPriority();
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::SetRecruitPriority(GameCore::AI::Control::ControlPriority priority) {
    m_recruitPriority = priority;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::MarkForDestroy() {
    m_markForDestroy = true;
}
}
namespace GameCore::AI::BehaviorTree {
inline const ::String::Basic& BehaviorTree::GetTreeName() const {
    return m_name.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline GameCore::FixedPoint BehaviorTree::GetPresentValue() const {
    return m_presentValue.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline bool BehaviorTree::IsInitialized() const {
    return m_numNodes.get() != 0;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::Activate() {
    m_isActive = true;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::SetAllowRecruiting(bool allow) {
    m_allowRecruiting = allow;
}
}
namespace GameCore::AI::BehaviorTree {
inline void BehaviorTree::MakeTemporary() {
    m_isTemporary = true;
}
}
namespace GameCore::AI::BehaviorTree {
inline FAutoArchive & BehaviorTree::GetAutoArchive() {
    return m_syncArchive;
}
}
inline const GameCore::AI::GameModifierAnalysis & GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const { return m_trigger.get(); }
namespace GameCore::AI::BehaviorTree {
inline IDType BehaviorTree::GetControlId() const {
    return m_parent ? m_parent->GetControlId() : m_controlId.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline IDType BehaviorTree::GetTreeId() const {
    return m_parent ? m_parent->GetTreeId() : m_treeId.get();
}
}
namespace GameCore::AI::BehaviorTree {
inline Control::ControlPriority BehaviorTree::GetRequestPriority() const {
    return m_parent ? m_parent->GetRequestPriority() : m_requestPriority.get();
}
}

namespace GameCore::AI::BehaviorTree {
inline unsigned int BehaviorTree::DefaultNextIndexFunction(unsigned int index, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    return index + 1;
}
}
