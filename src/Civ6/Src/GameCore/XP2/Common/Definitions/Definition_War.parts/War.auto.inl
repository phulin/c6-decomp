#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.parts/War.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::War::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::War::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::War::GetTypeHash() const {
    return m_WarTypeHash;
}
inline uint32 GameCore::Definition::War::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void War::SetWarType(const char * warType) {
    if (warType) {
        m_WarType = warType;
        m_WarTypeHash = GameCore::Utilities::MakeHash(warType);
    } else {
        m_WarType.Empty();
        m_WarTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void War::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * War::GetTypeName() const {
    return m_WarType.c_str();
}
}
namespace GameCore::Definition {
}
