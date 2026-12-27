#pragma once
#include "GameCore/Definition/Month.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Month::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Month::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Month::GetTypeHash() const {
    return m_MonthTypeHash;
}
namespace GameCore::Definition {
inline void Month::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Month::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Month::~Month() = default;
}
