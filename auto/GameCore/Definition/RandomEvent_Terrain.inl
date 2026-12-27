#pragma once
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_Terrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::RandomEvent_Terrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_Terrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Terrain::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_Terrain::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_Terrain::~RandomEvent_Terrain() = default;
}
