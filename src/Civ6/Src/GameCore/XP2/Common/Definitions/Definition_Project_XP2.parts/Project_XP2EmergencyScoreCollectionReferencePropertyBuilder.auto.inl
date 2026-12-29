#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/Project_XP2EmergencyScoreCollectionReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
namespace GameCore::Definition {
inline const char * Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyScoreSources as T1 "
           "inner join Projects_XP2 as T2 on T2.ProjectType = T1.FromProject "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void Project_XP2EmergencyScoreCollectionReferencePropertyBuilder::AssignProperty(Project_XP2 * project_XP2, EmergencyScoreSourceReferenceCollection && emergencyScoreCollectionReference) {
    project_XP2->SetEmergencyScoreCollectionReference(std::move(emergencyScoreCollectionReference));
}
}
