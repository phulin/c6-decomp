#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_BuildingCost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyScoreSource.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Project_XP2BuildingCostCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2BuildingCostCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_BuildingCost> > {
public:
    // XP2 declaration 0x229b9f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bab0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::Project_BuildingCostReferenceCollection && buildingCostCollectionReference);
};

inline const char * Project_XP2BuildingCostCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_BuildingCosts as T1 "
           "inner join Projects_XP2 as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void Project_XP2BuildingCostCollectionReferencePropertyBuilder::AssignProperty(Project_XP2 * project_XP2, Project_BuildingCostReferenceCollection && buildingCostCollectionReference) {
    project_XP2->SetBuildingCostCollectionReference(std::move(buildingCostCollectionReference));
}

class Project_XP2CreateBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2CreateBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bd90
    static const char * GetPropertySql();
    // XP2 declaration 0x229bda0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * createBuildingReference);
};

inline const char * Project_XP2CreateBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects_XP2 as T2 on T2.CreateBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_XP2CreateBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetCreateBuildingReference(value);
}

class Project_XP2EmergencyScoreCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Project_XP2EmergencyScoreCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyScoreSource> > {
public:
    // XP2 declaration 0x229bdc0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bdd0
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, GameCore::Definition::EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference);
};

inline const char * Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyScoreSources as T1 "
           "inner join Projects_XP2 as T2 on T2.ProjectType = T1.FromProject "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::AssignProperty(Project_XP2 * project_XP2, EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference) {
    project_XP2->SetEmergencyScoreCollectionReference(std::move(emergencyScoreCollectionReference));
}

class Project_XP2RequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_XP2RequiredBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bdf0
    static const char * GetPropertySql();
    // XP2 declaration 0x229be00
    static void AssignProperty(GameCore::Definition::Project_XP2 * project_XP2, const GameCore::Definition::Building * requiredBuildingReference);
};

inline const char * Project_XP2RequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects_XP2 as T2 on T2.RequiredBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_XP2RequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_XP2 * row, const GameCore::Definition::Building * value) {
    row->SetRequiredBuildingReference(value);
}

// Linux XP2 RVA 0x2207020
void Project_XP2::SetCreateBuilding(const char * createBuilding) {
    if (createBuilding) {
        m_CreateBuilding = createBuilding;
        m_CreateBuildingHash = GameCore::Utilities::MakeHash(createBuilding);
    } else {
        m_CreateBuilding.Clear();
        m_CreateBuildingHash = 0;
    }
}

// Linux XP2 RVA 0x22070e0
void Project_XP2::SetRequiredBuilding(const char * requiredBuilding) {
    if (requiredBuilding) {
        m_RequiredBuilding = requiredBuilding;
        m_RequiredBuildingHash = GameCore::Utilities::MakeHash(requiredBuilding);
    } else {
        m_RequiredBuilding.Clear();
        m_RequiredBuildingHash = 0;
    }
}

// Linux XP2 RVA 0x231d6b0
const char * Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}

// Linux XP2 RVA 0x2207160
Project_XP2 * Project_XP2CollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243880
    auto* row = new Project_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetCreateBuilding(nullptr);
    } else {
        row->SetCreateBuilding(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsFullyPoweredWhileActive(Optional<bool>(nullptr));
    } else {
        row->SetIsFullyPoweredWhileActive(Optional<bool>(query->GetBool(2)));
    }
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxSimultaneousInstances(Optional<int>(nullptr));
    } else {
        row->SetMaxSimultaneousInstances(Optional<int>(query->GetInt(3)));
    }
    row->SetProjectType(query->GetText(4));
    row->SetReligiousPressureModifier(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredBuilding(nullptr);
    } else {
        row->SetRequiredBuilding(query->GetText(6));
    }
    row->SetRequiredPowerWhileActive(query->GetInt(7));
    row->SetIsUnlocksFromEffect(query->GetBool(8));
    return row;
}

// Linux XP2 RVA 0x22073c0
void ResolveReferences_Project_XP2BuildingCostCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::Project_BuildingCostCollection & targets) {
    Project_XP2BuildingCostCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073d0
void ResolveReferences_Project_XP2CreateBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2CreateBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073e0
void ResolveReferences_Project_XP2EmergencyScoreCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::EmergencyScoreSourceCollection & targets) {
    Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22073f0
void ResolveReferences_Project_XP2RequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_XP2Collection & rows, const GameCore::Definition::BuildingCollection & targets) {
    Project_XP2RequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22070a0
void Project_XP2::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22073a0
const char * Project_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_XP2";
}

// Linux XP2 RVA 0x22073b0
const char * Project_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CreateBuilding, FullyPoweredWhileActive, MaxSimultaneousInstances, ProjectType, "
           "ReligiousPressureModifier, RequiredBuilding, RequiredPowerWhileActive, UnlocksFromEffect FROM "
           "Projects_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
