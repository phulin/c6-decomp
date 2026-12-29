#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::BoostName::GetBoostValue() const {
    return m_BoostValue;
}
inline void GameCore::Definition::BoostName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BoostName::SetBoostValue(int32 boostValue) {
    this->m_BoostValue = boostValue;
}
inline int32 GameCore::Definition::BoostName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BoostName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BoostName::GetTypeHash() const {
    return m_BoostTypeHash;
}
namespace GameCore::Definition {
inline void BoostName::SetBoostType(const char * boostType) {
    if (boostType) {
        m_BoostType = boostType;
        m_BoostTypeHash = GameCore::Utilities::MakeHash(boostType);
    } else {
        m_BoostType.Empty();
        m_BoostTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void BoostName::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
