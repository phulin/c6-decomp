#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eaef0
void BehaviorTree::SetTreeName(const char* treeName) {
    m_TreeName = treeName ? treeName : "";
    m_TreeNameHash = treeName ? GameCore::Utilities::MakeHash(treeName) : 0;
}

// Linux XP2 RVA 0x2222d90
BehaviorTree::BehaviorTree() = default;

// Linux XP2 RVA 0x2278b40
// Linux XP2 RVA 0x2278b70
BehaviorTree::~BehaviorTree() = default;

// Linux XP2 RVA 0x231ae60
void BehaviorTree::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x26e22b0
const char* BehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2283d30
    [[nodiscard]] std::int32_t BehaviorTree::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2222de0
    void BehaviorTree::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x26e22a0
    [[nodiscard]] std::uint32_t BehaviorTree::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22ae560
    void BehaviorTree::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x26e38f0
    [[nodiscard]] std::uint32_t BehaviorTree::GetTreeNameHash() const { return m_TreeNameHash; }

    // Linux XP2 RVA 0x2283fb0
    void BehaviorTree::SetTriggerCollection(TriggeredBehaviorTreeReferenceCollection&& triggerCollection) { m_TriggerCollection = std::move(triggerCollection); }

    [[nodiscard]] const TriggeredBehaviorTreeReferenceCollection& BehaviorTree::trigger_collection() const { return m_TriggerCollection; }

}
