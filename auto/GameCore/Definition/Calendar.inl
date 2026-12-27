#pragma once
#include "GameCore/Definition/Calendar.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Calendar::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Calendar::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Calendar::GetTypeHash() const {
    return m_CalendarTypeHash;
}
namespace GameCore::Definition {
inline void Calendar::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Calendar::~Calendar() = default;
}
