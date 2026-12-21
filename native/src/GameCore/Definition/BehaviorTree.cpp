#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/BehaviorTree.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2222de0
void GameCore::Definition::BehaviorTree::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2283d30
int32 GameCore::Definition::BehaviorTree::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ae560
void GameCore::Definition::BehaviorTree::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x26e22a0
uint32 GameCore::Definition::BehaviorTree::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x26e38f0
uint32 GameCore::Definition::BehaviorTree::GetTreeNameHash() const {
    return m_TreeNameHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eaef0
void BehaviorTree::SetTreeName(const char * treeName) {
    if (treeName) {
        m_TreeName = treeName;
        m_TreeNameHash = GameCore::Utilities::MakeHash(treeName);
    } else {
        m_TreeName.Empty();
        m_TreeNameHash = 0;
    }
}

// Linux XP2 RVA 0x231ae60
void BehaviorTree::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x26e22b0
const char * BehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}

// Linux XP2 RVA 0x2222d90
BehaviorTree::BehaviorTree() = default;

// Linux XP2 RVA 0x2278b40
// Linux XP2 RVA 0x2278b70
BehaviorTree::~BehaviorTree() = default;

// Linux XP2 RVA 0x2283fb0
void BehaviorTree::SetTriggerCollection(TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    m_TriggerCollection = std::move(triggerCollection);
}

} // namespace GameCore::Definition
