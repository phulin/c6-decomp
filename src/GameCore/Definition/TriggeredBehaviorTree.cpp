#include "GameCore/Definition/TriggeredBehaviorTree.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21124b0
const char* TriggeredBehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}

// Linux XP2 RVA 0x21124c0
const char* TriggeredBehaviorTree::GetOperationName() const {
    return m_OperationName ? m_OperationName->c_str() : nullptr;
}

// Linux XP2 RVA 0x221a4a0
void TriggeredBehaviorTree::SetAIEvent(const char* aIEvent) {
    m_AIEvent = aIEvent ? aIEvent : "";
    m_AIEventHash = aIEvent ? GameCore::Utilities::MakeHash(aIEvent) : 0;
}

// Linux XP2 RVA 0x221a4e0
void TriggeredBehaviorTree::SetOperationName(const char* operationName) {
    if (operationName) m_OperationName = operationName;
    else m_OperationName.reset();
}

// Linux XP2 RVA 0x221a540
void TriggeredBehaviorTree::SetTreeName(const char* treeName) {
    m_TreeName = treeName ? treeName : "";
}

// Linux XP2 RVA 0x221a560
void TriggeredBehaviorTree::SetTriggerType(const char* triggerType) {
    m_TriggerType = triggerType ? triggerType : "";
    m_TriggerTypeHash = triggerType ? GameCore::Utilities::MakeHash(triggerType) : 0;
}

// Linux XP2 RVA 0x2272bb0
TriggeredBehaviorTree::TriggeredBehaviorTree() = default;

// Linux XP2 RVA 0x2280fc0
// Linux XP2 RVA 0x2281000
TriggeredBehaviorTree::~TriggeredBehaviorTree() = default;

// Linux XP2 RVA 0x231eaf0
void TriggeredBehaviorTree::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231eb20
const char* TriggeredBehaviorTree::GetTypeName() const {
    return m_TriggerType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2112160
    [[nodiscard]] std::int32_t TriggeredBehaviorTree::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2272c40
    void TriggeredBehaviorTree::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230d320
    void TriggeredBehaviorTree::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x230d850
    [[nodiscard]] std::uint32_t TriggeredBehaviorTree::GetTypeHash() const { return m_TriggerTypeHash; }

    // Linux XP2 RVA 0x21124f0
    [[nodiscard]] std::int32_t TriggeredBehaviorTree::GetPriority() const { return m_Priority; }

    // Linux XP2 RVA 0x2272c50
    void TriggeredBehaviorTree::SetPriority(std::int32_t priority) { m_Priority = priority; }

    // Linux XP2 RVA 0x2112140
    [[nodiscard]] const AiEvent* TriggeredBehaviorTree::GetEventReference() const { return m_EventReference; }

    // Linux XP2 RVA 0x2323700
    void TriggeredBehaviorTree::SetEventReference(const AiEvent* eventReference) { m_EventReference = eventReference; }

    // Linux XP2 RVA 0x2323780
    void TriggeredBehaviorTree::SetTreeReference(const BehaviorTree* treeReference) { m_TreeReference = treeReference; }

    [[nodiscard]] const BehaviorTree* TriggeredBehaviorTree::tree_reference() const { return m_TreeReference; }

}
