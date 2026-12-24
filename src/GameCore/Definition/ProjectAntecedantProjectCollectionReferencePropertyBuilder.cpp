#include <utility>
#include "GameCore/Definition/ProjectAntecedantProjectCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229abe0
const char * ProjectAntecedantProjectCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ProjectPrereqs as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.PrereqProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229ac90
void ProjectAntecedantProjectCollectionReferencePropertyBuilder::AssignProperty(Project * project, ProjectPrereqReferenceCollection && antecedantProjectCollectionReference) {
    project->SetAntecedantProjectCollectionReference(std::move(antecedantProjectCollectionReference));
}

} // namespace GameCore::Definition
