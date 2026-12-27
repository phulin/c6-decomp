#pragma once
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definition/War.inl"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::War::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::War::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::War::GetTypeHash() const {
    return m_WarTypeHash;
}
inline uint32 GameCore::Definition::War::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void War::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * War::GetTypeName() const {
    return m_WarType.c_str();
}
}
namespace GameCore::Definition {
inline War::~War() = default;
}
