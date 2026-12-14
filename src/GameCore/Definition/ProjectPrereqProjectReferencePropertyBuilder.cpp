#include "GameCore/Definition/ProjectPrereqProjectReferencePropertyBuilder.hpp"
#include "GameCore/Definition/project_prereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b820
const char* ProjectPrereqProjectReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join ProjectPrereqs as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b830
void ProjectPrereqProjectReferencePropertyBuilder::AssignProperty(
    ProjectPrereq* row, const Project* value) {
    row->SetProjectReference(value);
}

} // namespace GameCore::Definition
