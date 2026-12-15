#include "GameCore/Definition/ProjectGreatPersonPointsReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229af80
const char* ProjectGreatPersonPointsReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_GreatPersonPoints as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229b010
void ProjectGreatPersonPointsReferencePropertyBuilder::AssignProperty(
    Project* row, Project_GreatPersonPointReferenceCollection&& value) {
    row->SetGreatPersonPointsReference(std::move(value));
}

} // namespace GameCore::Definition
