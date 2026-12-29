#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AiScoutUse::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::AiScoutUse::GetTypeHash() const {
    return m_ScoutUseTypeHash;
}
inline void GameCore::Definition::AiScoutUse::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiScoutUse::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AiScoutUse::SetScoutUseType(const char * scoutUseType) {
    if (scoutUseType) {
        m_ScoutUseType = scoutUseType;
        m_ScoutUseTypeHash = GameCore::Utilities::MakeHash(scoutUseType);
    } else {
        m_ScoutUseType.Empty();
        m_ScoutUseTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void AiScoutUse::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * AiScoutUse::GetTypeName() const {
    return m_ScoutUseType.c_str();
}
}
namespace GameCore::Definition {
}
