#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBuilding.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartingBuildingBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23211b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211c0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Building * buildingReference);
};

inline const char * StartingBuildingBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join StartingBuildings as T2 on T2.Building = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBuildingBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

class StartingBuildingDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23211e0
    static const char * GetPropertySql();
    // XP2 declaration 0x23211f0
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Difficulty * difficultyReference);
};

inline const char * StartingBuildingDifficultyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Difficulties as T1 "
           "inner join StartingBuildings as T2 on T2.MinDifficulty = T1.DifficultyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBuildingDifficultyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * row, const GameCore::Definition::Difficulty * value) {
    row->SetDifficultyReference(value);
}

class StartingBuildingDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321210
    static const char * GetPropertySql();
    // XP2 declaration 0x2321220
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::District * districtReference);
};

inline const char * StartingBuildingDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join StartingBuildings as T2 on T2.District = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBuildingDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

class StartingBuildingEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBuildingEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321240
    static const char * GetPropertySql();
    // XP2 declaration 0x2321250
    static void AssignProperty(GameCore::Definition::StartingBuilding * startingBuilding, const GameCore::Definition::Era * eraReference);
};

inline const char * StartingBuildingEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingBuildings as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBuildingEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBuilding * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

// Linux XP2 RVA 0x2218760
void StartingBuilding::SetDistrict(const char * district) {
    if (district) m_District = district;
    else m_District.Clear();
}

// Linux XP2 RVA 0x22187e0
void StartingBuilding::SetMinDifficulty(const char * minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.Clear();
}

// Linux XP2 RVA 0x2218840
GameCore::Definition::StartingBuilding * StartingBuildingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f5c0
    auto* row = new StartingBuilding();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuilding(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDistrict(nullptr);
    } else {
        row->SetDistrict(query->GetText(2));
    }
    row->SetEra(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinDifficulty(nullptr);
    } else {
        row->SetMinDifficulty(query->GetText(4));
    }
    row->SetIsMinorOnly(query->GetBool(5));
    return row;
}

// Linux XP2 RVA 0x2211b80
void ResolveReferences_StartingBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    StartingBuildingBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b90
void ResolveReferences_StartingBuildingDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::DifficultyCollection & targets) {
    StartingBuildingDifficultyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211ba0
void ResolveReferences_StartingBuildingDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    StartingBuildingDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211bb0
void ResolveReferences_StartingBuildingEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBuildingEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218740
void StartingBuilding::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}

// Linux XP2 RVA 0x22187c0
void StartingBuilding::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x2218980
const char * StartingBuildingCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBuildings";
}

// Linux XP2 RVA 0x2218990
const char * StartingBuildingCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, District, Era, MinDifficulty, MinorOnly FROM StartingBuildings ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
