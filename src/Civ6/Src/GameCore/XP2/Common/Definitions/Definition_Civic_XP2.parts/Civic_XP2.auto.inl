#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic_XP2.parts/Civic_XP2.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Civic_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Civic_XP2::SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete) {
    this->m_HiddenUntilPrereqComplete = hiddenUntilPrereqComplete;
}
inline void GameCore::Definition::Civic_XP2::SetIsRandomPrereqs(bool randomPrereqs) {
    this->m_RandomPrereqs = randomPrereqs;
}
inline void GameCore::Definition::Civic_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Civic_XP2::GetTypeHash() const {
    return m_CivicTypeHash;
}
inline bool GameCore::Definition::Civic_XP2::IsHiddenUntilPrereqComplete() const {
    return m_HiddenUntilPrereqComplete;
}
namespace GameCore::Definition {
inline void Civic_XP2::SetCivicType(const char * value) {
    if (value) {
        m_CivicType = value;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(value);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Civic_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
