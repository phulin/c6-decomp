#include <utility>
#include "GameCore/Definition/ProjectYieldConversionsCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229b450
const char * ProjectYieldConversionsCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Project_YieldConversions as T1 "
           "inner join Projects as T2 on T2.ProjectType = T1.ProjectType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229b4e0
void ProjectYieldConversionsCollectionReferencePropertyBuilder::AssignProperty(Project * project, Project_YieldConversionReferenceCollection && yieldConversionsCollectionReference) {
    project->SetYieldConversionsCollectionReference(std::move(yieldConversionsCollectionReference));
}

} // namespace GameCore::Definition
