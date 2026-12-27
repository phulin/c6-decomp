#pragma once
#include "GameCore/Definition/RandomEvent_DamagedUnit.hpp"
#include "GameCore/Definition/RandomEvent_DamagedUnit.inl"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_DamagedUnit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_DamagedUnit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomEvent_DamagedUnit::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_DamagedUnit::~RandomEvent_DamagedUnit() = default;
}
