#pragma once
#include "GameCore/Definition/BehaviorTree.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline void BehaviorTree::SetTreeName(const char * treeName) {
    if (treeName) {
        m_TreeName = treeName;
        m_TreeNameHash = GameCore::Utilities::MakeHash(treeName);
    } else {
        m_TreeName.Empty();
        m_TreeNameHash = 0;
    }
}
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
