#pragma once
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernmentBonusName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernmentBonusName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernmentBonusName::GetTypeHash() const {
    return m_GovernmentBonusTypeHash;
}
inline uint32 GameCore::Definition::GovernmentBonusName::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void GovernmentBonusName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GovernmentBonusName::GetTypeName() const {
    return m_GovernmentBonusType.c_str();
}
}
namespace GameCore::Definition {
inline GovernmentBonusName::~GovernmentBonusName() = default;
}
