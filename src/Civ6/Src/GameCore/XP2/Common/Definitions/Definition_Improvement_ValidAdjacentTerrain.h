#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Terrain; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_TerrainType;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Terrain * m_TerrainReference;
public:
    // XP2 declaration 0x223c6e0
    Improvement_ValidAdjacentTerrain() = default;
    // XP2 declaration 0x227d820
    // XP2 declaration 0x227d850
    Improvement_ValidAdjacentTerrain(const GameCore::Definition::Improvement_ValidAdjacentTerrain &);
    Improvement_ValidAdjacentTerrain(GameCore::Definition::Improvement_ValidAdjacentTerrain &&);
    GameCore::Definition::Improvement_ValidAdjacentTerrain & operator=(const GameCore::Definition::Improvement_ValidAdjacentTerrain &);
    GameCore::Definition::Improvement_ValidAdjacentTerrain & operator=(GameCore::Definition::Improvement_ValidAdjacentTerrain &&);
    // XP2 declaration 0x2297bf0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223c740
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dfcf0
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200660
    void SetImprovementType(const char * improvementType);
    const char * GetTerrainType() const;
    // XP2 declaration 0x2200680
    void SetTerrainType(const char * terrainType);
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298d00
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a3e460
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x2298d30
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x231cb40
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidAdjacentTerrain; }

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrainCollectionBuilder {
public:
    // XP2 declaration 0x22006a0
    static GameCore::Definition::Improvement_ValidAdjacentTerrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200750
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2200760
void ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & improvement_ValidAdjacentTerrain, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x2200770
void ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & improvement_ValidAdjacentTerrain, const GameCore::Definition::TerrainCollection & terrainDefinitions);

} // namespace GameCore::Definition
