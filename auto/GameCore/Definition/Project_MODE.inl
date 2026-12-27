#pragma once
#include "GameCore/Definition/Project_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Project_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project_MODE::GetTypeHash() const {
    return m_ProjectTypeHash;
}
inline uint32 GameCore::Definition::Project_MODE::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}
namespace GameCore::Definition {
inline void Project_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Project_MODE::~Project_MODE() = default;
}
