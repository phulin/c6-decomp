#pragma once
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
inline void GameCore::Definition::Terrain_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Terrain_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline void GameCore::Definition::Terrain_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Terrain_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Terrain_YieldChange::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
inline uint32 GameCore::Definition::Terrain_YieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
inline int32 GameCore::Definition::Terrain_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
namespace GameCore::Definition {
inline void Terrain_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Terrain_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline Terrain_YieldChange::~Terrain_YieldChange() = default;
}
