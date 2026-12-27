#pragma once
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::GreatWorkSlotType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::GreatWorkSlotType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::GreatWorkSlotType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWorkSlotType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWorkSlotType::GetTypeHash() const {
    return m_GreatWorkSlotTypeHash;
}
namespace GameCore::Definition {
inline void GreatWorkSlotType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkSlotType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatWorkSlotType::GetTypeName() const {
    return m_GreatWorkSlotType.c_str();
}
}
namespace GameCore::Definition {
inline GreatWorkSlotType::~GreatWorkSlotType() = default;
}
