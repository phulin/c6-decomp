#pragma once
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GreatWork_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWork_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWork_MODE::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}
inline uint32 GameCore::Definition::GreatWork_MODE::GetRequiredGovernorHash() const {
    return m_RequiredGovernorHash;
}
namespace GameCore::Definition {
inline void GreatWork_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GreatWork_MODE::~GreatWork_MODE() = default;
}
