#pragma once
#include "GameCore/Definition/BeliefClass.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::BeliefClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::BeliefClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BeliefClass::SetAdoptionOrder(int32 adoptionOrder) {
    this->m_AdoptionOrder = adoptionOrder;
}
inline void GameCore::Definition::BeliefClass::SetMaxInReligion(int32 maxInReligion) {
    this->m_MaxInReligion = maxInReligion;
}
inline int32 GameCore::Definition::BeliefClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BeliefClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BeliefClass::GetTypeHash() const {
    return m_BeliefClassTypeHash;
}
inline int32 GameCore::Definition::BeliefClass::GetMaxInReligion() const {
    return m_MaxInReligion;
}
namespace GameCore::Definition {
inline void BeliefClass::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BeliefClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline BeliefClass::~BeliefClass() = default;
}
