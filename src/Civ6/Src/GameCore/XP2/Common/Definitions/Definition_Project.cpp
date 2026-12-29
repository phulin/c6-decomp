#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_YieldConversion.parts/Project_YieldConversion.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ProjectAntecedantProjectCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectAntecedantProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> > {
public:
    // XP2 declaration 0x229abe0
    static const char * GetPropertySql();
    // XP2 declaration 0x229ac90
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && antecedantProjectCollectionReference);
};

inline const char * ProjectAntecedantProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ProjectPrereqs as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.PrereqProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ProjectAntecedantProjectCollectionReferencePropertyBuilder::AssignProperty(Project * project, ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    project->SetAntecedantProjectCollectionReference(std::move(antecedantProjectCollectionReference));
}

class ProjectGreatPersonPointsReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectGreatPersonPointsReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_GreatPersonPoint> > {
public:
    // XP2 declaration 0x229af80
    static const char * GetPropertySql();
    // XP2 declaration 0x229b010
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_GreatPersonPointReferenceCollection && greatPersonPointsReference);
};

inline const char * ProjectGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_GreatPersonPoints as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ProjectGreatPersonPointsReferencePropertyBuilder::AssignProperty(Project * project, Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    project->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}

class ProjectPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b300
    static const char * GetPropertySql();
    // XP2 declaration 0x229b310
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * ProjectPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join Projects as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

class ProjectPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b330
    static const char * GetPropertySql();
    // XP2 declaration 0x229b340
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::District * prereqDistrictReference);
};

inline const char * ProjectPrereqDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join Projects as T2 on T2.PrereqDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectPrereqDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::District * value) {
    row->SetPrereqDistrictReference(value);
}

class ProjectPrereqProjectCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectPrereqProjectCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ProjectPrereq> > {
public:
    // XP2 declaration 0x229b360
    static const char * GetPropertySql();
    // XP2 declaration 0x229b370
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::ProjectPrereqReferenceCollection && prereqProjectCollectionReference);
};

inline const char * ProjectPrereqProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ProjectPrereqs as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ProjectPrereqProjectCollectionReferencePropertyBuilder::AssignProperty(Project * project, ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    project->SetPrereqProjectCollectionReference(std::move(prereqProjectCollectionReference));
}

class ProjectPrereqResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b390
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3a0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Resource * prereqResourceReference);
};

inline const char * ProjectPrereqResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Projects as T2 on T2.PrereqResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectPrereqResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Resource * value) {
    row->SetPrereqResourceReference(value);
}

class ProjectPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b3c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b3d0
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * ProjectPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Projects as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class ProjectRequiredBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectRequiredBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b3f0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b400
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * requiredBuildingReference);
};

inline const char * ProjectRequiredBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects as T2 on T2.RequiredBuilding = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectRequiredBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Building * value) {
    row->SetRequiredBuildingReference(value);
}

class ProjectVisualBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ProjectVisualBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b420
    static const char * GetPropertySql();
    // XP2 declaration 0x229b430
    static void AssignProperty(GameCore::Definition::Project * project, const GameCore::Definition::Building * visualBuildingReference);
};

inline const char * ProjectVisualBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join Projects as T2 on T2.VisualBuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ProjectVisualBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project * row, const GameCore::Definition::Building * value) {
    row->SetVisualBuildingReference(value);
}

class ProjectYieldConversionsCollectionReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::ProjectYieldConversionsCollectionReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project_YieldConversion> > {
public:
    // XP2 declaration 0x229b450
    static const char * GetPropertySql();
    // XP2 declaration 0x229b4e0
    static void AssignProperty(GameCore::Definition::Project * project, GameCore::Definition::Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference);
};

inline const char * ProjectYieldConversionsCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_YieldConversions as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void ProjectYieldConversionsCollectionReferencePropertyBuilder::AssignProperty(Project * project, Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    project->SetYieldConversionsCollectionReference(std::move(yieldConversionsCollectionReference));
}

// Linux XP2 RVA 0x227eac0
// Linux XP2 RVA 0x227eba0

// Linux XP2 RVA 0x2205d80
void Project::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x2205e20
void Project::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}

// Linux XP2 RVA 0x2205ea0
void Project::SetPopupText(const char * popupText) {
    if (popupText) m_PopupText = ::String::Basic(popupText);
    else m_PopupText.Clear();
}

