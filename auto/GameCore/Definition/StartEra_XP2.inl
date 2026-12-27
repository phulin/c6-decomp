#pragma once
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
inline StartEra_XP2::~StartEra_XP2() = default;
}
