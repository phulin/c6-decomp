#pragma once
#include "GameCore/Definition/GovernmentTier.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GovernmentTier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernmentTier::SetSorting(int32 sorting) {
    this->m_Sorting = sorting;
}
inline int32 GameCore::Definition::GovernmentTier::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernmentTier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GovernmentTier::GetTypeHash() const {
    return m_TierTypeHash;
}
inline uint32 GameCore::Definition::GovernmentTier::GetTierTypeHash() const {
    return m_TierTypeHash;
}
inline int32 GameCore::Definition::GovernmentTier::GetSorting() const {
    return m_Sorting;
}
inline uint32 GameCore::Definition::GovernmentTier::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void GovernmentTier::SetTierType(const char * tierType) {
    if (tierType) {
        m_TierType = tierType;
        m_TierTypeHash = GameCore::Utilities::MakeHash(tierType);
    } else {
        m_TierType.Empty();
        m_TierTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GovernmentTier::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GovernmentTier::~GovernmentTier() = default;
}
namespace GameCore::Definition {
inline const GovernmentReferenceCollection & GovernmentTier::GetGovernmentsOfTier() const {
    return m_GovernmentsOfTier;
}
}
namespace GameCore::Definition {
inline void GovernmentTier::SetGovernmentsOfTier(GovernmentReferenceCollection && governmentsOfTier) {
    m_GovernmentsOfTier = std::move(governmentsOfTier);
}
}
