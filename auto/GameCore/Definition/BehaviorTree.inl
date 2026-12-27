#pragma once
#include "GameCore/Definition/BehaviorTree.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BehaviorTree::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BehaviorTree::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BehaviorTree::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BehaviorTree::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::BehaviorTree::GetTreeNameHash() const {
    return m_TreeNameHash;
}
namespace GameCore::Definition {
inline void BehaviorTree::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * BehaviorTree::GetTreeName() const {
    return m_TreeName.c_str();
}
}
namespace GameCore::Definition {
inline BehaviorTree::~BehaviorTree() = default;
}
namespace GameCore::Definition {
inline void BehaviorTree::SetTriggerCollection(TriggeredBehaviorTreeReferenceCollection && triggerCollection) {
    m_TriggerCollection = std::move(triggerCollection);
}
}
