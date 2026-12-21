#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2112160
int32 GameCore::Definition::TriggeredBehaviorTree::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21124f0
int32 GameCore::Definition::TriggeredBehaviorTree::GetPriority() const {
    return m_Priority;
}

// Linux XP2 RVA 0x2272c40
void GameCore::Definition::TriggeredBehaviorTree::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2272c50
void GameCore::Definition::TriggeredBehaviorTree::SetPriority(int32 priority) {
    this->m_Priority = priority;
}

// Linux XP2 RVA 0x230d320
void GameCore::Definition::TriggeredBehaviorTree::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x230d850
uint32 GameCore::Definition::TriggeredBehaviorTree::GetTypeHash() const {
    return m_TriggerTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2112140
const GameCore::Definition::AiEvent * TriggeredBehaviorTree::GetEventReference() const { return m_EventReference; }

// Linux XP2 RVA 0x21124b0
const char * TriggeredBehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}

// Linux XP2 RVA 0x21124c0
const char * TriggeredBehaviorTree::GetOperationName() const {
    return m_OperationName.IsValid() ? m_OperationName.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x221a4a0
void TriggeredBehaviorTree::SetAIEvent(const char * aIEvent) {
    if (aIEvent) {
        m_AIEvent = aIEvent;
        m_AIEventHash = GameCore::Utilities::MakeHash(aIEvent);
    } else {
        m_AIEvent.Empty();
        m_AIEventHash = 0;
    }
}

// Linux XP2 RVA 0x221a4e0
void TriggeredBehaviorTree::SetOperationName(const char * operationName) {
    if (operationName) m_OperationName = operationName;
    else m_OperationName.Clear();
}

// Linux XP2 RVA 0x221a540
void TriggeredBehaviorTree::SetTreeName(const char * treeName) {
    if (treeName) {
        m_TreeName = treeName;
    } else {
        m_TreeName.Empty();
    }
}

// Linux XP2 RVA 0x221a560
void TriggeredBehaviorTree::SetTriggerType(const char * triggerType) {
    if (triggerType) {
        m_TriggerType = triggerType;
        m_TriggerTypeHash = GameCore::Utilities::MakeHash(triggerType);
    } else {
        m_TriggerType.Empty();
        m_TriggerTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231eaf0
void TriggeredBehaviorTree::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231eb20
const char * TriggeredBehaviorTree::GetTypeName() const {
    return m_TriggerType.c_str();
}

// Linux XP2 RVA 0x2323700
void TriggeredBehaviorTree::SetEventReference(const GameCore::Definition::AiEvent * eventReference) { m_EventReference = eventReference; }

// Linux XP2 RVA 0x2323780
void TriggeredBehaviorTree::SetTreeReference(const GameCore::Definition::BehaviorTree * treeReference) { m_TreeReference = treeReference; }

// Linux XP2 RVA 0x2272bb0
TriggeredBehaviorTree::TriggeredBehaviorTree() = default;

// Linux XP2 RVA 0x2280fc0
// Linux XP2 RVA 0x2281000
TriggeredBehaviorTree::~TriggeredBehaviorTree() = default;

} // namespace GameCore::Definition
