#pragma once
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Feature_Floodplain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_Floodplain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Feature_Floodplain::GetTypeHash() const {
    return m_FeatureTypeHash;
}
namespace GameCore::Definition {
inline void Feature_Floodplain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Feature_Floodplain::~Feature_Floodplain() = default;
}
