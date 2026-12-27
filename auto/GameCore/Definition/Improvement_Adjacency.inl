#pragma once
#include "GameCore/Definition/Improvement_Adjacency.hpp"
#include "GameCore/Definition/Improvement_Adjacency.inl"
#include "GameCore/Definition/Adjacency_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Improvement_Adjacency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Improvement_Adjacency::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_Adjacency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Improvement_Adjacency::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_Adjacency::SetYieldChangeId(const char * yieldChangeId) {
    if (yieldChangeId) {
        m_YieldChangeId = yieldChangeId;
    } else {
        m_YieldChangeId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_Adjacency::SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference) { m_YieldChangeReference = yieldChangeReference; }
}
namespace GameCore::Definition {
inline void Improvement_Adjacency::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Improvement_Adjacency::GetYieldChangeId() const { return m_YieldChangeId.c_str(); }
}
namespace GameCore::Definition {
inline Improvement_Adjacency::~Improvement_Adjacency() = default;
}
