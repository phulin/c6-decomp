#include <utility>
#include "GameCore/Definition/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"
#include "GameCore/Definition/Project_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229bdc0
const char * Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyScoreSources as T1 "
           "inner join Projects_XP2 as T2 on T2.ProjectType = T1.FromProject "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229bdd0
void Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::AssignProperty(Project_XP2 * project_XP2, EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference) {
    project_XP2->SetEmergencyScoreCollectionReference(std::move(emergencyScoreCollectionReference));
}

} // namespace GameCore::Definition