// Linux XP2 RVA 0x2205f00
void Project::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2205f70
void Project::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = ::String::Basic(prereqDistrict);
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x2205fe0
void Project::SetPrereqResource(const char * prereqResource) {
    if (prereqResource) m_PrereqResource = ::String::Basic(prereqResource);
    else m_PrereqResource.Clear();
}

// Linux XP2 RVA 0x2206050
void Project::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2206190
void Project::SetVisualBuildingType(const char * visualBuildingType) {
    if (visualBuildingType) m_VisualBuildingType = ::String::Basic(visualBuildingType);
    else m_VisualBuildingType.Clear();
}

// Linux XP2 RVA 0x2206200
Project * ProjectCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2241fc0
    auto* row = new Project();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAdvisorType(nullptr);
    } else {
        row->SetAdvisorType(query->GetText(1));
    }
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetAmenitiesWhileActive(Optional<int>(nullptr));
    } else {
        row->SetAmenitiesWhileActive(Optional<int>(query->GetInt(2)));
    }
    row->SetCost(query->GetInt(3));
    row->SetCostProgressionModel(query->GetText(4));
    row->SetCostProgressionParam1(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetDescription(nullptr);
    } else {
        row->SetDescription(query->GetText(6));
    }
    if (query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaxPlayerInstances(Optional<int>(nullptr));
    } else {
        row->SetMaxPlayerInstances(Optional<int>(query->GetInt(7)));
    }
    row->SetName(query->GetText(8));
    row->SetIsOuterDefenseRepair(query->GetBool(9));
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPopupText(nullptr);
    } else {
        row->SetPopupText(query->GetText(10));
    }
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqDistrict(nullptr);
    } else {
        row->SetPrereqDistrict(query->GetText(12));
    }
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqResource(nullptr);
    } else {
        row->SetPrereqResource(query->GetText(13));
    }
    if (query->ColumnType(14) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(14));
    }
    row->SetProjectType(query->GetText(15));
    if (query->ColumnType(16) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredBuilding(nullptr);
    } else {
        row->SetRequiredBuilding(query->GetText(16));
    }
    row->SetShortName(query->GetText(17));
    row->SetIsSpaceRace(query->GetBool(18));
    row->SetIsUnlocksFromEffect(query->GetBool(19));
    if (query->ColumnType(20) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetVisualBuildingType(nullptr);
    } else {
        row->SetVisualBuildingType(query->GetText(20));
    }
    row->SetIsWMD(query->GetBool(21));
    return row;
}

// Linux XP2 RVA 0x2206660
void ResolveReferences_ProjectAntecedantProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectAntecedantProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206670
void ResolveReferences_ProjectGreatPersonPointsReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_GreatPersonPointCollection & targets) {
    ProjectGreatPersonPointsReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206680
void ResolveReferences_ProjectPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    ProjectPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206690
void ResolveReferences_ProjectPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    ProjectPrereqDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066a0
void ResolveReferences_ProjectPrereqProjectCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ProjectPrereqCollection & targets) {
    ProjectPrereqProjectCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066b0
void ResolveReferences_ProjectPrereqResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    ProjectPrereqResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066c0
void ResolveReferences_ProjectPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    ProjectPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066d0
void ResolveReferences_ProjectRequiredBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectRequiredBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066e0
void ResolveReferences_ProjectVisualBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    ProjectVisualBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22066f0
void ResolveReferences_ProjectYieldConversionsCollectionReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectCollection & rows, const GameCore::Definition::Project_YieldConversionCollection & targets) {
    ProjectYieldConversionsCollectionReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2205de0
void Project::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}

// Linux XP2 RVA 0x2205e80
void Project::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x22060c0
void Project::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206100
void Project::SetRequiredBuilding(const char * requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = ::String::Basic(requiredBuilding);
    else m_RequiredBuilding.Clear();
}

// Linux XP2 RVA 0x2206170
void Project::SetShortName(const char * shortName) {
    if (shortName) m_ShortName = shortName;
    else m_ShortName.Empty();
}

// Linux XP2 RVA 0x2206640
const char * ProjectCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects";
}

// Linux XP2 RVA 0x2206650
const char * ProjectCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdvisorType, AmenitiesWhileActive, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, MaxPlayerInstances, Name, OuterDefenseRepair, PopupText, PrereqCivic, PrereqDistrict, "
           "PrereqResource, PrereqTech, ProjectType, RequiredBuilding, ShortName, SpaceRace, UnlocksFromEffect, "
           "VisualBuildingType, WMD FROM Projects ORDER BY rowid";
}

} // namespace GameCore::Definition
