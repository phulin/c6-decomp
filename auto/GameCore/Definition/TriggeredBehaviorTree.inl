#pragma once
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::TriggeredBehaviorTree::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline int32 GameCore::Definition::TriggeredBehaviorTree::GetPriority() const {
    return m_Priority;
}
inline void GameCore::Definition::TriggeredBehaviorTree::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TriggeredBehaviorTree::SetPriority(int32 priority) {
    this->m_Priority = priority;
}
inline void GameCore::Definition::TriggeredBehaviorTree::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::TriggeredBehaviorTree::GetTypeHash() const {
    return m_TriggerTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::AiEvent * TriggeredBehaviorTree::GetEventReference() const { return m_EventReference; }
}
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}
}
namespace GameCore::Definition {
inline const char * TriggeredBehaviorTree::GetOperationName() const {
    return m_OperationName.IsValid() ? m_OperationName.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::SetAIEvent(const char * aIEvent) {
    if (aIEvent) {
        m_AIEvent = aIEvent;
        m_AIEventHash = GameCore::Utilities::MakeHash(aIEvent);
    } else {
        m_AIEvent.Empty();
        m_AIEventHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::SetTreeName(const char * treeName) {
    if (treeName) {
        m_TreeName = treeName;
    } else {
        m_TreeName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
        m_TriggerTypeHash = GameCore::Utilities::MakeHash(triggerType);
    } else {
        m_TriggerType.Empty();
        m_TriggerTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::SetEventReference(const GameCore::Definition::AiEvent * eventReference) { m_EventReference = eventReference; }
}
namespace GameCore::Definition {
inline void TriggeredBehaviorTree::SetTreeReference(const GameCore::Definition::BehaviorTree * treeReference) { m_TreeReference = treeReference; }
}
namespace GameCore::Definition {
inline TriggeredBehaviorTree::~TriggeredBehaviorTree() = default;
}
