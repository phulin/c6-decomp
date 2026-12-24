#include <utility>
#include "GameCore/Definition/ProjectPrereqProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b360
const char * ProjectPrereqProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ProjectPrereqs as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229b370
void ProjectPrereqProjectCollectionReferencePropertyBuilder::AssignProperty(Project * project, ProjectPrereqReferenceCollection && prereqProjectCollectionReference) {
    project->SetPrereqProjectCollectionReference(std::move(prereqProjectCollectionReference));
}

} // namespace GameCore::Definition
