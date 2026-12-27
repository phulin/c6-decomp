#pragma once
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/GovernmentSlot.inl"
#include "Database/IDatabaseQuery1.hpp"
inline bool GameCore::Definition::GovernmentSlot::IsAllowsAnyPolicy() const {
    return m_AllowsAnyPolicy;
}
inline uint32 GameCore::Definition::GovernmentSlot::GetTypeHash() const {
    return m_GovernmentSlotTypeHash;
}
inline void GameCore::Definition::GovernmentSlot::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernmentSlot::SetIsAllowsAnyPolicy(bool allowsAnyPolicy) {
    this->m_AllowsAnyPolicy = allowsAnyPolicy;
}
inline int32 GameCore::Definition::GovernmentSlot::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GovernmentSlot::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * GovernmentSlot::GetTypeName() const { return m_GovernmentSlotType.c_str(); }
}
namespace GameCore::Definition {
inline void GovernmentSlot::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernmentSlot::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GovernmentSlot::~GovernmentSlot() = default;
}
