#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.parts/GovernmentSlot.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void GovernmentSlot::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
