#pragma once
#include "GameCore/Definition/RandomEvent_PillagedBuilding.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_PillagedBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_PillagedBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedBuilding::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedBuilding::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_PillagedBuilding::~RandomEvent_PillagedBuilding() = default;
}
