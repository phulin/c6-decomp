#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.parts/Project_MODE.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d600
const char * Project_MODE::GetTypeName() const {
    return m_ProjectType.c_str();
}

void Project_MODE::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Clear();
        m_ResourceTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206ca0
GameCore::Definition::Project_MODE * Project_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2243500
    auto* row = new Project_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqImprovement(nullptr);
    } else {
        row->SetPrereqImprovement(query->GetText(1));
    }
    row->SetProjectType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetResourceType(nullptr);
    } else {
        row->SetResourceType(query->GetText(3));
    }
    return row;
}

// Linux XP2 RVA 0x2206b60
void Project_MODE::SetPrereqImprovement(const char * prereqImprovement) {
    if (prereqImprovement) {
        m_PrereqImprovement = prereqImprovement;
        m_PrereqImprovementHash = GameCore::Utilities::MakeHash(prereqImprovement);
    } else {
        m_PrereqImprovement.Clear();
        m_PrereqImprovementHash = 0;
    }
}

// Linux XP2 RVA 0x2206be0
void Project_MODE::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206da0
const char * Project_MODECollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Projects_MODE";
}

// Linux XP2 RVA 0x2206db0
const char * Project_MODECollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqImprovement, ProjectType, ResourceType FROM Projects_MODE ORDER BY rowid";
}

} // namespace GameCore::Definition
