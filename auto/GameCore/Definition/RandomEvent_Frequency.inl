#pragma once
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_Frequency::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Frequency::SetOccurrencesPerGame(float occurrencesPerGame) {
    this->m_OccurrencesPerGame = occurrencesPerGame;
}
inline int32 GameCore::Definition::RandomEvent_Frequency::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_Frequency::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Frequency::GetRealismSettingTypeHash() const {
    return m_RealismSettingTypeHash;
}
inline float GameCore::Definition::RandomEvent_Frequency::GetOccurrencesPerGame() const {
    return m_OccurrencesPerGame;
}
namespace GameCore::Definition {
inline void RandomEvent_Frequency::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_Frequency::~RandomEvent_Frequency() = default;
}
