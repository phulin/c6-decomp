#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
namespace GameCore::Definition {
inline const char * ProjectYieldConversionsCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_YieldConversions as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ProjectYieldConversionsCollectionReferencePropertyBuilder::AssignProperty(Project * project, Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    project->SetYieldConversionsCollectionReference(std::move(yieldConversionsCollectionReference));
}
}
