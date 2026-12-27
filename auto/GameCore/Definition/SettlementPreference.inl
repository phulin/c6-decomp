#pragma once
#include "GameCore/Definition/SettlementPreference.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::SettlementPreference::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::SettlementPreference::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::SettlementPreference::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::SettlementPreference::GetTypeHash() const {
    return m_PreferenceTypeHash;
}
namespace GameCore::Definition {
inline void SettlementPreference::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * SettlementPreference::GetTypeName() const {
    return m_PreferenceType ? m_PreferenceType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline SettlementPreference::~SettlementPreference() = default;
}
