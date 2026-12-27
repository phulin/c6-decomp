#pragma once
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/RandomEvent_Yield.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Optional.inl"
inline void GameCore::Definition::RandomEvent_Yield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Yield::SetAmount(int32 amount) {
    this->m_Amount = amount;
}
inline void GameCore::Definition::RandomEvent_Yield::SetPercentage(int32 percentage) {
    this->m_Percentage = percentage;
}
inline void GameCore::Definition::RandomEvent_Yield::SetIsReplaceFeature(bool replaceFeature) {
    this->m_ReplaceFeature = replaceFeature;
}
inline int32 GameCore::Definition::RandomEvent_Yield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_Yield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomEvent_Yield::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_Yield::~RandomEvent_Yield() = default;
}
namespace GameCore::Definition {
inline void RandomEvent_Yield::SetTurn(const GameCore::Optional<int> & turn) {
    m_Turn = turn;
}
}
