#pragma once
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_YieldsOutsideTerritory::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Improvement_YieldsOutsideTerritory::GetTypeHash() const {
    return m_ImprovementTypeHash;
}
inline uint32 GameCore::Definition::Improvement_YieldsOutsideTerritory::GetImprovementTypeHash() const {
    return m_ImprovementTypeHash;
}
namespace GameCore::Definition {
inline void Improvement_YieldsOutsideTerritory::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Improvement_YieldsOutsideTerritory::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Improvement_YieldsOutsideTerritory::~Improvement_YieldsOutsideTerritory() = default;
}
