#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidTerrain.parts/Improvement_ValidTerrain.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_ValidTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f10
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Improvement * improvementReference);
};

inline const char * Improvement_ValidTerrainImprovementReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvements as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.ImprovementType = T1.ImprovementType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidTerrainImprovementReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * row, const GameCore::Definition::Improvement * value) {
    row->SetImprovementReference(value);
}

class Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f40
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class Improvement_ValidTerrainPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f70
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class Improvement_ValidTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298fa0
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Terrain * terrainReference);
};

inline const char * Improvement_ValidTerrainTerrainReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Terrains as T1 "
           "inner join Improvement_ValidTerrains as T2 on T2.TerrainType = T1.TerrainType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidTerrainTerrainReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidTerrain * row, const GameCore::Definition::Terrain * value) {
    row->SetTerrainReference(value);
}

// Linux XP2 RVA 0x2200ca0
void Improvement_ValidTerrain::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200d00
void Improvement_ValidTerrain::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2200d80
GameCore::Definition::Improvement_ValidTerrain * Improvement_ValidTerrainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223d100
    auto* row = new Improvement_ValidTerrain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(2));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(3));
    }
    row->SetTerrainType(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x2200ec0
void ResolveReferences_Improvement_ValidTerrainImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::ImprovementCollection & targets) {
    Improvement_ValidTerrainImprovementReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ed0
void ResolveReferences_Improvement_ValidTerrainPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ee0
void ResolveReferences_Improvement_ValidTerrainPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    Improvement_ValidTerrainPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200ef0
void ResolveReferences_Improvement_ValidTerrainTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidTerrainCollection & rows, const GameCore::Definition::TerrainCollection & targets) {
    Improvement_ValidTerrainTerrainReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2200c80
void Improvement_ValidTerrain::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.Empty();
}

// Linux XP2 RVA 0x2200d60
void Improvement_ValidTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) m_TerrainType = terrainType;
    else m_TerrainType.Empty();
}

// Linux XP2 RVA 0x2200ea0
const char * Improvement_ValidTerrainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Improvement_ValidTerrains";
}

// Linux XP2 RVA 0x2200eb0
const char * Improvement_ValidTerrainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, PrereqCivic, PrereqTech, TerrainType FROM Improvement_ValidTerrains "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
