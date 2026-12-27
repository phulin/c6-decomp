#pragma once
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::MomentIllustrationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MomentIllustrationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MomentIllustrationType::GetTypeHash() const {
    return m_MomentIllustrationTypeHash;
}
namespace GameCore::Definition {
inline void MomentIllustrationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline MomentIllustrationType::~MomentIllustrationType() = default;
}
