#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentTerrain::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
    } else {
        m_TerrainType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentTerrain::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Terrain * Improvement_ValidAdjacentTerrain::GetTerrainReference() const { return m_TerrainReference; }
}
namespace GameCore::Definition {
}
