#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::StartEra_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartEra_XP2::SetDiploVP(int32 diploVP) {
    this->m_DiploVP = diploVP;
}
inline void GameCore::Definition::StartEra_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::StartEra_XP2::GetTypeHash() const {
    return m_EraTypeHash;
}
namespace GameCore::Definition {
inline void StartEra_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
