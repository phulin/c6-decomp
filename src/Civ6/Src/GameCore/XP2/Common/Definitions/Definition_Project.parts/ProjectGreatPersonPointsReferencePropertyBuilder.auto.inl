#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
namespace GameCore::Definition {
inline const char * ProjectGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_GreatPersonPoints as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ProjectGreatPersonPointsReferencePropertyBuilder::AssignProperty(Project * project, Project_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    project->SetGreatPersonPointsReference(std::move(greatPersonPointsReference));
}
}
