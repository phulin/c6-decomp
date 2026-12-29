#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Improvement_ValidTerrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidTerrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Improvement_ValidTerrain::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement * Improvement_ValidTerrain::GetImprovementReference() const { return m_ImprovementReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.Empty();
}
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) m_TerrainType = terrainType;
    else m_TerrainType.Empty();
}
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidTerrain::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetTerrainType() const { return m_TerrainType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetImprovementType() const { return m_ImprovementType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Improvement_ValidTerrain::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Improvement_ValidTerrain::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Improvement_ValidTerrain::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
}
