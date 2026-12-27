#pragma once
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Happiness_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Happiness_XP1::SetIdentityPerTurnChange(int32 identityPerTurnChange) {
    this->m_IdentityPerTurnChange = identityPerTurnChange;
}
inline void GameCore::Definition::Happiness_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Happiness_XP1::GetTypeHash() const {
    return m_HappinessTypeHash;
}
inline int32 GameCore::Definition::Happiness_XP1::GetIdentityPerTurnChange() const {
    return m_IdentityPerTurnChange;
}
namespace GameCore::Definition {
inline void Happiness_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Happiness_XP1::~Happiness_XP1() = default;
}
