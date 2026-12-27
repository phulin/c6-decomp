#pragma once
#include "GameCore/Definition/SavingType.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::SavingType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::SavingType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::SavingType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::SavingType::GetTypeHash() const {
    return m_SavingTypeHash;
}
namespace GameCore::Definition {
inline void SavingType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline SavingType::~SavingType() = default;
}
