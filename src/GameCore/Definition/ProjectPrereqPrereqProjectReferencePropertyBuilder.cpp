#include "GameCore/Definition/ProjectPrereqPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/project_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b7d0
const char* ProjectPrereqPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join ProjectPrereqs as T2 on T2.PrereqProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b800
void ProjectPrereqPrereqProjectReferencePropertyBuilder::AssignProperty(
    ProjectPrereq* row, const Project* value) {
    row->SetPrereqProjectReference(value);
}

} // namespace GameCore::Definition
