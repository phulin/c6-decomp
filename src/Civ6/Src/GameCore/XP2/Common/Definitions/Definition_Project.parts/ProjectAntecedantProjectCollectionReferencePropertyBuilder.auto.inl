#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
namespace GameCore::Definition {
inline const char * ProjectAntecedantProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ProjectPrereqs as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.PrereqProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ProjectAntecedantProjectCollectionReferencePropertyBuilder::AssignProperty(Project * project, ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    project->SetAntecedantProjectCollectionReference(std::move(antecedantProjectCollectionReference));
}
}
