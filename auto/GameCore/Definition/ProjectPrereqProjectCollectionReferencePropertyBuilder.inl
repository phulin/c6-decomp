#pragma once
#include "GameCore/Definition/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
namespace GameCore::Definition {
inline const char * ProjectPrereqProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ProjectPrereqs as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void ProjectPrereqProjectCollectionReferencePropertyBuilder::AssignProperty(Project * project, ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    project->SetPrereqProjectCollectionReference(std::move(prereqProjectCollectionReference));
}
}
