#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_ResourceCost.parts/Project_ResourceCost.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Project_ResourceCostProjectReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostProjectReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b960
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9a0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Project * projectReference);
};

inline const char * Project_ResourceCostProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Project_ResourceCosts as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_ResourceCostProjectReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost * row, const GameCore::Definition::Project * value) {
    row->SetProjectReference(value);
}

class Project_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Project_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229b9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229b9d0
    static void AssignProperty(GameCore::Definition::Project_ResourceCost * project_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

inline const char * Project_ResourceCostResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Project_ResourceCosts as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Project_ResourceCostResourceReferencePropertyBuilder::AssignProperty(GameCore::Definition::Project_ResourceCost * row, const GameCore::Definition::Resource * value) {
    row->SetResourceReference(value);
}

// Linux XP2 RVA 0x2206e00
GameCore::Definition::Project_ResourceCost * Project_ResourceCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243590
    auto* row = new Project_ResourceCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetProjectType(query->GetText(1));
    row->SetResourceType(query->GetText(2));
    row->SetStartProductionCost(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x2206ee0
void ResolveReferences_Project_ResourceCostProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ProjectCollection & targets) {
    Project_ResourceCostProjectReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206ef0
void ResolveReferences_Project_ResourceCostResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_ResourceCostCollection & rows, const GameCore::Definition::ResourceCollection & targets) {
    Project_ResourceCostResourceReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2206dc0
void Project_ResourceCost::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}

// Linux XP2 RVA 0x2206de0
void Project_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2206ec0
const char * Project_ResourceCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Project_ResourceCosts";
}

// Linux XP2 RVA 0x2206ed0
const char * Project_ResourceCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ProjectType, ResourceType, StartProductionCost FROM Project_ResourceCosts ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
