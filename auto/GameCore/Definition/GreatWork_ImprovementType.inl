#pragma once
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.inl"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GreatWork_ImprovementType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWork_ImprovementType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWork_ImprovementType::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}
namespace GameCore::Definition {
inline void GreatWork_ImprovementType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GreatWork_ImprovementType::~GreatWork_ImprovementType() = default;
}
