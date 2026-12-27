#pragma once
#include "GameCore/Definition/CivicRandomCost.hpp"
#include "GameCore/Definition/CivicRandomCost.inl"
#include "GameCore/Definition/Civic.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CivicRandomCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CivicRandomCost::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline int32 GameCore::Definition::CivicRandomCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CivicRandomCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CivicRandomCost::SetCivicType(const char * value) {
    if (value) {
        m_CivicType = value;
    } else {
        m_CivicType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CivicRandomCost::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }
}
namespace GameCore::Definition {
inline void CivicRandomCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline CivicRandomCost::~CivicRandomCost() = default;
}
