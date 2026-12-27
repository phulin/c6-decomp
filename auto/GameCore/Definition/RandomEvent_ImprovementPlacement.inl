#pragma once
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.hpp"
#include "GameCore/Definition/RandomEvent_ImprovementPlacement.inl"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_ImprovementPlacement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_ImprovementPlacement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void RandomEvent_ImprovementPlacement::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_ImprovementPlacement::~RandomEvent_ImprovementPlacement() = default;
}
