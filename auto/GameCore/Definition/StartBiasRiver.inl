#pragma once
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
inline void GameCore::Definition::StartBiasRiver::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartBiasRiver::SetTier(int32 tier) {
    this->m_Tier = tier;
}
inline int32 GameCore::Definition::StartBiasRiver::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartBiasRiver::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::StartBiasRiver::GetTypeHash() const {
    return m_CivilizationTypeHash;
}
namespace GameCore::Definition {
inline void StartBiasRiver::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void StartBiasRiver::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }
}
namespace GameCore::Definition {
inline StartBiasRiver::~StartBiasRiver() = default;
}
