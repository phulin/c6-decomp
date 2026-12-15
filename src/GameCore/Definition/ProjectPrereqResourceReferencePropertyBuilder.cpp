#include "GameCore/Definition/ProjectPrereqResourceReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b390
const char* ProjectPrereqResourceReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resources as T1 "
           "inner join Projects as T2 on T2.PrereqResource = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229b3a0
void ProjectPrereqResourceReferencePropertyBuilder::AssignProperty(
    Project* row, const Resource* value) {
    row->SetPrereqResourceReference(value);
}

} // namespace GameCore::Definition
