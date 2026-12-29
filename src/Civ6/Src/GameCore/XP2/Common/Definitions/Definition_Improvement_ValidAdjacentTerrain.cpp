#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298cc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298cf0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidAdjacentTerrains as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d20
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Terrain * terrainReference);
};

inline const char * Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Improvement_ValidAdjacentTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * row, const GameCore::Definition::Terrain * value) {
    row->SetTerrainReference(value);
}

// Linux XP2 RVA 0x22006a0
GameCore::Definition::Improvement_ValidAdjacentTerrain * Improvement_ValidAdjacentTerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c6e0
    auto* row = new Improvement_ValidAdjacentTerrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetTerrainType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2200760
void ResolveReferences_Improvement_ValidAdjacentTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200770
void ResolveReferences_Improvement_ValidAdjacentTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidAdjacentTerrain.parts/Improvement_ValidAdjacentTerrain.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200660
void Improvement_ValidAdjacentTerrain::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200680
void Improvement_ValidAdjacentTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
    } else {
        m_TerrainType.Empty();
    }
}

// Linux XP2 RVA 0x2200740
const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidAdjacentTerrains";
}

// Linux XP2 RVA 0x2200750
const char * Improvement_ValidAdjacentTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, TerrainType FROM Improvement_ValidAdjacentTerrains ORDER BY rowid";
}

} // namespace GameCore::Definition
