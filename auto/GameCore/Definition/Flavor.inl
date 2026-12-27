#pragma once
#include "GameCore/Definition/Flavor.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Flavor::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Flavor::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Flavor::GetTypeHash() const {
    return m_FlavorTypeHash;
}
namespace GameCore::Definition {
inline void Flavor::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Flavor::~Flavor() = default;
}
